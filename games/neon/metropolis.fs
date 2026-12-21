#version 300 es
precision highp float;
in vec3 curved;
vec3 surfaceNormal(vec3 p) {
    vec3 face = normalize(cross(dFdx(p), dFdy(p)));
    if(dot(curved,curved)<.01) return face;
    vec3 unit = normalize(curved);
    return dot(unit,face)<0. ? -unit : unit;
}
in vec4 tint;
in vec3 pos, eyeOffset;
uniform vec3 eye;
uniform vec4 watch;
uniform sampler2D streetMirror;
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
float night() { return .97 - .19*smoothstep(-105., 185., run.x) - .64*smoothstep(30.,85.,run.y)*smoothstep(20.,160.,run.x); }
// Integrate a small volume of illuminated sea mist along each sightline.
// Stop at the first solid surface so lights stay behind walls.
vec3 fogLamp(vec3 posn,vec3 ray,float reach,float radius,vec3 bulb){
 vec3 rel=posn-eye;
 float h=dot(ray,rel);
 vec3 tangent=rel-ray*clamp(h,0.,reach);
 float d=dot(tangent,tangent)/(radius*radius);
 return bulb*(.21/(1.+d)+.24*exp(-3.*d))*smoothstep(.05,1.,h)*smoothstep(-1.,.4,reach-h);
}
vec3 spill(vec3 view,float dist){
 vec3 glow=vec3(0.);
 if(eye.x>104.&&eye.z>21.){
   glow+=fogLamp(vec3(183.,5.7,94.),-view,dist,3.7,vec3(1.,.24,.05));
   glow+=fogLamp(vec3(201.,4.2,112.),-view,dist,2.7,vec3(1.,.082,.026));
   glow+=fogLamp(vec3(202.,10.8,80.),-view,dist,4.5,ice);
   glow+=fogLamp(vec3(190.78,7.21,101.89),-view,dist,2.37,vec3(1.,.25,.027));
   glow+=fogLamp(vec3(181.,5.2,145.),-view,dist,4.2,pink);
   glow*=smoothstep(104.,118.,eye.x)*smoothstep(21.,37.,eye.z);
 }
 if(abs(eye.z)<56.&&eye.x>0.){
   float strength=(1.-smoothstep(41.,56.,abs(eye.z)))*smoothstep(0.,14.,eye.x);
   glow+=strength*fogLamp(vec3(98.,18.,0.),-view,dist,5.1,vec3(.94,.21,.035));
   glow+=strength*fogLamp(vec3(46.,6.65,-1.),-view,dist,2.2,ice);
   glow+=strength*fogLamp(vec3(97.,4.,-10.),-view,dist,3.6,pink);
 }
 if(eye.x>172.){
   vec3 source=vec3(231.,30.4,-86.);
   vec3 axis=vec3(cos(run.y),0.,sin(run.y));
   vec3 offset=source-eye;
   float side=dot(axis,-view);
   float t=clamp((dot(offset,-view)*side-dot(offset,axis))/max(.002,1.-side*side),0.,89.);
   float strength=smoothstep(172.,212.,eye.x);
   glow+=strength*fogLamp(source,-view,dist,3.6,vec3(1.,.64,.19));
   glow+=strength*exp(-.033*t)*fogLamp(source+axis*t,-view,dist,1.1+.083*t,vec3(.82,.56,.24));
 }
 return glow;
}
vec3 vapor(vec3 col, vec3 world, vec3 view, float dist) {
    float district = night();
    float haze = 1. - exp(-dist * (.0054 + .005 * district));
    float ground = exp(-abs(world.y - 2.) * .12);
    vec2 track = world.xz * .068 + run.y * .19;
    float drift = pow(noise(track), 2.) * ground;
    float aerosol=noise(world.xz*.039+vec2(run.y*.094,0.));
    vec3 localLight=signColor(dot(floor(world.xz*.053),vec2(17.,61.)));
    float lowFog=ground*smoothstep(6.,60.,dist)*aerosol*aerosol;
    vec3 west = vec3(.064, .16, .233);
    vec3 east = vec3(.55, .18, .39);
    vec3 smog = mix(east, west, district) + .26 * pow(max(0., dot(-view, sun)), 8.);
    smog=mix(smog,vec3(.092,.223,.354),.52*smoothstep(24.,115.,dist));
    vec3 tintCol=mix(col, smog, clamp(haze * (.72 + .31 * ground + .43 * drift), 0., .91));
    return tintCol+.25*localLight*lowFog+spill(view,dist);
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
    col=mix(col,nightSky,night()*.93);
    col+=vec3(1.,.31,.12)*exp(-5.4*d)*(.83-.42*dust);
    col=mix(col,vec3(1.,.81,.46),(.98-.48*dust)*(1.-smoothstep(.081,.085,d)));
    // Far shore seen down the long avenues. The eastern bay stays open.
    float coast=-.002-.0019*eye.y;
    if(dir.y<.46&&dir.x<.81 && dir.y>coast-.06){
        float theta=atan(dir.z,-dir.x);
        for(int layer=0;layer<2;layer++){
            float f=float(layer);
            float lanes=theta*(27.+7.*f)+f*33.+.003*dot(vec2(-dir.z,dir.x),eye.xz);
            float k=floor(lanes);
            float skyline=hash(vec2(k,f+7.));
            float h=(.048+.273*skyline*skyline)*(1.-.48*f);
            h*=smoothstep(.31,.76,noise(vec2(k*.27,f)));
            h+=coast;
            h-=.028+f*.03;
            float edge=abs(fract(lanes)-.5);
            if(h>dir.y&&edge<.29+.18*hash(vec2(k,68.))){
                vec3 bank=mix(vec3(.125,.161,.229),vec3(.055,.104,.167),f);
                float key=hash(vec2(k,19.+f));
                vec2 window=vec2(lanes*(4.+floor(key*6.)),dir.y*(145.+108.*key));
                vec2 slat=abs(fract(window)-.5);
                float light=step(.71,hash(floor(window)+f*14.));
                bank+=step(slat.x,.214)*step(slat.y,.26)*light*vec3(.19,.128,.087);
                bank+=signColor(127.*k)*step(.79,key)*step(h-.003,dir.y)*.79;
                col=mix(col,bank,(.51+.3*f)*(1.-smoothstep(.69,.81,dir.x)));
            }
        }
    }
    col=mix(col,vec3(.38,.17,.34),.56*exp(-max(0.,dir.y-coast)*23.));
    return col;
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
    // Project light from the three moving waterfront subjects along the
    // reflected view. Distort in world space so glints survive a camera pan.
    if(eye.x>170.){
        vec2 ray=normalize(q-eye.xz);
        vec2 across=vec2(-ray.y,ray.x);
        float scatter=roll*2.+ripple*4.-3.;
        vec2 hub=vec2(244.,-11.)-q;
        float lane=dot(hub,across)+scatter*3.;
        float trail=abs(dot(hub,ray)-length(q-eye.xz)*26./max(1.,eye.y));
        vec3 rim=mix(ice,pink,.5+.5*sin(.28*lane+run.y));
        vec3 gleam=rim*exp(-abs(lane)*.064-trail*.034);
        vec2 sail=vec2(242.,127.+11.*sin(run.y*.139))-q;
        gleam+=vec3(1.,.27,.12)*exp(-.17*abs(dot(sail,across)+scatter)-.068*length(sail));
        vec2 reef=vec2(231.,-86.)-q;
        gleam+=amber*exp(-.29*abs(dot(reef,across)+scatter)-.036*length(reef));
        water+=smoothstep(170.,204.,eye.x)*gleam*(.36+2.5*smoothstep(.51,.74,ripple));
    }
    return vapor(water, p, view, length(eye - p) * .46);
}
// Intersect the reflected ray with the two nearest facade planes. Sample
// strip lights, window rows and covered shop fronts at the reflected height.
// Raindrops land at fresh positions each cycle. The short-lived ripples
// distort reflected shop signs in the puddles nearest the camera.
vec2 ripple(vec2 p) {
    vec2 cell=floor(p);
    float time=run.y*1.45+hash(cell);
    vec2 key=cell+floor(time)*vec2(3.78,1.26);
    vec2 d=fract(p)-.5+.56*(vec2(hash(key),hash(key+8.1))-.5);
    float t=fract(time);
    float radius=length(d);
    float rim=radius-.21*t;
    float wave=exp(-abs(rim)*62.)*sin(rim*131.);
    return d*(wave*(1.-t)*.37/max(.02,radius));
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
    vec2 puddleUV=gl_FragCoord.xy/vec2(1920.,1080.);
    puddleUV.y=1.-puddleUV.y;
    float water=smoothstep(.23,.63,pool);
    vec2 wobble=vec2(grain*.003,distortion*(.047-.031*water));
    float nearWet=water*(1.-smoothstep(6.,21.,length(q-eye.xz)));
    vec2 drops=vec2(0.);
    if(nearWet>.02){
        drops=ripple(q*1.17)+ripple(mat2(1.44,.87,-.87,1.44)*q+13.);
        wobble+=drops*nearWet*.085;
    }
    col+=abs(drops.x+drops.y)*nearWet*vec3(.22,.37,.47);
    vec3 street=texture(streetMirror,puddleUV+wobble).rgb*.46;
    street+=texture(streetMirror,puddleUV-wobble*.55).rgb*.34;
    street+=texture(streetMirror,puddleUV+vec2(.001,grain*.09)).rgb*.2;
    col+=street*(.21+.46*shine)*(.31+.68*water);

    for (int i = -1; i <= 1; i += 2) {
        float s = float(i);
        vec3 side = signColor(along + s * 47.);
        float street = abs(across + distortion - s * 4.9);
        float edge = abs(across + distortion - s * 10.);
        float lamp = pow(max(0., cos(.19 * along + .08 * across + 4.*noise(q*.053))), 4.);
        col += side * (.12 + .28 * pool) * exp(-edge * .72);
        col += mix(side, vec3(1.), .17) * (.08 + .48 * lamp) * exp(-street * .67);
        float red = abs(x - s * .78);
        col += mix(pink, ice, run.w) * exp(-red * 3.6 - abs(uv.y - 2.12) * .51) * 1.74;
        float cone = abs(x - s * (.63 - .057 * uv.y));
        float head = exp(-pow(cone * 1.32 / (.45 - .29 * min(0., uv.y)), 2.));
        col += vec3(.14, .23, .28) * head * smoothstep(1.7, 5., -uv.y) *
               (1. - smoothstep(3., 23., -uv.y));
    }
    vec3 siren = mix(ice, pink, step(0., sin(run.y * 23.)));
    col += siren * 1.8 * exp(-.22 * length(q - police.xy));
    col += amber * .58 * exp(-.76 * abs(length(q - police.zw) - 8.));
    col += (1. - night()) * vec3(.27, .12, .065) * shine *
           pow(max(0., dot(reflect(-view, vec3(0, 1, 0)), sun)), 38.);
    float grime=noise(q*vec2(.82,.33)+grain*.09);
    float deposit=smoothstep(.53,.78,grime+grain*.25);
    float gutter=exp(-abs(abs(across)-8.84)*1.83);
    col=mix(col,col*vec3(.48,.37,.42),deposit*gutter);
    col+=gutter*deposit*signColor(along)*.087;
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
        col = mix(col, vec3(1., .58, .1), stripe * (.72-.43*deposit));
        col = mix(col, vec3(.87, .89, 1.), edge * (.68-.34*deposit));
        if (fract(along * .13) < .41)
            col += vec3(.36, .44, .57) * (1. - smoothstep(.053, .053 + w, abs(abs(across) - 4.73)));
    }
    if (alongJunction < 13.6 && alongJunction > 11.2 && abs(across) < 8.8)
        col += .25 * step(.52, fract(across * .98));
    if (abs(across) > 9.42)
        col += reflected * .19;
    vec3 excess=max(col-.58,vec3(0.));
    col=min(col,vec3(.58))+.39*excess/(excess+.39);
    return col;
}
void main() {
    // Differentiate short camera-relative vectors. World coordinate
    // interpolation quantises millimetre details on nearby hands.
    vec3 view = normalize(-eyeOffset);
    vec3 n = surfaceNormal(eyeOffset);
    float depth = length(eyeOffset);

    vec3 c = tint.rgb;
    if (c.b > .999 && c.g < .001 && c.r < .001) {
        finalColor = vec4(sky(-view)+spill(view,depth), 1.);
        return;
    }
    if (c.g > .999 && c.r < .001 && c.b < .001) {
        finalColor = vec4(sea(pos, view), 1.);
        return;
    }
    if (c.b > .999 && c.r > .999 && c.g < .001)
        c = asphalt(pos, view);
    else if (tint.g < .001 && abs(tint.b-.372549)<.001) {
        // Glass with a recessed interior. The cabinets and lights use different
        // depths so their parallax changes while walking past each shop.
        float id=floor(c.r*255.+.5);
        float u=dot(pos.xz,vec2(1));
        vec2 slope=vec2(dot(view.xz,n.zx),view.y)/max(.19,abs(dot(n,view)));
        vec2 back=vec2(u,pos.y)-slope*2.6;
        vec2 mid=vec2(u,pos.y)-slope*.78;
        vec3 warm=mix(vec3(1.,.42,.13),vec3(.08,.73,.97),hash(vec2(id,71.)));
        vec2 lamp=vec2(fract(back.x*.29+id*.7)-.5,back.y-2.65);
        float strip=exp(-abs(lamp.y)*8.-pow(abs(lamp.x)*2.7,6.));
        float glow=exp(-length(lamp*vec2(1.7,1.))*.94);
        vec2 rack=mid*vec2(4.6,1.69);
        float bottle=hash(floor(rack)+id);
        float shelf=step(.91,fract(rack.y));
        float goods=step(.18,fract(rack.x))*step(fract(rack.y),bottle*.67)*step(.18,mid.y)*step(mid.y,1.95);
        c=warm*(.22+strip*1.58+glow*.75)*(.52+.55*noise(back*3.));
        c=mix(c,vec3(.035,.018,.058)+.25*signColor(200.*bottle),goods*.91);
        c*=1.-.69*shelf;
        vec3 r=reflect(-view,n);
        c+=signColor(u*3.+id)*(.15+.55*pow(1.-abs(dot(n,view)),3.))*(.35+noise(r.xy*12.+id));
    } else if(abs(tint.a-249./255.)<.001) {
        // Local neon and soft skylight for the speaking characters.
        float rim=pow(1.-clamp(abs(dot(n,view)),0.,1.),2.);
        float key=clamp(dot(n,normalize(vec3(-.54,.76,.42))),0.,1.);
        float grain=hash(floor((pos.xy+pos.z*.42)*310.));
        c*=vec3(.58,.49,.61)+key*vec3(.46,.42,.31)+grain*.056;
        c+=rim*mix(ice,pink,smoothstep(-.42,.57,n.x))*.31;
        c+=vec3(.2,.28,.42)*max(n.y,0.)*.28;
    } else if(tint.a>.981 && tint.a<.998) {
        float tag=floor(tint.a*255.+.5);
        vec3 r=reflect(-view,n);
        float rim=pow(1.-clamp(abs(dot(view,n)),0.,1.),3.);
        vec2 uv=pos.xz+r.xz*(6.+7.*r.y);
        float side=dot(uv,vec2(.78,.55));
        float roof=.25+.37*noise(uv*.21);
        vec3 env=mix(vec3(.027,.023,.067),mix(vec3(.045,.31,.58),vec3(.98,.42,.28),1.-night()),smoothstep(roof-.04,roof+.02,r.y));
        float pane=noise(vec2(side*1.85,r.y*32.));
        env+=signColor(side*11.)*smoothstep(.54,.83,pane)*.74;
        env+=pow(max(0.,dot(r,sun)),87.)*vec3(1.6,.93,.62);
        env+=vec3(.89,.93,1.)*exp(-abs(r.y-.13+.085*sin(side*1.4))*34.);
        env+=mix(ice,pink,step(0.,sin(run.y*23.)))*state.z*.52;
        float ao=smoothstep(-.15,.77,pos.y);
        if(tag==251.) c=c*(.31+.38*ao)+rim*.061;
        else if(tag==252.) c=env*.84+c*.24;
        else if(tag==253.) c=c*.19+env*(.36+.54*rim);
        else c=c*(.33+.46*ao+.31*max(n.y,0.))+env*(.19+.53*rim)+vec3(.24,.36,.57)*rim;
        c*=.54+.46*ao;
    } else if (abs(tint.b - .368627) < .001 && tint.g < .001) {
        float id = c.r * 205.;
        float u = dot(pos.xz, vec2(1));
        float kind=floor(hash(vec2(id,73.))*6.);
        vec2 scale=vec2(.24+.49*hash(vec2(id,133.)),.24+.23*hash(vec2(47.,id)));
        vec2 grid=vec2(u,pos.y)*scale+hash(vec2(id,44.));
        float level=floor(grid.y);
        float band=hash(vec2(level,id));
        float stack=hash(vec2(floor(grid.x*.38),id));
        if(kind==0.)grid.x*=.44;
        if(kind==1.)grid.x*=1.6;
        if(kind==3.)grid.x+=floor(grid.y*.33)*.5;
        vec2 room=floor(grid),f=fract(grid);
        float power=hash(room+id);
        float office=hash(floor(room/vec2(3.,2.))+id+7.);
        float lamp=step(.41,power*.65+office*.35)*(.34+.46*power+.22*band);
        float curtains=step(.37,stack)*(.14+.43*hash(room.yx+id));
        vec2 pad=abs(f-.5);
        float height=kind==1.?.37:kind==5.?.15:.28;
        float width=kind==0.?.46:kind==2.?.31:.419;
        float glass=(1.-smoothstep(height-.026,height,pad.y))*
                   (1.-smoothstep(width-.027,width,pad.x));
        if(kind==4.)glass*=step(.31,band);
        vec3 accent=signColor(id*3.12);
        vec3 bulb=mix(vec3(1.,.47,.184),vec3(.24,.64,.94),smoothstep(.31,.83,office));
        vec3 reflected=reflect(-view,n);
        float mirrored=noise(vec2(reflected.x+reflected.z,reflected.y)*vec2(9.,3.)+id);
        vec3 shell=vec3(.036,.044,.083)+.078*stack+.026*band;
        c=shell*(.74+.42*noise(vec2(u*.7,pos.y*.11)));
        c+=glass*(.17*accent*mirrored+.69*bulb*lamp*(1.-curtains*step(.39,f.x)));
        c+=glass*vec3(.119,.19,.25)*exp(-abs(f.y-.34)*22.);
        c*=1.-.32*step(.482,pad.x)-.26*step(.473,pad.y);
        c+=.073*accent*(1.-smoothstep(.012,.048,abs(f.y-.107)));
        if(kind==1.||kind==4.)c+=accent*step(.92,stack)*step(.43,pad.x)*.57;
        if(kind==3.||kind==5.)c+=accent*step(.85,band)*step(.37,pad.y)*.68;
        c+=vec3(.08,.15,.24)*smoothstep(.52,.85,mirrored);
        c+=mix(ice,pink,.5+.5*n.x)*.09*abs(n.x);
        c+=.13*accent*pow(1.-clamp(abs(dot(view,n)),0.,1.),2.);
        if (pos.y < 3.6) {
            c *= .45;
            c += signColor(id * 8.) * (.5 + .3 * noise(grid)) * step(.9, f.x);
        }
    } else if (tint.a > .998 && depth < .78) {
        // Soft light from the street lamps and glass shop fronts.
        vec3 ray=reflect(-view,n);
        float nv=clamp(dot(n,view),0.,1.);
        float grazing=pow(1.-nv,3.);
        float trim=smoothstep(.17,.55,max(c.r,c.b));
        float front=clamp(dot(n,normalize(view+vec3(-.19,.88,.36))),0.,1.);
        float spec=pow(max(0.,dot(ray,normalize(vec3(-.4,.93,.15)))),24.);
        float bar=exp(-abs(ray.y+.17*ray.x-.32)*18.);
        float side=clamp(.5+.5*ray.x,0.,1.);
        vec3 rim=mix(ice,pink,side);
        c*=.58+.66*front;
        c+=vec3(1.,.83,.66)*spec*(.16+.55*trim);
        c+=rim*(.08+.58*grazing+.4*bar)*(.31+.69*trim);
        c+=ice*.15*max(n.y,0.);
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
    if(watch.z>.5){
        float beam = 1.-smoothstep(3.45,4.2,length(pos.xz-watch.xy)+max(0.,pos.y)*.34);
        c+=mix(vec3(.24,.37,.53),vec3(.56,.31,.09),watch.w)*beam;
    }
    finalColor = vec4(vapor(c, pos, view, depth), tint.a);
}
