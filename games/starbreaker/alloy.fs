#version 300 es
precision highp float;
in vec3 curved;
vec3 surfaceNormal(vec3 p) {
    vec3 face = normalize(cross(dFdx(p), dFdy(p)));
    if(dot(curved,curved)<.01) return face;
    vec3 unit = normalize(curved);
    return dot(unit,face)<0. ? -unit : unit;
}
in vec3 pos;
in vec4 tint;
uniform vec3 eye;
out vec4 finalColor;
uniform vec4 pulse;
uniform float cabin;
uniform vec4 skyline[12];
uniform vec3 flare;
uniform vec3 flier;
const vec3 solar = vec3(.392, .269, -.879);
// Project the inner ring's side walls and rooftops along the key light.
float sunlit(vec3 p) {
    float cover = 0.;
    for (int j = 0; j < 12; j++) {
        vec4 b = skyline[j];
        vec2 d = (b.xy - p.xz) / solar.xz;
        vec2 w = b.w / abs(solar.xz);
        float a = max(.03, max(d.x - w.x, d.y - w.y));
        float z = min((b.z - p.y) / solar.y, min(d.x + w.x, d.y + w.y));
        cover = max(cover, smoothstep(.0, 1.1 + .028 * a, z - a));
    }
    vec2 q = p.xz - flier.xz - solar.xz * ((p.y - flier.y) / solar.y);
    float wing = 1. - smoothstep(.05, 1., length(q * vec2(.36, .76)));
    return (1. - cover) * (1. - wing * step(p.y, flier.y - .62));
}
float hash(vec2 q) {
    vec3 a = fract(q.xyx * vec3(.1031, .103, .0973));
    a += dot(a, a.yzx + 33.33);
    return fract((a.x + a.y) * a.z);
}
float noise(vec2 p) {
    vec2 i = floor(p), f = fract(p);
    f = f * f * (3. - 2. * f);
    return mix(mix(hash(i), hash(i + vec2(1, 0)), f.x),
               mix(hash(i + vec2(0, 1)), hash(i + 1.), f.x), f.y);
}
vec3 city(vec3 n, vec3 sky, float rim, float glint) {
    vec2 uv = vec2(abs(n.x) > .5 ? pos.z : pos.x, pos.y);
    if (abs(n.y) > .5)
        uv = pos.xz;
    float id = tint.r * 127.;
    float model = round(tint.g * 8.5);
    vec2 grid = uv * vec2(.42 + .28 * fract(id), .57 + .33 * fract(id * 1.43));
    vec2 tile = floor(grid), f = abs(fract(grid) - .5);
    float block = hash(floor(grid / vec2(4, 6)) + id);
    float power = hash(tile + id);
    vec3 win = mix(vec3(.21, .83, 1.), vec3(1.26, .59, .18), smoothstep(.46, .64, block));
    vec3 wall = mix(vec3(.017, .024, .051), vec3(.09, .112, .163), block);
    vec2 cut = fract(grid);
    float glass =
        (1. - smoothstep(.36, .45, f.x)) * (1. - smoothstep(.21, .27 + fract(id) * .18, f.y));
    if (model == 2.)
        glass = 1. - smoothstep(.33, .38, length(f * vec2(.89, 1.23)));
    if (model == 4.)
        glass = 1. - smoothstep(.21, .25, f.y);
    if (model == 3.)
        glass *= .45 + .55 * step(.21, fract(grid.x * 2.));
    float frame = step(.476, max(f.x, f.y));
    float room = hash(floor(grid * vec2(.42, 1.)) + id);
    vec3 ref = reflect(normalize(pos - eye), n);
    float slope = ref.y + .005 * power;
    float bearing = atan(ref.x, ref.z);
    float edge = noise(vec2(floor(bearing * 14.), 2.1));
    float tower = 1. - smoothstep(.0, .013, slope - edge * .59 + .13);
    vec3 mirror = mix(sky * vec3(.49, .52, .65), vec3(.08, .105, .16) * edge, tower);
    mirror += vec3(.38, .16, .071) * exp(-abs(slope - .17) * 7.) * (1. - tower);
    mirror +=
        vec3(.26, .38, .61) * tower * step(.971, hash(floor(vec2(bearing * 95., slope * 80.))));
    float office = step(.74, room) * (.31 + .56 * power) * (.4 + .6 * cut.y);
    office += step(.928, power) * (.38 + .58 * cut.y);
    office *= .62 + .38 * step(.36, cut.x);
    wall += glass * (mirror + win * office);
    wall += vec3(.11, .15, .19) * frame;
    vec2 lines = fract(grid * vec2(.22, .14));
    float seam = step(.956, max(lines.x, lines.y));
    if (model == 1. || model == 3.)
        wall *= 1. - seam * .68;
    wall += vec3(.46, .19, .036) * exp(-abs(pos.y - 15.) * .14) * .26;
    wall *= .73 + .31 * max(n.x, 0.) - .16 * n.z;
    wall += vec3(.12, .24, .32) * rim + vec3(.87, .48, .32) * pow(glint, 23.);
    if (abs(n.y) > .5) {
        wall = vec3(.089, .14, .19) * (.56 + power * .25) + vec3(.065) * frame;
        wall *= 1. - .61 * seam;
        wall += .26 * sky * noise(uv * 3.7);
        wall += vec3(.14, .47, .51) * smoothstep(.977, .989, max(lines.x, lines.y));
        wall += .29 * vec3(.72, .25, .08) * step(.973, power);
    }
    return wall;
}
vec3 floorCity(vec2 p) {
    vec2 cells = p * .046;
    cells.x += .62 * noise(vec2(cells.y * .71, 87.));
    cells.y += .24 * noise(vec2(cells.x * .31, 61.));
    vec2 block = floor(cells), f = fract(cells);
    vec2 road = min(f, 1. - f);
    float id = hash(block);
    vec3 col = vec3(.04, .073, .117) * (.42 + id);
    float grid = min(road.x, road.y);
    if (grid < .156) {
        col *= .32;
        col += vec3(.04, .52, .83) * exp(-abs(grid - .14) * 255.) * .72;
        float axis = road.x < road.y ? p.y : p.x;
        float car = fract(axis * .023 + pulse.x * .37 * sign(id - .5) + id * 8.);
        col += vec3(1., .35, .12) * exp(-abs(grid - .073) * 145.) * smoothstep(.71, .99, car);
    } else {
        vec2 tile = floor(p * .46);
        vec2 seam = abs(fract(p * .46) - .5);
        col += .155 * vec3(.38, .58, .82) * hash(tile);
        col += .117 * vec3(.31, .46, .71) * step(.46, max(seam.x, seam.y));
        col += .39 * vec3(.42, .76, .84) * step(.859, hash(floor(tile * .47))) *
               step(.43, min(.5, seam.x));
        col += .28 * vec3(.74, .51, .34) * step(.93, hash(tile)) * step(.45, seam.y);
    }
    // The basin has a single radial launch cradle, two inset rails and
    // sections of standing lamps along its outer apron.
    float radius = length(p);
    if (radius < 39.) {
        float bearing = atan(p.y, p.x);
        vec2 strip = vec2(bearing * 4.775, radius * .34);
        float grate = hash(floor(strip));
        float seam = max(abs(fract(strip.x) - .5), abs(fract(strip.y) - .5));
        vec3 deck = vec3(.051, .095, .151) * (.64 + grate * .48);
        deck *= 1. - .43 * step(.468, seam);
        vec3 amber = vec3(1., .51, .13);
        vec3 blue = vec3(.13, .74, .93);
        deck += blue * .48 * exp(-abs(radius - 34.) * 3.) * step(.58, grate);
        deck += amber * .48 * exp(-abs(radius - 25.) * 2.) * step(.31, fract(strip.x * .36));
        deck += amber * .43 * exp(-abs(radius - 14.8) * 10.);
        if (radius < 13.) {
            deck *= .38 + .43 * noise(p * .34);
            deck += blue * exp(-abs(radius - 11.7) * 5.) * .78;
            deck += blue * .3 * exp(-abs(radius - 10.8) * 3.);
            float guide = max(abs(p.x) - 5., abs(p.y - .4 * abs(p.x)) - .46);
            deck += amber * .8 * (1. - smoothstep(.0, .14, guide));
        }
        if (abs(p.x) < 7. && p.y > 12.) {
            deck *= .46;
            deck += amber * .71 * exp(-abs(abs(p.x) - 6.2) * 7.);
            deck += blue * exp(-abs(abs(p.x) - 3.65) * 5.) *
                    (.32 + .53 * pow(max(.0, sin(p.y * .43 + 2. * pulse.x)), 3.));
        }
        col = mix(deck, col, smoothstep(35., 39., radius));
    }
    col *= 1. - .67 * exp(-abs(radius - 39.) * 1.33);
    col += vec3(.91, .29, .08) * .27 * exp(-abs(radius - 37.9) * 1.2);
    return col;
}
void main() {
    if (tint.a > .8 && tint.a < .99) {
        finalColor =
            vec4(mix(tint.rgb, vec3(.15, .23, .38), smoothstep(90., 360., length(eye - pos))), 1.);
        return;
    }
    vec3 n = surfaceNormal(pos);
    vec3 v = normalize(eye - pos), r = reflect(-v, n);
    vec3 sun = solar;
    float rim = pow(max(0., 1. - abs(dot(v, n))), 3.);
    float glint = max(dot(r, sun), 0.);
    vec3 sky = mix(vec3(.05, .038, .13), vec3(.23, .44, .69), smoothstep(-.1, .06, r.y));
    float dist = length(pos - eye);
    float haze = 1. - exp(-dist * .0053);
    float direct = max(0., dot(-v, sun));
    vec3 mist = vec3(.072, .136, .235) + vec3(.28, .168, .089) * pow(direct, 4.);
    if (cabin > .5) {
        vec2 grain = pos.xy * vec2(624., 2139.);
        float scratch = .5 * noise(grain) + .5 * hash(floor(grain * .91));
        float glow = pulse.y * .35 + pulse.w * .28;
        vec3 panel = tint.rgb * (vec3(.38, .53, .74) + .41 * n.y + .33 * scratch);
        float edge = pow(max(.0, dot(r, normalize(vec3(-.73, .52, .45)))), 13.);
        panel += vec3(.99, .42, .16) * edge * (.34 + .54 * scratch);
        panel += vec3(.27, .13, .054) * pow(max(0., dot(n, normalize(vec3(.73, .41, .12)))), 6.);
        panel += vec3(.16, .29, .39) * exp(-abs(r.y + .34) * 9.) * (.25 + .58 * scratch);
        panel += vec3(.43, .53, .72) * pow(max(dot(r, sun), 0.), 17.);
        panel += vec3(.29, .65, .84) * exp(-abs(r.y - .24) * 26.) * .44;
        panel += vec3(.64, .215, .069) * exp(-abs(r.x - .61) * 11.) * .65;
        panel += vec3(.23, .33, .41) * rim + glow * vec3(.02, .45, .87) * max(0., n.z);
        panel += vec3(.81, .09, .03) * pulse.z * pulse.z;
        finalColor = vec4(panel, 1.);
        return;
    }
    float light = dist < 212. ? sunlit(pos + n * .2) : .65;
    float spread = 0.;
    // Integrate through moving ribbons of condensation in the launch lanes.
    for (int i = 0; i < 4; i++) {
        vec3 w = eye - v * (float(i) + .47) * min(dist, 175.) * .25;
        vec2 q = (w.xz - w.y * sun.xz / sun.y) * vec2(.037, .022);
        spread +=
            smoothstep(.21, .88, noise(q + vec2(.019 * pulse.x, 1.))) * exp(-abs(w.y - 30.) * .024);
    }
    mist += vec3(.71, .37, .126) * spread * .23 * (.24 + pow(direct, 5.));
    mist += vec3(.19, .39, .43) * exp(-abs(pos.y - 7.) * .069) * .55;
    mist += vec3(.78, .42, .18) * pow(direct, 36.) * .82;
    float fire = exp(-length(pos - flare) * .093);
    vec3 bounce = vec3(1., .32, .08) * fire * .88;
    if (tint.a < .52) {
        vec3 structures = tint.a < .35 ? floorCity(pos.xz) : city(n, sky, rim, glint);
        structures *= mix(vec3(.48, .65, .84), vec3(1.04, .99, .95), light);
        structures += vec3(.54, .28, .104) * light * max(.0, dot(n, sun)) * .3 + bounce;
        finalColor = vec4(mix(structures, mist, haze), 1.);
        return;
    }
    vec3 base =
        tint.rgb * (vec3(.36, .44, .59) + vec3(1.53, .93, .53) * light * max(dot(n, sun), 0.));
    vec3 lit = base + sky * (.19 + .49 * rim) +
               light * vec3(1., .67, .39) * (pow(glint, 24.) + .28 * pow(glint, 4.) + .58 * rim);
    if (tint.a > .58 && tint.a < .8) {
        bool shield = tint.a > .75;
        vec3 q = pos + vec3(.43, .71, .91) * pulse.x * 3.8;
        float f = noise(q.xy * 1.8 + q.z) + .57 * noise(q.yz * 4.2);
        float edge = pow(max(0., 1. - abs(dot(v, n))), .9);
        float alpha =
            shield ? .058 + .7 * rim + .23 * smoothstep(.91, 1.14, f)
                   : (tint.a - .59) * 7. * (.12 + .9 * edge + smoothstep(.78, 1.44, f) * .62);
        vec3 c = shield ? tint.rgb * (.65 + f) + vec3(rim)
                        : mix(vec3(.28, .026, .043), vec3(1.56, .37, .043),
                              smoothstep(.46, .89, f + .3 * edge)) +
                              vec3(.52, .67, .42) * pow(edge, 2.);
        finalColor = vec4(c, clamp(alpha, 0., 1.));
        return;
    }
    lit += vec3(.17, .29, .51) * exp(-abs(r.y - .32) * 17.) + bounce;
    lit += vec3(.43, .21, .081) * exp(-abs(r.y + .09) * 27.) * light;
    lit += vec3(.028, .19, .31) * pulse.w * exp(-dist * .085);
    lit *= .965 + .07 * hash(floor((pos.xy + pos.z) * 65.));

    finalColor = vec4(mix(lit, mist, haze * .84), 1.);
}
