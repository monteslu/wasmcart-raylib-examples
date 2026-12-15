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
