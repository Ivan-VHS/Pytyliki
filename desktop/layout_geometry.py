"""Pure helpers for the native workbench's 16:9 window geometry."""

from __future__ import annotations


def landscape_geometry(
    screen_width: int,
    screen_height: int,
    *,
    width_coverage: float = 0.94,
    height_coverage: float = 0.90,
    maximum_width: int = 2560,
    maximum_height: int = 1440,
) -> tuple[int, int]:
    """Return the largest bounded 16:9 window for the supplied screen size.

    The result uses whole 16:9 units, so the aspect ratio is exact rather than
    a floating-point approximation. Invalid dimensions and coverage values
    fail explicitly instead of producing a zero-sized or inverted window.
    """
    if (
        isinstance(screen_width, bool)
        or isinstance(screen_height, bool)
        or screen_width <= 0
        or screen_height <= 0
    ):
        raise ValueError("screen dimensions must be positive integers")
    if (
        not 0.0 < width_coverage <= 1.0
        or not 0.0 < height_coverage <= 1.0
        or maximum_width <= 0
        or maximum_height <= 0
    ):
        raise ValueError("coverage and maximum window dimensions must be positive")

    width_limit = min(maximum_width, int(screen_width * width_coverage))
    height_limit = min(maximum_height, int(screen_height * height_coverage))
    aspect_units = min(width_limit // 16, height_limit // 9)
    if aspect_units < 1:
        raise ValueError("available screen is too small for a 16:9 desktop window")

    return aspect_units * 16, aspect_units * 9
