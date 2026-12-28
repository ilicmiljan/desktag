"""Helpers for building a Blender scene from build123d parts."""

import math
from collections.abc import Sequence
from pathlib import Path

import bpy
from build123d import Shape
from mathutils import Color, Vector

RgbColor = Sequence[float]

MESH_TOLERANCE = 0.005
MESH_ANGLE = 0.08
SAMPLES = 64

GLASS_COLOR = (0.05, 0.05, 0.06)
GLASS_ROUGHNESS = 0.05

GRAINS_PER_MILLIMETER = 8
# How much the roughness of a grainy surface varies.
GRAIN_ROUGHNESS = 0.06
# How far light gets into soft plastic.
SOFT_DEPTH = 0.6

LENS = 60
# Blender takes the millimeters of this scene for meters, so a real f/16 is this small.
F_STOP = 16 / 1000


def start_scene() -> None:
    bpy.ops.wm.read_factory_settings(use_empty=True)
    scene = bpy.context.scene
    _use_cycles(scene)
    scene.view_settings.view_transform = "Standard"


def _use_cycles(scene: bpy.types.Scene) -> None:
    """Cycles is slower than Blender's default renderer, but its light is realistic."""
    scene.render.engine = "CYCLES"
    scene.render.use_persistent_data = True
    scene.cycles.samples = SAMPLES
    scene.cycles.use_denoising = True
    scene.cycles.max_bounces = 10
    scene.cycles.sample_clamp_indirect = 8

    preferences = bpy.context.preferences.addons["cycles"].preferences
    graphics_cards = [
        kind
        for kind, *_ in preferences.get_device_types(bpy.context)
        if preferences.get_devices_for_type(kind)
    ]
    if graphics_cards:
        preferences.compute_device_type = graphics_cards[0]
        for device in preferences.devices:
            device.use = device.type == graphics_cards[0]
        scene.cycles.device = "GPU"
        scene.cycles.denoising_use_gpu = True


def add_object(name: str, data: bpy.types.ID | None = None) -> bpy.types.Object:
    thing = bpy.data.objects.new(name, data)
    bpy.context.scene.collection.objects.link(thing)
    return thing


def add_part(name: str, part: Shape, material: bpy.types.Material) -> bpy.types.Object:
    # Each face has its own vertices, so the edges stay sharp in smooth shading.
    vertices, triangles = part.tessellate(MESH_TOLERANCE, MESH_ANGLE)
    mesh = bpy.data.meshes.new(name)
    mesh.from_pydata([tuple(vertex) for vertex in vertices], [], triangles)
    mesh.shade_smooth()
    mesh.materials.append(material)
    return add_object(name, mesh)


def add_picture(name: str, file: Path, width: float, height: float) -> bpy.types.Object:
    """A glowing picture behind glass that faces the viewer."""
    x, y = width / 2, height / 2
    mesh = bpy.data.meshes.new(name)
    mesh.from_pydata([(-x, -y, 0), (x, -y, 0), (x, y, 0), (-x, y, 0)], [], [(0, 1, 2, 3)])
    corners = mesh.uv_layers.new().data
    for corner, position in zip(corners, [(0, 0), (1, 0), (1, 1), (0, 1)], strict=True):
        corner.uv = position

    material = make_material(name, GLASS_COLOR, GLASS_ROUGHNESS)
    image = material.node_tree.nodes.new("ShaderNodeTexImage")
    image.image = bpy.data.images.load(str(file))
    image.image.pack()
    surface = _surface(material)
    surface.inputs["Emission Strength"].default_value = 1
    material.node_tree.links.new(image.outputs["Color"], surface.inputs["Emission Color"])
    mesh.materials.append(material)
    return add_object(name, mesh)


def make_material(
    name: str,
    color: RgbColor,
    roughness: float = 0.5,
    metallic: float = 0,
    glow: RgbColor | None = None,
    grain: float = 0,
    softness: float = 0,
) -> bpy.types.Material:
    """A material from colors as you see them on a screen, from 0 to 1.

    The grain is the depth of a fine surface texture in millimeters. The softness
    is how much light, from 0 to 1, gets into the material, as in white plastic.
    """
    material = bpy.data.materials.new(name)
    inputs = _surface(material).inputs
    inputs["Base Color"].default_value = _linear(color)
    inputs["Roughness"].default_value = roughness
    inputs["Metallic"].default_value = metallic
    inputs["Subsurface Weight"].default_value = softness
    inputs["Subsurface Scale"].default_value = SOFT_DEPTH
    if grain:
        _add_grain(material, grain)
    if glow:
        inputs["Emission Color"].default_value = _linear(glow)
        inputs["Emission Strength"].default_value = 1
    return material


