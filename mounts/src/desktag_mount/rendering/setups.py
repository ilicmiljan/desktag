"""What differs between the scenes."""

import argparse
from collections.abc import Sequence
from dataclasses import dataclass, replace
from typing import NamedTuple

from build123d import Bezier, Line, Part, Pos, Vector, Wire

from desktag_mount.board import FRAME_FRONT, STANDOFF_END
from desktag_mount.mounts import (
    BACK_PANEL_LEFT,
    CLIP_CENTER,
    CLIP_Y,
    EDGE_PANEL_FRONT,
    EDGE_PANEL_LEFT,
    INNER_SIDE,
    PLATE_Y,
    Mount,
    make_back_mount,
    make_edge_mount,
    make_top_edge_mount,
)
from desktag_mount.rendering.timeline import (
    AT_THE_MONITOR,
    END,
    IN_THE_CLIP,
    LINER_OFF,
    PLUGGED_IN,
    PRESSED_ON,
    SCREWED_ON,
    SEEN_FROM_THE_FRONT,
    START,
    TAPE_IN_VIEW,
    TURNED_BACK,
)
from desktag_mount.shapes import Range, box

Point = tuple[float, float, float]

TAPE_THICKNESS = 1.0
LINER_THICKNESS = 0.2
TAPE_MARGIN = 1.5

# The monitor is as thick as it has to be for its front to line up with the tag. With
# the top edge mount, it is further forward and lines up with the shelf.
MONITOR_BACK = STANDOFF_END + TAPE_THICKNESS
MONITOR_THICKNESS = FRAME_FRONT - MONITOR_BACK

MONITOR_WIDTH = 560.0
MONITOR_HEIGHT = 330.0

# The last two points of the cable, which hangs down behind the monitor. When the tag is
# on top of the monitor, -X points down.
HANGING_BESIDE = (Vector(-105, -200, -11), Vector(-105, -400, -11))
HANGING_ON_TOP = (Vector(-200, -40, -11), Vector(-400, -40, -11))
# How far the cable is from the clip before it is pressed in.
LOOSE = 8.0

LEFT = Vector(-1, 0, 0)
UP = Vector(0, 1, 0)
DOWN = Vector(0, -1, 0)
BACK = Vector(0, 0, -1)


class Plug(NamedTuple):
    body: Part
    # Where the cable leaves the plug, and in which direction.
    cable_start: Vector
    cable_direction: Vector


ANGLED_PLUG = Plug(box((-6, 6), (-33, -22.9), (-13, -2.2)), Vector(0, -28.5, -13), BACK)
STRAIGHT_PLUG = Plug(box((-6, 6), (-44.9, -22.9), (-9, -2.4)), Vector(0, -44.9, -5.7), DOWN)


class Bend(NamedTuple):
    """The curve of the cable from the plug to the clip.

    The cable goes straight out of the plug and straight up into the clip. In between,
    the middle pulls it away from the plate. A larger distance makes that end of the
    curve wider. A test checks that no bend is too sharp for a real cable.
    """

    from_plug: float
    middle: Vector
    to_clip: float


BEND_TO_PLATE = Bend(16, Vector(-21, -19.5, -33), 13)
BEND_TO_EDGE_PANEL = Bend(12.5, Vector(-7, -15, -30.5), 8)
# From the straight plug, the cable makes a loop below the tag.
LOOP_TO_PLATE = Bend(30, Vector(-35, -63.5, -45), 25.5)


class View(NamedTuple):
    """Where the camera is at a moment of the video. See Camera.aim for the angles."""

    frame: int
    target: Point
    turn: float
    tilt: float
    distance: float


