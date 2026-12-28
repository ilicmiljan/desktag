"""Shapes that the models and the renders have in common."""

from build123d import Box, Part, Pos

Range = tuple[float, float]


def box(x: Range, y: Range, z: Range) -> Part:
    """A box between two values on each axis."""
    center = [(start + end) / 2 for start, end in (x, y, z)]
    size = [abs(end - start) for start, end in (x, y, z)]
    return Pos(*center) * Box(*size)
