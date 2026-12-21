#version 300 es
precision highp float;
uniform vec3 motion;
uniform vec3 frame[3];
out vec4 finalColor;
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
float clouds(vec2 p) {
    float v = 0., w = .5;
    for (int i = 0; i < 5; i++) {
        v += w * noise(p);
        p = mat2(1.62, -1.31, 1.31, 1.62) * p + 15.;
        w *= .52;
    }
    return v;
}
void main() {
    vec2 uv = (gl_FragCoord.xy - vec2(960, 540)) / 1080.;
    vec3 ray = normalize(frame[0] + 2. * tan(motion.x) * (uv.x * frame[1] + uv.y * frame[2]));
    vec2 p =
        motion.y < .5 ? uv : vec2(atan(ray.x, -ray.z) * .91, asin(clamp(ray.y, -1., 1.)) * .92);
    float t = motion.z;
    vec2 q = p * vec2(2., 4.) + vec2(t * .005, .0);
    float f = clouds(q);
    float h = clouds(q * 2.4 + f * 3.);
    float dust = exp(-4. * abs(p.y + p.x * .42 + .23 - .44 * f));
    vec3 col = vec3(.013, .016, .064) + dust * mix(vec3(.12, .05, .36), vec3(.95, .15, .36), h) * f;
    col += vec3(.08, .49, .7) * pow(h, 3.) * (1. - smoothstep(.0, .6, abs(p.x - .53)));
    col += vec3(.74, .49, .48) * pow(h, 4.) * dust;
    for (int i = 0; i < 3; i++) {
        vec2 s = p * (i == 0 ? 210. : i == 1 ? 89. : 35.);
        float id = hash(floor(s));
        vec2 d = fract(s) - .18 - .64 * vec2(hash(floor(s) + 55.), hash(floor(s) + 7.));
        float r = dot(d, d);
        if (id > .91)
            col += mix(vec3(.28, .59, .96), vec3(1, .91, .64), fract(id * 722.)) *
                   (.7 + .3 * sin(t + id * 340.)) * exp(-r * float(105 + i * 39));
    }
    vec2 sun = p - vec2(.38, .25);
    col += vec3(1., .54, .23) *
           (.025 / (length(sun) + .003) + .23 * exp(-abs(sun.y) * 380. - abs(sun.x) * 6.));
    // Elliptical orbit tilted against the planet's circulation bands.
    vec2 c = p - vec2(-.535, .25);
    float disk = length(c);
    vec2 k = mat2(.94, -.342, .342, .94) * c;
    vec2 ring = k * vec2(1., 5.);
    float r = length(ring);
    if (disk < .305) {
        vec3 n = vec3(k / .305, sqrt(max(.0, 1. - dot(k, k) / (.305 * .305))));
        vec3 light = normalize(vec3(.92, -.37, -.16));
        float day = max(dot(n, light), 0.);
        float v = n.y + clouds(n.xy * 4. + t * .009) * .058;
        float b = .72 * noise(vec2(v * 17., 1.)) + .28 * noise(vec2(v * 99., 1.));
        vec3 planet = mix(vec3(.31, .09, .13), vec3(1.32, .76, .41), b);
        col = planet * (day + .035) + vec3(.038, .025, .093) +
              vec3(.98, .35, .18) * pow(1. - n.z, 3.) * (day + .15);
    }
    col += vec3(.95, .45, .21) * exp(-125. * abs(disk - .305)) * max(.0, .38 + c.x * 2.);
    if (r > .345 && r < .66 && (k.y < 0. || disk > .305)) {
        float a = (.32 + .67 * noise(vec2(r * 133., .5))) * smoothstep(.345, .39, r) *
                  (1. - smoothstep(.55, .66, r)) * smoothstep(.002, .009, abs(r - .492));
        col = mix(col, vec3(1., .7, .52) * (.86 + .22 * noise(vec2(r * 420., 1.))),
                  a * (.71 + k.x * .29));
    }
    if (motion.y > .5) {
        // A polar sky patch behind the planet blends out the azimuth seam.
        if (ray.z > 0.) {
            vec2 rear = ray.xy * 1.7;
            float filaments = clouds(rear * vec2(3., 5.) + t * .008);
            vec3 dust = vec3(.009, .016, .051) +
                        mix(vec3(.44, .076, .36), vec3(.14, .35, .67), filaments) *
                            pow(filaments, 2.) * exp(-abs(rear.x - .71 * rear.y - .42) * 1.67);
            vec2 cell = rear * 119.;
            dust += vec3(.69, .77, 1.) * step(.976, hash(floor(cell))) *
                    exp(-125. * dot(fract(cell) - .5, fract(cell) - .5));
            col = mix(col, dust, smoothstep(.0, .34, ray.z));
        }
        // The sunset catches the upper edge of a wind-sheared dust bank.
        vec2 veil = vec2(ray.x + .42 * ray.z, ray.y) * vec2(4.1, 16.);
        float folds = clouds(veil + vec2(t * .037, 0.));
        float storm = clouds(veil * .72 + folds * .86);
        float glimmer = max(.0, dot(ray, normalize(vec3(.392, .269, -.879))));
        float sunset = pow(glimmer, 5.);
        float layer = exp(-abs(ray.y - .092 - .23 * folds) * 9.);
        vec3 bank = mix(vec3(.13, .17, .33), vec3(1.07, .45, .18), sunset);
        col = mix(col, bank * (.33 + storm), layer * smoothstep(.27, .81, storm));
        col += vec3(.83, .41, .19) * sunset * layer * pow(storm, 2.);
        col += vec3(.99, .54, .24) * pow(glimmer, 37.) * (.23 + .2 * folds);
        float haze = exp(-max(0., ray.y) * 6.);
        vec2 air = vec2(ray.x + ray.z * .68, ray.y) * vec2(3., 10.);
        float m = clouds(air + vec2(t * .02, .0));
        col = mix(col, vec3(.065, .19, .35) + vec3(.17, .26, .37) * m, haze * .68);
        col +=
            vec3(.84, .36, .23) * haze * pow(max(0., dot(ray, normalize(vec3(.53, .07, -1.)))), 6.);
        col += vec3(.14, .49, .84) * exp(-abs(ray.y - .28 - .14 * m) * 22.) * .23 *
               clouds(air * 1.3 + vec2(t * .021, 0.));
    }
    finalColor = vec4(col, 1.);
}
