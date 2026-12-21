// From the repository root, with romdev running on the same machine:
// node scripts/review.mjs hydro neon wildwood crystal starbreaker ironworks
import { resolve } from "node:path";
import { mkdirSync, readFileSync } from "node:fs";
const url = process.env.ROMDEV_URL || "http://127.0.0.1:7331";
console.log(await (await fetch(url + "/healthz")).json());
for (const name of process.argv.slice(2)) {
  const dir = resolve("out/gate", name);
  mkdirSync(dir, { recursive: true });
  async function call(tool, args) {
    const res = await fetch(url + "/tool/" + tool, {
      method: "POST",
      headers: {
        "content-type": "application/json",
        "x-romdev-session": "raylib-" + process.pid + "-" + name,
      },
      body: JSON.stringify(args),
    });
    const body = await res.json();
    if (!res.ok || body.error || body.isError)
      throw new Error(JSON.stringify(body).slice(0, 1600));
    return body;
  }
  try {
    await call("loadMedia", {
      platform: "wasmcart",
      path: resolve("dist", name + ".wasc"),
      wgpu: false,
      deterministicSeed: 82,
    });
    const shot = (id) =>
      call("frame", { op: "screenshot", path: resolve(dir, id + ".png") });
    await call("frame", { op: "step", frames: 12 });
    if (process.env.CW_GAME_ART) {
      const cx = {
        hydro: 518,
        neon: 525,
        wildwood: 530,
        crystal: 510,
        starbreaker: 572,
        ironworks: 400,
      }[name];
      const x = Math.round(2.4 * cx) - 360;
      await shot("background");
      await call("frame", {
        op: "screenshot",
        path: resolve(dir, "icon.png"),
        crop: { x, y: 360, w: 720, h: 720 },
      });
      await call("frame", { op: "step", frames: 18 });
      await call("frame", {
        op: "screenshot",
        path: resolve(dir, "cover.png"),
        crop: { x, y: 0, w: 720, h: 1080 },
      });
      continue;
    }
    await shot("title");
    if (process.env.CW_GAME_DEEP) {
      const masks = readFileSync(resolve(".work", name + "-input.txt"), "utf8")
        .trim()
        .split(/\s+/)
        .map(Number);
      // Start launches without swallowing a South tap on the first tick.
      const keys = {
        1: "south",
        2: "east",
        256: "up",
        512: "down",
        1024: "left",
        2048: "right",
      };
      const samples = {
        hydro: [260, 620, 825, 1370, 1780],
        neon: [195, 490, 715, 895, 1020],
        wildwood: [205, 725, 1280, 1900, 2510],
        crystal: [95, 220, 440, 650, 805],
        starbreaker: [190, 460, 820, 960, 1100],
        ironworks: [63, 338, 515, 754, 1115],
      };
      let first = 0;
      for (const last of [...samples[name], masks.length + 36]) {
        const timeline = first
          ? []
          : [{ frame: 14, buttons: ["start"], until: 15 }];
        for (let i = first; i < last; ) {
          const mask = masks[i] || 0;
          let j = i + 1;
          while (j < last && (masks[j] || 0) === mask) j++;
          if (mask)
            timeline.push({
              frame: 15 + i,
              until: 15 + j,
              buttons: Object.keys(keys)
                .filter((k) => mask & k)
                .map((k) => keys[k]),
            });
          i = j;
        }
        if (timeline.length)
          await call("input", {
            op: "timeline",
            timeline,
            untilFrame: last + 15,
          });
        else await call("frame", { op: "step", frames: last - first });
        await shot(last > masks.length ? "result" : "tick-" + last);
        console.log(name, last);
        first = last;
      }
      await call("input", { op: "press", button: "south", frames: 3 });
      await shot("retry");
      continue;
    }
    for (const [id, button, frames] of [
      ["launch", "south", 4],
      ["coast", null, 50],
      ["action", "south", 32],
      ["steer", "right", 16],
      ["skill", "east", 6],
      ["late", null, 75],
      ["pause", "start", 2],
      ["resume", "south", 2],
    ]) {
      if (button) await call("input", { op: "press", button, frames });
      else await call("frame", { op: "step", frames });
      await shot(id);
    }
    console.log(name, "captured");
    if (process.env.CW_GAME_PROFILE) {
      const timing = await call("frame", {
        op: "timing",
        frames: 60,
        warmup: 6,
      });
      const sound = await call("audioDebug", {
        op: "record",
        frames: 90,
        path: resolve(dir, "sound.wav"),
      });
      console.log(
        name,
        JSON.stringify({
          wall: timing.wallMs,
          gpu: timing.gpuMs,
          rms: sound.rms,
          peak: sound.peak,
        }),
      );
      if (sound.silent || !sound.sampleCount)
        throw new Error(name + " has no audio");
    }
  } finally {
    await call("host", { op: "shutdown" });
  }
}
