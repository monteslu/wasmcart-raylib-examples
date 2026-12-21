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
  ["neon", "neon-city", 17],
  ["neon", "neon-gallery", 2048],
  ["neon", "neon-press", 63 << 5],
  ["neon", "neon-yard", 0],
  ["neon", "neon-glass", 4],
  ["wildwood", "wildwood", 0],
  ["wildwood", "wildwood-canopy", 0],
  ["wildwood", "wildwood-bloom", 0],
  ["crystal", "crystal", 0],
  ["starbreaker", "starbreaker", 0],
  ["ironworks", "ironworks", 0],
  ["ironworks", "ironworks-crane", 0],
  ["hydro", "hydro", 0],
]) {
  const host = new CartHost();
  await host.load("dist/" + name + ".wasc", {});
  prepareReplay(host);
  const expected = { neon: 19, starbreaker: 10, wildwood: 8, crystal: 5, ironworks: 7, hydro: 5 };
  assert.equal(host.getManifest().art.screenshots.length, expected[name]);
  const inputs = readFileSync(".work/" + trace + "-input.txt", "utf8")
    .trim()
    .split(/\s+/)
    .map(Number);
  const choose =
    unlock === 1 ? [2048, 0] : unlock === 8 ? [1024, 0] : unlock === 4 ? [1024, 0, 1024, 0] : [];
  for (const buttons of [0, ...choose, 0, 64, ...inputs, 0, 0])
    host.runFrame([{ connected: true, buttons }]);
  const save = progress(host);
  console.log(trace, inputs.length, save);
  if (trace === "neon-yard") {
    // Park, reclaim and sell a dented van without losing the damage discount.
    assert.equal(save["port-account"], 2000 * 4);
    assert(!save.medals);
    const restored = new CartHost();
    await restored.load("dist/neon.wasc", { saveData: Buffer.from(host.getSaveData()) });
    prepareReplay(restored);
    for (const buttons of [0, 0, 64, ...inputs, 0, 0])
      restored.runFrame([{ connected: true, buttons }]);
    assert.equal(progress(restored)["port-account"], 4000 * 4);
    continue;
  }
  if (trace === "neon-press") {
    // The paper pays a one-time fee even if you reload and take the same shot.
    assert.equal(save.vaults, unlock);
    assert.equal(save["port-account"], 4500 * 4);
    const restored = new CartHost();
    await restored.load("dist/neon.wasc", { saveData: Buffer.from(host.getSaveData()) });
    prepareReplay(restored);
    for (const buttons of [0, 0, 64, ...inputs, 0, 0])
      restored.runFrame([{ connected: true, buttons }]);
    assert.deepEqual(progress(restored), save);
    continue;
  }
  assert.equal(save.medals, 2);
  assert(save.record > 0);
  if (unlock) assert.equal(save.vaults, unlock);
  if (trace === "neon-glass") {
    assert.equal(save.record, 7875);
    assert.equal(save["port-account"], 6000 * 4);
  }
  if (trace === "ironworks-crane") assert.equal(save.record, 27310);
  if (trace === "wildwood-bloom") assert.equal(save.record, 21875);
  if (trace === "wildwood-canopy") assert.equal(save.record, 18575);
  if (name === "crystal") assert.equal(save.record, 23625);
  if (name === "starbreaker") assert.equal(save.record, 24915);
  if (trace === "neon-gallery") {
    assert.equal(save.record, 8300);
    assert.equal(save["port-account"], 8300 * 4);
    // Load the gallery flag and then earn photo grades in the same ledger.
    const restored = new CartHost();
    await restored.load("dist/neon.wasc", { saveData: Buffer.from(host.getSaveData()) });
    prepareReplay(restored);
    const press = readFileSync(".work/neon-press-input.txt", "utf8").trim().split(/\s+/).map(Number);
    for (const buttons of [0, 0, 64, ...press, 0, 0])
      restored.runFrame([{ connected: true, buttons }]);
    assert.equal(progress(restored).vaults, 2048 | (63 << 5));
    assert.equal(progress(restored)["port-account"], 12800 * 4);
  }
  if (trace === "neon-city") {
    // Publish, buy a V8, bank Pier Payroll, then reload and repeat both jobs.
    // Calling the V8 again should cost nothing and retain the first balance.
    assert.equal(save["port-account"], 3000 * 4 + 2);
    const restored = new CartHost();
    await restored.load("dist/neon.wasc", { saveData: Buffer.from(host.getSaveData()) });
    prepareReplay(restored);
    for (const buttons of [0, 0, 64, ...inputs, 0, 0])
      restored.runFrame([{ connected: true, buttons }]);
    assert.equal(progress(restored)["port-account"], 12000 * 4 + 2);
  }
}
