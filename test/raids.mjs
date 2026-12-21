// Verify the packed cartridges with the same pad traces used for the videos.
// Run scripts/expedition.sh before this optional long test.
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
for (const [name, trace, unlock] of [
  ["neon", "neon-bike", 8],
  ["neon", "neon", 1],
  ["neon", "neon-wire", 16],
  ["neon", "neon-tour", 16],
  ["neon", "neon-fence", 16],
  ["wildwood", "wildwood", 0],
  ["crystal", "crystal", 0],
  ["starbreaker", "starbreaker", 0],
  ["ironworks", "ironworks", 0],
  ["hydro", "hydro", 0],
]) {
  const host = new CartHost();
  await host.load("dist/" + name + ".wasc", {});
  prepareReplay(host);
  const expected = { neon: 7, starbreaker: 5, wildwood: 3, crystal: 3, ironworks: 5, hydro: 3 };
  assert.equal(host.getManifest().art.screenshots.length, expected[name]);
  const inputs = readFileSync(".work/" + trace + "-input.txt", "utf8")
    .trim()
    .split(/\s+/)
    .map(Number);
  const choose =
    unlock === 1 ? [2048, 0] : unlock === 8 ? [1024, 0] : [];
  for (const buttons of [0, ...choose, 0, 64, ...inputs, 0, 0])
    host.runFrame([{ connected: true, buttons }]);
  const save = progress(host);
  console.log(trace, inputs.length, save);
  assert.equal(save.medals, 2);
  assert(save.record > 0);
  if (unlock) assert.equal(save.vaults, unlock);
}
