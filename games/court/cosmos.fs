#version 300 es
precision highp float;
uniform vec2 viewport;
uniform vec4 matchState; // clock, rally, serving, power
uniform vec4 flight; // ball coordinates and velocity
uniform vec4 players; // two teams' scores and last contact side

out vec4 finalColor;
float hash(vec2 p){
    vec3 q=fract(p.xyx*vec3(.1637,.1093,.1379));
    q+=dot(q,q.yxz+29.94);
    return fract((q.x+q.z)*q.y);
}
float noise(vec2 p){
    vec2 i=floor(p),f=fract(p);
    f=f*f*(3.-2.*f);
    return mix(mix(hash(i),hash(i+vec2(1.,0.)),f.x),mix(hash(i+vec2(0.,1.)),hash(i+1.),f.x),f.y);
}
float cloud(vec2 p){
    float f=0.,w=.5;
    for(int i=0;i<5;i++){
        f+=w*noise(p);w*=.51;
        p=mat2(1.65,1.23,-1.23,1.65)*p+9.;
    }
    return f;
}
const vec3 teal=vec3(.07,.83,.94),magenta=vec3(1.,.14,.49);
// Gas giant viewed through an inclined dust belt. The rear half of the
// belt is occulted by the globe, the front half casts a shadow across it.
vec3 giant(vec3 sky, vec2 p, float t, float late){
    vec2 d=(p-vec2(454.+44.*sin(.061*t),148.+13.*cos(.093*t)))/104.;
    d=mat2(.939,.344,-.344,.939)*d;
    float r=length(d);
    float belt=length(d*vec2(1.,4.75));
    vec3 gold=mix(vec3(1.,.47,.24),vec3(.25,.93,.97),late);
    vec3 ice=vec3(.62,.54,1.);
    sky+=gold*.28*exp(-abs(r-1.)*5.);
    if(r<1.){
        float z=sqrt(max(0.,1.-r*r));
        float light=max(0.,dot(vec3(d,z),normalize(vec3(-.68,-.7,.25))));
        vec2 coord=vec2(atan(d.x,z)+t*.064,d.y-.19*z);
        float curl=cloud(coord*vec2(3.,7.));
        float gas=cloud(vec2(coord.x*3.,coord.y*37.+3.5*curl));
        float soft=cloud(vec2(coord.x,coord.y*12.+curl));
        vec3 bands=mix(vec3(.27,.09,.43),gold,soft);
        bands=mix(bands,vec3(1.,.87,.74),smoothstep(.33,.84,gas));
        float shadow=length(vec2(d.x,(d.y+.6*z)*4.75));
        light*=.44+.56*smoothstep(0.,.14,abs(shadow-1.67)-.35);
        sky=bands*(.13+.88*sqrt(light))+vec3(.032,.022,.128);
        sky+=mix(ice,gold,light)*pow(1.-z,3.)*.78;
    }
    if((d.y>0.||r>=1.)&&belt<2.57&&belt>1.21){
        float dust=noise(vec2(belt*115.,72.));
        float lane=noise(vec2(belt*13.,2.));
        float body=smoothstep(1.21,1.46,belt)*(1.-smoothstep(1.94,2.55,belt));
        body*=.16+.84*smoothstep(.008,.041,abs(belt-1.96));
        vec3 rings=mix(ice,gold,lane)*(.36+.56*dust+.42*lane);
        rings+=gold*.56*exp(-abs(belt-2.13)*114.);
        sky=mix(sky,rings,body*(.78-.48*smoothstep(.6,1.35,d.x)));
    }
    return sky;
}
void main(){
    vec2 uv=gl_FragCoord.xy/viewport;
    uv.y=1.-uv.y;
    vec2 p=uv*vec2(800.,450.);
    float t=matchState.x;
    vec3 color=vec3(0.);
    vec3 home=p.x<400.?teal:magenta;
    float cheer=min(1.,matchState.y*.115+matchState.w*.5+matchState.z*.69);
    float score=players.x+players.y;
    float late=clamp(score*.1,0.,1.);
    float arc=pow(abs(p.x-400.)*.0025,2.);
    float rows=p.y+33.*arc;
    if(rows<=311.){
        float mask=1.-smoothstep(.39,.66,uv.y);
        float fog=smoothstep(.11,.67,uv.y);
        vec3 horizon=mix(vec3(.98,.31,.32),vec3(.12,.65,.84),late);
        vec2 drift=uv*vec2(4.,9.)+vec2(.036*t,.21*sin(t*.47+uv.x*4.));
        float vapour=cloud(drift);
        float haze=cloud(drift*2.+vapour*3.6);
        color=mix(vec3(.018,.008,.081),vec3(.26,.057,.44),fog);
        color+=mix(magenta,teal,haze)*vapour*haze*.67;
        color+=step(.999,hash(floor(p*.87)))*mask*(.6+.32*sin(t*3.+p.x));
        color=giant(color,p,t,late);
        color=mix(color,horizon,fog*fog*.9);
        float wisps=abs(p.y-216.-23.*(vapour-.45)-13.*(haze-.4));
        color+=horizon*.5*exp(-wisps*.093)*smoothstep(.3,.65,haze);
        if(p.y>136.){
            // Uneven ridgelines, ice lit on the western slopes.
            for(int j=0;j<3;j++){
                float k=float(j);
                float x=p.x+(.46-.35*k)*(p.y-200.)+8.*haze;
                float ridge=cloud(vec2(x*(.012+.004*k)+21.*k,6.2*k+p.y*.006));
                float h=207.+31.*k+96.*(.51-ridge)+33.*sin(.009*p.x+1.5*k);
                float dy=p.y-h;
                float rim=smoothstep(.37,.65,noise(vec2(x*.064,p.y*.026+k*11.)));
                vec3 rock=mix(vec3(.20,.056,.31),vec3(.026,.024,.11),k*.44);
                rock+=horizon*(.15+.53*rim)*exp(-max(dy,0.)*.049);
                color=mix(color,rock,smoothstep(-.6,.55,dy));
            }
        }
        color+=home*(.08+cheer*.12)*exp(-abs(rows-289.)*.049);
    }
    if(p.y>130.){
        float side=sign(p.x-400.);
        float beam=abs(p.x-400.-side*(329.-(339.-p.y)*(.48+.21*sin(t*.63+side))));
        color+=home*(.095+cheer*.13)*exp(-beam*.041)*smoothstep(134.,320.,p.y);
    }
    if(rows>311.){
        // Broad pools of color and offset seats break up the grandstand.
        float region=cloud(vec2(p.x*.019,rows*.047));
        color=vec3(.028,.023,.082)+.07*home*region;
        if(rows<314.)color+=home*.68;
        float row=rows+noise(p*.015)*5.;
        float band=floor((row-314.)/16.);
        float stride=9.5+band*.85+hash(vec2(2.,band))*4.;
        float x=p.x/stride+hash(vec2(band,7.))*13.;
        vec2 seat=vec2(floor(x),band);
        float id=hash(seat);
        float wave=sin(t*4.8+id*7.+p.x*.009);
        vec2 q=vec2(fract(x)-.5,fract((row-314.)/16.)-.55);
        q.y+=.15*wave+.13*cheer*wave+.18*(region-.47);
        q.x+=.14*(id-.5);
        float stripe=hash(seat+128.);
        if(rows>314.&&stripe>.14){
            vec3 jersey=mix(vec3(.063,.06,.19),home,id*.42+.14);
            float face=length(q*vec2(.92,1.15));
            if(face<.23+.13*stripe)color=jersey*(1.-q.y*1.7);
            if(q.y>.19&&abs(q.x)<.29+id*.21)color=jersey*.52;
            if(id<.36&&abs(q.x)<.27&&abs(q.y+.09)<.07)color=jersey*1.37;
            if(abs(abs(q.x)-.107)<.036 && abs(q.y)<.037)color=home*.84;
            if(stripe>.74&&abs(q.x-.31+q.y*.22*wave)<.045&&abs(q.y+.17)<.22)
                color=mix(home,vec3(.74,.73,.41),id)*(.7+.27*wave);
        }
        color*=(.29+.33*region+cheer*.16);
        if(rows>371.)color*=exp(-(rows-371.)*.07);
        color+=home*.57*exp(-abs(rows-313.)*.31);
    }
    float reflected=abs(flight.x-p.x)+.58*abs(384.-p.y);
    color+=vec3(.66,.39,.09)*exp(-reflected*.023)*smoothstep(140.,380.,flight.y);
    finalColor=vec4(color,1.);
}
