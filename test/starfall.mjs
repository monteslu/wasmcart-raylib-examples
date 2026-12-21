// Run the native controller trace through the actual Singles cartridge.
import { resolve } from "node:path";
import { readFileSync } from "node:fs";
import assert from "node:assert/strict";
import { progress, prepareReplay } from "./save.mjs";
const { CartHost } = await import(
  resolve(process.env.SDK || "../wasmcart-raylib", "node_modules/wasmcart/index.js")
);
const host = new CartHost();
await host.load("dist/court.wasc", {});
prepareReplay(host);
const frame = buttons => host.runFrame([{ connected: true, buttons }]);
frame(0);
frame(1);
const input = readFileSync(".work/court-input.txt", "utf8").trim().split(/\s+/).map(Number);
for (const buttons of input) frame(buttons);
for (let i = 0; i < 36; i++) frame(0);
const save = progress(host);
console.log("Singles", input.length, save);
assert.equal(save.record, 1030);
assert.equal(save.medals, 2);
frame(1);
for (let i = 0; i < 91; i++) frame(0);
assert.deepEqual(progress(host), save);
