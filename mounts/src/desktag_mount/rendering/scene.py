"""The tag on its mount, taped to a monitor, with the cable plugged in."""

import math
from collections.abc import Sequence
from dataclasses import dataclass

import bpy
from build123d import (
    Axis,
    Box,
    Cylinder,
    Part,
    Plane,
    Polyline,
    Pos,
    Rot,
    Wire,
    fillet,
    make_face,
    revolve,
)
from mathutils import Vector

from desktag_mount.board import (
    DISPLAY_HEIGHT,
    DISPLAY_WIDTH,
    FRAME_BOTTOM,
    FRAME_FRONT,
    FRAME_TOP,
    STANDOFFS,
    load_components,
)
from desktag_mount.mounts import CABLE_DIAMETER, PLATE_BACK, SCREW_LENGTH
from desktag_mount.paths import IMAGES
from desktag_mount.rendering import blender
from desktag_mount.rendering.setups import (
    MONITOR_THICKNESS,
    Monitor,
    Plug,
    Point,
    Setup,
)
from desktag_mount.shapes import box

ORANGE = (0.98, 0.63, 0.25)
WHITE = (0.87, 0.87, 0.86)
STEEL = (0.81, 0.81, 0.83)
DARK_GRAY = (0.2, 0.2, 0.21)

THREAD_PITCH = 0.4

CABLE_POINTS = 1000


@dataclass(frozen=True)
class Scene:
    # The tag, the mount, the screws and the tape, which move together.
    tag: bpy.types.Object
    mount: bpy.types.Object
    screws: Sequence[bpy.types.Object]
    tape: bpy.types.Object
    cable: bpy.types.Object
    plug: bpy.types.Object
    camera: blender.Camera


def build_scene(setup: Setup) -> Scene:
    blender.start_scene()
    _add_studio_light()

    monitor = _add_monitor(setup.monitor)
    orange = blender.make_material("Mount", ORANGE, roughness=0.6, grain=0.05, softness=0.1)
    foam = blender.make_material("Tape", WHITE, roughness=0.8)
    mount = blender.add_part("Mount", setup.mount.part, orange)
    tape = blender.add_part("Tape", setup.tape, foam)
    screws = _add_screws()

    tag = blender.add_object("Tag and mount")
    tag.location = setup.pivot
    display = _add_display(setup.is_on_top)
    blender.attach([*_add_board(), display, mount, tape, *screws], tag)
    cable = _add_cable(setup.cable)
    plug = _add_plug(setup.plug)

    if setup.is_on_top:
        everything = blender.add_object("Everything")
        blender.attach([*monitor, tag, cable, plug], everything)
        everything.rotation_euler.z = math.radians(90)

    return Scene(
        tag=tag,
        mount=mount,
        screws=screws,
        tape=tape,
        cable=cable,
        plug=plug,
        camera=blender.Camera(),
    )


def _add_studio_light() -> None:
    """One strong light from the side, and weaker ones that keep the shadows soft."""
    blender.set_background((0.92, 0.92, 0.925), strength=0.28)
    blender.add_light("Main light", Vector((-230, 220, -150)), 1_750_000, width=150, height=110)
    blender.add_light("Edge light", Vector((240, 150, 60)), 800_000, width=60, height=240)
    blender.add_light("Back light", Vector((170, 20, -330)), 150_000, width=240, height=240)
    blender.add_light("Front light", Vector((0, 200, 260)), 500_000, width=200, height=200)


def cable_path(cable: Wire) -> list[Point]:
    """Evenly spaced points along the cable."""
    return [tuple(cable @ (index / (CABLE_POINTS - 1))) for index in range(CABLE_POINTS)]


def _add_board() -> list[bpy.types.Object]:
    chip = blender.make_material("Chip", DARK_GRAY)
    steel = _make_steel()
    plastic = blender.make_material("White plastic", (0.85, 0.84, 0.8))
    # By their names in Waveshare's model. Everything else looks like a chip.
    materials = {
        "ESP32-S3-TOUCH-AMOLED-1_64-CASE": blender.make_material(
            "Case", (0.15, 0.15, 0.16), roughness=0.36, grain=0.012
        ),
        "MS-DO0164FMST02": blender.make_material(
            "Glass", blender.GLASS_COLOR, blender.GLASS_ROUGHNESS
        ),
        "BOARD": blender.make_material("Circuit board", (0.09, 0.12, 0.15)),
        "HEX_STUDS-M2XH4XL3": blender.make_material("Brass", (0.91, 0.75, 0.46), 0.27, metallic=1),
        # The antenna, the USB-C port, the card slot, the battery connector and the buttons.
        "J4_ASM": blender.make_material("Antenna", (0.85, 0.12, 0.12)),
        "J1_ASM": steel,
        "MUP-M6017-8P-2_5H": steel,
        "HP1_25MM-2P-SMT-HORIZONTAL": plastic,
        "KEY1_ASM": plastic,
        "KEY2_ASM": plastic,
    }
    return [
        blender.add_part(component.label, component, materials.get(component.label, chip))
        for component in load_components()
    ]


