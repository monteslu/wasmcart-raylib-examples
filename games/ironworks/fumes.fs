#version 300 es
precision highp float;
uniform float clock;
uniform float zone;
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
 if(zone==1.) c=mix(vec3(.025,.35,.38),vec3(.22,.36,.56),p.y)+vec3(.52,.85,.97)*(.34*ray+f*f*.73);
 if(zone==2.) {
    vec2 delta=(p-vec2(.69,.7))*vec2(1.77778,1.);
    float d=length(delta);
    c=mix(vec3(1.,.36,.17),vec3(.17,.07,.33),smoothstep(.13,1.,p.y));
    c+=vec3(1.,.59,.24)*(.58*exp(-6.*d)+.81*(1.-smoothstep(.083,.086,d)));
    c=mix(c,vec3(.31,.12,.29),smoothstep(.56,.88,f+.22*p.y)*.84);
    c+=vec3(.31,.11,.08)*f;
 }
 if(zone==3.) c=vec3(.06,.01,.15)+vec3(.25,.12,.6)*f*f;
 finalColor=vec4(c,1.);
}
