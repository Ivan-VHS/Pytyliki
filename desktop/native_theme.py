"""Native semantic palettes for the Pytyliki Tk/ttk workbench.

The palette is an implementation adapter for design-system/ivhs-color-system-v1.json.
Keep product data, benchmark values and hardware evidence outside the brand palette.
"""
from __future__ import annotations

PALETTES: dict[str, dict[str, str]] = {
    "dark": {
        "page": "#090C10",
        "surface": "#151B22",
        "raised": "#222C37",
        "active": "#2E3B49",
        "ink": "#080808",
        "text": "#FFFFFF",
        "secondary": "#E1E8EF",
        "muted": "#B7C1CB",
        "disabled": "#929DA8",
        "border": "#465362",
        "accent": "#F0C568",
        "hover": "#FFE1A0",
        "accent_ink": "#080808",
        "focus": "#F4CF75",
        "selection": "#534324",
        "selection_text": "#FFFFFF",
        "label_accent": "#F0C568",
        "warning": "#EDB75C",
        "warning_text": "#17120A",
        "metal_shadow": "#05080C",
        "metal_edge": "#697889",
        "metal_highlight": "#D6E0E8",
        "metal_lowlight": "#0C1117",
        "glass_top": "#263341",
        "glass_bottom": "#151B22",
    },
    "paper": {
        "page": "#FCFBF7",
        "surface": "#FFFFFF",
        "raised": "#F2F2F0",
        "active": "#FFF9B0",
        "ink": "#0A0A0A",
        "text": "#0A0A0A",
        "secondary": "#2E2E2E",
        "muted": "#4A4A4A",
        "disabled": "#4A4A4A",
        "border": "#D4D4D4",
        "accent": "#FFE600",
        "hover": "#E09F00",
        "accent_ink": "#050505",
        "focus": "#0A0A0A",
        "selection": "#FFF9B0",
        "selection_text": "#0A0A0A",
        "label_accent": "#0A0A0A",
        "warning": "#FFC400",
        "warning_text": "#050505",
    },
}

_TEXT_CONTRAST_PAIRS = (
    ("text", "page", 4.5),
    ("secondary", "surface", 4.5),
    ("muted", "surface", 4.5),
    ("disabled", "surface", 4.5),
    ("accent_ink", "accent", 4.5),
    ("accent_ink", "hover", 4.5),
    ("selection_text", "selection", 4.5),
    ("label_accent", "surface", 4.5),
    ("warning_text", "warning", 4.5),
    ("focus", "page", 3.0),
)


def _luminance(color: str) -> float:
    value = color.lstrip("#")
    if len(value) != 6:
        raise ValueError(f"Expected #RRGGBB color, got {color!r}")
    channels = [int(value[index:index + 2], 16) / 255 for index in (0, 2, 4)]

    def linear(channel: float) -> float:
        if channel <= 0.04045:
            return channel / 12.92
        return ((channel + 0.055) / 1.055) ** 2.4

    red, green, blue = (linear(channel) for channel in channels)
    return 0.2126 * red + 0.7152 * green + 0.0722 * blue


def contrast_ratio(foreground: str, background: str) -> float:
    """Return the WCAG contrast ratio for two #RRGGBB colors."""
    lighter, darker = sorted(
        (_luminance(foreground), _luminance(background)),
        reverse=True,
    )
    return (lighter + 0.05) / (darker + 0.05)


def palette_contrast_issues(palette: dict[str, str]) -> list[str]:
    """Return text/focus contrast violations for a semantic palette."""
    issues: list[str] = []
    for foreground, background, minimum in _TEXT_CONTRAST_PAIRS:
        if foreground not in palette or background not in palette:
            issues.append(f"missing token: {foreground}/{background}")
            continue
        ratio = contrast_ratio(palette[foreground], palette[background])
        if ratio < minimum:
            issues.append(
                f"{foreground}/{background} contrast {ratio:.2f}:1 is below {minimum:.1f}:1"
            )
    return issues


def palette_for(mode: str = "dark") -> dict[str, str]:
    """Return a validated copy of the requested native appearance palette."""
    selected = str(mode or "dark").strip().casefold()
    if selected not in PALETTES:
        raise ValueError("Theme must be 'dark' or 'paper'.")
    palette = dict(PALETTES[selected])
    issues = palette_contrast_issues(palette)
    if issues:
        raise ValueError("Native UI palette fails contrast checks: " + "; ".join(issues))
    return palette


__all__ = ["PALETTES", "contrast_ratio", "palette_contrast_issues", "palette_for"]
