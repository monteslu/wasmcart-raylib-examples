#version 300 es
precision highp float;
in vec3 pos;
in vec4 tint;
uniform vec3 eye;
uniform float time;
out vec4 finalColor;

void main(){
 vec3 n=normalize(cross(dFdx(pos),dFdy(pos)));
 vec3 sun=normalize(vec3(.65,.55,-.34));
 vec3 v=normalize(eye-pos);
 float diffuse=max(0.,dot(n,sun));
 float rim=pow(1.-abs(dot(n,v)),3.);
 vec3 light=mix(vec3(.56,.57,.80),vec3(1.35,1.12,.96),diffuse);
 vec3 surface=tint.rgb*light+vec3(.17,.085,.04)*rim;
 float dist=length(eye-pos);
 vec3 haze=mix(vec3(.95,.46,.46),vec3(1.,.79,.55),max(0.,v.x+.25));
 float fog=1.-exp(-.000063*max(0.,dist-18.)*max(0.,dist-18.));
 vec3 c=mix(surface,haze,fog*.89);
 if(pos.y<0. && tint.a>.99)discard;
 if(pos.y<0.){
   float phase=gl_FragCoord.y*1.88+time*2.5+sin(pos.x*1.6+time)+pos.z*.48;
   float wave=sin(phase)+.43*sin(phase*2.3+time);
   if(wave>1.06)discard;
   c=mix(vec3(.02,.16,.32),c,.44)+vec3(.035,.14,.16)*wave;
 }else if(pos.y>.08 && tint.r>.93 && tint.g<.44){
   // Emissive warm segments stay visible on the next gate at dusk.
   c+=vec3(.33,.11,.025)*(.78+.22*sin(time*5.+pos.y));
 }
 finalColor=vec4(c,tint.a);
}
