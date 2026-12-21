// From the repository root, with romdev running on the same machine:
// node scripts/review.mjs hydro neon wildwood crystal starbreaker ironworks
import { resolve } from "node:path";
import { mkdirSync, readFileSync } from "node:fs";
const url = process.env.ROMDEV_URL || "http://127.0.0.1:7331";
console.log(await (await fetch(url + "/healthz")).json());
for (const name of process.argv.slice(2)) {
  const art = process.env.CW_GAME_ART;
  const job = art ? (name === "wildwood" ? "canopy" : "wire") : process.env.CW_JOB;
  const gardens = name === "moth" && job === "gardens" && process.env.CW_GAME_DEEP;
  const canopy = name === "wildwood" && ["canopy", "bloom"].includes(job);
  const impact = name === "neon" && ["rider", "smash", "pier"].includes(job);
  const cityJob = name === "neon" &&
    ["wire", "fence", "tour", "yard", "city", "press", "gallery", "glass"].includes(job);
  const crane = name === "ironworks" && job === "crane";
  const route = gardens || canopy || crane || cityJob ? job : "";
  const skyjack = name === "neon" && process.env.CW_SKYJACK === "1";
  const dir = resolve("out/gate", art ? name : impact ? job : route || (skyjack ? "skyjack" : name));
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
    const bike = !route && skyjack;
    if (route === "glass") {
      for (let n = 0; n < 2; n++) {
        await call("frame", { op: "step", frames: 2 });
        await call("input", { op: "press", button: "left", frames: 1 });
      }
    } else if (name === "neon" && !route && job !== "rider") {
      await call("frame", { op: "step", frames: 5 });
      await call("input", { op: "press", button: bike ? "left" : "right", frames: 1 });
    }
    await call("frame", { op: "step", frames: name === "neon" ? ((route && route !== "glass") || job === "rider" ? 8 : 2) : 12 });
    // These are the same held inputs as the simulation, indexed by game tick.
    // Start launches without swallowing a South press on the first tick.
    const mantis = name === "circuit" && process.env.CW_GAME_DEEP && !art;
    const silk = !gardens && name === "moth" && process.env.CW_GAME_DEEP && !art;
    const tide = name === "reef" && process.env.CW_GAME_DEEP && !art;
    const singles = name === "court" && process.env.CW_GAME_DEEP && !art;
    const mission = singles || tide || gardens || silk || mantis || name === "brine" || name === "sunskip";
    const original = [
      "brine",
      "reef",
      "circuit",
      "court",
      "moth",
      "sunskip",
    ].includes(name);
    const exposures = {
      brine: 1320,
      sunskip: 345,
      hydro: 85,
      neon: route ? 46 : 511,
      wildwood: 820,
      crystal: 1408,
      starbreaker: 247,
      ironworks: 372,
    };
    const hold = (ticks, button = 0) => Array(ticks).fill(button);
    const masks =
      impact && job === "rider" ? [...hold(31, 512), ...hold(5), 16, ...hold(122, 1), ...hold(90)]
      : impact && job === "pier" ? [16, ...hold(100, 1), ...hold(42, 512), ...hold(80)]
      :
      (!original || mission) &&
      (process.env.CW_GAME_DEEP ||
        process.env.CW_GAME_VIDEO ||
        process.env.CW_GAME_ART)
        ? readFileSync(
            resolve(
              ".work",
              name + (impact && job === "smash" ? "-courier" : route ? "-" + route : bike ? "-bike" : "") + "-input.txt",
            ),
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
        : [{ frame: launch, until: launch + 1, buttons: [singles ? "south" : "start"] }];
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
      const timeline = schedule(first, last, mantis || tide ? 17 : 14);
      if (silk && !first) timeline.unshift({ frame: 13, until: 14, buttons: ["west"] });
      if ((mantis || tide) && !first) timeline.unshift({frame: 14, until: 15, buttons: ["south"]});
      if (timeline.length)
        await call("input", {
          op: "timeline",
          timeline,
          untilFrame: (mantis || tide ? 18 : 15) + last,
        });
      else await call("frame", { op: "step", frames: last - first });
    }
    if (process.env.CW_GAME_VIDEO) {
      const full = process.env.CW_GAME_VIDEO === "full";
      if (original && !mission) {
        if (full)
          throw new Error("Only short recordings are scripted for " + name);
        const clip = {
          circuit: [
            [0, 103],
            [2, 6],
            [2048, 14],
            [1, 13],
            [1024, 64],
            [256, 22],
            [2050, 18],
            [2048, 35],
            [513, 20],
            [512, 19],
            [1024, 33],
            [1026, 12],
            [257, 15],
            [2048, 44],
          ],
          reef: [
            [2048, 55],
            [512, 44],
            [1, 11],
            [2048, 38],
            [2, 14],
            [0, 68],
            [2048, 60],
            [256, 54],
            [1024, 32],
            [1, 12],
            [512, 18],
            [1026, 14],
          ],
          court: [
            [0, 91],
            [1, 18],
            [2048, 49],
            [1024, 27],
            [0, 24],
            [2049, 22],
            [1024, 32],
            [512, 24],
            [2050, 16],
            [257, 25],
            [1024, 40],
            [2048, 30],
            [1, 20],
          ],
        }[name];
        if (name === "moth") {
          // Solve the first garden. Leave six frames between presses for the turn animation.
          for (const key of [
            1024, 1024, 256, 256, 1, 1, 2048, 1, 1, 2048, 1, 1, 1, 2048, 1,
            1024, 1024, 1024, 512, 1, 1, 1, 2048, 2048, 2048, 1, 1, 1, 1024,
            1024, 1024, 512, 1, 1, 2048, 2048, 1, 2048, 1, 1, 1024, 1024, 512,
            1, 1, 1, 2048, 1, 1, 1, 2048, 1, 1, 1,
          ])
            masks.push(key, 0, 0, 0, 0, 0, 0);
        } else
          for (const [mask, duration] of clip)
            masks.push(...Array(duration).fill(mask));
      }
      const frames = full ? masks.length + 150 : 480;
      if (full && !route && !bike && name === "neon") {
        masks[495] |= 8;
        masks[822] |= 8;
      }
      if (full && name === "starbreaker") masks[518] |= 8;
      if (name === "starbreaker") masks[238] |= 8;
      // Sprint back to the coupe to fit the getaway in the short clip.
      if (!full && !route && !bike && name === "neon") {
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
      if (name === "court" || (name === "moth" && !silk)) input[0].buttons = ["south"];
      if (silk) input.unshift({ frame: 43, buttons: ["west"], hold: 1 });
      if (name === "reef" || name === "circuit")
        input.unshift({ frame: 51, buttons: ["south"], hold: 2 });
      if (name === "circuit" && !mantis)
        input.unshift({ frame: 41, buttons: ["right", "up"], hold: 1 });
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
        hydro: [675, 200, 570],
        neon: [570, 256, 644],
        wildwood: [600, 196, 720],
        crystal: [618, 112, 684],
        starbreaker: [600, 272, 720],
        ironworks: [160, 360, 720],
        brine: [1100, 145, 720],
        sunskip: [610, 152, 720],
        moth: [635, 156, 650],
        circuit: [718, 198, 484],
        reef: [627, 232, 666],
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
      if (name === "reef") {
        await play("right");
        await shot("pearl-title");
        await play(null, 1);
      }
      if (name === "circuit") {
        await play("right");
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
          [null, 29],
          ["east", 6],
          ["right", 14],
          ["south", 13],
          ["left", 86],
          [null, 65],
        ],
        reef: [
          ["right", 55],
          ["down", 44],
          ["south", 11],
          ["right", 38],
          ["east", 14],
          [null, 68],
          ["right", 60],
          ["up", 54],
          ["left", 32],
          ["south", 12],
          ["down", 18],
        ],
        court: [
          [null, 65],
          [null, 26],
          ["south", 18],
          ["right", 49],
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
        moth: gardens ? [86,139,243,334,529,719,992,1076,1245,1452,1628,1751,2027,2250,2372,2664,2742,2907,3050,3103] : [27,83,115,137,165,207,302,445,535,652,770,978,1130,1470,1630,1980,2290,2450,2730,2980],
        court: [65,87,110,121,128,132,145,186,258,371,535,677,990,1256,1532,1862,2129,2402,2584],
        reef: [50,111,132,149,176,240,362,432,620,689,711,907,1163,1212,1394,1550,1664,1708,1755,1798],
        circuit: [85,132,203,218,252,384,451,525,669,812,979,1030,1145,1260,1310,1355,1422,1500,1601,1648],
        sunskip: [52, 86, 99, 163, 214, 345, 351, 513, 604, 829, 898, 978, 1120, 1290, 1390, 1470, 1800],
        brine: [
          14, 250, 414, 494, 598, 703, 736, 941, 1150, 1286, 1320, 1370, 1730,
          1863, 1910, 1970, 2120, 2320, 2387, 2450, 2540, 3020, 3400, 3510,
          3650, 3780, 3950, 4210, 4520, 4810,
        ],
        hydro: [30, 62, 85, 107, 145, 260, 407, 467, 620, 802, 840, 1370, 1718, 1780],
        neon:
          job === "rider" ? [30,41,68,90,116,145,185]
            : job === "smash" ? [320,325,332,350,830,836,1300]
            : job === "pier" ? [40,65,76,84,97,118,140]
            : route === "glass" ? [8,32,52,75,93,105,115,120,121,124,128,134,160,190,210,330,469,790,1150]
            : route === "gallery" ? [160,222,278,322,369,395,445,510,540,563,590,605,622,676,721,838,918,945,989,1110,1190,1240]
            : route === "press"
            ? [8, 34, 70, 96, 109, 140, 248, 415, 445, 567, 795, 1032, 1060]
            : route === "city"
            ? [1340, 1380, 1480, 1510, 1540, 1595, 1620, 1660, 1710, 1740,
               1770, 1820, 1870, 1940, 2029, 2110, 2190, 2400, 2660, 3030]
            : route === "yard"
            ? [1, 95, 127, 261, 547, 890, 1130, 1200, 1240, 1265, 1300, 1324]
            : route === "tour"
            ? [1, 18, 40, 64, 100, 161, 250, 810, 1290]
            : route === "wire"
            ? [10, 46, 185, 317, 440, 630, 687, 860, 1260]
            : route === "fence"
              ? [42, 142, 270, 330, 440, 539, 773, 860, 890, 937, 1020]
              : bike
                ? [
                    3, 16, 35, 51, 83, 92, 95, 104, 118, 144, 160, 183, 194,
                    201, 222, 275, 284, 304, 354, 400, 442, 511, 537, 685, 920,
                  ]
                : [
                    12, 32, 49, 58, 65, 96, 151, 173, 256, 457, 528, 625, 788, 991,
                    1200, 1470,
                  ],
        wildwood: route === "bloom" ? [820,850,878,902,935,977,1003,1062,1125,1160,1196,1220,1260] : route === "canopy" ? [391, 596, 611, 659, 712, 765, 783, 806, 820, 836, 845, 874, 920, 1200, 1630, 2140] : [
          10, 118, 209, 324, 354, 391, 620, 735, 828, 984, 1150, 1390, 1420, 1610, 1720, 1780,
          1850, 1897, 1960, 2055, 2100, 2150, 2220,
        ],
        crystal: [
          17, 79, 128, 193, 289, 350, 420, 453, 603, 638, 700, 740, 768, 780, 879, 980,
          1050, 1160, 1370, 1390, 1408, 1450, 1540, 1610, 1645,
        ],
        starbreaker: [
          20, 45, 62, 104, 212, 247, 317, 486, 653, 742, 851, 918, 963, 1030,
          1098, 1122, 1146, 1152, 1184, 1205, 1227, 1232, 1255, 1276, 1299,
          1365, 1517, 1524, 1566, 1748, 1766, 1770, 1782, 1794, 1801,
          1820, 1848, 1867, 1877, 1950, 1980, 2016, 2050, 2074, 2128,
        ],
        ironworks: crane ? [14, 31, 49, 67, 84, 98, 107, 423, 453, 490, 514, 525, 903, 927, 945, 980, 1430, 1875]
          : [62, 82, 355, 372, 832, 925, 1330, 1353, 1373, 1855],
      };
      let first = 0;
      for (const last of [
        ...(process.env.CW_TICKS
          ? process.env.CW_TICKS.split(",").map(Number)
          : samples[name]
        ).filter((t) => t < masks.length),
        masks.length + 36,
      ]) {
        await replay(first, last);
        await shot(last > masks.length ? "result" : "tick-" + last);
        console.log(name, last);
        first = last;
      }
      if (impact || route === "yard" || route === "press") continue; // Side jobs leave the city open.
      await call("input", { op: "press", button: "south", frames: 3 });
      await shot("retry");
      if (mantis || tide || silk || singles) {
        await call("input", {op:"press",button:"start",frames:2});
        await shot("pause");
      }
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
