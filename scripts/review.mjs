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
    // These are the same held inputs as the simulation, indexed by game tick.
    // Start launches without swallowing a South press on the first tick.
    const original = [
      "brine",
      "reef",
      "circuit",
      "court",
      "moth",
      "sunskip",
    ].includes(name);
    const exposures = {
      hydro: 840,
      neon: 490,
      wildwood: 335,
      crystal: 72,
      starbreaker: 782,
      ironworks: 372,
    };
    const masks =
      !original &&
      (process.env.CW_GAME_DEEP ||
        process.env.CW_GAME_VIDEO ||
        process.env.CW_GAME_ART)
        ? readFileSync(resolve(".work", name + "-input.txt"), "utf8")
            .trim()
            .split(/\s+/)
            .map(Number)
        : [];
    function schedule(first, last, launch = 14) {
      const keys = {
        1: "south",
        2: "east",
        256: "up",
        512: "down",
        1024: "left",
        2048: "right",
      };
      const timeline = first
        ? []
        : [{ frame: launch, until: launch + 1, buttons: ["start"] }];
      for (let i = first; i < last; ) {
        const mask = masks[i] || 0;
        let j = i + 1;
        while (j < last && (masks[j] || 0) === mask) j++;
        if (mask)
          timeline.push({
            frame: launch + 1 + i,
            until: launch + 1 + j,
            buttons: Object.keys(keys)
              .filter((k) => mask & k)
              .map((k) => keys[k]),
          });
        i = j;
      }
      return timeline;
    }
    async function replay(first, last) {
      const timeline = schedule(first, last);
      if (timeline.length)
        await call("input", {
          op: "timeline",
          timeline,
          untilFrame: 15 + last,
        });
      else await call("frame", { op: "step", frames: last - first });
    }
    if (process.env.CW_GAME_VIDEO) {
      const frames = 480;
      const input = schedule(0, frames - 60, 59).map(
        ({ frame, buttons, until }) => ({
          frame,
          buttons,
          hold: until - frame,
        }),
      );
      const video = await call("frame", {
        op: "video",
        path: resolve(dir, "game.mp4"),
        frames,
        input,
        video: { crf: 17, preset: "veryfast" },
      });
      console.log(name, JSON.stringify(video).slice(0, 380));
      continue;
    }
    if (process.env.CW_GAME_ART) {
      if (!original) await replay(0, exposures[name]);
      const [iconX, iconY, edge] = {
        hydro: [704, 440, 512],
        neon: [704, 472, 512],
        wildwood: [660, 360, 512],
        crystal: [704, 554, 512],
        starbreaker: [600, 272, 720],
        ironworks: [160, 360, 720],
        brine: [692, 328, 536],
        moth: [620, 276, 680],
      }[name] || [600, 252, 720];
      await shot("background");
      await call("frame", {
        op: "screenshot",
        path: resolve(dir, "icon.png"),
        crop: { x: iconX, y: iconY, w: edge, h: edge },
      });
      if (original) await call("frame", { op: "step", frames: 18 });
      else await call("input", { op: "press", button: "start", frames: 1 });
      await call("frame", {
        op: "screenshot",
        path: resolve(dir, "cover.png"),
        crop: { x: name === "ironworks" ? 160 : 600, y: 0, w: 720, h: 1080 },
      });
      continue;
    }
    await shot("title");
    if (original) continue;
    if (process.env.CW_GAME_DEEP) {
      const samples = {
        hydro: [107, 145, 260, 620, 802, 840, 1370, 1780],
        neon: [102, 195, 253, 490, 560, 760, 895, 915],
        wildwood: [99, 114, 120, 335, 1020, 1880, 2277],
        crystal: [68, 72, 123, 156, 223, 345, 419, 580, 720],
        starbreaker: [190, 216, 555, 782, 823, 915, 960, 985, 1089, 1100],
        ironworks: [62, 82, 355, 372, 832, 1330, 1353, 1373, 1855],
      };
      let first = 0;
      for (const last of [
        ...samples[name].filter((t) => t < masks.length),
        masks.length + 36,
      ]) {
        await replay(first, last);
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
