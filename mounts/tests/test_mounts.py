import pytest
from build123d import Cylinder, Pos, Rot

from desktag_mount.board import STANDOFF_END, STANDOFFS, THREAD_DEPTH
from desktag_mount.mounts import (
    CABLE_DIAMETER,
    CLIP_CENTER,
    PLATE_BACK,
    SCREW_HOLE_DIAMETER,
    SCREW_LENGTH,
    WALL,
)
from desktag_mount.shapes import box

SCREW_DIAMETER = 2.0
SCREWDRIVER_RADIUS = 2.5
SCREWDRIVER_LENGTH = 40
# The thinnest wall that print services accept.
THINNEST_WALL = 1.0
# Printed parts can be 0.3 mm larger than the model.
SMALLEST_GAP = 0.4


def find_components(board, name):
    return [component for component in board if component.label.startswith(name)]


def overlap(first, second):
    return sum(shape.volume for shape in first.intersect(second))


def test_mount_is_one_solid_piece(mount):
    assert len(mount.part.solids()) == 1
    assert mount.part.is_valid


def test_mount_only_touches_the_standoffs(mount, board):
    standoffs = find_components(board, "HEX_STUDS")
    others = [component for component in board if component not in standoffs]
    too_close = [part.label for part in others if mount.part.distance_to(part) < SMALLEST_GAP]
    assert too_close == []


def test_screws_go_through_the_mount_into_the_standoffs(mount, board):
    standoffs = find_components(board, "HEX_STUDS")
    assert len(standoffs) == 4
    for standoff in standoffs:
        center = standoff.bounding_box().center()
        screw = Pos(center.X, center.Y, PLATE_BACK) * Cylinder(SCREW_DIAMETER / 2, 20)
        assert overlap(mount.part, screw) == 0
        assert mount.part.distance_to(standoff) == pytest.approx(0, abs=0.01)


def test_screws_hold_without_reaching_the_bottom_of_the_thread():
    assert SCREW_DIAMETER <= SCREW_LENGTH - WALL < THREAD_DEPTH


@pytest.mark.parametrize("position", STANDOFFS)
def test_screwdriver_reaches_the_screw(mount, position):
    screwdriver = Cylinder(SCREWDRIVER_RADIUS, SCREWDRIVER_LENGTH)
    behind_plate = Pos(*position, PLATE_BACK - SCREWDRIVER_LENGTH / 2 - 0.01)
    assert overlap(mount.part, behind_plate * screwdriver) == 0


@pytest.mark.parametrize("position", STANDOFFS)
def test_wall_around_the_screw_is_thick_enough(mount, position):
    hole_radius = SCREW_HOLE_DIAMETER / 2
    thin_slice = 0.1
    wall = Cylinder(hole_radius + THINNEST_WALL, thin_slice) - Cylinder(hole_radius, thin_slice)
    middle_of_plate = Pos(*position, (PLATE_BACK + STANDOFF_END) / 2)
    assert overlap(mount.part, middle_of_plate * wall) == pytest.approx(wall.volume)


def test_usb_plug_reaches_the_port(mount, board):
    [port] = find_components(board, "J1_ASM")
    port = port.bounding_box()
    middle = port.center().Z
    plug = box((-6, 6), (port.min.Y - 20, port.min.Y - 0.2), (middle - 3.5, middle + 3.5))
    assert overlap(mount.part, plug) == 0


def test_nothing_covers_the_antenna(mount, board):
    [antenna] = find_components(board, "J4_ASM")
    antenna = antenna.bounding_box()
    behind_antenna = box(
        (antenna.min.X, antenna.max.X), (antenna.min.Y, antenna.max.Y), (-30, antenna.max.Z)
    )
    assert overlap(mount.part, behind_antenna) == 0


def test_cable_fits_in_the_clip(mount):
    assert overlap(mount.part, cable_in_clip(mount, moved_out=0)) == 0


def test_cable_cannot_fall_out_of_the_clip(mount):
    assert overlap(mount.part, cable_in_clip(mount, moved_out=CABLE_DIAMETER / 2)) > 0


def cable_in_clip(mount, moved_out):
    cable = Rot(90, 0, 0) * Cylinder(CABLE_DIAMETER / 2, 100)
    return mount.clip * Pos(CLIP_CENTER + moved_out, 0, 0) * cable
