"""Native semantic palettes for the Pytyliki Tk/ttk workbench.

The palette is Pytyliki's product adapter for design-system/product-palette.v2.json.
Keep product data, benchmark values and hardware evidence outside the brand palette.
"""
from __future__ import annotations

PALETTES: dict[str, dict[str, str]] = {
    "dark": {
        "page": "#0A0A0A",
        "surface": "#1A1A1A",
        "raised": "#2A2A2A",
        "active": "#333333",
        "ink": "#080808",
        "text": "#FFFFFF",
        "secondary": "#D0D0D0",
        "muted": "#BDBDBD",
        "disabled": "#8A8A8A",
        "border": "#3A3A3A",
        "accent": "#D7B65A",
        "hover": "#E9CF85",
        "accent_ink": "#080808",
        "accent_secondary": "#78C8B8",
        "shadow": "#03070B",
        "shadow_soft": "#0D141C",
        "focus": "#D7B65A",
        "selection": "#493A16",
        "selection_text": "#FFFFFF",
        "label_accent": "#D7B65A",
        "warning": "#D97706",
        "warning_text": "#0A0A0A",
        "metal_shadow": "#000000",
        "metal_edge": "#6B5A3A",
        "metal_highlight": "#FFFFFF",
        "metal_lowlight": "#0A0A0A",
        "glass_top": "#2A2A2A",
        "glass_bottom": "#1A1A1A",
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
        "focus": "#080808",
        "selection": "#F4E28A",
        "selection_text": "#080808",
        "label_accent": "#0A0A0A",
        "warning": "#D6B85D",
        "warning_text": "#050505",
        "accent_secondary": "#A68A3D",
        "shadow": "#D7D9DE",
        "shadow_soft": "#ECEEF2",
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
