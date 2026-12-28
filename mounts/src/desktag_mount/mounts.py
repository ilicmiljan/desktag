"""The three mounts.

The tag screws onto a plate, and a clip leads the cable behind the monitor. With
the back mount and the edge mount, the tag sits to the right of the monitor. The
back mount is taped to the back of the monitor, the edge mount to its side edge.

The top edge mount holds the tag above the monitor. It is turned a quarter turn to
the left there, so its -X side points down.
"""

from dataclasses import dataclass

from build123d import (
    Axis,
    Circle,
    Convexity,
    Cylinder,
    Edge,
    Location,
    Part,
    Plane,
    Polyline,
    Pos,
    Rectangle,
    Rot,
    ShapeList,
    Sketch,
    extrude,
    fillet,
    make_face,
)

from desktag_mount.board import (
    FRAME_BOTTOM,
    FRAME_CORNER,
    FRAME_FRONT,
    FRAME_LEFT,
    FRAME_RIGHT,
    FRAME_TOP,
    STANDOFF_END,
    STANDOFFS,
)
from desktag_mount.shapes import Range, box

# Change these to fit your monitor and cable. The clip also holds cables that are
# up to 0.2 mm thinner or 0.6 mm thicker.
BACK_PANEL_WIDTH = 40.0
EDGE_PANEL_DEPTH = 30.0
CABLE_DIAMETER = 4.0

# The screws go through the plate into the standoffs, but must not reach the bottom.
WALL = 2.6
SCREW_LENGTH = 5.0
SCREW_HOLE_DIAMETER = 2.6
FRAME_GAP = 0.6

# The mounts are slightly smaller than the frame of the tag, with the same corners.
FRAME_INSET = 0.25
PLATE_Y: Range = (FRAME_BOTTOM + FRAME_INSET, FRAME_TOP - FRAME_INSET)
PLATE_RIGHT = FRAME_RIGHT - FRAME_INSET
PLATE_BACK = STANDOFF_END - WALL
CORNER_RADIUS = FRAME_CORNER - FRAME_INSET
SMALL_CORNER_RADIUS = 1.5
INNER_CORNER_RADIUS = 1.0
EDGE_RADIUS = 0.6

# The opening in the plate for the antenna.
ANTENNA_X: Range = (-6.0, 6.0)
ANTENNA_BOTTOM = 15.0

# The side of the tag that faces the monitor.
INNER_SIDE = FRAME_LEFT - FRAME_GAP

BACK_PANEL_LEFT = INNER_SIDE - BACK_PANEL_WIDTH

# The edge panel ends just behind the front of the tag, so that it is hard to see.
EDGE_PANEL_LEFT = INNER_SIDE - WALL
EDGE_PANEL_FRONT = FRAME_FRONT - 1
EDGE_PANEL_BACK = EDGE_PANEL_FRONT - EDGE_PANEL_DEPTH

# The top edge mount has a shelf on the top edge, and a lip behind the monitor. The
# lip is short, because the back of many monitors gets thicker further down.
LIP_LENGTH = 9.0
LIP_END = EDGE_PANEL_LEFT - LIP_LENGTH

# The arms of the clip bend when the cable is pressed in. They are long and thin, so
# that they don't break. At the base, they widen into the plate, which spreads the load.
CLIP_WALL = 1.2
CLIP_ARM_LENGTH = 5.0
CLIP_OPENING = 0.8 * CABLE_DIAMETER
CLIP_BASE_RADIUS = 1.5
CLIP_EDGE_RADIUS = 0.4
CLIP_HOLE_RADIUS = CABLE_DIAMETER / 2 + 0.3
CLIP_RADIUS = CLIP_HOLE_RADIUS + CLIP_WALL
CLIP_CENTER = CLIP_HOLE_RADIUS + CLIP_ARM_LENGTH
CLIP_REACH = CLIP_CENTER + CLIP_RADIUS
CLIP_BASE_WIDTH = 2 * (CLIP_RADIUS + CLIP_BASE_RADIUS)
CLIP_BASE_DEPTH = WALL / 2
# High enough for the cable to reach it from the USB port in a wide curve, and low
# enough for the cable to stay hidden behind the tag when it turns to the monitor.
CLIP_Y: Range = (-12.5, 5.5)


@dataclass(frozen=True)
class Mount:
    name: str
    part: Part
    # Where the clip is. See _make_clip for its own axes.
    clip: Location


# At the end of the lip. The back mount has its clip in the same place.
CLIP_ON_PLATE = Pos(LIP_END + EDGE_RADIUS + CLIP_BASE_WIDTH / 2, 0, PLATE_BACK) * Rot(0, 90, 0)
CLIP_ON_EDGE_PANEL = Pos(INNER_SIDE, 0, EDGE_PANEL_BACK + EDGE_RADIUS + CLIP_BASE_WIDTH / 2)

# The upper back corner of the edge panel is cut out. Above the clip, the cable passes
# through there to the back of the monitor.
CUTOUT_Y: Range = (CLIP_Y[1] + CORNER_RADIUS, PLATE_Y[1])
CUTOUT_Z: Range = (EDGE_PANEL_BACK, CLIP_ON_EDGE_PANEL.position.Z + CABLE_DIAMETER)


def make_back_mount() -> Mount:
    plate = _make_plate(BACK_PANEL_LEFT)
    plate = fillet(_find_corners(plate), CORNER_RADIUS)
    part = _finish(plate) + CLIP_ON_PLATE * _make_clip()
    return Mount("back_mount", part, CLIP_ON_PLATE)