def _add_grain(material: bpy.types.Material, depth: float) -> None:
    surface = _surface(material)
    nodes, links = material.node_tree.nodes, material.node_tree.links

    position = nodes.new("ShaderNodeTexCoord")
    noise = nodes.new("ShaderNodeTexNoise")
    noise.inputs["Scale"].default_value = GRAINS_PER_MILLIMETER
    links.new(position.outputs["Object"], noise.inputs["Vector"])

    bumps = nodes.new("ShaderNodeBump")
    bumps.inputs["Distance"].default_value = depth
    links.new(noise.outputs["Factor"], bumps.inputs["Height"])
    links.new(bumps.outputs["Normal"], surface.inputs["Normal"])

    roughness = nodes.new("ShaderNodeMapRange")
    average = surface.inputs["Roughness"].default_value
    roughness.inputs["To Min"].default_value = average - GRAIN_ROUGHNESS
    roughness.inputs["To Max"].default_value = average + GRAIN_ROUGHNESS
    links.new(noise.outputs["Factor"], roughness.inputs["Value"])
    links.new(roughness.outputs["Result"], surface.inputs["Roughness"])


def attach(things: Sequence[bpy.types.Object], parent: bpy.types.Object) -> None:
    """Makes things move together with the parent, without moving them now."""
    for thing in things:
        thing.parent = parent
        thing.matrix_parent_inverse = parent.matrix_basis.inverted()


def add_light(name: str, position: Vector, power: float, width: float, height: float) -> None:
    """A soft light that shines on the center of the scene."""
    light = bpy.data.lights.new(name, "AREA")
    light.shape = "RECTANGLE"
    light.energy = power
    light.size = width
    light.size_y = height
    lamp = add_object(name, light)
    lamp.visible_camera = False
    lamp.location = position
    lamp.rotation_euler = (-position).to_track_quat("-Z", "Y").to_euler()


def set_background(color: RgbColor, strength: float) -> None:
    """The camera sees the color as it is. The strength is how much light it gives."""
    world = bpy.data.worlds.new("World")
    background = world.node_tree.nodes["Background"].inputs
    background["Color"].default_value = _linear(color)
    seen_by = world.node_tree.nodes.new("ShaderNodeLightPath")
    brightness = world.node_tree.nodes.new("ShaderNodeMapRange")
    brightness.inputs["To Min"].default_value = strength
    brightness.inputs["To Max"].default_value = 1
    world.node_tree.links.new(seen_by.outputs["Is Camera Ray"], brightness.inputs["Value"])
    world.node_tree.links.new(brightness.outputs["Result"], background["Strength"])
    bpy.context.scene.world = world


class Camera:
    """A camera that circles around a target and focuses on it."""

    def __init__(self) -> None:
        self.target = add_object("Camera target")
        self.camera = add_object("Camera", bpy.data.cameras.new("Camera"))
        self.camera.data.lens = LENS
        self.camera.data.clip_end = 5000
        self.camera.data.dof.use_dof = True
        self.camera.data.dof.focus_object = self.target
        self.camera.data.dof.aperture_fstop = F_STOP
        self.camera.parent = self.target
        bpy.context.scene.camera = self.camera

    def aim(self, target: Sequence[float], turn: float, tilt: float, distance: float) -> None:
        """Turn 0 looks from the front and 180 from behind. A tilt looks down from above."""
        self.target.location = target
        self.target.rotation_euler = (math.radians(-tilt), math.radians(turn), 0)
        self.camera.location = (0, 0, distance)


def _surface(material: bpy.types.Material) -> bpy.types.Node:
    return material.node_tree.nodes["Principled BSDF"]


def _linear(color: RgbColor) -> tuple[float, float, float, float]:
    return (*Color(color).from_srgb_to_scene_linear(), 1)
