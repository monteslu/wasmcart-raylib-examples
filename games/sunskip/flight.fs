#version 300 es
precision highp float;
in vec3 pos;
in vec4 tint;
uniform vec3 eye;
uniform float time;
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
    vec3 n = normalize(cross(dFdx(pos), dFdy(pos)));
    vec3 sun = normalize(vec3(.65, .55, -.34));
    vec3 v = normalize(eye - pos);
    float diffuse = max(0., dot(n, sun));
    float rim = pow(1. - abs(dot(n, v)), 3.);
    vec3 light = mix(vec3(.56, .57, .80), vec3(1.35, 1.12, .96), diffuse);
    vec3 surface = tint.rgb * light + vec3(.17, .085, .04) * rim;
    float dist = length(eye - pos);
    if (abs(pos.x) > 14. && pos.y > 0.) {
        vec2 uv = abs(n.x) > abs(n.z) ? pos.zy : pos.xy;
        float veins = fbm(uv * vec2(.78, 1.36));
        float stone = noise(uv * 9.6);
        surface *= .57 + .59 * veins + .17 * stone;
        if (tint.r > tint.g && tint.r < .76) {
            surface *= .61 + .39 * smoothstep(.013, .084, abs(veins - .53));
            surface += vec3(.34, .19, .09) * smoothstep(.54, .69, veins + stone * .12);
        }
        surface += vec3(.11, .46, .52) * exp(-2.3 * pos.y);
    } else {
        vec3 reflection = reflect(-v, n);
        float gloss = pow(max(0., dot(n, normalize(sun + v))), 34.);
        surface += vec3(1., .71, .47) * gloss * .87;
        surface += vec3(.29, .31, .46) * rim;
        if (tint.b > tint.r) {
            surface += vec3(.24, .49, .54) * smoothstep(.19, .75, reflection.y);
            surface += vec3(.81, .52, .12) * exp(-abs(reflection.y - .17) * 14.);
        }
    }
    vec3 haze = mix(vec3(.95, .46, .46), vec3(1., .79, .55), max(0., v.x + .25));
    float fog = 1. - exp(-.000063 * max(0., dist - 18.) * max(0., dist - 18.));
    vec3 c = mix(surface, haze, fog * .89);
    if (pos.y < 0. && tint.a > .99)
        discard;
    if (pos.y < 0.) {
        vec2 plane = mix(eye, pos, eye.y / (eye.y - pos.y)).xz;
        float wave = fbm(plane * vec2(1.8, 3.4) + .45 * time);
        if (wave > .65)
            discard;
        c = mix(vec3(.02, .16, .32), c, .44) + vec3(.035, .14, .16) * wave;
        float density = (.84 + .23 * wave) * exp(.154 * pos.y);
        finalColor = vec4(c, tint.a * density);
        return;
    } else if (pos.y > .08 && tint.r > .93 && tint.g < .44) {
        // Emissive warm segments stay visible on the next gate at dusk.
        c += vec3(.33, .11, .025) * (.78 + .22 * sin(time * 5. + pos.y));
    }
    finalColor = vec4(c, tint.a);
}
