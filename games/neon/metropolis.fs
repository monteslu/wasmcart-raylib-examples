#version 300 es
precision highp float;
in vec4 tint;
in vec3 pos;
uniform vec3 eye;
uniform vec4 drift, runner; // closest two cars plus courier, impact and slipstream
uniform vec4 run;           // travel, time, car location, turbo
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
vec3 sky(vec3 dir) {
    vec2 p = dir.xy;
    float haze = fbm(p * vec2(7, 21) + run.y * .01);
    float d = distance(p, vec2(-.061 + .11 * sin(run.x * .008), .202));
    float sector = .5 - .5 * cos(.009 * run.x);
    vec3 col =
        mix(vec3(.79, .12, .34), vec3(.034, .028, .13), smoothstep(.01, .37, p.y + .14 * haze));
    col = mix(col, col.bgr, .65 * sector);
    col += .37 * vec3(.68, .17, .98) * haze;
    col += vec3(1., .4, .17) * (.095 / (d + .023) + .28 * exp(-20. * d));
    col = mix(col, vec3(1., .9, .66), 1. - smoothstep(.088, .089, d));
    col += .4 * step(.996, hash(floor(p * 390.)));
    for (int j = 0; j < 3; j++) {
        float i = float(j), u = p.x * (64. - i * 13.) + .03 * i + run.x * .00027;
        float h = .172 * hash(vec2(floor(u), i)) + .035 - .038 * i;
        if (p.y < h * (1. - .34 * sector)) {
            col = mix(vec3(.38, .104, .34), vec3(.046, .045, .23), i * .48);
            float lit = hash(floor(vec2(u * 6., p.y * 240.)));
            col += .5 * step(.83, lit) * signColor(u * 10.);
        }
    }
    return col;
}
vec3 reflection(vec2 delta, vec3 brake) {
    float bulb = abs(abs(delta.x) - .73);
    float tail = exp(-3.9 * bulb - .56 * abs(delta.y - 3.3));
    float light = exp(-2.24 * bulb - .41 * abs(delta.y + 3.7));
    float shadow = exp(-1.31 * delta.x * delta.x - .32 * delta.y * delta.y);
    return brake * 1.95 * tail + vec3(.39, .77, .98) * light - .19 * shadow;
}
vec3 asphalt(vec3 p, vec3 view) {
    vec2 uv = p.xz;
    vec2 q = uv;
    q.y -= run.x;
    float pool = smoothstep(.27, .81, fbm(q * .58));
    float grain = noise(q * vec2(17, 42)) - .5;
    float shine = pow(1. - view.y, 3.);
    vec3 col = vec3(.036, .038, .091) + .039 * grain;
    // The reflected street glows break up in shallow rainwater.
    float x = p.x + (grain + .42 * (noise(q * vec2(3, 21)) - .5)) * (.34 + .52 * pool);
    float behind = eye.z - p.z;
    vec3 reflected = signColor(q.y);
    col += vec3(.27, .12, .45) * shine;
    for (int i = -1; i <= 1; i += 2) {
        float s = float(i);
        vec3 side = signColor(q.y + 39. * s);
        float street = abs(x - eye.x - (s * 7.45 - eye.x) * .34);
        float edge = abs(x - s * 7.46);
        float lamp = pow(max(0., cos(.30 * (q.y - behind * 1.98))), 4.);
        col += side * (.048 + .21 * pool) * exp(-edge * .72);
        col += mix(side, vec3(1), .17) * (.11 + .43 * lamp) * exp(-street * .86);
        float red = abs(x - run.z - s * .78);
        col += mix(pink, ice, run.w) * exp(-red * 3.6 - abs(p.z - 2.12) * .51) * 1.52;
        float glass = exp(-pow(abs(x - run.z - s * .8) * .54, 2.));
        col += ice * .66 * glass * smoothstep(1.7, 5., -p.z) * (1. - smoothstep(3., 21., -p.z));
    }
    // Rain distorts reflections independently from the lane markings.
    vec2 reflectedUV = vec2(x, uv.y + grain * 1.86 + .44 * pool);
    col += reflection(reflectedUV - drift.xy, pink);
    col += reflection(reflectedUV - drift.zw, pink);
    col += reflection(reflectedUV - runner.xy, amber);
    float wheel = abs(abs(x - run.z) - 1.);
    col += mix(pink, ice, run.w) * (.28 + .68 * run.w) * exp(-3.8 * wheel - .33 * abs(uv.y - 3.4));
    col += runner.z * amber * exp(-.24 * abs(x - run.z) - .23 * abs(p.z + 3.));
    float wake = abs(abs(x - run.z) - (1.22 + .035 * uv.y));
    col += runner.w * ice * exp(-9. * wake - .19 * abs(p.z + 5.));
    col *= .67 + .45 * pool + .52 * grain + shine * .51;
    col *= 1. - .88 * exp(-.69 * pow(abs(x - run.z), 2.) - .27 * p.z * p.z);
    float lane = abs(fract(p.x / 3.5 + .5) - .5);
    float paint = 1. - smoothstep(.012, .023 + fwidth(lane), lane);
    if (abs(p.x) > 6.9 || fract(q.y * .11) < .39)
        col = mix(col, vec3(.77, .91, 1.), paint * (.44 + grain * .32));
    if (abs(p.x) > 6.9)
        col += reflected * .27;
    return col;
}
void main() {
    vec3 view = normalize(eye - pos);
    vec3 n = normalize(cross(dFdx(pos), dFdy(pos)));
    float depth = length(pos - eye);
    float fog = 1. - exp(-depth * .009);
    vec3 c = tint.rgb;
    if (c.b > .999 && c.g < .001 && c.r < .001) {
        finalColor = vec4(sky(-view), 1.);
        return;
    }
    if (c.b > .999 && c.r > .999 && c.g < .001)
        c = asphalt(pos, view);
    else if (abs(pos.x) > 10. && tint.g < .001) {
        float id = c.r * 205.;
        float u = dot(vec2(pos.x, pos.z - run.x), vec2(1));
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
        c += abs(n.x) * .34 * (n.x > 0. ? pink : ice) + edge * vec3(.3, .24, .46);
        c += gloss * .52 + signColor(run.x + ref.x * 51.) * smoothstep(.5, 1., ref.y) * .19;
        float line = abs(fract(ref.y * 6. + .1 * ref.x + .07 * run.x) - .5);
        c += .32 * step(.22, ref.y) * signColor(run.x + 155. * ref.x) * smoothstep(.39, .49, line);
        c += ice * .15 * exp(-abs(pos.y - .19) * 6.);
    } else {
        c *= 1.43;
        if (tint.a > .94)
            c += .48 * pow(tint.rgb, vec3(3.));
    }
    finalColor = vec4(mix(c, vec3(.21, .086, .31), fog * .88), tint.a);
}
