// From the repository root, with romdev running on the same machine:
// node scripts/review.mjs hydro neon wildwood crystal starbreaker ironworks
import { resolve } from "node:path";
import { mkdirSync, readFileSync } from "node:fs";
const url = process.env.ROMDEV_URL || "http://127.0.0.1:7331";
console.log(await (await fetch(url + "/healthz")).json());
for (const name of process.argv.slice(2)) {
  const dir = resolve(
    "out/gate",
    name === "neon" && process.env.CW_SKYJACK === "1" ? "skyjack" : name,
  );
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
    const bike =
      name === "neon" &&
      (process.env.CW_SKYJACK === "1" || process.env.CW_GAME_ART);
    if (bike) {
      await call("frame", { op: "step", frames: 5 });
      await call("input", { op: "press", button: "left", frames: 1 });
    }
    await call("frame", { op: "step", frames: bike ? 3 : 12 });
    // These are the same held inputs as the simulation, indexed by game tick.
    // Start launches without swallowing a South press on the first tick.
    const mission = name === "brine" || name === "sunskip";
    const original = [
      "brine",
      "reef",
      "circuit",
      "court",
      "moth",
      "sunskip",
    ].includes(name);
    const exposures = {
      brine: 1372,
      sunskip: 345,
      hydro: 840,
      neon: 511,
      wildwood: 391,
      crystal: 1160,
      starbreaker: 247,
      ironworks: 372,
    };
    const masks =
      (!original || mission) &&
      (process.env.CW_GAME_DEEP ||
        process.env.CW_GAME_VIDEO ||
        process.env.CW_GAME_ART)
        ? readFileSync(
            resolve(".work", name + (bike ? "-bike-input.txt" : "-input.txt")),
            "utf8",
          )
            .trim()
            .split(/\s+/)
            .map(Number)
        : [];
    if (bike) {
      for (const tick of [42, 151, 401, 485]) masks[tick] |= 8;
    }
    function schedule(first, last, launch = 14) {
      const keys = {
        1: "south",
        2: "east",
        8: "north",
        4: "west",
        16: "l",
        32: "r",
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
      const full = process.env.CW_GAME_VIDEO === "full";
      const frames = full ? masks.length + 150 : 480;
      if (full && !bike && name === "neon") {
        masks[495] |= 8;
        masks[822] |= 8;
      }
      if (full && name === "starbreaker") masks[518] |= 8;
      if (name === "starbreaker") masks[238] |= 8;
      // Sprint back to the coupe to fit the getaway in the short clip.
      if (!full && !bike && name === "neon") {
        masks.fill(513, 279, 377);
        masks[377] = 16;
        masks.fill(1, 378, 420);
      }
      const input = schedule(0, frames - 60, 59).map(
        ({ frame, buttons, until }) => ({
          frame,
          buttons,
          hold: until - frame,
        }),
      );
      const video = await call("frame", {
        op: "video",
        path: resolve(dir, full ? "full.mp4" : "game.mp4"),
        frames,
        input,
        video: { crf: 17, preset: "veryfast" },
      });
      console.log(name, JSON.stringify(video).slice(0, 380));
      continue;
    }
    if (process.env.CW_GAME_ART) {
      if (name === "starbreaker") masks[1] |= 8;
      if (!original || mission) await replay(0, exposures[name]);
      const [iconX, iconY, edge] = {
        hydro: [704, 440, 512],
        neon: [638, 374, 644],
        wildwood: [660, 360, 512],
        crystal: [618, 112, 684],
        starbreaker: [600, 272, 720],
        ironworks: [160, 360, 720],
        brine: [750, 190, 720],
        sunskip: [610, 152, 720],
        moth: [620, 276, 680],
      }[name] || [600, 252, 720];
      await shot("background");
      await call("frame", {
        op: "screenshot",
        path: resolve(dir, "icon.png"),
        crop: { x: iconX, y: iconY, w: edge, h: edge },
      });
      if (original && !mission) await call("frame", { op: "step", frames: 18 });
      else await call("input", { op: "press", button: "start", frames: 1 });
      await call("frame", {
        op: "screenshot",
        path: resolve(dir, "cover.png"),
        crop: {
          x: name === "ironworks" ? 160 : name === "brine" ? 960 : 600,
          y: 0,
          w: 720,
          h: 1080,
        },
      });
      continue;
    }
    await shot("title");
    if (original && !(mission && process.env.CW_GAME_DEEP)) {
      const play = async (button, frames = 1) =>
        button
          ? call("input", { op: "press", button, frames })
          : call("frame", { op: "step", frames });
      if (mission) {
        // Show the optional classic mode, then restore the new default.
        await play(name === "sunskip" ? "left" : "right");
        await play(null, 2);
        await shot("classic-title");
        await play(name === "sunskip" ? "right" : "left");
        await play(null, 2);
      }
      const party = ["circuit", "reef"].includes(name);
      if (name === "circuit") {
        await play("up");
        await play(null, 1);
      }
      await play("south");
      if (party) {
        await play(null, 2);
        await play("start");
      }
      const plan = {
        circuit: [
          [null, 31],
          [null, 18],
          [null, 25],
          ["south", 18],
          ["right", 43],
          ["east", 10],
          [null, 16],
          ["left", 55],
        ],
        reef: [
          ["right", 55],
          ["down", 44],
          ["south", 11],
          ["right", 38],
          ["east", 14],
          [null, 68],
          ["right", 60],
        ],
        court: [
          [null, 65],
          ["right", 36],
          ["south", 18],
          [null, 49],
          ["left", 27],
        ],
        sunskip: [
          [null, 59],
          [null, 59],
          ["right", 22],
          ["up", 13],
          ["south", 29],
          [null, 35],
        ],
        brine: [
          ["down", 44],
          ["right", 35],
          ["east", 14],
          ["down", 32],
          ["south", 8],
        ],
        moth: [
          [null, 15],
          ["south", 1],
          [null, 25],
          ["down", 1],
          [null, 1],
          ["south", 1],
          [null, 1],
          ["south", 1],
          [null, 1],
          ["south", 1],
          [null, 24],
          ["right", 1],
          [null, 1],
          ["south", 1],
          [null, 1],
          ["south", 1],
          [null, 1],
          ["south", 1],
          [null, 22],
        ],
      };
      let idx = 0;
      for (const [key, duration] of plan[name]) {
        await play(key, duration);
        await shot("play-" + ++idx);
      }
      if (name === "court" || name === "sunskip") {
        await play("start");
        await play(null, 2);
        await play("east");
        await play(null, 3);
        await play("right");
        await play(null, 2);
        await play("south");
        await play(null, 2);
        await play("start");
        await play(null, 73);
        await shot("multi-1");
        await play("right", 49);
        await shot("multi-2");
        await play("south", 46);
        await shot("multi-3");
      }
      continue;
    }

    if (process.env.CW_GAME_DEEP) {
      const samples = {
        sunskip: [52, 163, 214, 345, 604, 829, 978, 1120, 1390, 1470, 1800],
        brine: [
          14, 125, 250, 330, 414, 620, 633, 678, 697, 1080, 1309, 1372, 1391,
          1843, 2034, 2120, 2478, 2540,
        ],
        hydro: [107, 145, 260, 620, 802, 840, 1370, 1780],
        neon: bike
          ? [
              3, 16, 35, 51, 83, 92, 95, 104, 118, 144, 160, 183, 194, 201, 222,
              275, 284, 304, 354, 400, 442, 511, 537, 685, 920,
            ]
          : [
              12, 32, 49, 65, 96, 151, 173, 256, 457, 528, 625, 788, 991, 1200,
              1470,
            ],
        wildwood: [
          10, 118, 209, 324, 354, 391, 620, 735, 984, 1150, 1420, 1610, 1780,
          1880, 1897, 1953,
        ],
        crystal: [
          17, 79, 128, 193, 289, 350, 420, 453, 603, 638, 700, 768, 879, 980,
          1050, 1160, 1390, 1540,
        ],
        starbreaker: [
          20, 45, 62, 104, 212, 247, 317, 486, 653, 742, 851, 918, 963, 1030,
          1102, 1132, 1155, 1160, 1172, 1210, 1313, 1333, 1383, 1515, 1558,
          1609, 1665, 1716, 1745, 1851, 1908, 1933,
        ],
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
    if (name === "neon") {
      for (const [button, frames, id] of [
        ["start", 1, "street"],
        ["l", 1, "enter"],
        ["north", 1, "cockpit"],
        ["south", 44, "drive"],
        ["north", 1, "chase"],
        ["start", 1, "pause"],
        ["south", 2, "resume"],
      ]) {
        await call("input", { op: "press", button, frames });
        await shot(id);
      }
    } else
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
    if (name === "starbreaker") {
      await call("input", { op: "press", button: "north", frames: 1 });
      await call("input", { op: "press", button: "south", frames: 33 });
      await shot("chase");
    } else if (name === "neon") {
      for (const station of ["palm", "breaks", "silence", "night"]) {
        await call("input", { op: "press", button: "west", frames: 1 });
        await call("frame", { op: "step", frames: 6 });
        await shot(station);
      }
    }
    if (name === "neon") {
      await call("frame", { op: "step", frames: 63 });
      await call("input", { op: "press", button: "l", frames: 1 });
      await shot("walk");
      await call("input", { op: "press", button: "right", frames: 36 });
      await call("input", { op: "press", button: "south", frames: 38 });
      await call("input", { op: "press", button: "east", frames: 10 });
      await shot("jump");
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
