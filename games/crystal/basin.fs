#version 300 es
precision highp float;
in vec3 curved;
vec3 surfaceNormal(vec3 p) {
    vec3 face = normalize(cross(dFdx(p), dFdy(p)));
    if(dot(curved,curved)<.01) return face;
    vec3 unit = normalize(curved);
    return dot(unit,face)<0. ? -unit : unit;
}
in vec3 p;
in vec4 tint;
uniform float t;
uniform vec3 eye;
uniform vec3 beacon;
uniform vec3 lantern;
uniform vec3 sound;
uniform vec4 rays[4];
uniform vec3 lagoon;
out vec4 finalColor;
float hash(vec2 q) {
    vec3 x = fract(vec3(q.xyx) * vec3(.1031, .103, .0973));
    x += dot(x, x.yzx + 33.33);
    return fract((x.x + x.y) * x.z);
}
float noise(vec2 q) {
    vec2 f = fract(q), i = floor(q);
    f *= f * (3. - 2. * f);
    return mix(mix(hash(i), hash(i + vec2(1, 0)), f.x),
               mix(hash(i + vec2(0, 1)), hash(i + 1.), f.x), f.y);
}
float streak(vec2 q) {
    vec2 warp = vec2(noise(q * .45 + t * .55), noise(q * .62 - t * .4));
    return noise(2. * q + warp) + .43 * noise(q * 4. + t + 3. * warp);
}
// Concentrate two crossing currents into moving caustic filaments.
float caustics(vec2 p) {
    vec2 w = p * .69 + vec2(1.17 * t, -.72 * t);
    w += 1.76 * vec2(noise(p * .43 - .26 * t), noise(p * .34 + .34 * t));
    float x = sin(w.x + 1.47 * sin(w.y * .91)) + cos(w.y + sin(w.x * 1.34));
    float y = sin(1.54 * w.y + .69 * cos(w.x * 1.33)) + cos(1.62 * w.x + sin(w.y * .91) - .31 * t);
    return exp(-7.9 * abs(x)) * .72 + exp(-8.3 * abs(y)) * .39;
}
void main() {
    vec3 ray = p - eye;
    float d = length(ray);
    bool iso = eye.y > 20.;
    vec3 v = iso ? vec3(0., -.57735, -.8165) : ray / d, n = surfaceNormal(p);
    if (iso)
        d = length(p.xz - lantern.xz);
    float rim = pow(max(0., 1. - abs(dot(n, v))), 3.);
    float ang = atan(p.x, p.z);
    vec3 ambient =
        mix(vec3(.035, .09, .20), vec3(.22, .07, .30), .5 + .5 * sin(4. * ang + t * .16));
    float charge = beacon.y / 9.;
    ambient += charge * vec3(.12, .045, .017);
    float target = length(p.xz - beacon.xz);
    float flare = 1. / (1. + .25 * target * target);
    if (iso)
        flare *= .38;
    float light = 1. / (1. + .56 * dot(p - lantern, p - lantern));
    if (iso)
        light *= .45;
    vec3 hot = vec3(1., .55, .12);
    vec3 rgb = tint.rgb;
    vec2 q = p.xz;
    // Keep the chase camera clear near cliff faces and dormant spires.
    if (!iso && d < 7.2 && tint.a > .15 && tint.a < .9 && d < 4.7 + hash(gl_FragCoord.xy) * 2.5)
        discard;
    if (tint.a < .14) {
        float bend = streak(q * vec2(.45, 1.3));
        float stripes = pow(max(0., 1. - abs(bend - .77)), 13.);
        float pools = noise(q * .12);
        float shore = smoothstep(19., 32., length(q));
        rgb = ambient * .55 + pools * vec3(.02, .12, .17);
        rgb += vec3(.03, .41, .45) * stripes * (.08 + .64 * pools);
        rgb += vec3(.03, .34, .38) * shore * noise(q + vec2(0., t * .57));
        if (iso) {
            // Vary depths with warped ribbons of silt and buried basalt.
            float silt = noise(q * .24 + vec2(pools, bend * .12));
            float grit = noise(q * 4.6);
            float ridge = smoothstep(.45, .71, silt + grit * .13);
            rgb = mix(rgb * .45, lagoon * (.16 + .27 * grit + .16 * bend), .12 + .62 * ridge);
            float mist = noise(vec2(.42 * q.x - .14 * q.y + t * .22, .052 * q.y - .17 * t));
            rgb += lagoon * pow(mist, 4.) * .57;
        }
        float ripple = length(q - sound.xy) + .11 * bend;
        float network = caustics(q + vec2(bend, .26 * bend));
        rgb += (iso ? mix(lagoon, vec3(.18, .87, 1.), .2) : vec3(.18, .87, 1.)) * network *
               (.08 + .48 * pools);
        if (sound.z > 0.) {
            float gap = ripple - sound.z;
            float power = 1. - sound.z / 12.;
            rgb += vec3(.5, 1.8, 2.1) * exp(-abs(gap) * 4.1) * power;
            rgb += vec3(.13, .46, 1.) * exp(-abs(gap + 1.25) * 2.7) * power;
            rgb += vec3(.42, 1., 1.) * network * power * exp(-abs(gap) * .37);
        }
        float wavefront = sin(.97 * length(q) + .43 * noise(q) + 2.8 * t);
        rgb += charge * vec3(.24, .045, .29) * (1. + wavefront) * (.2 + stripes) * (iso ? .47 : 1.);
        rgb += hot * flare * (.6 + bend);
        rgb += light * vec3(.12, .63, .83) * bend;
    } else if (tint.a < .33) {
        float foam = streak(p.xz * 5. + vec2(0., (p.y + t * 11.) * .4));
        rgb = mix(vec3(.03, .22, .42), vec3(.51, 1., 1.), foam * .93);
    } else {
        vec3 h = normalize(vec3(.4, .76, -.52) - v);
        float glitter = pow(max(0., dot(n, h)), 42.);
        if (tint.a < .58) {
            float granite = noise(q * .317 + p.y * .214);
            float veins = .69 * noise(q * .7 + p.y * .24 + granite) + .31 * granite +
                          .24 * noise(q * 3. + p.y * .64);
            float seam = noise(q * vec2(.77, 1.16) + p.y * .73 + noise(q * 1.12));
            rgb *= .64 + .54 * smoothstep(.004, .048, abs(seam - .51)) + .11 * noise(q * 7.2);
            rgb *= .7 + veins + .37 * dot(n, normalize(vec3(.4, .83, -.32)));
            rgb += ambient * (.26 + rim * .74);
            if (iso)
                rgb += lagoon * (.03 + .21 * rim + .116 * exp(-abs(p.y) * .44));
            if (abs(p.y) < 6.)
                rgb += vec3(.17, .55, .81) * caustics(q + p.y * vec2(.43, .6) + granite * 1.27) *
                       .37 * exp(-abs(p.y) * .34);
        } else if (abs(tint.a - .69) < .004) {
            vec3 refl = reflect(v, n);
            float wet = pow(max(0., dot(refl, normalize(vec3(-.43,.85,.31)))), 14.);
            float facets = .78 + .45 * dot(n, normalize(vec3(-.2,.88,.43)));
            float flecks = noise(p.xz * 9.4 + p.y * 3.5);
            rgb *= facets * (.77 + .32 * flecks);
            rgb += .38 * rim * vec3(.51,.91,1.) + .61 * wet + .15 * glitter;
        } else if (tint.a < .9) {
            float prism = .4 + .44 * sin(7.2 * n.x + 4.4 * n.z + 1.7 * n.y);
            float band = pow(.5 + .5 * cos(7. * p.y + p.x * 1.88 + noise(q) * 7. + t * .62), 8.);
            rgb *= prism + .39 * rim + band * .15 + .41 / (1. + abs(p.y)) +
                   .26 * sin(p.y * .82 + ang * 23.);
            float run = sin(.86 * p.y + sin(4. * ang) - 2.3 * t);
            rgb += charge * (1. + run) * vec3(.40, .16, .022);
            rgb += vec3(.46, .85, 1.) * rim * .38 + glitter;
        } else if (tint.a < .934) {
            // Matte cloth retains local colour in reflected crystal light.
            float cloth = .47 + .64 * max(0., dot(n, normalize(vec3(-.53, .77, .31))));
            rgb = rgb * cloth + .26 * rim * vec3(.45, .78, 1.) + .052 * lagoon;
        } else if (tint.a < .964) {
            // Worn limestone with warped mineral veins and wet edges.
            vec2 st = p.xz + p.y * vec2(.49, .71);
            float vein = noise(st * .57 + noise(st * .46) * 1.73 + .3 * noise(st * 1.54));
            float fleck = noise(st * 8.7);
            float fracture = smoothstep(.006, .027, abs(vein + .067 * fleck - .53));
            float damp = exp(-5. * max(.0, p.y));
            float shade = .37 + .5 * max(0., dot(normalize(vec3(-.67, .8, -.21)), n));
            rgb *= shade * (.63 + .21 * fleck + .41 * vein) * (.66 + .34 * fracture);
            rgb += lagoon * (.056 + .2 * damp + .15 * caustics(st) * damp) + .118 * glitter;
            rgb *= 1. - .67 * exp(-1.53 * dot(q - lantern.xz, q - lantern.xz));
        } else {
            vec3 reflected = reflect(v, n);
            vec3 metal = mix(vec3(.03, .14, .38), vec3(.55, .15, .84),
                             .5 + .5 * sin(13. * reflected.x + 7. * reflected.z));
            float gloss = pow(.5 + .5 * cos(18. * reflected.y + reflected.z * 5.), 12.);
            rgb *= .46 + .86 * max(0., dot(n, normalize(vec3(-.38, .8, .21))));
            rgb += (iso ? .14 : .32) * metal + .32 * gloss * vec3(.58, .85, 1.);
            rgb += (iso ? .17 : .32) * rim + glitter;
            if (tint.r > .9)
                rgb += (iso ? .19 : .46) * tint.rgb;
        }
        rgb += hot * flare * .35 + vec3(.12, .63, .98) * light * .25;
        if (p.y < -.02) {
            // Modulate submerged geometry in world space so the glints
            // follow the current as the camera moves.
            float depth = exp(p.y * .26);
            float eddy = noise(q * 1.75 + vec2(t * .38, -t * .45));
            float glint = noise(q * vec2(3.2, 8.1) + vec2(eddy * 1.5 - t * .46, t * .3));
            vec3 water = mix(ambient * .46, lagoon * .32, .25 + .42 * eddy);
            rgb = mix(water, rgb, depth * (.29 + .51 * glint));
            rgb += vec3(.16, .51, .57) * depth * smoothstep(.72, .95, glint);
        }
    }
    // The vanes cast moving shafts onto the flooded floor and nearby masonry.
    if (abs(p.y) < 2.5 && (rays[0].y < -20. || (rays[0].z != 0. && dot(q,q) < 138.))) {
        for (int i = 0; i < 4; i++) {
            vec2 span = rays[i].zw - rays[i].xy;
            float l2 = dot(span, span);
            if (l2 < .01) break;
            vec2 offset = q - rays[i].xy;
            float u = clamp(dot(span, offset) / l2, 0., 1.);
            vec2 gap = offset - u * span;
            float penumbra = exp(-dot(gap, gap)*1.73 - abs(p.y)*.54);
            float crest = pow(.5+.5*cos(u*6.28 - t*4.2 + float(i)), 5.);
            if (rays[0].y < -20.) {
                if (p.y > .54) break;
                float spread = length(gap);
                float band = sin(spread * 3. + 17. * u - t * 7. + noise(q + t));
                rgb += exp(-spread * 1.37) * (.67 + .25 * band) *
                       mix(vec3(.07, .78, 1.), vec3(.84, .16, 1.), .5 + .5 * band);
            }
            rgb += penumbra * (.34+.38*crest) * (i == 0 ? vec3(1.,.56,.13) : vec3(.08,.86,1.));
        }
    }
    if (sound.z > 0. && tint.a > .15) {
        float glow = exp(-abs(length(q - sound.xy) - sound.z) * 1.37 - abs(p.y) * .32);
        rgb += (q.y < -24. ? .43 : 1.) * glow * vec3(.3, .8, 1.) * (1. - sound.z / 12.);
    }
    rgb = mix(rgb, ambient, smoothstep(8., iso ? 28. : 65., d) * .82);
    if (iso) {
        float gradient = 1. - smoothstep(12., 25., d);
        rgb *= .48 + .52 * gradient;
        if (tint.a < .14) {
            rgb *= 1. - .52 * exp(-.72 * length(q - lantern.xz));
            rgb += lagoon * .12 * noise(vec2(q.x * .41 + .12 * q.y - t * .11, q.y * .18));
        }
    }
    finalColor = vec4(rgb, tint.a < .14 ? (iso ? .68 : .57) : 1.);
}
