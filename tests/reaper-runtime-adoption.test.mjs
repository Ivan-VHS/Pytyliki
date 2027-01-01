import test from "node:test";
import assert from "node:assert/strict";
import { readFileSync } from "node:fs";

const contract = JSON.parse(readFileSync(new URL("../reaper-runtime.adoption.v1.json", import.meta.url), "utf8"));
test("Reaper is mandatory and the repository has a real runtime role", () => {
  assert.equal(contract.runtime_authority.name, "Reaper");
  assert.equal(contract.runtime_authority.mandatory, true);
  assert.ok(contract.project_role.responsibility.length > 40);
});
test("all five formats have explicit adapters and no generic fallback", () => {
  assert.deepEqual(Object.keys(contract.format_routes).sort(), [".gdr", ".ka", ".most", ".opl", ".ptl"]);
  assert.equal(contract.host_boundary.runtime_fallback, "none");
});