def make_edge_mount() -> Mount:
    plate = _make_plate(EDGE_PANEL_LEFT)
    plate = fillet(plate.edges().filter_by(Axis.Z).group_by(Axis.X)[-1], CORNER_RADIUS)
    panel = box((EDGE_PANEL_LEFT, INNER_SIDE), PLATE_Y, (EDGE_PANEL_BACK, EDGE_PANEL_FRONT))
    panel -= box((EDGE_PANEL_LEFT, INNER_SIDE), CUTOUT_Y, CUTOUT_Z)
    corners = panel.edges().filter_by(Axis.X)
    corners = corners.filter_by_position(Axis.Z, EDGE_PANEL_BACK, PLATE_BACK)
    panel = fillet(corners, CORNER_RADIUS)
    part = _finish(_join(plate, panel)) + CLIP_ON_EDGE_PANEL * _make_clip()
    return Mount("edge_mount", part, CLIP_ON_EDGE_PANEL)


def make_top_edge_mount() -> Mount:
    """A mount that hooks over the top edge. Its lip keeps the tag from tipping backward."""
    plate_and_lip = _make_plate(LIP_END)
    plate_and_lip = fillet(_find_corners(plate_and_lip), CORNER_RADIUS)
    shelf = box((EDGE_PANEL_LEFT, INNER_SIDE), PLATE_Y, (STANDOFF_END, EDGE_PANEL_FRONT))
    part = _finish(_join(plate_and_lip, shelf)) + CLIP_ON_PLATE * _make_clip()
    return Mount("top_edge_mount", part, CLIP_ON_PLATE)


def _make_plate(left: float) -> Part:
    """The plate behind the tag, with an opening for the antenna."""
    plate = box((left, PLATE_RIGHT), PLATE_Y, (PLATE_BACK, STANDOFF_END))
    plate -= box(ANTENNA_X, (ANTENNA_BOTTOM, FRAME_TOP), (PLATE_BACK - 1, STANDOFF_END + 1))
    opening = plate.edges().filter_by(Axis.Z).filter_by_position(Axis.X, *ANTENNA_X)
    return fillet(opening, SMALL_CORNER_RADIUS)


def _find_corners(plate: Part) -> ShapeList[Edge]:
    """The four outer corners of a plate."""
    corners = plate.edges().filter_by(Axis.Z).group_by(Axis.X)
    return corners[0] + corners[-1]


def _join(plate: Part, panel: Part) -> Part:
    """Joins the plate and a panel, with rounded corners between them."""
    panel = fillet(panel.edges().filter_by(Axis.X).group_by(Axis.Z)[-1], SMALL_CORNER_RADIUS)
    body = plate + panel
    corners = body.edges().filter_by(Axis.Y).filter_by(Convexity.CONCAVE)
    return fillet(corners, INNER_CORNER_RADIUS)


def _finish(body: Part) -> Part:
    """Rounds the edges and adds the screw holes."""
    body = fillet(body.edges().filter_by(Convexity.CONVEX), EDGE_RADIUS)
    for x, y in STANDOFFS:
        body -= Pos(x, y, STANDOFF_END) * Cylinder(SCREW_HOLE_DIAMETER / 2, 4 * WALL)
    return body


def _make_clip() -> Part:
    """A cable clip along Y that stands on the YZ plane and opens toward +X.

    Its underside has a slope of 45 degrees, so that it prints without supports.
    """
    bottom, top = CLIP_Y
    # The slope starts at the hidden end of the base, inside the plate.
    bottom -= CLIP_BASE_DEPTH
    reach = CLIP_REACH + CLIP_BASE_DEPTH
    slope = Polyline((0, 0), (reach, 0), (reach, reach), close=True)
    underside = extrude(make_face(slope), CLIP_BASE_WIDTH, both=True)
    clip = extrude(Plane.XZ.offset(-top) * _draw_clip(), top - bottom)
    clip -= Pos(-CLIP_BASE_DEPTH, bottom, 0) * underside
    # The edges of the base are inside the plate.
    ends = clip.edges().filter_by(Convexity.CONVEX).filter_by(lambda edge: edge.center().X > 0.01)
    return fillet(ends, CLIP_EDGE_RADIUS)


def _draw_clip() -> Sketch:
    """The outline of the clip, with a base that reaches into the plate."""
    base = Pos(-CLIP_BASE_DEPTH / 2, 0) * Rectangle(CLIP_BASE_DEPTH, CLIP_BASE_WIDTH)
    outline = base + Pos(CLIP_CENTER / 2, 0) * Rectangle(CLIP_CENTER, 2 * CLIP_RADIUS)
    foot = [v for v in outline.vertices() if abs(v.X) < 0.01 and abs(v.Y) < CLIP_RADIUS + 0.01]
    outline = fillet(foot, CLIP_BASE_RADIUS)
    outline += Pos(CLIP_CENTER, 0) * Circle(CLIP_RADIUS)

    # The hole is round at both ends, because arms with sharp corners break there.
    hole = Pos(CLIP_HOLE_RADIUS, 0) * Circle(CLIP_HOLE_RADIUS)
    hole += Pos(CLIP_CENTER, 0) * Circle(CLIP_HOLE_RADIUS)
    hole += Pos((CLIP_HOLE_RADIUS + CLIP_CENTER) / 2, 0) * Rectangle(
        CLIP_ARM_LENGTH, 2 * CLIP_HOLE_RADIUS
    )
    hole += Pos(CLIP_REACH, 0) * Rectangle(2 * CLIP_RADIUS, CLIP_OPENING)
    outline -= hole
    lips = [v for v in outline.vertices() if v.X > CLIP_CENTER + 0.01]
    return fillet(lips, CLIP_EDGE_RADIUS)
