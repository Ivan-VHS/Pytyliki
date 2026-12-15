from __future__ import annotations

import pytest

from desktop.pytyliki_desktop import (
    _fallback_workspace_layout,
    validate_workspace_layout,
)


def test_wide_workspace_keeps_all_three_zones():
    layout = _fallback_workspace_layout(1280)
    assert layout["navigation"] == {"visible": True, "width": 224}
    assert layout["inspector"] == {"visible": True, "width": 256}
    assert layout["workspace"]["width"] == 800


def test_compact_workspace_hides_inspector_before_navigation():
    layout = _fallback_workspace_layout(900)
    assert layout["navigation"]["visible"] is True
    assert layout["inspector"] == {"visible": False, "width": 0}
    assert layout["workspace"]["width"] == 712


def test_narrow_workspace_uses_full_width_for_work_area():
    layout = _fallback_workspace_layout(640)
    assert layout["navigation"]["visible"] is False
    assert layout["inspector"]["visible"] is False
    assert layout["workspace"]["width"] == 640


def test_native_layout_response_is_checked_before_use():
    payload = _fallback_workspace_layout(1280)
    assert validate_workspace_layout(payload, 1280) is payload
    payload["inspector"]["width"] = 800
    with pytest.raises(ValueError, match="exceeds the viewport"):
        validate_workspace_layout(payload, 1280)


def test_workspace_rejects_too_small_viewport():
    with pytest.raises(ValueError, match="at least 520"):
        _fallback_workspace_layout(519)
