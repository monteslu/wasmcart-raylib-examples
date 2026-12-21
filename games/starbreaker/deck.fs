#version 300 es
precision highp float;
in vec3 pos;
in vec4 tint;
uniform vec3 eye;
uniform vec4 power;
out vec4 finalColor;
float hash(vec2 p){
 vec3 a=fract(p.xyx*vec3(.1031,.103,.0973));a+=dot(a,a.yzx+33.33);
 return fract((a.x+a.y)*a.z);
}
float noise(vec2 p){
 vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);
 return mix(mix(hash(i),hash(i+vec2(1,0)),f.x),mix(hash(i+vec2(0,1)),hash(i+1.),f.x),f.y);
}
vec3 lamp(vec3 src,vec3 n,vec3 r,vec3 color){
 vec3 d=src-pos;
 vec3 l=normalize(d);
 return color*(.13+max(0.,dot(n,l))+2.6*pow(max(dot(r,l),0.),29.))/(1.+.084*dot(d,d));
}
// Glass parallax uses independent skyline silhouettes at three depths.
vec3 port(vec3 v){
 vec3 col=mix(vec3(.39,.138,.062),vec3(.009,.036,.132),smoothstep(-.14,.25,-v.y));
 float star=hash(floor(v.yz*470.));
 col+=.62*smoothstep(.998,1.,star);
 for(int j=0;j<3;j++){
 float depth=62.-float(j)*19.;
 vec3 q=pos-v*(depth/max(.01,abs(v.x)));
 float x=q.z*.19+float(j)*13.;
 float id=floor(x);
 float h=hash(vec2(id,13.+float(j)));
 float y=q.y+9.-17.*h;
 if(y<0.&&abs(fract(x)-.5)<.32+h*.13){
 vec2 b=vec2(x*7.,q.y*1.72);
 vec2 f=abs(fract(b)-.5);
 float windowLight=hash(floor(b)+vec2(0.,float(j)));
 col=vec3(.026,.061,.135)*(1.42-.31*float(j));
 col+=mix(vec3(.07,.68,1.),vec3(1.,.43,.1),step(.59,h))*
      step(.62,windowLight)*step(f.x,.33)*step(f.y,.26);
 col+=vec3(.59,.029,.019)*step(-.22,y);
 }
 }
 return col;
}
void main(){
 vec3 n=normalize(cross(dFdx(pos),dFdy(pos)));
 vec3 v=normalize(eye-pos),r=reflect(-v,n);
 vec2 uv=abs(n.y)>.75?pos.xz:vec2(abs(n.x)>.6?pos.z:pos.x,pos.y);
 float t=power.x;
 float f=noise(uv*3.)*.45+noise(uv*vec2(40.,150.))*.32+.23*hash(floor(uv*235.));
 float rim=pow(1.-abs(dot(v,n)),3.);
 vec3 copper=vec3(1.65,.39,.085),blue=vec3(.07,.82,1.68);
 vec3 c=tint.rgb*(vec3(.21,.32,.51)+.26*n.y+.34*f);
 c+=vec3(.2,.46,.67)*rim*.85;
 c+=vec3(.42,.74,1.)*exp(-abs(r.y-.42)*21.)*(.08+.35*f);
 c+=vec3(.87,.34,.14)*exp(-abs(r.x+.64)*13.)*.24;
 for(int i=0;i<3;i++){
 float z=i==0?-5.:i==1?-21.:-37.;
 c+=.62*(tint.rgb+.18)*(lamp(vec3(-4.,3.8,z+3.),n,r,i==1?copper:blue)
    +lamp(vec3(4.3,4.7,z-1.),n,r,i==1?blue:copper));
 }
 c+=lamp(vec3(0,2,-44),n,r,mix(blue,copper,power.z)*.86);
 c+=.34*power.y*lamp(eye+vec3(0,-.25,0),n,r,vec3(.11,.59,.88));
 if(pos.y<.018){
 vec2 s=pos.xz;
 float lane=abs(abs(s.x)-2.7);
 float seams=abs(fract((s.y+.25*sin(s.y*.7))*.24)-.5);
 c*=.62+.29*f;
 c*=.54+.46*smoothstep(.002,.013,seams);
 c+=mix(blue,copper,smoothstep(-38.,-14.,s.y))*(.54*exp(-lane*26.)+.12*exp(-lane*2.));
 c+=vec3(.14,.42,.61)*exp(-abs(s.x-.32*sin(9.*s.y)*f)*.93)*f;
 }
 if(tint.a<.98)c=tint.rgb*.84;
 if(tint.a>.98&&abs(n.y)<.2){
   float joint=abs(fract(uv.y*.49)-.46);
   float scrapes=noise(uv*vec2(1.2,46.));
 c*=.7+.3*smoothstep(.007,.019,joint);
 c+=vec3(.16,.19,.21)*smoothstep(.61,.91,scrapes+.13*f)*exp(-joint*10.);
   c+=.09*exp(-joint*24.);
 }
 if(tint.a<.6){finalColor=vec4(port(v)+.12*rim,1.);return;}
 if(tint.a<.86){
 vec3 a=pos-vec3(0,1.6,-44);
 vec2 q=a.xy*1.53+a.z*.38;
 float w=noise(q+vec2(-t*.3,t*.62));
 q+=vec2(w,noise(q.yx+w*2.-t))*.84;
 float k=noise(q)+.47*noise(2.37*q+t*.58)+.19*noise(5.92*q-t);
 float fire=smoothstep(.22,.98,k-.45*w);
 float spark=exp(-abs(k-.931)*21.);
 c=mix(vec3(.05,.38,1.24),vec3(1.47,.28,.028),tint.a<.7?1.:power.z)*(.13+.89*fire);
 c+=vec3(.72,.93,1.)*(rim+.52*spark+.23*fire*fire);
 }
 c=c/(.95+.24*c);
 c=mix(c,vec3(.075,.173,.26),1.-exp(-length(pos-eye)*.022));
 finalColor=vec4(c+vec3(1.,.38,.1)*power.w,1.);
}
