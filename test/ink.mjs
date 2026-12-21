// Play the actual cartridge with the same traces used by the native simulation.
import { resolve } from "node:path";
import { readFileSync } from "node:fs";
import assert from "node:assert/strict";
import { progress, prepareReplay } from "./save.mjs";
const { CartHost } = await import(
  resolve(process.env.SDK || "../wasmcart-raylib", "node_modules/wasmcart/index.js")
);
for (const [name, seats, cells] of [["reef", 1, 6090], ["reef-team", 4, 6423]]) {
  const host = new CartHost();
  await host.load("dist/reef.wasc", {});
  prepareReplay(host);
  const frame = buttons => host.runFrame(buttons.map(mask => ({connected: true, buttons: mask})));
  for (const button of [0, 2048, 0, 1024, 0, 1, 0, 64])
    frame(Array.from({length: seats}, (_, i) => i ? button & 1 : button));
  const input = readFileSync(".work/" + name + "-input.txt", "utf8").trim().split("\n");
  assert.equal(input.length, 1800);
  for (const line of input) frame(line.split(" ").map(Number));
  frame(Array(seats).fill(0));
  const save = progress(host);
  console.log(name, seats, "pads", save);
  assert.equal(save.medals, 512);
  assert.equal(save.ink, cells);
  assert.equal(save.record, undefined);
  const restored = new CartHost();
  await restored.load("dist/reef.wasc", {saveData: Buffer.from(host.getSaveData())});
  prepareReplay(restored);
  for (const buttons of [0, 2048, 0, 1, 0, 64, 0])
    restored.runFrame([{connected:true, buttons}]);
  assert.deepEqual(progress(restored), save);
}
