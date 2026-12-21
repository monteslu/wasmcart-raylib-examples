#version 300 es
precision highp float;
in vec3 pos;
in vec4 tint;
in vec2 slope;
uniform vec3 eye;
uniform vec4 race; // distance, clock, steering, hull center
out vec4 finalColor;
float hash(vec2 p) {
    vec3 q = fract(p.xyx * vec3(.1413, .1339, .0854));
    q += dot(q, q.zxy + 31.7);
    return fract((q.x + q.y) * q.z);
}
float noise(vec2 p) {
    vec2 a = floor(p), b = fract(p);
    b = b * b * (3. - 2. * b);
    return mix(mix(hash(a), hash(a + vec2(1, 0)), b.x),
               mix(hash(a + vec2(0, 1)), hash(a + 1.), b.x), b.y);
}
float fbm(vec2 p) {
    mat2 m = mat2(1.7, 1.12, -1.12, 1.7);
    return .51 * noise(p) + .28 * noise(m * p) + .14 * noise(m * m * p) +
           .07 * noise(m * m * m * p);
}
const vec3 light = vec3(-.36, .207, -.909);
const vec3 mist = vec3(1., .86, .63);
vec3 dawn(vec3 d) {
    float disk = distance(d, light);
    vec3 sky = mix(mist, vec3(.035, .46, .84), smoothstep(0., .41, d.y));
    vec2 c = vec2(d.x, d.y * 2.8) * 3.8;
    float billow = fbm(c + vec2(race.y * .017, race.x * .0008));
    sky = mix(sky, mix(vec3(.93, .69, .63), vec3(1., .98, .88), smoothstep(.54, .72, billow)),
              smoothstep(.46, .61, billow));
    sky += vec3(.89, .49, .24) * exp(-disk * 6.);
    sky = mix(sky, vec3(1., 1., .96), 1. - smoothstep(.055, .057, disk));
    for (int i = 0; i < 3; i++) {
        float v = float(i);
        float h = fbm(vec2(d.x * (4. + v) + race.x * .0005, 23. + 4. * v)) * (.33 - .055 * v) - .06;
        sky = mix(sky, mix(vec3(.63, .76, .79), vec3(.13, .48, .57), v * .43),
                  1. - smoothstep(h, h + .003, d.y));
    }
    return sky;
}
void main() {
    vec3 view = normalize(eye - pos);
    float dist = length(eye - pos);
    float fog = 1. - exp(-.00019 * dist * dist);
    if (tint.b > .999 && tint.g < .001 && tint.r < .001) {
        vec3 c = dawn(-view);
        finalColor = vec4(
            mix(c, c * vec3(1.22, .46, .71) + vec3(.18, .043, .13), smoothstep(542., 775., race.x)),
            1.);
        return;
    }
    if (tint.g > .999 && tint.r < .001 && tint.b < .001) {
        float stream = fbm(vec2((pos.z - race.x) * 2., pos.y * .18 + race.y * 3.7));
        finalColor =
            vec4(mix(vec3(.15, .49, .65), vec3(.95, 1., 1.), smoothstep(.25, .69, stream)), 1.);
        return;
    }
    vec3 col;
    if (tint.r > .999 && tint.g < .001 && tint.b > .999) {
        vec2 p = vec2(pos.x, pos.z - race.x);
        float t = race.y;
        float riffle = fbm(p * vec2(1.2, 2.9) + vec2(.33, -.62) * t);
        vec2 dn = vec2(noise(p * 1.84 + t * .68), noise(p * 2.51 - t * .84)) - .5;
        vec3 n = normalize(vec3(slope.x, 1., slope.y) +
                           vec3(dn.x, 0., dn.y) * (.26 / (1. + dist * .025)));
        vec3 r = reflect(-view, n);
        float glint = pow(max(0., dot(r, light)), 110.);
        float fres = pow(1. - max(0., dot(view, n)), 3.);
        vec2 floorUV = (p + n.xz * 1.05) * .43;
        float coral = fbm(floorUV);
        vec3 sand = mix(vec3(.0, .19, .37), vec3(.01, .77, .66), smoothstep(.19, .68, coral));
        float lens = abs(fbm(floorUV * 2.3 + riffle * .24) - .53);
        sand += vec3(.13, .24, .2) * exp(-lens * 48.) * smoothstep(.37, .65, coral);
        col = mix(sand, vec3(.02, .35, .50), smoothstep(5., 31., dist));
        vec3 sky = mix(vec3(.9, .92, .95), vec3(.09, .49, .89), smoothstep(.01, .6, r.y));
        col = mix(col, sky, .13 + .65 * fres);
        col += vec3(1.25, .99, .66) * glint;
        float white = smoothstep(.72, .86, riffle + .4 * pos.y);
        float stern = pos.z;
        float trail = abs(pos.x - race.w + race.z * (.15 + stern * .19) + .33 * (riffle - .5));
        float bow = smoothstep(-1., 1.6, stern) *
                    (1. - smoothstep(.0, .44, abs(trail - .67 - stern * .34)));
        float jet = step(1.66, stern) * (1. - smoothstep(.03, .23 + stern * .15, trail));
        col *= 1. - .72 * exp(-pow(trail * .98, 2.) - .34 * stern * stern);
        col = mix(col, vec3(.86, 1., 1.),
                  clamp(white + .95 * (jet + bow) * smoothstep(.15, .63, riffle), 0., 1.));
        col = mix(col, vec3(.25, .65, .74), fog);
    } else {
        vec3 n = normalize(cross(dFdx(pos), dFdy(pos)));
        float diff = max(0., dot(light, n));
        float edge = pow(1. - abs(dot(view, n)), 4.);
        float spec = pow(max(0., dot(n, normalize(view + light))), 48.);
        col = tint.rgb * (vec3(.55, .7, .90) + diff * vec3(.92, .68, .41));
        if (abs(pos.x) > 15.5) {
            vec2 rockUV = vec2(pos.z - race.x + pos.x * .65, pos.y);
            float moss = fbm(rockUV * .64);
            col += .05 * sin(rockUV.y * 6. + moss * 14.) + .04 * noise(rockUV * 9.);
            col *= .56 + moss * .84;
            if (pos.y < 1.)
                col += .27 * vec3(.21, .79, .74);
        } else {
            col += vec3(.21, .29, .34) * edge + vec3(1., .94, .73) * spec;
            if (tint.r > .95 && tint.g > .45)
                col += tint.rgb * .12;
        }
        col = mix(col, vec3(.57, .82, .86), fog);
    }
    float dusk = smoothstep(542., 775., race.x);
    col = mix(col, col * vec3(1.28, .72, .87) + vec3(.12, .026, .08), dusk);
    finalColor = vec4(col, tint.a);
}
