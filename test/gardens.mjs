import { resolve } from "node:path";
const { CartHost } = await import(
  resolve(
    process.env.SDK || "../wasmcart-raylib",
    "node_modules/wasmcart/index.js",
  )
);
import assert from "node:assert/strict";
const h = new CartHost();
await h.load("dist/moth.wasc", {});
h.setFixedStep(1000 / 60);
let count = 0;
const frame = (buttons) => {
  count++;
  h.runFrame([{ connected: true, buttons }]);
};
const press = (b) => {
  frame(b);
  frame(0);
};
frame(0);
frame(0);
press(1);
for (let stage = 0; stage < 12; stage++) {
  let seed = 1123 + stage * 813;
  const rand = (n) =>
    ((seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0) >>> 8) % n;
  const side = 4 + Math.floor(stage / 3),
    middle = Math.floor(side / 2),
    root = middle * side + middle;
  const answer = Array(side * side).fill(0),
    order = [root];
  while (order.length < side * side) {
    let k = order[rand(order.length)],
      d = rand(4),
      x = (k % side) + [0, 1, 0, -1][d],
      y = Math.floor(k / side) + [-1, 0, 1, 0][d],
      n = x + y * side;
    if (x < 0 || x >= side || y < 0 || y >= side || n === root || answer[n])
      continue;
    order.push(n);
    answer[k] |= 1 << d;
    answer[n] |= 1 << (d ^ 2);
  }
  const turn = (m) => ((m * 2) & 15) | (m >> 3);
  let x = middle,
    y = middle;
  for (let i = 0; i < answer.length; i++) {
    let goal = answer[i],
      m = goal;
    for (let j = rand(4); j; j--) m = turn(m);
    if (goal === m) continue;
    const tx = i % side,
      ty = Math.floor(i / side);
    while (x !== tx) {
      press(tx > x ? 2048 : 1024);
      x += Math.sign(tx - x);
    }
    while (y !== ty) {
      press(ty > y ? 512 : 256);
      y += Math.sign(ty - y);
    }
    while (m !== goal) {
      press(1);
      m = turn(m);
    }
  }
  for (let j = 0; j < 87; j++) frame(0);
}
const save = Buffer.from(h.getSaveData());
console.log("frames", count, "score", save.readInt32LE(14));
assert(save.readInt32LE(14) >= 1200);
