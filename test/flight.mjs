import { progress, prepareReplay } from "./save.mjs";
import { resolve } from "node:path";
const { CartHost } = await import(
  resolve(
    process.env.SDK || "../wasmcart-raylib",
    "node_modules/wasmcart/index.js",
  )
);
import assert from "node:assert/strict";
const h = new CartHost();
await h.load("dist/sunskip.wasc", {});
prepareReplay(h);
const frame = (buttons) => h.runFrame([{ connected: true, buttons }]);
frame(0);
frame(1024); // Select classic Slalom.
frame(0);
frame(1);
let path = 0,
  x = 0,
  y = 6,
  count = 0;
for (let g = 0; g < 36; g++) {
  const dx = Math.round(
    (9 * Math.sin(g * 0.82) + 4 * Math.sin(g * 0.31) - x) / 0.247,
  );
  const dy = Math.round((3.4 * Math.sin(g * 1.37) + 6 - y) / 0.185);
  x += dx * 0.247;
  y += dy * 0.185;
  for (let j = 0; path < 34 + 26 * g; j++) {
    frame(
      (j < Math.abs(dx) ? (dx > 0 ? 2048 : 1024) : 0) |
        (j < Math.abs(dy) ? (dy > 0 ? 256 : 512) : 0),
    );
    path += 0.28 + g * 0.004;
    count++;
  }
}
for (let i = 0; i < 5; i++) frame(0);
const save = progress(h);
assert.equal(save.record, 180 * (1 + 2 + 3 + 4 + 5 * 32) + 2500);
assert.equal(save.medals, 2);
console.log("frames", count, "full clear, perfect chain", save);
