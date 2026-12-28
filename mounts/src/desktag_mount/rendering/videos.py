"""Renders the assembly video of each mount, and saves its Blender file."""

import bpy

from desktag_mount.paths import RENDERS
from desktag_mount.rendering.animation import animate
from desktag_mount.rendering.captions import add_captions
from desktag_mount.rendering.scene import build_scene
from desktag_mount.rendering.setups import Setup, choose_setups


def render_video(setup: Setup) -> None:
    animate(build_scene(setup), setup)
    video = _make_video(bpy.context.scene)
    add_captions(video, setup.taped_to)
    _set_video_format(video, setup.name)
    _open_in_camera_view()
    # Without this, Blender keeps a copy of the previous file.
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(RENDERS / f"{setup.name}.blend"), compress=True)

    print(f"Rendering {setup.name}.mp4")
    bpy.ops.render.render(animation=True, scene=video.name)


def _make_video(scene: bpy.types.Scene) -> bpy.types.Scene:
    """A scene for Blender's video editor that shows the given scene."""
    video = bpy.data.scenes.new("Video")
    # A new scene has different colors.
    video.view_settings.view_transform = scene.view_settings.view_transform
    video.frame_end = scene.frame_end
    video.render.fps = scene.render.fps
    for render in (scene.render, video.render):
        render.resolution_x = 2560
        render.resolution_y = 1440
    strips = video.sequence_editor_create().strips
    strips.new_scene(name="Assembly", scene=scene, channel=1, frame_start=1)
    return video


def _set_video_format(video: bpy.types.Scene, name: str) -> None:
    render = video.render
    # In Blender, // is the folder of the Blender file.
    render.filepath = f"//{name}.mp4"
    render.image_settings.media_type = "VIDEO"
    render.image_settings.file_format = "FFMPEG"
    render.ffmpeg.format = "MPEG4"
    render.ffmpeg.codec = "H264"
    render.ffmpeg.constant_rate_factor = "HIGH"


def _open_in_camera_view() -> None:
    for screen in bpy.data.screens:
        for area in screen.areas:
            if area.type == "VIEW_3D":
                view = area.spaces.active
                view.region_3d.view_perspective = "CAMERA"
                view.shading.type = "MATERIAL"
                view.overlay.show_overlays = False


def main() -> None:
    RENDERS.mkdir(exist_ok=True)
    for setup in choose_setups():
        render_video(setup)
