#version 300 es
precision highp float;
in vec3 pos;
in vec4 tint;
uniform vec4 blast;
uniform float clock;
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
 vec3 view=normalize(eye-pos),n=normalize(cross(dFdx(pos),dFdy(pos)));
 vec3 heat=vec3(1.,.234,.044);
 vec3 c=tint.rgb;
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
   if(tint.a<.3){
     c=mix(lava,vec3(.13,.036,.048),smoothstep(.13,.18,abs(.49-f)+.11*(flow-.5)));
     c*=.49+.24*grain(p*3.);
   }else c=lava;
 }else if(tint.a>.99){
   vec2 uv=pos.xy+vec2(pos.z*.34,pos.z*.79);
   float rust=grain(uv*3.)*.4+grain(uv*11.)*.4+.2*hash(floor(uv*90.));
   float age=smoothstep(.65,.78,rust);
   vec3 h=normalize(vec3(-.76,.68,.27));
   vec3 r=reflect(-view,n);
   c=mix(c,vec3(.45,.17,.06),age*.74);
   c*=vec3(.38,.48,.66)+max(dot(n,h),0.)*vec3(1.,1.16,1.24);
   c*=.57+rust*.8;
   c+=vec3(.9,.94,1.)*pow(max(dot(r,h),0.),23.)*(1.-rust);
   c+=heat*(.06+.52*max(-r.y,0.)+.5*max(-n.y,0.))/(.61+abs(pos.y+.6)*.47);
   c+=vec3(.74,.82,.82)*pow(max(0.,1.-abs(dot(view,n))),4.)*.38;
   c+=vec3(.72,.92,1.)*exp(-abs(r.y-.03)*41.)*.32;
   c+=heat*.59*exp(-abs(abs(pos.x)-9.)*.57);
   if(tint.b>.75 && tint.r<.3)c+=vec3(.05,.3,.53);
 }
 c+=(blast.w<0.?vec3(.07,.76,1.):vec3(1.,.65,.25))*abs(blast.w)/(1.+dot(pos-blast.xyz,pos-blast.xyz));
 float steam=exp(-abs(pos.y-2.)*.41)*.34;
 vec3 fog=mix(vec3(.093,.146,.215),vec3(.91,.285,.048),steam);
 float depth=max(0.,-pos.z-1.);
 c=mix(c,fog,1.-exp(-depth*.045));
 finalColor=vec4(c,1.);
}
