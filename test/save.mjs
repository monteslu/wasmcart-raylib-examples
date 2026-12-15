import assert from "node:assert/strict";

// Named save records can move when a checkpoint or best score is rewritten.
export function progress(host) {
  const bytes = Buffer.from(host.getSaveData());
  const values = {};
  for (let i = 0; i + 8 <= bytes.length; ) {
    const n = bytes.readUInt32LE(i);
    if (!n) break;
    const length = bytes.readUInt32LE(i + 4);
    assert.equal(length, 4);
    const name = bytes.toString("ascii", i + 8, i + 8 + n);
    values[name] = bytes.readInt32LE(i + 8 + n);
    i += 8 + n + length;
  }
  return values;
}

// The score replays drive 13,000+ frames of input. On CI's software renderer,
// skip fragment shading for these save-only tests. The separate GLES capture
// tests and WebGL2 tests always render and read back the full-size frames.
export function prepareReplay(host) {
  host.setFixedStep(1000 / 60);
  if (process.env.WC_LOGIC_REPLAY === "1") {
    const gl = host.getGlContext();
    gl.enable(gl.RASTERIZER_DISCARD);
    assert.equal(gl.getError(), 0);
  }
}
