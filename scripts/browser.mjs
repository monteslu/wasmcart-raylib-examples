import { readFileSync } from "node:fs";
import { resolve } from "node:path";
import { createServer } from "node:http";
const sdk = resolve(process.env.SDK || "../wasmcart-raylib");
const { chromium } = await import(sdk + "/node_modules/playwright/index.mjs");
const server = createServer((req, res) => {
  if (req.url === "/") {
    res.setHeader("Content-Type", "text/html");
    return res.end(
      '<script type="importmap">{"imports":{"fflate":"/node_modules/fflate/esm/browser.js"}}</script>',
    );
  }
  const path = new URL(req.url, "http://localhost").pathname;
  if (!/^\/(dist|node_modules)\/[\w./-]+$/.test(path) || path.includes(".."))
    return res.writeHead(404).end();
  try {
    const bytes = readFileSync((path.startsWith("/dist/") ? "." : sdk) + path);
    res.setHeader(
      "Content-Type",
      path.endsWith(".wasc") ? "application/octet-stream" : "text/javascript",
    );
    res.end(bytes);
  } catch {
    res.writeHead(404).end();
  }
});
await new Promise((done) => server.listen(0, "127.0.0.1", done));
let browser;
try {
  browser = await chromium.launch({ args: ["--enable-unsafe-swiftshader"] });
  for (const name of [
    "hydro",
    "neon",
    "wildwood",
    "crystal",
    "starbreaker",
    "ironworks",
    "race",
    "circuit",
    "reef",
    "doubles",
    "brine",
    "court",
    "moth",
    "sunskip",
    "road",
    "rink",
    "rainbow",
    "keyout",
  ]) {
    const page = await browser.newPage();
    const errors = [];
    page.on("console", (m) => {
      if (
        /compile FAILED|failed to compile|INVALID_OPERATION|failed to link/i.test(
          m.text(),
        )
      )
        errors.push(m.text());
    });
    await page.goto("http://127.0.0.1:" + server.address().port + "/");
    await page.evaluate(async (name) => {
      const { CartHostWeb } = await import("/node_modules/wasmcart/web.js");
      const h = new CartHostWeb();
      const canvas = document.createElement("canvas");
      const [w, t] = {
        road: [640, 480],
        rainbow: [800, 450],
        rink: [1280, 720],
        keyout: [490, 500],
      }[name] || [1920, 1080];
      canvas.width = w;
      canvas.height = t;
      const gl = canvas.getContext("webgl2", {
        alpha: false,
        antialias: false,
        stencil: true,
      });
      if (!gl) throw Error("WebGL2 unavailable");
      const cart = { race: "sunskip", doubles: "court" }[name] || name;
      await h.load("/dist/" + cart + ".wasc", { glBackend: gl });
      h.setFixedStep(1000 / 60);
      let sound = false;
      for (let i = 0; i < 50; i++) {
        const multi = ["race", "circuit", "reef", "doubles"].includes(name);
        const { audio } = h.runFrame(
          multi
            ? Array.from({ length: 4 }, (_, k) => ({
                connected: true,
                buttons:
                  i === 3 && !k && cart !== name
                    ? 2048
                    : i === 6
                      ? 1
                      : i === 20 && !k
                        ? 64
                        : i > 25
                          ? 2048
                          : 0,
              }))
            : [{ connected: true, buttons: i === 6 || i === 20 ? 1 : 0 }],
        );
        sound ||= audio.some((x) => Math.abs(x) > 0.0001);
      }
      const frame = new Uint8Array(w * t * 4);
      const read = () =>
        gl.readPixels(0, 0, w, t, gl.RGBA, gl.UNSIGNED_BYTE, frame);
      if (!h.withRenderedFrame?.(read)) read();
      if (gl.getError() || new Set(frame).size < 5 || !sound)
        throw Error("Bad GL or silent cart " + name);
    }, name);
    if (errors.length) throw Error(name + " " + errors.join(" "));
    await page.close();
    console.log("Chromium OK", name);
  }
} finally {
  await browser?.close();
  server.close();
}
