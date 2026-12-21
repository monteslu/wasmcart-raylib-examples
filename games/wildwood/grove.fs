#version 300 es
precision highp float;
in vec3 curved;
vec3 surfaceNormal(vec3 p) {
    vec3 face = normalize(cross(dFdx(p), dFdy(p)));
    if(dot(curved,curved)<.01) return face;
    vec3 unit = normalize(curved);
    return dot(unit,face)<0. ? -unit : unit;
}
in vec3 p;
in vec4 tint;
uniform vec3 eye;
uniform float season;
uniform vec3 bark;
uniform vec3 pup;
uniform vec2 allies[4];
uniform float t;
out vec4 finalColor;
float hash(vec2 x){
    vec3 h=fract(vec3(x.xyx)*vec3(.1031,.103,.0973));
    h+=dot(h,h.yzx+33.33);
    return fract((h.x+h.y)*h.z);
}
float noise(vec2 p){
    vec2 i=floor(p),f=fract(p);
    f=f*f*(3.-2.*f);
    return mix(mix(hash(i),hash(i+vec2(1,0)),f.x),mix(hash(i+vec2(0,1)),hash(i+1.),f.x),f.y);
}
float leaves(vec2 q){
    return noise(q*.45)*.58+noise(q*1.57+t*.07)*.27+noise(q*4.)*.15;
}
void main(){
    vec3 n=surfaceNormal(p);
    vec3 l=normalize(vec3(.74,1.,-.64));
    vec3 dir=p-eye;
    float d=length(dir);
    vec3 v=dir/d;
    vec2 proj=p.xz-p.y*vec2(.74,-.64);
    float sun=smoothstep(.4,.68,leaves(proj));
    float autumn=season<0.?0.:smoothstep(-12.,31.,p.x);
    float dusk=smoothstep(1.5,4.,season);
    bool alpine=eye.y>10. && tint.a<.36 && max(abs(p.x),abs(p.z))>53.;
    if(tint.a<.01 || alpine) {
        vec2 ray=normalize(v.xz);
        vec2 cirrus=v.xz/(.31+max(v.y,0.))*vec2(2.2,6.1)+.019*t;
        float clouds=noise(cirrus)+.36*noise(cirrus*2.1)+.14*noise(cirrus*5.);
        vec3 sky=mix(vec3(.96,.82,.57),vec3(.14,.49,.72),smoothstep(-.03,.42,v.y));
        sky=mix(sky,vec3(.27,.11,.49),dusk*.66);
        sky=mix(sky,vec3(1.,.86,.75),smoothstep(.71,1.21,clouds)*.72);
        float halo=length(v-normalize(vec3(.32,.17,-1.)));
        sky+=vec3(1.,.78,.26)*(.54*exp(-6.*halo)+1.-smoothstep(.046,.048,halo));
        for(int layer=0;layer<4;layer++) {
            float j=float(layer);
            vec2 q=ray*(6.+1.7*j)+j*71.+eye.xz*(.002+.001*j);
            float ridge=.34*noise(q)+.109*noise(q*2.71)+.038*noise(q*7.2)+.013*noise(q*21.);
            float high=smoothstep(7.,16.,eye.y);
            ridge-=.09+.072*j+high*(.056+j*.035);
            ridge=mix(ridge,.57*ridge-.041-.046*j,high);
            ridge+=high*(.022*noise(q*4.+noise(q)*2.)+.021*noise(q*13.7));
            q+=high*(v.y*vec2(1.8,2.5)+.42*noise(q*3.+v.y*7.));
            vec3 rock=mix(vec3(.59,.62,.71),vec3(.09,.33,.39),j*.32);
            float snow=smoothstep(.16,.23,v.y+noise(q*17.+v.y*9.)*.064);
            rock=mix(rock,vec3(1.,.86,.83),snow*.81);
            float crag=noise(q*7.+v.y*vec2(13.,-9.))+.38*noise(q*23.+v.y*vec2(31.,14.));
            rock+=.18*crag+.13*exp(-abs(v.y+.05)*6.);
            rock=mix(rock,vec3(.88,.83,.67),high*.62*smoothstep(.04,.25,ridge-v.y));
            sky=mix(sky,rock*(1.-.22*dusk),1.-smoothstep(ridge-.002,ridge,v.y));
        }
        float mist=smoothstep(8.,14.,eye.y)*smoothstep(.16,.49,-v.y);
        sky=mix(sky,vec3(.83,.76,.57)*(1.-.24*dusk),mist);
        finalColor=vec4(sky,1.);
        return;
    }
    float rim=pow(max(0.,1.-abs(dot(n,v))),3.);
    vec3 c=tint.rgb;
    float pool=0.;
    if(tint.a<.36){
        vec2 q=p.xz;
        float w=noise(q*.55)+noise(q*1.6)*.35;
        float grain=noise(q*14.);
        float trail=abs(q.x+sin(q.y*.069)*2.4+sin(q.y*.041)*2.1+sin(q.y*.77)*.13);
        if(season>=0.){
            vec2 local=abs(q);
            float straight=min(local.x,local.y);
            float bank=min(abs(local.x-34.),abs(local.y-34.));
            float diag=abs(local.x-local.y)*.707;
            trail=min(min(straight,bank),diag)+.46*sin(.76*q.x+.83*q.y)+.23*noise(q*2.);
            float pond=length((local-18.)*vec2(.92,1.22));
            pool=step(q.x*q.y,0.)*(1.-smoothstep(8.,9.,pond+w*1.75+grain*.52));
        }
        float dirt=1.-smoothstep(2.05,3.4,trail+.87*w+.26*grain);
        c=mix(mix(vec3(.032,.19,.157),vec3(.43,.65,.15),w),vec3(.64,.402,.26)*(.8+.49*grain),dirt);
        float flecks=step(.74,grain);
        c+=flecks*vec3(.28,.19,.01);
        if(pool>0.){
            vec2 shore=q+vec2(1.24*w,.29*noise(q*1.4+t*.36));
            float flow=noise(shore*vec2(.44,3.1)+t*.37);
            float ripple=noise(vec2(q.x*.78,q.y*5.+flow*2.5)-t*.51);
            float stars=smoothstep(.78,.94,ripple);
            vec3 lake=mix(vec3(.06,.33,.49),vec3(.22,.82,.83),flow);
            lake=mix(lake,vec3(.93,.36,.58),dusk*(.22+.66*flow));
            // Broken canopy reflections and a narrow line of light on the bank.
            vec3 reflection=reflect(v,normalize(vec3(.08*(ripple-.5),1.,.14*(flow-.5))));
            float canopy=leaves(q+reflection.xz*7.+vec2(flow,ripple)*.52);
            lake=mix(lake,vec3(.03,.16,.23),smoothstep(.48,.85,canopy)*.68);
            lake+=vec3(.46,.24,.14)*(1.-abs(2.*pool-1.))*(.28+.72*ripple);
            float distanceToFeet=length(q-pup.xz);
            float swell=sin(distanceToFeet*8.-t*5.+flow*1.7);
            lake+=vec3(.32,.74,.88)*smoothstep(.67,.99,swell)*exp(-distanceToFeet*.94-pup.y);
            c=mix(c,lake+stars*vec3(1.,.92,.58),pool);
            sun=mix(sun,.74,pool);
        }
        if(season>=0.){
            for(int i=0;i<4;i++){
                vec2 foot=q-allies[i];
                float attenuation=1.-smoothstep(.01,i==2?.91:.54,dot(foot,foot));
                c*=1.-(i==2?.42:.77)*attenuation;
            }
            vec2 hoof=(abs(q.x)-4.68)*vec2(.64,0.)+vec2(0.,q.y+2.89);
            c*=1.-.68*(1.-smoothstep(.03,1.53,dot(hoof,hoof)));
        }
        vec2 offset=(p.xz-pup.xz)*vec2(1.6,1.);
        c*=1.-.82*exp(-dot(offset,offset)/(1.+.38*pup.y));
        c*=1.-.80*exp(-7.*dot(offset,offset))/(1.+pup.y);
    } else if(abs(tint.a-.97)<.003) {
        vec2 q=p.xz;
        float clump=noise(q*2.4+leaves(q)*4.4);
        float lichen=noise(q*9.+clump*3.)*.65+.35*noise(q*34.);
        c=mix(c*vec3(.36,.54,.55),c*1.2,smoothstep(.12,.93,clump));
        c+=vec3(.27,.37,.08)*smoothstep(.3,.71,lichen);
        c=mix(c,vec3(.99,.76,.31),smoothstep(.75,.92,lichen+.13*clump));
        c*=1.-.43*exp(-2.*dot(q-pup.xz,q-pup.xz));
    } else if(tint.a>.74&&tint.a<.8){
        vec2 q=vec2(p.x+.47*p.y,p.z+.71*p.y);
        float cut=noise(q*7.3)+.44*noise(q*2.3);
        float groups=noise(q*1.85+noise(q*3.4));
        if(cut+.61*groups<.63+.25*rim)discard;
        c*=.72+.53*groups;
        c*=.52+.44*smoothstep(.35,1.18,cut);
    } else if(tint.a>.59&&tint.a<.67){
        vec3 q=p-pup;
        vec2 uv=vec2(q.x+.71*q.z,q.y-.26*q.z);
        float hair=noise(uv*vec2(146.,65.)+1.6*noise(uv*27.));
        float gloss=pow(max(.0,dot(n,normalize(l-v))),12.);
        c*=.83+.17*hair;
        c+=vec3(.25,.15,.065)*rim+.076*gloss;
        sun=.61;
    } else if(tint.a>.87&&tint.a<.94){
        // layered grain along the trunk
        float bark=noise(p.xz*14.+p.y*.29)+.5*noise(p.xz*30.);
        c*=.52+.62*bark;
        c=mix(c,vec3(.14,.38,.1),.84*(1.-smoothstep(.1,1.8,p.y+.75*bark)));
    }
    if(tint.a>.68&&tint.a<.85&&p.y>2.){
        c=mix(c,vec3(1.,.1+.49*c.g,.035),autumn*.86);
    }
    if(tint.a>.68 && tint.a<.85){
        float transmitted=max(0.,dot(v,l));
        c+=vec3(.41,.24,.086)*transmitted*transmitted*sun;
    }
    if(tint.a>.94) sun=max(sun,.65);
    float dif=max(.0,dot(n,l));
    vec3 rgb=c*(vec3(.48,.62,.84)+sun*vec3(1.,.79,.38)*(.36+.94*dif));
    rgb+=vec3(1.,.78,.35)*rim*(.055+.30*sun);
    if(tint.a>.51&&tint.a<.57) rgb=c*1.22;
    vec3 haze=mix(vec3(.36,.67,.67),vec3(1.,.92,.58),smoothstep(-.42,.82,v.x+v.y*2.));
    haze=mix(haze,vec3(.95,.48,.67),dusk*.63);
    rgb=mix(rgb,haze,smoothstep(4.,58.,d));
    // Integrate short, staggered intervals through gaps in the tree canopy.
    float beams=0.;
    vec2 origin=eye.xz-eye.y*vec2(.74,-.64);
    for(int i=0;i<7;i++){
        vec2 q=mix(origin,proj,(float(i)+hash(gl_FragCoord.xy))/7.);
        beams+=smoothstep(.62,.9,noise(q*.39+t*.014));
    }
    rgb+=vec3(1.,.86,.47)*beams*.103*min(1.,d*.058);
    float sheen=pow(max(0.,dot(v,l)),9.)*(.22+beams*.14);
    if(p.y>8.) {
        sheen*=.24;
        rgb*=.78;
    }
    rgb+=vec3(1.,.75,.36)*sheen;
    if(pool>0.)rgb=mix(rgb,rgb*vec3(.71,.81,.91),pool);
    rgb=mix(rgb,rgb*vec3(.95,.65,.79)+vec3(.085,.017,.115),dusk);
    if(bark.y>0.){
        float ring=abs(length(p.xz-bark.xz)-bark.y);
        rgb+=vec3(.18,.91,1.)*(1.-bark.y/8.)*exp(-ring*2.1-abs(p.y)*.72);
    }
    if(season>=0.) {
        // Preserve warm highlights through the final bloom pass.
        rgb*=.86;
        rgb=rgb/(1.+.21*max(rgb-.54,vec3(0.)));
    }
    finalColor=vec4(rgb,1.);
}
