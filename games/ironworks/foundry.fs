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
uniform vec4 blast;
uniform vec4 stacks[13];
uniform float clock;
uniform float zone;
out vec4 finalColor;
float hash(vec2 p){
 vec3 q=fract(p.xyx*vec3(.1031,.1030,.0973));q+=dot(q,q.yzx+33.33);
 return fract((q.x+q.y)*q.z);
}
float grain(vec2 p){
 vec2 f=fract(p),q=floor(p);f=f*f*(3.-2.*f);
 return mix(mix(hash(q),hash(q+vec2(1,0)),f.x),mix(hash(q+vec2(0,1)),hash(q+1.),f.x),f.y);
}
float billow(vec2 p){
 float f=0.,a=.5;
 for(int i=0;i<5;i++){f+=grain(p)*a;p=mat2(1.62,-1.34,1.34,1.62)*p+4.;a*=.53;}
 return f;
}
void main(){
 vec3 eye=vec3(0.,5.,17.);
 vec3 view=normalize(eye-pos),n=surfaceNormal(pos);
 vec3 heat=zone==1.?vec3(.056,.67,1.):zone==2.?vec3(1.,.32,.54):
           zone==3.?vec3(.62,.21,1.):vec3(1.,.234,.044);
 vec3 c=tint.rgb;
 if(tint.a>.815 && tint.a<.84){
   float x=abs(pos.x)-9.3;
   float h=pos.y+1.5;
   vec2 q=vec2(pos.x*1.42,pos.y-.93*clock);
   float body=billow(q*.74+vec2(.2*clock,0.));
   float scatter=billow(q+body*2.4);
   float lobe=1.-smoothstep(.3,2.85,abs(x+.45*sin(h+clock)+body-.58));
   float opacity=smoothstep(.42,.94,scatter)*lobe*(1.-smoothstep(1.,9.,h))*.75;
   vec3 smoke=mix(vec3(.12,.13,.18),vec3(.76,.55,.45),body);
   smoke+=heat*1.4*exp(-h*.63);
   finalColor=vec4(smoke,opacity);
   return;
 }
 if(tint.a>.53 && tint.a<.8){
   vec3 q=pos+clock*vec3(-.84,-3.82,.26);
   float f=grain(q.xy*1.69+q.z*.6)+.6*grain(q.yz*4.2);
   float edge=max(0.,1.-abs(dot(view,n)));
   float opacity=tint.a>.74 ? .8 : (tint.a-.56)*6.;
   vec3 hot=tint.b>.6 ? vec3(.02,.74,1.25) : vec3(1.42,.31,.02);
   vec3 fire=mix(vec3(.12,.056,.1),hot,smoothstep(.45,.94,f+edge*.25))+vec3(.94)*edge*edge;
   finalColor=vec4(fire,clamp(opacity*(.17+.61*edge+smoothstep(.72,1.35,f)*.65),0.,1.));
   return;
 }
 if(tint.a<.5){
   vec2 p=tint.a<.3?pos.xz*.53:vec2(pos.x*2.1,pos.y*.24);
   p.y+=clock*(tint.a<.3?-.23:2.4);
   float flow=billow(p*.61+vec2(clock*.09,0.));
   float f=billow(p+flow*3.);
   float crust=smoothstep(.02,.23,abs(.57-f));
   vec3 lava=mix(vec3(1.8,.77,.14),vec3(.99,.075,.006),crust);
   if(zone==1.) {
     float foam=smoothstep(.59,.82,f+.065*sin(flow*32.));
     float sheen=pow(max(0.,1.-abs(f-.6)*4.),6.);
     c=mix(vec3(.012,.079,.17),vec3(.04,.46,.52),f)+heat*(foam+.42*sheen);
     if(tint.a<.3) c*=.46+.25*sin(p.x+f*4.);
     else c+=vec3(.74,.88,1.)*(foam*.41+.14);
   } else if(zone>1.) {
     float streak=pow(max(0.,1.-abs(flow-.57)*4.),5.);
     c=vec3(.015,.022,.074)+heat*(.12+streak*.26+f*.15);
     c+=heat*exp(-abs(pos.z-1.4)*2.)*.4;
   } else if(tint.a<.3){
     c=mix(lava,vec3(.13,.036,.048),smoothstep(.13,.18,abs(.49-f)+.11*(flow-.5)));
     c*=.4+.19*grain(p*3.);
     c+=vec3(1.,.62,.09)*pow(clamp(1.-abs(.57-f)*27.,0.,1.),4.)*.44;
     float reflection=abs(abs(pos.x)-9.3+.5*sin(pos.z+flow*6.));
     c+=heat*.6*exp(-reflection*2.);
     c*=.38+.62*smoothstep(.9,3.,abs(pos.z));
     c+=heat*.18*smoothstep(.77,1.,flow);
   }else c=lava;
 }else if(tint.a>.99){
   vec2 uv=pos.xy+vec2(pos.z*.34,pos.z*.79);
   float rust=grain(uv*3.)*.4+grain(uv*11.)*.4+.2*hash(floor(uv*90.));
   float age=smoothstep(.65,.78,rust);
   vec3 h=normalize(vec3(-.76,.68,.27));
   vec3 r=reflect(-view,n);
   c=mix(c,vec3(.45,.17,.06),age*.74);
   c*=vec3(.38,.48,.66)+max(dot(n,h),0.)*vec3(1.,1.16,1.24);
   c*=.44+rust*.77;
   vec2 steel=uv*vec2(.87,26.);
   float brush=grain(steel*5.1);
   c+=vec3(.29,.36,.54)*pow(max(dot(r,h),0.),3.)*brush;
   float band=pow(max(0.,1.-abs(.22+r.y)*3.4),8.);
   c+=vec3(.64,.72,.85)*(.13+.58*brush)*band;
   // Furnace light moves over raised rims, including the underside of the gun.
   float flame=.76+.17*sin(4.3*clock+pos.x)+.09*cos(clock*9.-pos.z);
   c+=heat*flame*(.055+.28*max(0.,-n.y))*exp(-abs(pos.y)*.38);
   c*=.77+.23*smoothstep(.02,.44,abs(pos.y));
   if(abs(pos.x)<9.4&&pos.z<1.49&&pos.z>-.98&&pos.y<8.){
       float shadow=0.; float glow=0.;
       for(int i=0;i<13;i++){
           vec4 stack=stacks[i];
           float dx=abs(pos.x-stack.x);
           if(stack.z>0. && dx<2.){
               if(pos.y<.058 && pos.z>.42){
                   float y=stack.y;
                   float reach=.46+stack.z*.14;
                   shadow=max(shadow,exp(-max(0.,dx-.45)*4.-abs(y)*1.7-max(0.,pos.z-reach)*5.));
               }
               if(stack.w>0.)glow=max(glow,exp(-3.*length(vec2(dx,stack.w-pos.y))));
           }
       }
       c*=1.-.81*shadow;
       c+=vec3(.02,.73,.93)*glow*.47;
   }
   c+=vec3(.9,.94,1.)*pow(max(dot(r,h),0.),23.)*(1.-rust);
   c+=heat*(.06+.52*max(-r.y,0.)+.5*max(-n.y,0.))/(.61+abs(pos.y+.6)*.47);
   c+=vec3(.74,.82,.82)*pow(max(0.,1.-abs(dot(view,n))),4.)*.38;
   c+=vec3(.72,.92,1.)*exp(-abs(r.y-.03)*41.)*.32;
   c+=heat*.59*exp(-abs(abs(pos.x)-9.)*.57);
   if(tint.b>.75 && tint.r<.3)c+=vec3(.05,.3,.53);
 }
 vec3 source=blast.xyz-pos;
 float pulseDist=length(source);
 float lobe=pow(max(dot(reflect(-view,n),normalize(source)),0.),12.);
 float bounce=abs(blast.w)*(.35*lobe+.11*max(0.,dot(n,normalize(source))))/(1.+.21*pulseDist);
 c+=bounce*(blast.w<0.?vec3(.03,.87,1.):vec3(1.,.44,.1));
 c+=(blast.w<0.?vec3(.07,.76,1.):vec3(1.,.65,.25))*abs(blast.w)/(1.+dot(pos-blast.xyz,pos-blast.xyz));
 float steam=exp(-abs(pos.y-2.)*.41)*.34;
 vec3 fog=mix(zone==2.?vec3(.27,.11,.28):zone==3.?vec3(.06,.03,.14):vec3(.093,.146,.215),heat,steam);
 if(zone>0. && tint.a>.99) {
    float grazing=pow(1.-abs(dot(view,n)),3.);
    c+=heat*(.12+.24*grazing)*max(.0,dot(n,normalize(vec3(.35,.79,-.25))));
 }
 float depth=max(0.,-pos.z-1.);
 c=mix(c,fog,1.-exp(-depth*.046));
 if(depth>1.) {
   float smoke=billow(pos.xy*.42+vec2(pos.z*.4,clock*-.27));
   float shaft=exp(-abs(pos.x-.39*pos.y+1.59)*1.7);
   c+=vec3(.27,.43,.62)*shaft*smoke*.66;
   c+=mix(vec3(.12,.28,.53),heat,steam*2.)*smoothstep(.6,1.,smoke)*.34;
 }
 finalColor=vec4(c,1.);
}
