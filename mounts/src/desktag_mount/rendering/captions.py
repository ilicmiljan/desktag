"""Puts the captions on a video, in Blender's video editor.

There they stay sharp. In front of the camera, they would be out of focus.
"""

import bpy

from desktag_mount.mounts import SCREW_LENGTH
from desktag_mount.paths import FONTS
from desktag_mount.rendering.timeline import (
    IN_THE_CLIP,
    LINER_OFF,
    PRESSED_ON,
    SCREWED_ON,
    START,
)

# In pixels, for the size of the videos in videos.py.
SIZE = 45
# From the left and the bottom, as a share of the picture.
POSITION = (0.5, 0.078)
MARGIN = 0.013

WHITE = (1, 1, 1, 1)
BLACK = (0.1, 0.1, 0.12, 1)


def add_captions(video: bpy.types.Scene, taped_to: str) -> None:
    captions = [
        (
            START,
            SCREWED_ON,
            f"1. Screw the mount to the tag with four M2 × {SCREW_LENGTH:g} mm screws",
        ),
        (SCREWED_ON + 18, LINER_OFF, "2. Add double-sided tape and peel off the liner"),
        (LINER_OFF + 8, PRESSED_ON + 4, f"3. Press it onto the {taped_to} of the monitor"),
        (PRESSED_ON + 10, IN_THE_CLIP + 6, "4. Plug in the cable and press it into the clip"),
    ]
    font = bpy.data.fonts.load(str(FONTS / "HankenGrotesk.woff2"))
    font.pack()
    for start, end, words in captions:
        caption = video.sequence_editor.strips.new_effect(
            name=words, type="TEXT", channel=2, frame_start=start, length=end - start
        )
        caption.text = words
        caption.font = font
        caption.font_size = SIZE
        caption.color = WHITE
        caption.location = POSITION
        caption.use_box = True
        caption.box_color = BLACK
        caption.box_margin = MARGIN
        caption.box_roundness = 1
