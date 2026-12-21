import { resolve } from "node:path";
import { mkdirSync, readFileSync, writeFileSync } from "node:fs";
import assert from "node:assert/strict";
const { CartHost } = await import(
  resolve(
    process.env.SDK || "../wasmcart-raylib",
    "node_modules/wasmcart/index.js",
  )
);
const name = process.argv[2];
const cart = { race: "sunskip", doubles: "court" }[name] || name;
const h = new CartHost();
await h.load("dist/" + cart + ".wasc", {});
h.setFixedStep(1000 / 60);
const { width: w, height: ht } = h.getInfo();
const gl = h.getGlContext();
const manifest = h.getManifest();
assert.equal(manifest.width, w);
assert.equal(manifest.height, ht);
if (!["road", "rainbow", "keyout", "rink"].includes(cart))
  assert.deepEqual([w, ht], [1920, 1080]);
assert(manifest.art.screenshots.length >= 3);
if (["court", "sunskip"].includes(cart))
  assert.equal(manifest.art.screenshots.length, 6);
assert(
  manifest.art.icon &&
    manifest.art.cover &&
    manifest.art.logo &&
    manifest.art.background &&
    manifest.art.title,
);
assert(manifest.controls.includes("a"));
mkdirSync(".work/" + name + "-shots", { recursive: true });
const multi = ["reef", "race", "doubles", "circuit"].includes(name);
const expedition = [
  "hydro",
  "neon",
  "wildwood",
  "crystal",
  "starbreaker",
  "ironworks",
].includes(name);
const trace = expedition
  ? readFileSync(".work/" + name + "-input.txt", "utf8")
      .trim()
      .split(/\s+/)
      .map(Number)
  : null;
const frames = expedition
  ? [5, 62, 97, 180]
  : {
      reef: [14, 75, 179, 410],
      race: [14, 139, 239, 350],
      doubles: [14, 73, 131, 237],
      circuit: [14, 89, 179, 225],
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
  if (expedition) return i === 10 ? 64 : trace[i - 11];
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
      return i === 133
        ? 2
        : i < 90
          ? 512
          : i < 156
            ? 2048
            : i < 220
              ? 512
              : 1024;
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
  const pads = multi
    ? Array.from({ length: 4 }, (_, k) => {
        let input =
          i === 5 && k === 0 && cart !== name
            ? 2048
            : i === 9
              ? 1
              : i === 20 && k === 0
                ? 64
                : 0;
        if (i > 22) {
          const x = k % 2 ? 1024 : 2048,
            y = k < 2 ? 512 : 256;
          if (name === "race")
            input = i === 199 ? 1 : i > 230 && i < 250 ? x | y : 0;
          else if (name === "reef")
            input =
              (i % 180 < 90 ? x : x ^ 3072) |
              (i % 95 < 50 ? y : y ^ 768) |
              (i % 92 === 0 ? 1 : i === 115 ? 2 : 0);
          else
            input =
              (i % 116 < 60 ? x : x ^ 3072) |
              (i % 76 === 14 + k * 4 ? 1 : i % 106 === 40 ? 2 : 0);
        }
        return { connected: true, buttons: input };
      })
    : [{ connected: true, buttons: buttons(i) }];
  const fr = h.runFrame(pads);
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
        const k =
          4 *
          ((ht - 1 - Math.round((y * ht) / 450)) * w +
            Math.round((x * w) / 800));
        if (
          buf[k] > 192 &&
          buf[k + 1] < 145 &&
          buf[k + 2] > 75 &&
          buf[k + 2] < 180
        ) {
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
if (multi) {
  assert.equal(manifest.players, 4);
  const pads = (connected, button = 0) =>
    Array.from({ length: 4 }, (_, i) => ({
      connected: i !== 3 || connected,
      buttons: i === 0 ? button : 0,
    }));
  function capture() {
    const raw = Buffer.alloc(w * ht * 4);
    const read = () =>
      gl.readPixels(0, 0, w, ht, gl.RGBA, gl.UNSIGNED_BYTE, raw);
    if (!h.withRenderedFrame?.(read)) read();
    assert.equal(gl.getError(), 0);
    return raw;
  }
  // A missing fourth port should suspend a running match. The reconnect prompt is static.
  for (let i = 0; i < 3; i++) h.runFrame(pads(false));
  const missing = capture();
  h.runFrame(pads(false));
  assert(
    capture().equals(missing),
    "simulation continued without the fourth pad",
  );
  for (let i = 0; i < 3; i++) h.runFrame(pads(true));
  assert(!capture().equals(missing), "the fourth pad could not reconnect");
  for (let i = 0; i < 3; i++) h.runFrame(pads(false));
  h.runFrame(pads(false, 2));
  for (let i = 0; i < 3; i++) h.runFrame(pads(false));
  assert(!capture().equals(missing), "CPU substitution failed");
  // Return to the lobby, then launch again with only the last physical port.
  for (const button of [64, 0, 2, 0, 0]) h.runFrame(pads(true, button));
  const single = (b) =>
    h.runFrame([{}, {}, {}, { connected: true, buttons: b }]);
  if (cart !== name) {
    single(2048);
    single(0);
  }
  single(1);
  single(0);
  single(64);
  single(0);
  single(0);
  h.runFrame(pads(false));
  h.runFrame(pads(false));
  const singleMissing = capture();
  single(0);
  single(0);
  assert(!capture().equals(singleMissing), "single-pad restart did not resume");
  console.log(
    name,
    "four seats, reconnect, CPU replacement and one-pad restart OK",
  );
}
