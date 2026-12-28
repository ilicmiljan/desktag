# DeskTag mounts

3D-printable mounts that hold a [DeskTag](../README.md) Waffle on your monitor.

![The top edge mount on a monitor](renders/top_edge_mount_front.jpg)

| Mount          | Taped to                | Needs                        | Files                                                                   |
| -------------- | ----------------------- | ---------------------------- | ----------------------------------------------------------------------- |
| Back mount     | The back of the monitor | A flat area of 40 × 44 mm    | [Model](models/back_mount.stl), [video](renders/back_mount.mp4)         |
| Edge mount     | The side                | A flat side of 10 mm or more | [Model](models/edge_mount.stl), [video](renders/edge_mount.mp4)         |
| Top edge mount | The top edge            | A back that is flat for 8 mm | [Model](models/top_edge_mount.stl), [video](renders/top_edge_mount.mp4) |

The back mount also works [on top of the monitor](renders/back_mount_on_top.mp4). Upside down, the back mount and the edge mount should fit on the left side.

![The edge mount on a monitor, seen from behind](renders/edge_mount_rear.jpg)

## Print

Print the STL file as it is, in PETG, with a 5 mm brim and without supports. If you order it, choose MJF nylon (PA12).

You also need:

- Four M2 × 5 mm pan head screws
- Double-sided foam tape, 1 mm thick
- A USB-C cable, 3.4 to 4.6 mm thick. The plug can be straight or angled up or down.

The mount covers the BOOT button of the tag. After taping, wait a day before you plug in the cable.

## Change

The sizes are at the top of [mounts.py](src/desktag_mount/mounts.py). Install [uv](https://docs.astral.sh/uv/) and run these commands in this folder:

```sh
uv run pytest
uv run export-models
uv run --extra render render-pictures
uv run --extra render render-videos  # Takes about two hours
```

The first run downloads Waveshare's 3D model of the board.

## Folders

| Folder     | Content                                             |
| ---------- | --------------------------------------------------- |
| `src/`     | The mounts, and the code that renders them          |
| `models/`  | The STL and STEP files                              |
| `renders/` | The pictures and videos                             |
| `assets/`  | The font and the screen images for the renders      |
| `tests/`   | The tests that check the fit of the board and cable |
