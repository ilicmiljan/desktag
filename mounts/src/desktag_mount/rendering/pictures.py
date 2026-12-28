"""Renders a picture of each mount from the front and from behind."""

import bpy

from desktag_mount.paths import RENDERS
from desktag_mount.rendering.scene import build_scene
from desktag_mount.rendering.setups import Setup, choose_setups


def render_pictures(setup: Setup) -> None:
    camera = build_scene(setup).camera
    render = bpy.context.scene.render
    render.resolution_x = 2400
    render.resolution_y = 1800
    render.image_settings.file_format = "JPEG"
    render.image_settings.quality = 92
    bpy.context.scene.cycles.samples = 200

    if setup.is_on_top:
        camera.aim((2, -14, -5), turn=-19, tilt=10, distance=230)
    else:
        camera.aim((-22, -17, -5), turn=19, tilt=10, distance=250)
    _save(f"{setup.name}_front")

    if setup.is_on_top:
        camera.aim((2, -20, -12), turn=207, tilt=15, distance=240)
    else:
        camera.aim((-26, -18, -12), turn=147, tilt=15, distance=255)
    _save(f"{setup.name}_rear")


def _save(name: str) -> None:
    file = RENDERS / f"{name}.jpg"
    bpy.context.scene.render.filepath = str(file)
    bpy.ops.render.render(write_still=True)
    print(f"Saved {file}")


def main() -> None:
    RENDERS.mkdir(exist_ok=True)
    for setup in choose_setups():
        render_pictures(setup)
