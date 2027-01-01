import { readFileSync, existsSync } from "node:fs";
import { resolve } from "node:path";
import { fileURLToPath } from "node:url";

const root = resolve(fileURLToPath(new URL("..", import.meta.url)));
const contract = JSON.parse(readFileSync(resolve(root, "reaper-runtime.adoption.v1.json"), "utf8"));
const required = { ".ptl": "pytyliki", ".opl": "opl", ".ka": "reaper", ".gdr": "godra", ".most": "reaper" };
const failures = [];
const fail = (message) => failures.push(message);

if (contract.schema !== "ivhs.reaper.runtime-consumer.v1") fail("unsupported Reaper runtime contract schema");
if (contract.runtime_authority?.name !== "Reaper" || contract.runtime_authority?.mandatory !== true) fail("Reaper is not declared mandatory");
if (contract.runtime_authority?.fallback !== "forbidden") fail("runtime fallback must be forbidden");
if (!contract.project_role?.id || !contract.project_role?.responsibility) fail("project-specific runtime role is missing");
if (contract.host_boundary?.unknown_formats !== "reject" || contract.host_boundary?.runtime_fallback !== "none") fail("fail-closed host boundary is incomplete");
const routes = contract.format_routes ?? {};
for (const [extension, adapter] of Object.entries(required)) {
  const route = routes[extension];
  if (!route) { fail(`missing route for ${extension}`); continue; }
  if (route.adapter !== adapter || !route.profile || !route.purpose || !route.execution_boundary) fail(`invalid route contract for ${extension}`);
}
if (Object.keys(routes).sort().join("|") !== Object.keys(required).sort().join("|")) fail("format route set differs from the mandatory five-format set");

const manifestPath = ["polyglot.fabric.json", "POLYGLOT_FABRIC.json"].find((name) => existsSync(resolve(root, name)));
if (manifestPath) {
  const manifest = JSON.parse(readFileSync(resolve(root, manifestPath), "utf8"));
  if (manifest.runtime_authority?.authority !== "Reaper" || manifest.runtime_authority?.mandatory !== true) fail("Polyglot Fabric manifest does not require Reaper");
  for (const [extension, adapter] of Object.entries(required)) {
    if (manifest.discovery?.extensions?.[extension] !== adapter) fail(`Fabric route mismatch for ${extension}`);
    const runtime = manifest.runtimes?.[adapter];
    if (!Array.isArray(runtime?.command) || runtime.command.length === 0) fail(`missing Fabric runtime argv for ${extension}`);
  }
}
if (failures.length) {
  for (const failure of failures) process.stderr.write(`REAPER-ADOPTION-E001: ${failure}\n`);
  process.exitCode = 1;
} else {
  process.stdout.write(`Reaper runtime adoption verified for ${contract.repository}: five routes and fail-closed host boundary.\n`);
}
