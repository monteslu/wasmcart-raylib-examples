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

for (const name of ["brine", "sunskip"]) {
  const h = new CartHost();
  await h.load("dist/" + name + ".wasc", {});
  prepareReplay(h);
  const press = (buttons) => h.runFrame([{ connected: true, buttons }]);
  const inputs = readFileSync(".work/" + name + "-input.txt", "utf8")
    .trim()
    .split(/\s+/)
    .map(Number);
  const direction = name === "brine" ? 2048 : 1024;
  for (const b of [
    0,
    direction,
    0,
    direction === 2048 ? 1024 : 2048,
    0,
    64,
    ...inputs,
    0,
    0,
  ])
    press(b);
  const save = progress(h);
  assert.equal(save.medals, 1 << 9, name);
  assert(save["story-record"] > 0);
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
