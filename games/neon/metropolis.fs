#version 300 es
precision highp float;
in vec4 tint;
in vec3 pos;
uniform vec3 eye;
uniform vec4 state, police; // direction, heat, skid and nearest lights
uniform vec4 run;           // east, time, south, turbo
out vec4 finalColor;
float hash(vec2 p) {
    vec3 q = fract(p.xyx * vec3(.137, .097, .241));
    q += dot(q, q.yzx + 17.91);
    return fract((q.x + q.z) * q.y);
}
float noise(vec2 p) {
    vec2 f = fract(p), i = floor(p);
    f = f * f * (3. - 2. * f);
    return mix(mix(hash(i), hash(i + vec2(1, 0)), f.x),
               mix(hash(i + vec2(0, 1)), hash(i + 1.), f.x), f.y);
}
float fbm(vec2 p) {
    mat2 m = mat2(1.12, 1.61, -1.61, 1.12);
    return .54 * noise(p) + .28 * noise(m * p) + .13 * noise(m * m * p) +
           .05 * noise(m * m * m * p);
}
const vec3 pink = vec3(1., .046, .365), ice = vec3(.017, .73, 1.), amber = vec3(1., .62, .19);
vec3 signColor(float f) { return mix(ice, pink, .5 + .5 * sin(f * .059 + 2.4 * sin(f * .019))); }
const vec3 sun = vec3(.401, .185, -.897);
float night() { return 1. - smoothstep(-105., 185., run.x); }
vec3 vapor(vec3 col, vec3 world, vec3 view, float dist) {
    float district = night();
    float haze = 1. - exp(-dist * (.0054 + .005 * district));
    float ground = exp(-abs(world.y - 2.) * .12);
    vec2 track = world.xz * .068 + run.y * .19;
    float drift = pow(noise(track), 2.) * ground;
    vec3 west = vec3(.064, .16, .233);
    vec3 east = vec3(.55, .18, .39);
    vec3 smog = mix(east, west, district) + .26 * pow(max(0., dot(-view, sun)), 8.);
    return mix(col, smog, clamp(haze * (.77 + .33 * ground + .39 * drift), 0., .94));
}
vec3 sky(vec3 dir) {
    float d = length(dir - sun);
    float sector = smoothstep(-150., 170., run.x);
    vec2 coord = dir.xz / (.21 + max(.0, dir.y)) * vec2(1.36, 1.94);
    float cloud = fbm(coord + vec2(run.y * .023, 0.));
    float wisps = fbm(coord * 3. + cloud * 2.);
    float dust = smoothstep(.36, .7, cloud + .16 * wisps - .058);
    vec3 col =
        mix(vec3(1., .24, .38), vec3(.06, .02, .29), smoothstep(.0, .46, dir.y + .12 * cloud));
    col = mix(col, vec3(.19, .064, .36), .48 * (1. - sector));
    col += vec3(1., .36, .10) * exp(-d * 3.7);
    col = mix(col, vec3(.8, .20, .58) + vec3(1., .67, .12) * exp(-d * 2.7), dust * .54);
    col += .28 * step(.996, hash(floor(dir.xy * 413.))) * smoothstep(.14, .32, dir.y);
    col = mix(col, vec3(1., .91, .61), 1. - smoothstep(.083, .085, d));
    float horizon = fbm(vec2(6. * dir.x + dir.z * 3., dir.z * 9.)) * .092 - .015;
    col = mix(vec3(.39, .15, .42), col, smoothstep(horizon, horizon + .003, dir.y));
    float city = smoothstep(.18, .62, cloud + wisps * .14);
    vec3 nightSky = mix(vec3(.06, .17, .22), vec3(.03, .045, .103), smoothstep(0., .48, dir.y));
    nightSky += city * vec3(.083, .09, .123);
    nightSky += vec3(.18, .05, .025) * exp(-abs(dir.y) * 9.);
    return mix(col, nightSky, night() * .93);
}
vec3 sea(vec3 p, vec3 view) {
    vec2 q = p.xz;
    float wave = fbm(q * vec2(.45, 1.95) + vec2(run.y * .85, run.y * .81));
    float roll = noise(q * 2.6 + run.y);
    vec3 n = normalize(vec3(.22 * (wave - .5), 1., .26 * (roll - .5)));
    vec3 ref = reflect(-view, n);
    float sunfall = length(ref - sun);
    float fres = pow(1. - max(0., view.y), 3.);
    vec3 water = mix(vec3(.027, .21, .31), vec3(.28, .067, .41), fres);
    water += vec3(.71, .16, .32) * wave;
    water += vec3(1.6, .87, .27) * exp(-sunfall * 11.);
    water += vec3(.066, .75, .87) * exp(-abs(max(abs(q.x), abs(q.y)) - 205.) * .34) * wave;
    water = mix(water, water * vec3(.34, .69, .73), night());
    float ripple = fbm(q * vec2(.78, 7.) + .56 * run.y);
    float reflection = abs(q.y - (-11. + (q.x - 244.) * 1.7) + 4. * (roll - .5));
    water += vec3(.83, .31, .18) * smoothstep(.58, .8, ripple) * exp(-reflection * .052);
    return vapor(water, p, view, length(eye - p) * .46);
}
// Intersect the reflected ray with the two nearest facade planes. Sample
// strip lights, window rows and covered shop fronts at the reflected height.
vec3 storeLights(vec2 q, vec3 view, float grain, float pool) {
    vec2 lane = mod(q + 32., 64.) - 32.;
    vec2 dir = -view.xz;
    vec2 hit = (sign(dir) * 12. - lane) / (dir + .0001);
    float range = max(.1, min(hit.x, hit.y));
    vec2 contact = q + dir * range;
    float al = hit.x < hit.y ? contact.y : contact.x;
    float end = abs(mod(al + 32., 64.) - 32.);
    float gate = smoothstep(9., 14.3, end) *
                 (1. - smoothstep(194., 196., max(abs(contact.x), abs(contact.y))));
    float h = range * view.y + (grain + pool * .26) * (.55 + .069 * range);
    vec2 uv = vec2(al, h);
    vec2 cell = floor(uv * vec2(.4, .62));
    vec2 pane = fract(uv * vec2(.4, .62));
    float lit = hash(cell);
    vec3 strip = signColor(floor(al * .081) * 26.);
    vec3 glass = mix(vec3(.18, .56, .79), amber, hash(cell.yx + vec2(2.91, 58.4)));
    vec3 tower = glass * step(.43, lit) * lit * step(.21, pane.x) * step(.36, pane.y);
    vec3 light = mix(strip, glass, .3) * (.11 + .64 * lit) * step(.08, pane.x);
    light = mix(light, tower * .61, smoothstep(3., 4., h));
    light += strip * exp(-abs(h - 4.3) * 3.);
    return gate * light * (.28 + .81 * pool) * (.4 + .6 * max(0., 1. - h * .043));
}
vec3 asphalt(vec3 p, vec3 view) {
    vec2 q = p.xz;
    float pool = smoothstep(.27, .81, fbm(q * .58));
    float grain = noise(q * vec2(17, 42)) - .5;
    vec2 delta = q - run.xz;
    vec2 uv = mat2(state.y, -state.x, state.x, state.y) * delta;
    float shine = pow(1. - abs(view.y), 3.);
    vec3 col = vec3(.05, .032, .094) + .039 * grain;
    float distortion = (grain + .42 * (noise(q * vec2(3, 21)) - .5)) * (.34 + .52 * pool);
    float x = uv.x + distortion;
    vec2 lane = mod(q + 32., 64.) - 32.;
    float across = abs(lane.x) < abs(lane.y) ? lane.x : lane.y;
    float along = abs(lane.x) < abs(lane.y) ? q.y : q.x;
    float alongJunction = max(abs(lane.x), abs(lane.y));
    vec3 reflected = signColor(along + 12. * floor((q.x + q.y) / 61.));
    col += mix(vec3(.19, .065, .24), vec3(.03, .08, .115), night()) * shine;
    col += storeLights(q + distortion * .7, view, grain, pool) * .83;
    for (int i = -1; i <= 1; i += 2) {
        float s = float(i);
        vec3 side = signColor(along + s * 47.);
        float street = abs(across + distortion - s * 4.9);
        float edge = abs(across + distortion - s * 10.);
        float lamp = pow(max(0., cos(.19 * along + .08 * across)), 4.);
        col += side * (.12 + .28 * pool) * exp(-edge * .72);
        col += mix(side, vec3(1.), .17) * (.08 + .48 * lamp) * exp(-street * .67);
        float red = abs(x - s * .78);
        col += mix(pink, ice, run.w) * exp(-red * 3.6 - abs(uv.y - 2.12) * .51) * 1.74;
        float cone = abs(x - s * (.63 - .057 * uv.y));
        float head = exp(-pow(cone * 1.32 / (.45 - .29 * min(0., uv.y)), 2.));
        col += vec3(.46, .69, .81) * head * smoothstep(1.7, 5., -uv.y) *
               (1. - smoothstep(3., 23., -uv.y));
    }
    vec3 siren = mix(ice, pink, step(0., sin(run.y * 23.)));
    col += siren * 1.8 * exp(-.22 * length(q - police.xy));
    col += amber * .58 * exp(-.76 * abs(length(q - police.zw) - 8.));
    col += (1. - night()) * vec3(1., .38, .19) * shine *
           pow(max(0., dot(reflect(-view, vec3(0, 1, 0)), sun)), 38.);
    float roadwear = noise(q * 4.) * .39 + noise(q * 1.05) * .61;
    float cracks = 1. - smoothstep(.007, .018, abs(roadwear - .5));
    float tracks = exp(-pow(abs(abs(abs(across) - 2.35) - .83) * 2.7, 2.));
    col *= .62 + .41 * pool + .45 * grain + shine * .36 - .12 * tracks - .16 * cracks;
    col *= 1. - .25 * smoothstep(8., 12., abs(across));
    col *= 1. - .91 * exp(-.69 * x * x - .25 * uv.y * uv.y);
    float w = max(.055, fwidth(across));
    float stripe = 1. - smoothstep(.052, .052 + w, abs(abs(across) - .18));
    float edge = 1. - smoothstep(.09, .09 + w, abs(abs(across) - 9.35));
    if (alongJunction > 10.5) {
        col = mix(col, vec3(1., .58, .1), stripe * .82);
        col = mix(col, vec3(.87, .89, 1.), edge * .76);
        if (fract(along * .13) < .41)
            col += vec3(.36, .44, .57) * (1. - smoothstep(.053, .053 + w, abs(abs(across) - 4.73)));
    }
    if (alongJunction < 13.6 && alongJunction > 11.2 && abs(across) < 8.8)
        col += .25 * step(.52, fract(across * .98));
    if (abs(across) > 9.42)
        col += reflected * .19;
    return col;
}
void main() {
    vec3 view = normalize(eye - pos);
    vec3 n = normalize(cross(dFdx(pos), dFdy(pos)));
    float depth = length(pos - eye);

    vec3 c = tint.rgb;
    if (c.b > .999 && c.g < .001 && c.r < .001) {
        finalColor = vec4(sky(-view), 1.);
        return;
    }
    if (c.g > .999 && c.r < .001 && c.b < .001) {
        finalColor = vec4(sea(pos, view), 1.);
        return;
    }
    if (c.b > .999 && c.r > .999 && c.g < .001)
        c = asphalt(pos, view);
    else if (abs(tint.b - .368627) < .001 && tint.g < .001) {
        float id = c.r * 205.;
        float u = dot(pos.xz, vec2(1));
        vec2 grid = vec2(u * (.72 + .76 * fract(id)), pos.y * (.45 + .42 * fract(id * .78)));
        vec2 frame = fract(grid * vec2(.24, .12));
        float steel = step(.982, max(frame.x, frame.y));
        vec2 f = fract(grid);
        float dark = step(.24, hash(vec2(floor(grid.y), id)));
        float light = hash(floor(grid) + id);
        vec3 lit = mix(ice, amber, hash(floor(grid / vec2(6, 3)) + id));
        float panel = step(.1, f.x) * step(.39, f.y) * step(f.y, .85);
        c = vec3(.026, .015, .073) + lit * panel * dark * step(.44, light) * light * .8;
        c += vec3(.042, .063, .099) * abs(n.x) + signColor(id) * .23 * exp(-pos.y * .12);
        c += steel * vec3(.096, .075, .15);
        float tower = hash(vec2(id, 2.));
        c += signColor(id) * .56 * step(.91, f.y) * step(.65, tower);
        c += ice * .3 * fract(id) * smoothstep(.35, 1., view.z) * noise(grid * .29);
        if (pos.y < 3.6) {
            c *= .45;
            c += signColor(id * 8.) * (.5 + .3 * noise(grid)) * step(.9, f.x);
        }
    } else if (tint.a > .985) {
        vec3 ref = reflect(-view, n);
        float gloss = pow(max(0., dot(normalize(view + vec3(-.49, .8, -.41)), n)), 34.);
        float edge = pow(1. - abs(dot(n, view)), 3.);
        c *= .42 + .52 * n.y + .19 * abs(n.x);
        c += abs(n.x) * .17 * (n.x > 0. ? pink : ice) + edge * vec3(.29, .24, .41);
        vec2 block = pos.xz + ref.xz * (9. + 9. * ref.y);
        vec2 pane = vec2(dot(block, vec2(.8, .65)), ref.y * 19.);
        float windows = hash(floor(pane));
        float reflection = step(.71, windows) * step(.48, fract(pane.y)) * step(.32, fract(pane.x));
        c += .38 * signColor(block.x + block.y) * reflection * max(0., ref.y);
        c *= .86 + .15 * noise(pos.xz * 9.);
        c += gloss * .52 + signColor(run.x + ref.x * 51.) * smoothstep(.5, 1., ref.y) * .19;
        float line = abs(fract(ref.y * 6. + .1 * ref.x + .07 * run.x) - .5);
        c += .32 * step(.22, ref.y) * signColor(run.x + 155. * ref.x) * smoothstep(.39, .49, line);
        c += vec3(1., .48, .25) * pow(max(0., dot(ref, sun)), 26.);
        c += state.z * .33 * mix(ice, pink, step(0., sin(run.y * 23.))) * abs(n.x);
        c += ice * .15 * exp(-abs(pos.y - .19) * 6.);
    } else {
        c *= 1.43;
        if (tint.a > .94)
            c += .48 * pow(tint.rgb, vec3(3.));
    }
    finalColor = vec4(vapor(c, pos, view, depth), tint.a);
}
