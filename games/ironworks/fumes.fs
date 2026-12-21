#version 300 es
precision highp float;
uniform float clock;
out vec4 finalColor;
float mist(vec2 p){
 vec2 a=floor(p),f=fract(p);f=f*f*(3.-2.*f);
 vec4 q=fract(sin(dot(a,vec2(13.89,37.54))+vec4(0.,13.89,37.54,51.43))*2371.41);
 return mix(mix(q.x,q.y,f.x),mix(q.z,q.w,f.x),f.y);
}
void main(){
 vec2 p=gl_FragCoord.xy/vec2(1920.,1080.);
 vec2 q=p*vec2(7.,4.)-clock*vec2(.025,.118);
 float f=0.,a=.48;
 for(int i=0;i<5;i++){f+=a*mist(q+f*.88);q=q*2.22+14.;a*=.58;}
 float ray=exp(-abs(p.x-p.y*.57-.205)*9.)+.38*exp(-abs(p.x-p.y*.57-.3)*90.);
 vec3 c=mix(vec3(.98,.25,.042),vec3(.07,.13,.21),smoothstep(.18,.88,p.y+.34*f));
 c+=vec3(.46,.68,.83)*pow(f,3.)+ray*vec3(.47,.69,.79)*p.y*f;
 finalColor=vec4(c,1.);
}
