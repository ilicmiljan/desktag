"""Writes the mounts as STL files for printing and STEP files for CAD programs."""

from build123d import Pos, Rot, export_step, export_stl

from desktag_mount.mounts import Mount, make_back_mount, make_edge_mount, make_top_edge_mount
from desktag_mount.paths import MODELS

# The mounts stand on the side with the USB port. This way they need no supports, and
# the layers run along the arms of the clip, which makes them stronger.
PRINT_ROTATION = Rot(90, 0, 0)

# STEP files contain a date. It is always the same, so that a file only changes when
# the mount does.
STEP_DATE = "2026-01-01T00:00:00"


def export(mount: Mount) -> None:
    on_bed = PRINT_ROTATION * mount.part
    on_bed = Pos(0, 0, -on_bed.bounding_box().min.Z) * on_bed
    export_stl(on_bed, MODELS / f"{mount.name}.stl")
    export_step(mount.part, MODELS / f"{mount.name}.step", timestamp=STEP_DATE)

    size = on_bed.bounding_box().size
    print(f"{mount.name}: {size.X:.1f} x {size.Y:.1f} x {size.Z:.1f} mm")


def main() -> None:
    MODELS.mkdir(exist_ok=True)
    export(make_back_mount())
    export(make_edge_mount())
    export(make_top_edge_mount())
