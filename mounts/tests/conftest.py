import pytest

from desktag_mount.board import load_components
from desktag_mount.mounts import make_back_mount, make_edge_mount, make_top_edge_mount


@pytest.fixture(scope="session")
def board():
    return load_components()


@pytest.fixture(scope="session", params=[make_back_mount, make_edge_mount, make_top_edge_mount])
def mount(request):
    return request.param()
