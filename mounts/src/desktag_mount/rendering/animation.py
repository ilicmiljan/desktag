"""Animates how the tag, the mount, the monitor and the cable go together."""

import math
from collections.abc import Sequence

import bpy
from mathutils import Vector

from desktag_mount.rendering import blender
from desktag_mount.rendering.scene import Scene, cable_path
from desktag_mount.rendering.setups import Setup
from desktag_mount.rendering.timeline import (
    AT_THE_MONITOR,
    END,
    FRAMES_PER_SECOND,
    IN_THE_CLIP,
    LINER_OFF,
    PLUGGED_IN,
    PRESSED_ON,
    SCREWED_ON,
    START,
    TAPE_IN_VIEW,
    TURNED_BACK,
)

IN_PLACE = Vector((0, 0, 0))
# Where the tag and the mount are put together, before they go to the monitor.
WORKPLACE = Vector((62, 0, -30))
OUT_OF_VIEW = Vector((0, -120, 0))
CABLE_DROP = 170


def animate(scene: Scene, setup: Setup) -> None:
    scene_settings = bpy.context.scene
    scene_settings.render.fps = FRAMES_PER_SECOND
    scene_settings.frame_end = END

    _move_tag(scene.tag, setup)
    _put_on_mount(scene.mount)
    _drive_screws(scene.screws)
    _stick_tape(scene, setup)
    _plug_in_cable(scene, setup)
    _move_camera(scene.camera, setup)
    scene_settings.frame_set(START)


def _move_tag(tag: bpy.types.Object, setup: Setup) -> None:
    pivot, approach = Vector(setup.pivot), Vector(setup.approach)

    def pose(frame: int, offset: Vector, turn: float = 0) -> None:
        _key(tag, "location", frame, pivot + offset)
        _key(tag, "rotation_euler", frame, (0, math.radians(turn), 0))

    pose(SCREWED_ON, WORKPLACE)
    pose(TAPE_IN_VIEW, WORKPLACE, setup.turn_to_tape)
    pose(LINER_OFF - 2, WORKPLACE, setup.turn_to_tape)
    pose(TURNED_BACK, WORKPLACE)
    pose(AT_THE_MONITOR, approach)
    pose(AT_THE_MONITOR + 4, approach)
    pose(PRESSED_ON, IN_PLACE)


def _put_on_mount(mount: bpy.types.Object) -> None:
    _key(mount, "location", START + 19, (0, 0, -34))
    _key(mount, "location", START + 55, IN_PLACE)


def _drive_screws(screws: Sequence[bpy.types.Object]) -> None:
    for number, screw in enumerate(screws):
        start = START + 61 + 13 * number
        in_place = screw.location.copy()
        _key(screw, "location", start, in_place + Vector((0, 0, -52)))
        _key(screw, "location", start + 16, in_place + Vector((0, 0, -5)))
        _key(screw, "location", start + 36, in_place)
        _key(screw, "rotation_euler", start + 10, (0, 0, 0))
        _key(screw, "rotation_euler", start + 36, (0, 0, math.radians(-900)))


def _stick_tape(scene: Scene, setup: Setup) -> None:
    red = blender.make_material("Tape liner", (0.88, 0.19, 0.19))
    liner = blender.add_part("Tape liner", setup.liner, red)
    blender.attach([liner], scene.tag)

    outward = Vector(setup.tape_faces)
    for thing in (scene.tape, liner):
        _key(thing, "location", TAPE_IN_VIEW + 2, OUT_OF_VIEW + 30 * outward)
        _key(thing, "location", TAPE_IN_VIEW + 22, 16 * outward)
        _key(thing, "location", TAPE_IN_VIEW + 34, IN_PLACE)
        _show_from(TAPE_IN_VIEW, thing)

    _key(liner, "location", LINER_OFF - 22, IN_PLACE)
    _key(liner, "location", LINER_OFF - 18, 3 * outward)
    _key(liner, "location", LINER_OFF, OUT_OF_VIEW + 34 * outward)
    _hide_from(LINER_OFF + 1, liner)


def _plug_in_cable(scene: Scene, setup: Setup) -> None:
    loose = cable_path(setup.loose_cable)
    last = len(loose) - 1
    # The plug starts out of view, while the far end of the cable stays in place.
    lowered = [(x, y - CABLE_DROP * (1 - index / last), z) for index, (x, y, z) in enumerate(loose)]
    scene.cable.shape_key_add(name="In the clip")
    loose_shape = _add_cable_shape(scene.cable, "Loose", loose)
    lowered_shape = _add_cable_shape(scene.cable, "Lowered", lowered)

    start = PRESSED_ON + 6
    _key(scene.plug, "location", start, (0, -CABLE_DROP, 0))
    _key(scene.plug, "location", PLUGGED_IN, IN_PLACE)
    _key(lowered_shape, "value", start, 1)
    _key(lowered_shape, "value", PLUGGED_IN, 0)
    _key(loose_shape, "value", start, 0)
    _key(loose_shape, "value", PLUGGED_IN, 1)

    _key(loose_shape, "value", PLUGGED_IN + 8, 1)
    _key(loose_shape, "value", IN_THE_CLIP, 0)

    for thing in (scene.cable, scene.plug, *scene.plug.children):
        _show_from(start - 1, thing)


def _add_cable_shape(
    cable: bpy.types.Object, name: str, path: Sequence[Sequence[float]]
) -> bpy.types.ShapeKey:
    shape = cable.shape_key_add(name=name, from_mix=False)
    for point, position in zip(shape.data, path, strict=True):
        point.co = position
    return shape


def _move_camera(camera: blender.Camera, setup: Setup) -> None:
    for frame, target, turn, tilt, distance in setup.views:
        camera.aim(target, turn, tilt, distance)
        camera.target.keyframe_insert("location", frame=frame)
        camera.target.keyframe_insert("rotation_euler", frame=frame)
        camera.camera.keyframe_insert("location", frame=frame)


def _key(thing: bpy.types.bpy_struct, setting: str, frame: int, value: object) -> None:
    setattr(thing, setting, value)
    thing.keyframe_insert(setting, frame=frame)


def _show_from(frame: int, thing: bpy.types.Object) -> None:
    _hide_from(START, thing)
    for setting in ("hide_render", "hide_viewport"):
        _key(thing, setting, frame, False)


def _hide_from(frame: int, thing: bpy.types.Object) -> None:
    for setting in ("hide_render", "hide_viewport"):
        _key(thing, setting, frame, True)
