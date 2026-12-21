#version 300 es
precision highp float;
in vec4 tint;
in vec3 pos;
in vec2 normalXY;
uniform vec3 eye;
uniform vec4 search;  // rotor centre and mission time
uniform vec4 weather; // storm, active fire XZ, fire strength
out vec4 finalColor;
float hash(vec2 p) {
    vec3 q = fract(p.xyx * vec3(.116, .247, .161));
    q += dot(q, q.zxy + 17.19);
    return fract((q.x + q.y) * q.z);
}
float noise(vec2 p) {
    vec2 a = floor(p), b = fract(p);
    b = b * b * (3. - 2. * b);
    return mix(mix(hash(a), hash(a + vec2(1, 0)), b.x),
               mix(hash(a + vec2(0, 1)), hash(a + 1.), b.x), b.y);
}
float field(vec2 p) {
    mat2 r = mat2(1.6, -1.16, 1.16, 1.6);
    return .53 * noise(p) + .25 * noise(r * p) + .14 * noise(r * r * p) +
           .08 * noise(r * r * r * p);
}
const vec3 sun = vec3(-.357, .148, -.922);
vec3 cloudscape(vec3 ray, float t) {
    float day = 1. - weather.x;
    float sunDist = length(ray - sun);
    vec2 q = ray.xz / (.265 + max(.0, ray.y));
    float cloud = field(q * vec2(2.72, 1.82) + vec2(.023, .017) * t);
    float fringe = field(q * 8.2 + cloud * 2.5 - vec2(.07, .021) * t);
    float mask = smoothstep(.38, .77, cloud + .16 * fringe);
    vec3 dusk = mix(vec3(.98, .56, .37), vec3(.17, .15, .42), smoothstep(.025, .45, ray.y));
    vec3 night = mix(vec3(.51, .53, .64), vec3(.025, .075, .17), smoothstep(.025, .34, ray.y));
    vec3 col = mix(night, dusk, day);
    vec3 cloudColor = mix(vec3(.078, .115, .16), vec3(.72, .27, .28), day);
    col = mix(col, cloudColor * (1.63 - .86 * fringe), mask * .85);
    float halo = exp(-sunDist * 5.);
    col += vec3(1., .61, .23) * halo * (1. + fringe) * (.29 + day * .71);
    vec2 spoke = (ray.xy - sun.xy) / max(sunDist, .001);
    col += vec3(.93, .64, .35) * halo * noise(21. * spoke) * noise(11. * spoke);
    col = mix(col, vec3(1.8, 1.54, .93), 1. - smoothstep(.045, .048, sunDist));
    for (int i = 0; i < 3; i++) {
        float k = float(i);
        float peak =
            .19 * field(vec2(8. * ray.x + ray.z + search.x * .001, 4. + k * 7.)) - .038 * k;
        peak += .016 * noise(vec2(ray.x * 128., k));
        vec3 cliff = mix(vec3(.57, .35, .43), vec3(.47, .29, .36), k * .47);
        col = mix(col, cliff, 1. - smoothstep(peak, peak + .0016, ray.y));
    }
    return col;
}
void main() {
    vec3 v = normalize(eye - pos);
    float t = search.w;
    float dist = length(eye - pos);
    float haze = 1. - exp(-.000075 * dist * dist);
    float storm = weather.x;
    vec3 fog = mix(vec3(.98, .58, .43), vec3(.31, .47, .57), storm);
    if (tint.r < .001 && tint.g < .001 && tint.b > .999) {
        finalColor = vec4(cloudscape(-v, t), 1.);
        return;
    }
    vec2 delta = pos.xz - search.xz;
    float range = length(delta);
    float blaze = weather.w * exp(-.155 * length(pos.xz - weather.yz));
    float lamp = exp(-dot(delta, delta) * .15);
    vec3 col = tint.rgb;
    float alpha = tint.a;
    if (col.r > .999 && col.g < .001 && col.b > .999) {
        vec2 p = pos.xz;
        float swell = field(p * .113 + vec2(-.08, .091) * t);
        float drift = field(p * .73 + vec2(.16, .27) * t);
        float wave = field(p * vec2(1.03, 2.02) + swell * 1.53 + vec2(-.39, .17) * t + .48 * drift);
        float chop = noise(p * 5.67 + wave + .52 * t);
        float wash = exp(-abs(range - 5.7) * .41) * clamp(1.39 - .045 * search.y, 0., 1.);
        float ripple = sin(.84 * range - 6.1 * t + wave * 5.) * wash;
        vec2 dn = (vec2(wave, chop) - .5) * (.38 + .14 * storm) + ripple * .15;
        vec3 n = normalize(vec3(normalXY.x + dn.x, 1., normalXY.y + dn.y));
        vec3 r = reflect(-v, n);
        float fres = pow(clamp(1. - dot(n, v), 0., 1.), 3.);
        vec3 deep = mix(vec3(.014, .125, .22), vec3(.01, .058, .101), storm);
        float sand = smoothstep(.21, .68, swell);
        col = mix(deep, vec3(.033, .54, .54), sand * (1. - .82 * storm));
        vec3 reflected = mix(fog, vec3(.067, .22, .48), smoothstep(.12, .76, r.y));
        col = mix(col, reflected, .19 + .63 * fres);
        float glint = max(0., dot(r, sun));
        col +=
            vec3(1.36, .79, .35) * (pow(glint, 148.) + .32 * pow(glint, 24.)) * (1. - storm * .68);
        col += vec3(1.1, .33, .045) * blaze * (.6 + .8 * chop);
        col *= 1. - .67 * exp(-dot(delta, delta) * .14);
        col += vec3(.17, .21, .18) * lamp + wash * vec3(.064, .27, .26);
        float foam =
            smoothstep(.68, .87, wave * .76 + chop * .19 + drift * .14 + .34 * wash + .16 * pos.y);
        col = mix(col, vec3(.84, .95, 1.), foam * .94);
        col = mix(col, fog, haze * .64);
    } else if (col.g > .999 && col.r < .001 && col.b < .001) {
        float fire = field(pos.xz * 1.51 + vec2(.4, -1.8) * t + pos.y * .81);
        col = mix(vec3(.98, .057, .016), vec3(2., 1.51, .59), smoothstep(.21, .77, fire));
    } else {
        vec3 n = normalize(cross(dFdx(pos), dFdy(pos)));
        vec3 r = reflect(-v, n);
        float diff = max(0., dot(n, normalize(vec3(-.55, .76, -.45))));
        float edge = pow(1. - clamp(abs(dot(v, n)), 0., 1.), 3.);
        float gloss = pow(max(0., dot(r, sun)), 51.);
        float id = floor(255. * tint.a + .5);
        if (id == 247.) {
            float mist = noise(pos.xz * 4. + vec2(8. * t, pos.y * 3.));
            col = mix(vec3(.19, .68, .93), vec3(.97, 1., 1.), mist + edge);
            alpha = .92;
        } else if (id == 250.) {
            col = vec3(.93, 1., 1.) * tint.rgb * 1.81;
            alpha = 1.;
        } else if (id == 249.) {
            col = vec3(.038, .092, .14) +
                  .44 * mix(fog, vec3(.058, .21, .42), smoothstep(.0, .66, r.y));
            col += .36 * edge + gloss;
            alpha = 1.;
        } else if (id == 248.) {
            vec2 p = abs(n.x) > abs(n.z) ? pos.zy : pos.xy;
            if (abs(n.y) > .73)
                p = pos.xz;
            float rock = field(p * .42);
            float crack = smoothstep(.0, .071, abs(field(p * vec2(.46, 1.24) + rock) - .41));
            col *= .46 + rock * .63 + noise(p * 8.) * .14;
            col *= .54 + crack * .46;
            col *= vec3(.51, .65, .78) + vec3(1.2, .76, .49) * diff;
            col += vec3(.17, .56, .48) * exp(-abs(pos.y) * 1.3);
            alpha = 1.;
        } else {
            col *= mix(vec3(.54, .63, .81), vec3(.39, .58, .74), storm) + diff * vec3(1., .73, .51);
            col += vec3(.28, .31, .41) * edge + vec3(.98, .58, .31) * gloss;
            col += vec3(.57, .15, .04) * blaze * blaze;
            col += vec3(.13, .17, .21) * lamp * smoothstep(.0, 6., search.y - pos.y);
        }
        if (tint.a < .86 && tint.r > .18 && tint.r < .22) {
            float smoke = field((pos.xy + .34 * pos.z) * .51 - vec2(.37, 1.64) * t);
            col = mix(vec3(.097, .09, .16), vec3(.43, .31, .31), smoke) + .27 * blaze;
            alpha *= smoothstep(.19, .65, smoke) * (1. - edge);
        }
        col = mix(col, fog, haze * (id == 248. ? .62 : .78));
    }
    finalColor = vec4(col, alpha);
}
