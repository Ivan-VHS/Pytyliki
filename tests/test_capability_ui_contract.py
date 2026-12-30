from __future__ import annotations

import json
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


def _catalog() -> dict:
    return json.loads((ROOT / "catalogs" / "workbench-capabilities.v1.json").read_text(encoding="utf-8"))


def _desktop_source() -> str:
    return (ROOT / "desktop" / "pytyliki_desktop.py").read_text(encoding="utf-8")


def test_native_ui_lists_every_capability_in_the_canonical_catalogue() -> None:
    catalogue = _catalog()
    source = _desktop_source()
    ids = [item["id"] for item in catalogue["capabilities"]]

    assert len(ids) == catalogue["summary"]["total_capabilities"] == 96
    assert len(ids) == len(set(ids))
    assert "_build_capability_registry" in source
    assert "_render_capability_tree" in source
    assert "Capability Registry" in source


def test_every_enabled_capability_has_a_registered_native_ui_action() -> None:
    catalogue = _catalog()
    source = _desktop_source()
    enabled = {item["id"] for item in catalogue["capabilities"] if item["enabled"]}

    expected = {
        "file-content-comparison",
        "file-format-inspector",
        "empty-file-review",
        "line-ending-review",
        "encoding-marker-review",
        "swap-pressure-monitor",
        "memory-pressure-summary",
        "host-health-monitor",
    }
    assert enabled == expected
    for capability_id in expected:
        assert capability_id in source


def test_planned_capabilities_are_never_executable_in_the_ui() -> None:
    catalogue = _catalog()
    source = _desktop_source()
    for item in catalogue["capabilities"]:
        if item["maturity"] == "planned":
            assert item["enabled"] is False
            assert item["implementation_status"] == "not_implemented"
    assert 'route_ready = capability.get("enabled") is True and action_kind is not None' in source
    assert 'self.capability_run_button.configure(state="normal" if route_ready else "disabled")' in source


def test_external_capability_actions_never_use_a_system_shell() -> None:
    source = _desktop_source()
    assert "def _run_external(" in source
    assert "check=False, shell=False" in source
    assert "def _run_selected_capability(" in source
    assert '"--files", "inspect", "--path", path' in source
    assert '"--files", "compare", "--left", left, "--right", right' in source


def test_memory_monitor_is_bounded_and_read_only() -> None:
    source = _desktop_source()
    assert '"--interval", "0.5", "--count", "2", "--format", "table"' in source
    assert "memory_insights.py" in source