VIEWS_BESIDE = [
    View(START, (60, -2, -52), 118, 14, 265),
    View(SCREWED_ON - 22, (58, -2, -44), 128, 14, 240),
    View(SCREWED_ON, (54, -3, -36), 132, 12, 230),
    View(TAPE_IN_VIEW, (52, -4, -34), 140, 10, 235),
    View(LINER_OFF, (52, -4, -34), 140, 10, 235),
    View(AT_THE_MONITOR - 2, (0, -6, -16), 142, 14, 285),
    View(PRESSED_ON, (-14, -6, -12), 146, 12, 265),
]
VIEWS_WITH_ANGLED_PLUG = [
    *VIEWS_BESIDE,
    View(PLUGGED_IN - 16, (-14, -14, -14), 146, 8, 265),
    View(IN_THE_CLIP + 8, (-14, -10, -14), 146, 10, 250),
    View(SEEN_FROM_THE_FRONT, (-22, -8, 0), 14, 8, 285),
    View(END, (-22, -8, 0), 10, 7, 280),
]
VIEWS_WITH_STRAIGHT_PLUG = [
    *VIEWS_BESIDE,
    View(PLUGGED_IN - 16, (-14, -30, -14), 146, 8, 340),
    View(IN_THE_CLIP + 8, (-14, -30, -14), 146, 10, 330),
    View(SEEN_FROM_THE_FRONT, (-22, -22, 0), 14, 8, 310),
    View(END, (-22, -22, 0), 10, 7, 305),
]
VIEWS_ON_TOP = [
    View(START, (2, 34, -52), 118, 14, 320),
    View(SCREWED_ON - 22, (2, 32, -44), 128, 14, 295),
    View(SCREWED_ON, (3, 34, -36), 132, 12, 290),
    View(TAPE_IN_VIEW, (4, 52, -34), 140, 10, 300),
    View(LINER_OFF, (4, 52, -34), 140, 10, 300),
    View(TURNED_BACK, (4, 36, -28), 141, 12, 325),
    View(AT_THE_MONITOR - 2, (6, -26, -16), 142, 14, 330),
    View(PRESSED_ON, (6, -30, -12), 146, 12, 310),
    View(PLUGGED_IN - 16, (14, -30, -14), 165, 12, 310),
    View(IN_THE_CLIP + 8, (10, -28, -14), 180, 16, 290),
    View(SEEN_FROM_THE_FRONT, (8, -16, 0), 14, 8, 285),
    View(END, (8, -16, 0), 10, 7, 280),
]
VIEWS_OF_TOP_EDGE_MOUNT = [
    View(START, (2, 46, -52), 118, 14, 275),
    View(SCREWED_ON - 22, (2, 50, -44), 128, 14, 240),
    View(SCREWED_ON, (3, 50, -38), 132, 12, 235),
    View(TAPE_IN_VIEW, (4, 54, -34), 140, 10, 235),
    View(LINER_OFF, (4, 54, -34), 140, 10, 235),
    View(TURNED_BACK, (4, 46, -28), 141, 12, 275),
    View(AT_THE_MONITOR - 2, (4, 3, -16), 142, 14, 305),
    View(PRESSED_ON, (6, -8, -12), 146, 12, 265),
    View(PLUGGED_IN - 16, (14, -14, -14), 165, 12, 285),
    View(IN_THE_CLIP + 8, (8, -12, -14), 180, 16, 260),
    View(SEEN_FROM_THE_FRONT, (8, -10, 0), 14, 8, 270),
    View(END, (8, -10, 0), 10, 7, 265),
]


@dataclass(frozen=True)
class Monitor:
    # The edge next to the tag, and how far the monitor reaches from there.
    edge: float
    reach: float
    # Where the monitor begins and ends along that edge.
    along_edge: Range
    # The same for the thicker part of its back.
    bulge_along_edge: Range
    back: float


@dataclass(frozen=True)
class Setup:
    name: str
    mount: Mount
    monitor: Monitor
    tape: Part
    liner: Part
    # The direction in which the sticky side of the tape faces.
    tape_faces: Point

    plug: Plug
    # The cable from the plug to the back of the monitor, in the clip and before it
    # is pressed in.
    cable: Wire
    loose_cable: Wire

    # The animation turns the tag around the pivot to show the tape, and presses
    # it onto the monitor from the approach position.
    pivot: Point
    turn_to_tape: float
    approach: Point
    taped_to: str
    views: Sequence[View]

    # On the top edge, the whole scene is turned a quarter turn to the left.
    is_on_top: bool = False


def choose_setups() -> list[Setup]:
    """All setups, or only the ones that are named on the command line."""
    setups = {setup.name: setup for setup in make_setups()}
    parser = argparse.ArgumentParser()
    parser.add_argument("names", nargs="*", choices=setups, help="what to render (default: all)")
    names = parser.parse_args().names
    return [setups[name] for name in names or setups]


def make_setups() -> list[Setup]:
    """Beside the monitor and on top of it, one setup has a straight plug and one an angled plug."""
    return [
        make_back_setup(),
        make_edge_setup(),
        make_back_on_top_setup(),
        make_top_edge_setup(),
    ]


def make_back_setup() -> Setup:
    mount = make_back_mount()
    monitor_edge = INNER_SIDE - 0.8
    tape_x = (BACK_PANEL_LEFT + TAPE_MARGIN, monitor_edge - TAPE_MARGIN)
    return Setup(
        name=mount.name,
        mount=mount,
        monitor=_monitor_beside_tag(monitor_edge),
        tape=box(tape_x, _tape_y(), (STANDOFF_END, MONITOR_BACK)),
        liner=box(tape_x, _tape_y(), (MONITOR_BACK, MONITOR_BACK + LINER_THICKNESS)),
        tape_faces=(0, 0, 1),
        plug=STRAIGHT_PLUG,
        cable=_route_cable(mount, STRAIGHT_PLUG, LOOP_TO_PLATE, HANGING_BESIDE),
        loose_cable=_route_cable(mount, STRAIGHT_PLUG, LOOP_TO_PLATE, HANGING_BESIDE, LOOSE),
        pivot=(-15, -0.5, -6),
        turn_to_tape=128,
        approach=(0, 0, -38),
        taped_to="back",
        views=VIEWS_WITH_STRAIGHT_PLUG,
    )


