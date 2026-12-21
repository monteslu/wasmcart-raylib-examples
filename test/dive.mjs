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
const h = new CartHost();
await h.load("dist/brine.wasc", {});
prepareReplay(h);
const frame = (buttons) => h.runFrame([{ connected: true, buttons }]);
// Replay only button states from the waypoint pilot in rules.c.
// The packed WASM runs independently of the native simulation.
const inputs = readFileSync(".work/dive-input.txt", "utf8")
  .trim()
  .split(/\s+/)
  .map(Number);
for (const b of [0, 2048, 0, 1, ...inputs, 0, 0]) frame(b);
const save = progress(h);
console.log("dive frames", inputs.length, save);
assert.equal(save.medals, 2);
assert(save.record >= 3000);
