# Pytyliki UI/UX contract — supported Workbench

**Maintainer:** Ivan-VHS  
**Supported product surface:** Tk/ttk desktop Workbench in `desktop/pytyliki_desktop.py`  
**Backend:** bounded C11 Workbench CLI

This document describes the supported product, not the retired Win32 Processor Systems Workstation. It is an operational engineering tool, not a marketing dashboard. The current task, relevant evidence and safe next action must be obvious without decorative noise.

## Application structure

One application window contains seven work areas: Overview, Processor, Measurements, Reports, Console, Capabilities and Settings. Navigation changes the content inside that window. Keep logs, reports and source diagnostics reachable without letting an empty output pane dominate the entire interface.

## Tokens and materials

The canonical semantic tokens are in `design-system/ivhs-color-system-v1.json`; the native Tk/ttk adapter is `desktop/native_theme.py`. The supported appearance modes are dark and paper. Use semantic page/surface/raised/text/muted/border/focus/selection/accent/status roles; do not scatter one-off colors through widgets. Diagnostic and measurement meanings are not redefined by brand color.

## Hierarchy and density

- One primary task area, persistent navigation and a contextual page heading.
- Keep labels, values and units together. Use aligned numeric columns for measurements.
- Group actions by task; reserve the primary treatment for the next meaningful action.
- Avoid oversized button bars, tiny labels, unexplained empty panes, decorative badges and unbounded nested cards.
- Use a consistent 4 px base spacing rhythm and preserve the existing 16:9 launch geometry while allowing useful resizing.

## Accessibility and input

- Every active control has a meaningful name and a visible focus state.
- Keyboard navigation and existing shortcuts remain available.
- Normal text targets at least 4.5:1 contrast; focus and large-text contrast follow applicable accessibility guidance.
- State and severity are communicated by text and structure as well as color.
- Long values, localized text, empty/error/success states and narrow windows remain usable.

## Motion

The supported frontend does not require motion. Keep state changes immediate and preserve native input response. Any future motion feature must have a tested reduced-motion path and may not animate measurement or processing work.

## Backend truth

The only processor operations presented as active are the real read-only profile and bounded CPU/memory/matrix suite provided by the C11 CLI. The interface must not fabricate progress, telemetry or hardware controls. Unknown/unavailable values remain explicit. Hardware mutation, firmware, clock, voltage, driver and device controls are not part of this Workbench.

## Review and release gate

A visible interface change requires:
- all DR-01…DR-08 review items checked in the PR;
- a screenshot of the running application showing the changed screen/state;
- relevant native/build/UI test output;
- review of compact and wide layouts, keyboard/focus, contrast, long content and error states.

The exact merge blockers and legacy-signature firewall are in [DESIGN_REVIEW.md](../DESIGN_REVIEW.md) and [UI_NON_REGRESSION_POLICY_V1.md](UI_NON_REGRESSION_POLICY_V1.md). Do not reintroduce the removed Win32 implementation or its distinctive screen content.
