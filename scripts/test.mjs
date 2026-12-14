import { resolve } from "node:path";
import { mkdirSync, writeFileSync } from "node:fs";
import assert from "node:assert/strict";
const { CartHost } = await import(
  resolve(
    process.env.SDK || "../wasmcart-raylib",
    "node_modules/wasmcart/index.js",
  )
);
const name = process.argv[2];
const h = new CartHost();
await h.load("dist/" + name + ".wasc", {});
h.setFixedStep(1000 / 60);
const { width: w, height: ht } = h.getInfo();
const gl = h.getGlContext();
const manifest = h.getManifest();
assert.equal(manifest.width, w);
assert.equal(manifest.height, ht);
assert.equal(manifest.art.screenshots.length, 3);
assert(
  manifest.art.icon &&
    manifest.art.cover &&
    manifest.art.logo &&
    manifest.art.background &&
    manifest.art.title,
);
assert(manifest.controls.includes("a"));
mkdirSync(".work/" + name + "-shots", { recursive: true });
const frames = {
  road: [5, 260, 390, 510],
  rink: [5, 74, 105, 230],
  keyout: [5, 60, 208, 380],
  rainbow: [5, 72, 185, 324],
  brine: [5, 70, 150, 260],
  moth: [5, 40, 110, 175],
  sunskip: [5, 70, 206, 352],
  court: [5, 70, 143, 210],
}[name];
function buttons(i) {
  if (i < 10) return 0;
  if (i === 10) return 1;
  switch (name) {
    case "rainbow":
      return 1 | (i % 160 < 42 ? 2048 : i % 160 > 118 ? 1024 : 0);
    case "road":
      return i === 32 || i > 56 ? 1 : 0;
    case "rink":
      return (
        {
          29: 2048,
          40: 1,
          54: 2048,
          72: 1,
          83: 512,
          151: 1,
          172: 2048,
          205: 256,
        }[i] || 0
      );
    case "keyout":
      return (
        {
          16: 2048,
          21: 2048,
          27: 2048,
          32: 2048,
          36: 1,
          126: 512,
          129: 1,
          133: 2048,
          138: 2048,
          142: 1,
          176: 1,
          180: 1024,
          184: 1,
        }[i] || 0
      );
    case "brine":
      return i < 90 ? 512 : i < 156 ? 2048 : i < 220 ? 512 : 1024;
    case "moth":
      return i % 10 ? 0 : [1, 2048, 1, 512, 1, 1024, 1, 256][(i / 10) % 8];
    case "court":
      return (
        (i % 90 < 40 ? 2048 : 1024) |
        (i % 62 === 0 ? 1 : 0) |
        (i % 89 === 0 ? 2 : 0)
      );
    case "sunskip":
      return (
        (i >= 140 && i < 171 ? 2048 : 0) |
        (i >= 140 && i < 158 ? 256 : 0) |
        (i >= 228 && i < 239 ? 512 : 0) |
        (i >= 245 && i < 259 ? 2048 : 0)
      );
  }
}
let sound = false,
  prev;
for (let i = 0; i <= frames.at(-1); i++) {
  const fr = h.runFrame([{ connected: true, buttons: buttons(i) }]);
  assert(fr.audio.length === 1600 && fr.audio.every(Number.isFinite));
  if (fr.audio?.some((x) => Math.abs(x) > 0.0001)) sound = true;
  if (!frames.includes(i)) continue;
  const raw = Buffer.alloc(w * ht * 4);
  assert.equal(gl.getError(), 0, "GL error");
  const read = () => gl.readPixels(0, 0, w, ht, gl.RGBA, gl.UNSIGNED_BYTE, raw);
  if (!h.withRenderedFrame?.(read)) read();
  writeFileSync(
    ".work/" +
      name +
      "-shots/" +
      frames.indexOf(i) +
      "-" +
      w +
      "-" +
      ht +
      ".rgba",
    raw,
  );
  console.log(name, i, w, ht, sound, new Set(raw).size);
  assert(new Set(raw).size > 4);
  assert(!prev?.equals(raw), "frozen frame");
  prev = raw;
}
assert(sound, "no audio");
// Leave the first run, then check that a second controller can move Pink.
if (name === "court") {
  const pad = (buttons) => ({ connected: true, buttons });
  const frame = (p1 = 0, p2 = 0) => h.runFrame([pad(p1), pad(p2)]);
  frame();
  frame(64);
  frame();
  frame(2);
  frame();
  frame(64);
  for (let j = 0; j < 55; j++) frame();
  function pinkX() {
    const buf = Buffer.alloc(w * ht * 4);
    const read = () =>
      gl.readPixels(0, 0, w, ht, gl.RGBA, gl.UNSIGNED_BYTE, buf);
    if (!h.withRenderedFrame?.(read)) read();
    let sum = 0,
      count = 0;
    for (let y = 326; y < 381; y++)
      for (let x = 433; x < 780; x++) {
        const k = 4 * ((ht - 1 - y) * w + x);
        if (buf[k] === 255 && buf[k + 1] === 86 && buf[k + 2] === 119) {
          sum += x;
          count++;
        }
      }
    return sum / count;
  }
  const before = pinkX();
  for (let j = 0; j < 17; j++) frame(0, 2048);
  assert(pinkX() > before + 40, "player two did not move right");
}
