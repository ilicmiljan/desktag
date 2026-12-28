import pytest
from build123d import Vertex

from desktag_mount.board import FRAME_TOP
from desktag_mount.mounts import CABLE_DIAMETER
from desktag_mount.rendering.setups import MONITOR_THICKNESS, make_setups
from desktag_mount.shapes import box

# Three times the thickness of a 4 mm cable.
SHARPEST_BEND = 12.0


@pytest.fixture(scope="module", params=make_setups(), ids=lambda setup: setup.name)
def setup(request):
    return request.param


def test_cable_has_no_sharp_bends(setup):
    points = points_along(setup.cable)
    neighbors = zip(points, points[5:], points[10:], strict=False)
    assert min(bend_radius(*three) for three in neighbors) > SHARPEST_BEND


def test_cable_does_not_run_through_the_mount(setup):
    distances = [setup.mount.part.distance_to(Vertex(*p)) for p in points_along(setup.cable)]
    assert min(distances) > CABLE_DIAMETER / 2


def test_cable_does_not_run_through_the_monitor(setup):
    edge, back = setup.monitor.edge, setup.monitor.back
    sides = (edge - setup.monitor.reach, edge)
    monitor = box(sides, setup.monitor.along_edge, (back, back + MONITOR_THICKNESS))
    distances = [monitor.distance_to(Vertex(*point)) for point in points_along(setup.cable)]
    assert min(distances) > CABLE_DIAMETER / 2


def test_cable_does_not_stick_out_above_the_tag(setup):
    assert max(point.Y for point in points_along(setup.cable)) + CABLE_DIAMETER / 2 < FRAME_TOP


def points_along(cable):
    return [cable @ (step / 1000) for step in range(1001)]


def bend_radius(first, second, third):
    """The radius of the circle through three points."""
    area = (second - first).cross(third - first).length / 2
    sides = (second - first).length * (third - second).length * (third - first).length
    return sides / (4 * area) if area > 1e-6 else float("inf")
