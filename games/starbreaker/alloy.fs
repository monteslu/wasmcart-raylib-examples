#version 300 es
precision highp float;
in vec3 pos;
in vec4 tint;
uniform vec3 eye;
out vec4 finalColor;
uniform float travel;
float hash(vec2 q){
 vec3 a=fract(q.xyx*vec3(.1031,.103,.0973));
 a+=dot(a,a.yzx+33.33);
 return fract((a.x+a.y)*a.z);
}
float noise(vec2 p){
 vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);
 return mix(mix(hash(i),hash(i+vec2(1,0)),f.x),mix(hash(i+vec2(0,1)),hash(i+1.),f.x),f.y);
}
vec3 basalt(vec3 n,vec3 sun,float rim){
 vec2 p=pos.xy+vec2(.41,.53)*mod(pos.z-travel,169.);
 float grain=.6*noise(p*1.7)+.3*noise(p*8.)+.1*noise(p*37.);
 float seam=abs(sin(p.y*13.+p.x*6.+grain*5.));
 float patina=smoothstep(.4,.9,grain);
 vec3 rock=mix(vec3(.14,.105,.19),vec3(.66,.48,.39),patina)*(.65+grain*.64-.22*smoothstep(.8,.99,seam));
 vec2 u=p*.98, f=fract(u)-.5;
 float a=hash(floor(u));
 float crater=length(f+(vec2(a,hash(floor(u)+44.))-.5)*.33)+.05*grain;
 if(a>.45)rock*=.56+.44*smoothstep(.17,.26,crater)+.55*exp(-63.*abs(crater-.25));
 vec3 light=vec3(.2,.25,.45)+vec3(.96,.74,.48)*max(dot(n,sun),0.);
 return rock*light+rim*vec3(.56,.23,.097)*(.34+.65*max(dot(n,sun),0.));
}
void main(){
 if(tint.a>.8&&tint.a<.99){ finalColor=vec4(tint.rgb,1.);return; }
 vec3 n=normalize(cross(dFdx(pos),dFdy(pos)));
 vec3 v=normalize(eye-pos), r=reflect(-v,n);
 vec3 sun=normalize(vec3(.77,.52,-.34));
 float rim=pow(max(0.,1.-abs(dot(v,n))),3.);
 float glint=max(dot(r,sun),0.);
 vec3 sky=mix(vec3(.05,.038,.13),vec3(.23,.44,.69),smoothstep(-.1,.06,r.y));
 if(abs(tint.a-.404)<.003){
   vec3 w=pos-vec3(0,0,travel);
   vec2 uv=vec2(abs(n.x)>.5?w.z:w.x,w.y);
   if(abs(n.y)>.5)uv=w.xz;
   vec2 tiles=uv*vec2(.89,1.21);
   float seed=hash(floor(tiles*.125)+tint.rr*99.);
   vec2 f=abs(fract(tiles)-.5);
   float dist=length(eye-pos);
   float key=hash(floor(tiles)+tint.rr*69.);
   vec3 win=mix(vec3(.15,.68,1.),vec3(1.,.46,.25),step(.64,seed));
   vec3 wall=mix(vec3(.012,.028,.057),vec3(.113,.211,.35),seed);
   wall+=sky*(.19+rim*.65)+.013*key;
   float glass=1.-smoothstep(.23,.32,max(f.x*.84,f.y));
   wall+=glass*win*step(.66,key)*(.26+seed*.84);
   wall+=.22*pow(glint,13.)+vec3(.12,.18,.26)*rim;
   finalColor=vec4(mix(wall,vec3(.12,.135,.26),smoothstep(10.,170.,dist)),1.);
   return;
 }
 vec3 base=tint.rgb*(vec3(.31,.36,.58)+vec3(1.2,.84,.66)*max(dot(n,sun),0.));
 vec3 lit=base+sky*(.35+.6*rim)+vec3(1.,.67,.39)*(pow(glint,24.)+.28*pow(glint,4.)+.58*rim);
 if(tint.a>.58 && tint.a<.8){
   bool shield=tint.a>.75;
   vec3 q=pos+vec3(.43,.71,.91)*travel*.59;
   float f=noise(q.xy*1.8+q.z)+.57*noise(q.yz*4.2);
   float edge=pow(max(0.,1.-abs(dot(v,n))),.9);
   float alpha=shield? .058+.7*rim+.23*smoothstep(.91,1.14,f) :
       (tint.a-.59)*7.*(.12+.9*edge+smoothstep(.78,1.44,f)*.62);
   vec3 c=shield ? tint.rgb*(.65+f)+vec3(rim) :
       mix(vec3(.28,.026,.043),vec3(1.56,.37,.043),smoothstep(.46,.89,f+.3*edge))+
       vec3(.52,.67,.42)*pow(edge,2.);
   finalColor=vec4(c,clamp(alpha,0.,1.));return;
 }
 lit+=vec3(.21,.37,.61)*exp(-abs(r.y-.32)*17.);
 if(tint.a<.8)lit=basalt(n,sun,rim);
 finalColor=vec4(mix(lit,vec3(.13,.09,.26),smoothstep(75.,220.,-pos.z)),1.);
}
