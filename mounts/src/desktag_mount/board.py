"""The board of the DeskTag Waffle, a Waveshare ESP32-S3-Touch-AMOLED-1.64.

The sizes come from Waveshare's drawing. Its 3D model is downloaded when it is
needed, because it is not part of this project.
"""

import io
import zipfile
from collections.abc import Iterator
from pathlib import Path
from urllib.request import urlopen

from build123d import Shape, import_step

from desktag_mount.paths import DOWNLOADS

FRAME_LEFT, FRAME_RIGHT = -14.56, 14.56
FRAME_BOTTOM, FRAME_TOP = -22.5, 21.5
FRAME_FRONT = 1.6
FRAME_CORNER = 3.69

DISPLAY_WIDTH, DISPLAY_HEIGHT = 22.34, 36.06

# The brass standoffs with M2 threads.
STANDOFFS = [(-11, 18.75), (11, 18.75), (11, -19.75), (-11, -19.75)]
STANDOFF_END = -8.0
THREAD_DEPTH = 3.0

MODEL_URL = (
    "https://files.waveshare.com/wiki/ESP32-S3-Touch-AMOLED-1.64/ESP32-S3-Touch-AMOLED-1.64-DAD.zip"
)

# The model has assemblies in assemblies. These ones only group the components.
ASSEMBLIES = {
    "ESP32-S3-TOUCH-AMOLED-1_64_ASM",
    "ESP32-S3-TOUCH-AMOLED-1_64-PCBA_ASM",
    "ESP32-S3-T-AMOLED-1_64-PCBA1031_ASM",
    "PCB_ASM",
}
# The pin headers come with the board, but are not soldered on.
PIN_HEADER = "PIN_HEADER-2_54MM_1X10PIN"


def load_components() -> list[Shape]:
    """Every component of the board in its place, without the loose pin headers.

    The label of a component is its name in Waveshare's model.
    """
    model_file = DOWNLOADS / "waveshare-esp32-s3-touch-amoled-1.64.step"
    if not model_file.exists():
        _download_model(model_file)
    components = _find_components(import_step(model_file))
    return [component for component in components if component.label != PIN_HEADER]


def _find_components(part: Shape) -> Iterator[Shape]:
    if part.label in ASSEMBLIES:
        for child in part.children:
            yield from _find_components(child)
    else:
        yield part.located(part.global_location)


def _download_model(model_file: Path) -> None:
    with urlopen(MODEL_URL) as response:
        archive = zipfile.ZipFile(io.BytesIO(response.read()))
    [name] = [name for name in archive.namelist() if name.endswith(".stp")]
    model_file.parent.mkdir(exist_ok=True)
    model_file.write_bytes(archive.read(name))
