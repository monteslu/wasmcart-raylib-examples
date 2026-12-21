#version 300 es
precision highp float;

// A glass floor hangs above a spinning accelerator. Distances and velocities
// are expressed in the same logical coordinates as the moving rail hitboxes.
uniform vec4 bounds;
uniform vec4 sentinel; // Eye position, phase (zero in versus), stun time
uniform vec4 phase; // time, round, slow field, round break
uniform vec4 pilots[4];
uniform vec4 neon[4];
uniform vec4 sweeps[8];
out vec4 finalColor;

float hash(vec2 p) {
    vec3 h=fract(p.xyx*vec3(.137,.103,.093));
    h+=dot(h,h.yzx+17.31);
    return fract((h.x+h.y)*h.z);
}
float noise(vec2 p){
    vec2 i=floor(p),f=fract(p);
    f=f*f*(3.-2.*f);
    return mix(mix(hash(i),hash(i+vec2(1.,0.)),f.x),
               mix(hash(i+vec2(0.,1.)),hash(i+1.),f.x),f.y);
}
float cloud(vec2 p) {
    float f=0.,weight=.52;
    for(int j=0;j<5;j++){
        f+=weight*noise(p);
        p=mat2(1.87,1.29,-1.29,1.87)*p+9.17;
        weight*=.5;
    }
    return f;
}
float spark(float d,float radius){return radius/(abs(d)+radius);}
float belt(float d,float w){return 1.-smoothstep(w,w+.75,abs(d));}

// Looking down through the glass into a superconducting flywheel. Different
// depth planes follow the surviving pilots as they cross the arena.
vec3 reactor(vec2 p,float t,float grit,vec3 led,vec3 copper){
    float r=length(p);
    float a=atan(p.y,p.x);
    float spin=t*.54;
    vec3 color=vec3(.018,.033,.066);
    float dark=cos(a-spin*.13)*.5+.5;
    float light=pow(.5+.5*cos(a-.73+sin(a*3.)*.38),7.);
    // Induction chamber and its moving magnet.
    float swirl=cloud(normalize(p+vec2(.001))*(r*.042+1.)+vec2(t*.45,t*.5));
    float plasma=pow(max(0.,1.-abs(.63-swirl)*3.),4.);
    color+=led*(.19+.38*plasma)*exp(-abs(r-47.)*.044);
    color+=vec3(.15,.21,.32)*exp(-r*.084);
    color+=copper*pow(.5+.5*sin(a*2.+r*.126-t*2.+swirl*5.),9.)*exp(-abs(r-36.)*.073)*.45;
    for(int i=0;i<3;i++){
        float j=float(i);
        float route=a+(i==1?spin:-spin)*(.84+j*.38)+j*1.7;
        float radius=56.+j*26.+j*j*4.;
        float d=r-radius;
        float segment=cos(route)+sin(route*2.4+j)*.25;
        float end=step(.24-j*.23,segment);
        float metal=step(-.72,segment);
        vec3 chrome=mix(vec3(.04,.08,.15),vec3(.33,.46,.51),light+grit*.16);
        float bevel=exp(-abs(d+7.)*.9)+.53*exp(-abs(d-9.)*.85);
        color*=1.-metal*.74*belt(d-4.,10.);
        color+=metal*(chrome*(.63+.37*dark)*belt(d,8.)+bevel*(.28+light)*chrome);
        float arc=end*belt(d-2.,1.63);
        vec3 lens=i==1?copper:led;
        color+=lens*(.56*arc+end*.23*exp(-abs(d)*.17));
        color+=vec3(.29,.52,.6)*metal*belt(d+4.,.24)*light;
        color+=lens*.5*exp(-.055*abs(d))*pow(.5+.5*sin(route+.36),46.);
    }
    // Electrical leads curve toward four separate terminals.
    vec2 panel=abs(p);
    float trace=abs(panel.y-24.-.46*max(0.,242.-panel.x)-9.*sin(p.x*.018));
    float link=smoothstep(126.,159.,abs(p.x))*(1.-smoothstep(308.,366.,abs(p.x)));
    color*=1.-link*.64*belt(trace,9.);
    color+=link*(copper*(.32+.31*pow(.5+.5*cos(.043*r-2.*t),10.))*belt(trace-3.,1.)+vec3(.16,.21,.26)*belt(trace-8.,.57));
    return color;
}