def make_edge_setup() -> Setup:
    mount = make_edge_mount()
    monitor_edge = EDGE_PANEL_LEFT - TAPE_THICKNESS
    tape_z = (MONITOR_BACK, EDGE_PANEL_FRONT - 1)
    return Setup(
        name=mount.name,
        mount=mount,
        monitor=_monitor_beside_tag(monitor_edge),
        tape=box((monitor_edge, EDGE_PANEL_LEFT), _tape_y(), tape_z),
        liner=box((monitor_edge - LINER_THICKNESS, monitor_edge), _tape_y(), tape_z),
        tape_faces=(-1, 0, 0),
        plug=ANGLED_PLUG,
        cable=_route_cable(mount, ANGLED_PLUG, BEND_TO_EDGE_PANEL, HANGING_BESIDE),
        loose_cable=_route_cable(mount, ANGLED_PLUG, BEND_TO_EDGE_PANEL, HANGING_BESIDE, LOOSE),
        pivot=(-2, -0.5, -9),
        turn_to_tape=-104,
        approach=(42, 0, 0),
        taped_to="edge",
        views=VIEWS_WITH_ANGLED_PLUG,
    )


def make_back_on_top_setup() -> Setup:
    """The back mount again, but on the top edge of the monitor."""
    beside = make_back_setup()
    return replace(
        beside,
        name="back_mount_on_top",
        monitor=_monitor_below_tag(beside.monitor.edge, MONITOR_BACK),
        plug=ANGLED_PLUG,
        cable=_route_cable(beside.mount, ANGLED_PLUG, BEND_TO_PLATE, HANGING_ON_TOP),
        loose_cable=_route_cable(beside.mount, ANGLED_PLUG, BEND_TO_PLATE, HANGING_ON_TOP, LOOSE),
        turn_to_tape=160,
        views=VIEWS_ON_TOP,
        is_on_top=True,
    )


def make_top_edge_setup() -> Setup:
    mount = make_top_edge_mount()
    monitor_edge = EDGE_PANEL_LEFT - TAPE_THICKNESS
    # The lip touches the back of the monitor. Only the shelf is taped.
    tape_z = (STANDOFF_END + 1, EDGE_PANEL_FRONT - 1)
    return Setup(
        name=mount.name,
        mount=mount,
        monitor=_monitor_below_tag(monitor_edge, STANDOFF_END),
        tape=box((monitor_edge, EDGE_PANEL_LEFT), _tape_y(), tape_z),
        liner=box((monitor_edge - LINER_THICKNESS, monitor_edge), _tape_y(), tape_z),
        tape_faces=(-1, 0, 0),
        plug=STRAIGHT_PLUG,
        cable=_route_cable(mount, STRAIGHT_PLUG, LOOP_TO_PLATE, HANGING_ON_TOP),
        loose_cable=_route_cable(mount, STRAIGHT_PLUG, LOOP_TO_PLATE, HANGING_ON_TOP, LOOSE),
        pivot=(-2, -0.5, -9),
        turn_to_tape=-128,
        approach=(26, 0, 0),
        taped_to="top edge",
        views=VIEWS_OF_TOP_EDGE_MOUNT,
        is_on_top=True,
    )


def _monitor_beside_tag(edge: float) -> Monitor:
    return Monitor(edge, MONITOR_WIDTH, (45 - MONITOR_HEIGHT, 45), (-280, -60), MONITOR_BACK)


def _monitor_below_tag(edge: float, back: float) -> Monitor:
    return Monitor(edge, MONITOR_HEIGHT, (-70, MONITOR_WIDTH - 70), (35, 385), back)


def _tape_y() -> Range:
    bottom, top = PLATE_Y
    return bottom + TAPE_MARGIN, top - TAPE_MARGIN


def _route_cable(
    mount: Mount, plug: Plug, bend: Bend, hanging: tuple[Vector, Vector], distance: float = 0
) -> Wire:
    """Leads the cable from the plug through the clip to the back of the monitor.

    The distance is how far the cable is outside the clip.
    """
    bottom, top = CLIP_Y
    out_of_clip = mount.clip.x_axis.direction * distance
    # The underside of the clip is slanted, so it begins further up at its center.
    enter = (mount.clip * Pos(CLIP_CENTER, bottom + CLIP_CENTER, 0)).position + out_of_clip
    leave = (mount.clip * Pos(CLIP_CENTER, top, 0)).position + out_of_clip
    turned = leave + 13 * UP + 13 * LEFT
    return Wire(
        [
            Bezier(
                plug.cable_start,
                plug.cable_start + bend.from_plug * plug.cable_direction,
                bend.middle + out_of_clip,
                enter - bend.to_clip * UP,
                enter,
            ),
            Line(enter, leave),
            Bezier(leave, leave + 7.2 * UP, turned - 7.2 * LEFT, turned),
            Bezier(turned, turned + 60 * LEFT, *hanging),
        ]
    )
