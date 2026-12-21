// Replay the same winning pad traces used for the Romdev gallery in the
// packed WASM and verify progress survives a mode change and a cold load.
import { resolve } from "node:path";
import { readFileSync } from "node:fs";
import assert from "node:assert/strict";
import { progress, prepareReplay } from "./save.mjs";
const { CartHost } = await import(
  resolve(
    process.env.SDK || "../wasmcart-raylib",
    "node_modules/wasmcart/index.js",
  )
);

for (const name of ["brine", "sunskip", "circuit"]) {
  const h = new CartHost();
  await h.load("dist/" + name + ".wasc", {});
  prepareReplay(h);
  const press = (buttons) => h.runFrame([{ connected: true, buttons }]);
  const inputs = readFileSync(".work/" + name + "-input.txt", "utf8")
    .trim()
    .split(/\s+/)
    .map(Number);
  const boss = name === "circuit";
  const direction = name === "brine" ? 2048 : 1024;
  for (const b of [
    0,
    direction,
    0,
    direction === 2048 ? 1024 : 2048,
    0,
    ...(boss ? [1, 0] : []),
    64,
    ...inputs,
    0,
    0,
  ])
    press(b);
  const save = progress(h);
  assert.equal(save.medals, 1 << 9, name);
  if (boss) {
    assert.equal(save.mantis, 8372);
    assert.equal(h.getManifest().art.screenshots.length, 6);
  } else assert(save["story-record"] > 0);
  if (name === "sunskip") assert.equal(save["story-record"], 10081);
  assert.equal(save.record, undefined);
  const restored = new CartHost();
  await restored.load("dist/" + name + ".wasc", {
    saveData: Buffer.from(h.getSaveData()),
  });
  prepareReplay(restored);
  for (const buttons of [0, direction, 0, 1, 0])
    restored.runFrame([{ connected: true, buttons }]);
  assert.deepEqual(progress(restored), save);
  console.log(name, inputs.length, "mission frames", save);
}

// Launch a fresh party with four pads, no computer wingmen, then split the
// shield cells between P1 and P4. The result must survive a reload.
const team = new CartHost();
await team.load("dist/circuit.wasc", {});
prepareReplay(team);
const frame = (buttons) =>
  team.runFrame(buttons.map((mask) => ({ connected: true, buttons: mask })));
for (const mask of [0, 1, 0, 64]) frame([mask, mask & 1, mask & 1, mask & 1]);
const squad = readFileSync(".work/squad-input.txt", "utf8").trim().split("\n");
for (const row of squad) frame(row.split(" ").map(Number));
frame([0, 0, 0, 0]);
const saved = progress(team);
assert.equal(saved.medals, 512);
assert.equal(saved.mantis, 14373);
console.log("Mantis, four controllers", squad.length, saved);
const backup = new CartHost();
await backup.load("dist/circuit.wasc", { saveData: Buffer.from(team.getSaveData()) });
prepareReplay(backup);
backup.runFrame([{ connected: true, buttons: 0 }]);
assert.deepEqual(progress(backup), saved);