void main(){
    vec2 px=vec2(gl_FragCoord.x,1080.-gl_FragCoord.y)/2.4;
    vec2 p=px-vec2(400.,239.);
    float t=phase.x;
    vec2 local=p*vec2(.84,1.);
    float r=length(local), a=atan(local.y,local.x);
    float style=sin(phase.y*2.34+1.);
    vec3 cold=mix(vec3(.11,.46,.96),vec3(.15,.76,.79),phase.z);
    vec3 ember=mix(vec3(.75,.14,.54),vec3(.66,.32,.97),.5+.5*style);
    vec3 hue=mix(cold,ember,.5+.5*sin(a*2.+t*.5));
    float turn=.35*sin(t*.33)+.002*r+.47;
    vec2 swirl=mat2(cos(turn),sin(turn),-sin(turn),cos(turn))*local;
    vec2 uv=swirl*.013+vec2(-.16,.07)*t;
    float f=cloud(uv+.43*noise(uv*.82));
    float field=cloud(uv*1.43+f*3.-.083*t);
    vec3 col=vec3(.018,.019,.075)+.19*hue*field*field;
    col+=mix(ember,cold,f)*(.11+.24*f)*exp(-8.*abs(field-.58));
    col+=vec3(.6,.8,1.)*step(.9977,hash(floor(px*.91)))*(.18+.13*sin(px.x+t));
    vec2 pull=vec2(0.);
    for(int i=0;i<4;i++) if(pilots[i].w>0.)pull+=(pilots[i].xy-vec2(400.,239.))*.019;
    vec3 brass=mix(vec3(1.,.29,.07),vec3(.88,.21,.71),.34+.31*style);
    vec3 engine;
    if(sentinel.z>0.){
        // An orbital foundry. The glass spans two turbine halves above the
        // glowing limb of a storm planet. The gantry follows the eye in depth.
        vec2 eye=px-sentinel.xy;
        vec2 offset=p+pull-vec2(.09*(sentinel.x-400.),-22.);
        vec3 amber=mix(vec3(.97,.37,.05),vec3(.98,.05,.15),.5*(sentinel.z-1.));
        if(sentinel.w>0.) amber=vec3(.06,.98,.77);
        vec3 ice=mix(vec3(.05,.56,1.),vec3(.53,.17,.97),.36*(sentinel.z-1.));
        vec2 planet=px-vec2(278.,1007.);
        float altitude=length(planet)-819.;
        float cloudbank=cloud(vec2(planet.x*.008+t*.1,altitude*.04)+field*1.4);
        float terminator=exp(-abs(planet.x+130.)*.004);
        vec3 weather=mix(ice,vec3(.94,.34,.25),terminator);
        float limb=exp(-abs(altitude)*.037);
        vec3 air=weather*(.52*limb+1.12*exp(-abs(altitude)*.28));
        air+=weather*terminator*exp(-abs(altitude)*.011)*(.14+cloudbank*.49);
        if(altitude<0.){
            air+=ice*(.044+.52*cloudbank*cloudbank);
            air+=vec3(1.,.57,.19)*smoothstep(.65,.91,field+.2*cloudbank)*step(.86,hash(floor(px*.71)));
        }
        engine=air+col*1.35;
        float rr=length(offset*vec2(.87,1.));
        float arc=rr-284.;
        float u=atan(offset.y,offset.x);
        float shine=.45+.42*sin(u*4.+field+t*.17);
        float seam=abs(arc);
        if(seam<22.){
            engine*=.21;
            engine+=vec3(.13,.20,.32)*(.22+shine*field);
            engine+=ice*(.64*belt(arc+19.,1.8)+.16*belt(arc+15.,.73));
            engine+=amber*pow(.5+.5*cos(u*3.+t),11.)*belt(arc-8.,3.5);
            engine+=vec3(.46,.51,.62)*shine*belt(arc-18.,1.);
        }
        engine+=ice*.28*exp(-abs(arc+19.)*.07);
        // The spindle and a hot reflection underneath the floating machine.
        float weight=1.-smoothstep(112.,143.,length(offset));
        if(weight>0.)engine=mix(engine,reactor(offset,t,field,ice,amber),.71*weight);
        float halo=length((eye-vec2(0.,19.))*vec2(.52,1.));
        engine*=.98-.78*exp(-halo*halo*.00026);
        engine+=amber*(.68*exp(-halo*.016)+.16*exp(-abs(eye.x+11.*field)*.063)*field);
        col+=weather*.05;
        hue=ice;
    }else engine=reactor(p+pull,t,field,cold,brass);
    vec2 d=abs(px-bounds.xy-bounds.zw*.5)-bounds.zw*.5;
    float edge=max(d.x,d.y);
    if(edge>0.){
        col*=.48;
        col+=engine*.55;
        col+=hue*.55*exp(-edge*.09);
        col+=vec3(.27,.36,.47)*belt(edge-5.,.75);
        col+=brass*.47*belt(edge-9.,.6);
        col+=vec3(.13,.16,.23)*belt(edge-14.,2.3);
    } else {
        col=engine*.68+col*.39;
        float streak=abs(p.x*.45+p.y+57.+7.*field);
        col+=vec3(.05,.073,.096)*exp(-streak*.024);
        col+=hue*(.19*exp(edge*.055)+.35*exp(edge*.52));
        col+=.065*vec3(.27,.84,.88)*sin(r*.076-2.6*t+field*2.)*phase.z;
        for(int i=0;i<4;i++){
            if(pilots[i].w<=0.)continue;
            vec2 offset=px-pilots[i].xy;
            float lift=pilots[i].z;
            float dist=length(offset);
            col+=neon[i].rgb*.5/(1.+dist*dist*.00098+lift*.025);
            col+=neon[i].rgb*.25*exp(-abs(dist-23.-lift*.56)*.29);
        }
        for(int i=0;i<8;i++){
            vec4 rail=sweeps[i];
            if(rail.y==0. || rail.w>0.)continue;
            float gap=(mod(rail.z,2.)>.5?px.x:px.y)-rail.x;
            vec3 color=rail.z>.5?vec3(1.,.07,.36):vec3(1.,.54,.08);
            if(rail.z>1.5)color=vec3(.61,.31,1.);
            float reach=sign(rail.y)*gap;
            col+=color*(.44*exp(-abs(gap)*.065)+
                   .17*field*exp(-abs(reach+29.)*.041));
        }
    }
    float grain=hash(floor(gl_FragCoord.xy));
    finalColor=vec4(col+vec3(.025*(grain-.5)),1.);
}
