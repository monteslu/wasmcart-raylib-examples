#version 300 es
precision highp float;
uniform vec4 camera; // width, height, distance along course, altitude
uniform float azimuth;
out vec4 finalColor;
float hash(vec2 p) {
    vec3 p3 = fract(p.xyx * vec3(.1031, .1030, .0973));
    p3 += dot(p3, p3.yzx + 33.33);
    return fract((p3.x + p3.y) * p3.z);
}
float noise(vec2 p) {
    vec2 i = floor(p), f = fract(p);
    f = f * f * (3. - 2. * f);
    return mix(mix(hash(i), hash(i + vec2(1, 0)), f.x),
               mix(hash(i + vec2(0, 1)), hash(i + 1.), f.x), f.y);
}
float fbm(vec2 p) {
    mat2 rotate = mat2(1.67, 1.07, -1.07, 1.67);
    return .52 * noise(p) + .27 * noise(rotate * p) + .14 * noise(rotate * rotate * p) +
           .07 * noise(rotate * rotate * rotate * p);
}
void main() {
    vec2 uv = gl_FragCoord.xy / camera.xy;
    float offset = (uv.x - .5) * camera.x / camera.y;
    float h = uv.y - .602;
    float t = camera.z * .002;
    vec2 pos = vec2(offset, h);
    float sunX = .27 + azimuth * .004;
    float sunDist = distance(pos, vec2(sunX, .138));
    vec3 peach = vec3(1., .49, .31), gold = vec3(1., .83, .54);
    vec3 sky = mix(peach, vec3(.23, .18, .55), smoothstep(0., .45, h));
    sky += vec3(.35, .18, .105) * exp(-sunDist * 5.);
    vec2 q = vec2(offset * 2.4 + t, h * 13.);
    float cloud = fbm(q * 1.93 + noise(q * .61));
    vec2 axis = (pos - vec2(sunX, .138)) / max(.001, sunDist);
    float shafts = noise(axis * 8. + t * .4) * noise(axis * 22.);
    sky += vec3(.64, .42, .27) * exp(-sunDist * 2.26) * shafts;
    sky += vec3(.21, .24, .32) * smoothstep(.37, .68, fbm(q * 2.3 + cloud * 2.));
    sky = mix(sky, vec3(.14, .31, .61), .73 * smoothstep(.08, .42, h));
    sky = mix(sky, mix(peach, gold, cloud), smoothstep(.52, .7, cloud) * .59);
    sky += vec3(1., .45, .18) * exp(-sunDist * 7.);
    sky = mix(sky, vec3(1., .99, .75), 1. - smoothstep(.086, .089, sunDist));
    for (int i = 0; i < 3; i++) {
        float f = float(i);
        vec2 ridge = vec2(offset * (3.4 + 1.6 * f) + t * .22, 3. + f);
        float spine = fbm(ridge) * .21 + .021 * noise(vec2(offset * 42. + t, 10. + f)) - .034 * f;
        float trees = smoothstep(.46, .7, noise(vec2(offset * 283. + t * 21., 3. + f)));
        spine += trees * .007;
        sky = mix(sky, mix(vec3(.98, .49, .46), vec3(.31, .24, .51), f * .36),
                  1. - smoothstep(spine, spine + .003, h));
    }
    vec3 color = sky;
    if (h < 0.) {
        float z = (camera.w + 2.) / max(.013, -h);
        vec2 ocean = vec2(offset * z * .76 + azimuth, (z + camera.z));
        vec2 q = ocean * vec2(.72, .47);
        float trough = fbm(q * .34 + .45);
        float streak = fbm(q * vec2(1.35, 1.85) + 2.38 * trough);
        float ripple = noise(q * vec2(2.5, 3.5) + streak * 1.26);
        float shimmer = noise(q * vec2(4.8, 6.5) + ripple);
        float ridge = smoothstep(.38, .78, streak + .18 * ripple);
        float reef = fbm(ocean * .12);
        color = mix(vec3(.022, .135, .37), vec3(.0, .61, .66),
                    smoothstep(.22, .79, reef + .13 * ridge));
        float caustic = abs(noise(ocean * .67 + .57 * streak) - .49);
        color += vec3(.19, .4, .23) * exp(-caustic * 84.) * smoothstep(.42, .71, reef);
        color += vec3(.11, .2, .32) * ridge * shimmer;
        color = mix(color, vec3(.85, .41, .4), .91 * exp(h * 6.7));
        float light = exp(-abs(offset - sunX + .45 * (streak - .5) + .11 * (ripple - .5)) * 7.);
        float sparkle = smoothstep(.62, .91, shimmer * .43 + streak * .8);
        color += gold * light * (.19 + .68 * ridge + 1.12 * sparkle);
        color += vec3(.35, .62, .72) * smoothstep(.79, .94, streak + .13 * trough);
        color += vec3(.2, .4, .38) * sparkle * smoothstep(.02, .16, -h);
        color = mix(sky, color, smoothstep(0., .021, -h));
    }
    finalColor = vec4(color, 1.);
}
