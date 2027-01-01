# DAK appearance adapter — Ivan-VHS/Pytyliki

Scope: diagnostics, system monitoring and resource inspection panels.

The prepared-opt-in stylesheet exposes Signal Gold, Ivory and Blackline design tokens for monitoring and report surfaces. Import `theme.css` and set `data-dak-theme` on the view root to adopt them. All measurements, status labels, timestamps and diagnostic values must continue to come from real Pytyliki providers.

Guard: Does not fabricate metrics or change provider collection, host control or diagnostic semantics.

Test: `node --test integrations/dak-appearance/adapter.test.mjs`. Canonical DAK theme contract: https://github.com/Ivan-VHS/DAK/blob/main/distribution/dak-appearance-theme-contract.v1.json
