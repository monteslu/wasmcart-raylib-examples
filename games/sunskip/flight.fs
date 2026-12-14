#version 300 es
precision highp float;
in vec3 pos;
in vec4 tint;
uniform vec3 eye;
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
 if(pos.y<0.)discard;
 finalColor=vec4(c,tint.a);
}
