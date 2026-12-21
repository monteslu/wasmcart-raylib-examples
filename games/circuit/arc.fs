#version 300 es
precision highp float;

// A glass floor hangs above a spinning accelerator. Distances and velocities
// are expressed in the same logical coordinates as the moving rail hitboxes.
uniform vec4 bounds;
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
    // Uneven lengths of copper bus bar and reflected light in the chamber.
    vec2 d=abs(p)-bounds.zw*.5;
    float edge=max(d.x,d.y);
    if(edge>0.) {
        col*=.44;
        col+=hue*.49*exp(-edge*.15);
        col+=vec3(.22,.32,.4)*belt(edge-5.,1.);
        col+=hue*.44*belt(edge-8.,.4);
    } else {
        float inner=sin(a*3.+t*.68+r*.047+field*5.)*.5+.5;
        col+=hue*(.21+.3*inner)*exp(-.023*abs(r-51.))*field;
        col+=cold*(.1+.13*sin(t*2.))*exp(-.042*r);
        // Each orbit is a unique broken arc, with an asymmetric lit nose.
        for(int i=0;i<4;i++){
            float j=float(i);
            float radius=44.+j*(12.+4.*j);
            float angle=a+(i%2==0?1.:-1.)*t*(.11+j*.068)+j*1.72;
            float sweep=smoothstep(-.76,-.69,cos(angle)+.23*sin(angle*2.));
            float ring=r-radius;
            vec3 copper=mix(hue,cold,cos(j)*.5+.5);
            col*=1.-sweep*belt(ring,3.+j*.72)*.72;
            col+=sweep*copper*(.16*belt(ring+2.,.7)+.19*spark(ring-2.,1.));
            col+=sweep*copper*.51*exp(-abs(ring)*.7)*pow(max(cos(angle-.86),0.),41.);
        }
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
