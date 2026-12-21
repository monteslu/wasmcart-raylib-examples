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
in vec2 slope;
uniform vec3 eye;
uniform vec4 wash; // lift, splash pulse, touchdown in view space
uniform vec4 pilot;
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
    // Thin, high-altitude cirrus and crepuscular rays under the cloud bank.
    vec2 ray = (d.xy - light.xy) / max(.001, disk);
    float rays = noise(ray * 17. + race.y * .046) * noise(ray * 5.);
    sky += vec3(.91, .72, .33) * (.14 + .67 * rays) * exp(-disk * 3.7);
    sky += vec3(.89, .49, .24) * exp(-disk * 6.);
    sky += .15 * smoothstep(.61, .79, fbm(c * vec2(3, 4.5) + billow * 3.));
    sky = mix(sky, vec3(1.7, 2.17, .96), 1. - smoothstep(.055, .057, disk));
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
    float fog = 1. - exp(-.000116 * dist * dist);
    float mistCrossing = smoothstep(294., 351., race.x) * (1. - smoothstep(511., 563., race.x));
    fog += .26 * mistCrossing * exp(-abs(pos.y) * .32) * smoothstep(15., 76., dist);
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
        float froth = fbm(p * vec2(4., 1.66) + n.xz + .65 * t);
        // Broken reflections of the palm canopy and deep water at the headlands.
        float inlet = abs(pos.x) - 18. + 4. * noise(vec2(.075 * p.y, 4.));
        float shade = smoothstep(13., 26., abs(pos.x) + r.x * 7. + noise(p * .2) * 4.);
        vec3 reflection = mix(vec3(.011, .132, .156), vec3(.09, .31, .22), noise(p * .48 + r.xz));
        col = mix(col, reflection, .53 * shade);
        float tree = smoothstep(.2, .64, noise(vec2(p.x, .21 * p.y) + r.xz * 5.));
        col *= 1. - smoothstep(11., 25., abs(pos.x) + r.x * 3.) * (.23 + .44 * tree);
        col += vec3(.4, .85, .97) * pow(clamp(dot(r, light), 0., 1.), 48.) * froth;
        float surging = exp(-abs(inlet + 2. * riffle + sin(t * 2.1 + p.y * .7)) * .95);
        float white = smoothstep(.72, .86, riffle + .4 * pos.y + .43 * surging);
        col += vec3(.6, .35, .07) * pow(max(0., dot(r, light)), 25.) * smoothstep(.52, .68, froth);
        float reef = smoothstep(.44, .73, coral) * exp(-.092 * dist);
        col += vec3(.19, .42, .27) * reef * (.48 + .52 * cos(78. * lens)) *
               smoothstep(.1, .38, abs(n.x));
        float stern = pos.z;
        float trail = abs(pos.x - race.w + race.z * (.15 + stern * .19) + .33 * (riffle - .5));
        float bow = smoothstep(-1., 1.6, stern) *
                    (1. - smoothstep(.0, .44, abs(trail - .67 - stern * .34)));
        float jet = step(1.66, stern) * (1. - smoothstep(.03, .23 + stern * .15, trail));
        float contact = 1. - smoothstep(.15, 1.85, wash.x);
        col *= 1. - (.28 + .44 * contact) * exp(-pow(trail * .98, 2.) - .34 * stern * stern);
        float band = abs(trail - (1.18 + .43 * stern) + (froth - .5) * .77);
        float curl = exp(-band * band * 2.3) * smoothstep(-1.3, .9, stern);
        float aerated = abs(froth - .52);
        float crest = (curl + bow + jet) * contact;
        float along = pos.z - pilot.y;
        if(pilot.w > .5 && along > -3. && along < 23.){
            float dx = pos.x - pilot.x;
            float touch = 1.-smoothstep(.2,1.7,pilot.z);
            col *= 1.-.67*exp(-.63*dx*dx-.24*along*along);
            float wing = abs(dx)-1.04-.31*along + .81*(froth-.5);
            float foam = exp(-wing*wing*2.4) + exp(-.6*dx*dx)*smoothstep(1.,2.,along);
            crest += foam * smoothstep(-1.,1.,along) * (1.-smoothstep(3.,23.,along)) * touch;
        }
        float impact = length(vec2(pos.x - wash.z, pos.z - wash.w)) - (1. - wash.y) * 11.;
        crest += wash.y * 3. * exp(-abs(impact + riffle) * 1.7);
        col += .46 * vec3(.14, .91, 1.) * crest;
        col = mix(
            col, vec3(.86, 1., 1.),
            clamp(white + crest * (.9 - aerated * 1.57) * smoothstep(.14, .48, riffle), 0., 1.));
        // Preserve the blue troughs between adjacent highlights after bloom.
        col /= 1. + .38 * max(col - .64, vec3(0.));
        col = mix(col, vec3(.25, .65, .74), fog);
    } else {
        vec3 n = surfaceNormal(pos);
        if (tint.a < .93 && tint.g > .8) {
            finalColor = vec4(tint.rgb * 1.12, tint.a);
            return;
        }
        float diff = max(0., dot(light, n));
        float edge = pow(1. - abs(dot(view, n)), 4.);
        float spec = pow(max(0., dot(n, normalize(view + light))), 48.);
        col = tint.rgb * (vec3(.55, .7, .90) + diff * vec3(.92, .68, .41));
        if (abs(pos.x) > 15.5) {
            // Project onto the dominant axis of each planar rock face.
            vec3 local = vec3(pos.xy, pos.z - race.x);
            vec3 axis = abs(n);
            vec2 rockUV = axis.x > axis.z ? local.zy : local.xy;
            if (axis.y > max(axis.x, axis.z))
                rockUV = local.xz;
            float moss = fbm(rockUV * .64);
            float strata = fbm(rockUV * vec2(.49, 2.15) + moss * 1.8);
            float cracks = smoothstep(.0, .043, abs(strata - .37));
            float grit = noise(rockUV * 14.);
            col *= (.5 + moss * .71 + .19 * grit) * (.77 + .42 * strata);
            // Salt-stained rock, greenery on ledges and a dark intertidal band.
            if (tint.r < .59 && tint.g < tint.r) {
                col *= .48 + .52 * cracks;
                float ledge = smoothstep(.51, .77, moss + .23 * n.y);
                col = mix(col, vec3(.12, .34, .115) * (.62 + grit), ledge * .85);
                col += vec3(.16, .12, .09) * smoothstep(.63, .73, strata);
                col *= .52 + .48 * smoothstep(.1, 1.46, pos.y + grit * .44);
                col += vec3(.073, .196, .2) * exp(-abs(pos.y * .73 + .35 * strata));
            } else if (tint.g > tint.r)
                col *= .57 + .87 * smoothstep(.18, .72, grit * .53 + moss * .76);
        } else {
            col += vec3(.21, .29, .34) * edge + vec3(1., .94, .73) * spec;
            bool glass=abs(tint.a-250./255.)<.001;
            if(glass || abs(tint.a-248./255.)<.001){
                vec3 ray=reflect(-view,n);
                vec3 reflected=mix(vec3(.016,.14,.22),vec3(.18,.49,.79),smoothstep(-.02,.04,ray.y));
                reflected+=vec3(.9,.93,.91)*exp(-abs(ray.y-.06)*9.);
                reflected+=vec3(1.,.79,.42)*pow(max(0.,dot(ray,light)),145.)*2.;
                reflected*=.62+.38*smoothstep(-.06,.02,ray.y-.11*noise(ray.xz*9.));
                col=mix(col,reflected,(glass?.37:.08)+.58*edge);
                col+=vec3(.22,.42,.51)*pow(1.-abs(dot(view,n)),2.);
            }
            if (tint.r > .95 && tint.g > .45)
                col += tint.rgb * .12;
        }
        float shaft = pow(max(0., dot(light, -view)), 9.);
        col += vec3(.46, .35, .11) * shaft * smoothstep(6., 48., dist);
        col = mix(col, vec3(.57, .82, .86), min(fog, 1.));
    }
    float dusk = smoothstep(542., 775., race.x);
    col = mix(col, col * vec3(1.28, .72, .87) + vec3(.12, .026, .08), dusk);
    finalColor = vec4(col, tint.a);
}
