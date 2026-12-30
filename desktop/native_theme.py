"""Native semantic palettes for the Pytyliki Tk/ttk workbench.

The palette is Pytyliki's product adapter for design-system/product-palette.v2.json.
Keep product data, benchmark values and hardware evidence outside the brand palette.
"""
from __future__ import annotations

PALETTES: dict[str, dict[str, str]] = {
    "dark": {
        "page": "#050505",
        "surface": "#141414",
        "raised": "#1F1F1F",
        "active": "#2E2E2E",
        "ink": "#080808",
        "text": "#FFFFFF",
        "secondary": "#E4E4E4",
        "muted": "#B8B8B8",
        "disabled": "#929DA8",
        "border": "#3A3A3A",
        "accent": "#FFD600",
        "hover": "#FFE66E",
        "accent_ink": "#080808",
        "focus": "#FFD600",
        "selection": "#514400",
        "selection_text": "#FFFFFF",
        "label_accent": "#FFD600",
        "warning": "#E3C36A",
        "warning_text": "#080808",
        "metal_shadow": "#05080C",
        "metal_edge": "#697889",
        "metal_highlight": "#D6E0E8",
        "metal_lowlight": "#0C1117",
        "glass_top": "#263341",
        "glass_bottom": "#151B22",
    },
    "paper": {
        "page":"#F3F6F7","surface":"#FFFFFF","raised":"#E8EEF0","active":"#DCEAEF",
        "ink":"#15262B","text":"#15262B","secondary":"#334C54","muted":"#506B73","disabled":"#52656A",
        "border":"#C7D3D7","accent":"#0F7778","hover":"#0B6365","accent_ink":"#FFFFFF",
        "focus":"#0F7778","selection":"#CFEDEA","selection_text":"#102D2D","label_accent":"#0F7778",
        "warning":"#76500D","warning_text":"#FFFFFF",
    },
    "studio": {
        "page": "#080808",
        "surface": "#181818",
        "raised": "#252525",
        "active": "#574800",
        "ink": "#080808",
        "text": "#FFFFFF",
        "secondary": "#EEEEEE",
        "muted": "#C7C7C7",
        "disabled": "#AFAFAF",
        "border": "#5A5A5A",
        "accent": "#FFD600",
        "hover": "#FFE66E",
        "accent_ink": "#080808",
        "focus": "#FFD600",
        "selection": "#574800",
        "selection_text": "#FFFFFF",
        "label_accent": "#FFD600",
        "warning": "#F0CB65",
        "warning_text": "#080808",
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
        raise ValueError("Theme must be 'dark', 'paper', or 'studio'.")
    palette = dict(PALETTES[selected])
    issues = palette_contrast_issues(palette)
    if issues:
        raise ValueError("Native UI palette fails contrast checks: " + "; ".join(issues))
    return palette


__all__ = ["PALETTES", "contrast_ratio", "palette_contrast_issues", "palette_for"]