def _add_display(is_landscape: bool) -> bpy.types.Object:
    if is_landscape:
        file = IMAGES / "free-screen-landscape.png"
        display = blender.add_picture("Display", file, DISPLAY_HEIGHT, DISPLAY_WIDTH)
        display.rotation_euler.z = math.radians(-90)
    else:
        file = IMAGES / "free-screen.png"
        display = blender.add_picture("Display", file, DISPLAY_WIDTH, DISPLAY_HEIGHT)
    # Just in front of the glass in Waveshare's model.
    display.location = (0, (FRAME_BOTTOM + FRAME_TOP) / 2, FRAME_FRONT - 0.04)
    return display


def _add_monitor(monitor: Monitor) -> list[bpy.types.Object]:
    dark = blender.make_material("Monitor", DARK_GRAY, roughness=0.46, grain=0.02)
    blue = blender.make_material("Monitor screen", (0.1, 0.1, 0.1), glow=(0.25, 0.35, 0.48))
    front = monitor.back + MONITOR_THICKNESS

    edge = monitor.edge
    far_edge = edge - monitor.reach
    start, end = monitor.along_edge
    body = box((far_edge, edge), (start, end), (monitor.back, front))
    bulge = box(
        (far_edge + 15, edge - 130),
        monitor.bulge_along_edge,
        (monitor.back - 35, monitor.back + 1),
    )
    screen = box((far_edge + 6, edge - 6), (start + 6, end - 6), (front - 0.1, front + 0.1))
    return [
        blender.add_part("Monitor", fillet(body.edges(), 1.2), dark),
        blender.add_part("Monitor back", fillet(bulge.edges(), 12), dark),
        blender.add_part("Monitor screen", screen, blue),
    ]


def _make_steel() -> bpy.types.Material:
    return blender.make_material("Steel", STEEL, roughness=0.27, metallic=1)


def _add_screws() -> list[bpy.types.Object]:
    steel = _make_steel()
    screw = _make_screw()
    screws = []
    for number, (x, y) in enumerate(STANDOFFS, start=1):
        thing = blender.add_part(f"Screw {number}", screw, steel)
        thing.location = (x, y, PLATE_BACK)
        screws.append(thing)
    return screws


def _make_screw() -> Part:
    """An M2 screw that points toward +Z, with the underside of its head at Z 0."""
    outline = [(0, 0), (0.8, 0)]
    for turn in range(int(SCREW_LENGTH / THREAD_PITCH)):
        start = turn * THREAD_PITCH
        outline += [(1, start + THREAD_PITCH / 2), (0.8, start + THREAD_PITCH)]
    outline += [(0.8, SCREW_LENGTH), (0, SCREW_LENGTH)]
    thread = revolve(make_face(Plane.XZ * Polyline(*outline, close=True)), Axis.Z)

    head = Pos(0, 0, -0.8) * Cylinder(1.9, 1.6)
    head = fillet(head.edges().group_by(Axis.Z)[0], 0.7)
    for angle in (0, 90):
        head -= Pos(0, 0, -1.6) * Rot(0, 0, angle) * Box(2.2, 0.5, 1.6)
    return thread + head


def _add_cable(cable: Wire) -> bpy.types.Object:
    path = cable_path(cable)
    curve = bpy.data.curves.new("Cable", "CURVE")
    curve.dimensions = "3D"
    curve.bevel_depth = CABLE_DIAMETER / 2
    curve.bevel_resolution = 14
    line = curve.splines.new("POLY")
    line.points.add(len(path) - 1)
    line.use_smooth = True
    for point, position in zip(line.points, path, strict=True):
        point.co = (*position, 1)
    white = blender.make_material("Cable", WHITE, roughness=0.42, grain=0.01, softness=0.2)
    curve.materials.append(white)
    return blender.add_object("Cable", curve)


def _add_plug(plug: Plug) -> bpy.types.Object:
    tip = box((-4.1, 4.1), (-23.5, -16.8), (-6.9, -4.5))
    white = blender.make_material("Plug", WHITE, roughness=0.36, grain=0.01, softness=0.2)
    steel = _make_steel()
    body = blender.add_part("Plug", fillet(plug.body.edges(), 2), white)
    blender.attach([blender.add_part("Plug tip", tip, steel)], body)
    return body
