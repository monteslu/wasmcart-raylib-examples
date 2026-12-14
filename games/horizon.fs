#version 300 es
precision highp float;
uniform vec4 camera; // width, height, distance along course, altitude
uniform float azimuth;
out vec4 finalColor;
float hash(vec2 p) {
 vec3 p3=fract(p.xyx*vec3(.1031,.1030,.0973));
 p3+=dot(p3,p3.yzx+33.33);
 return fract((p3.x+p3.y)*p3.z);
}
float noise(vec2 p) {
 vec2 i=floor(p),f=fract(p);
 f=f*f*(3.-2.*f);
 return mix(mix(hash(i),hash(i+vec2(1,0)),f.x),mix(hash(i+vec2(0,1)),hash(i+1.),f.x),f.y);
}
void main(){
 vec2 uv=gl_FragCoord.xy/camera.xy;
 float offset=(uv.x-.5)*camera.x/camera.y;
 float h=uv.y-.602;
 float t=camera.z*.002;
 vec2 pos=vec2(offset,h);
 float sunX=.27+azimuth*.004;
 float sunDist=distance(pos,vec2(sunX,.138));
 vec3 peach=vec3(1.,.49,.31),gold=vec3(1.,.83,.54);
 vec3 sky=mix(peach,vec3(.23,.18,.55),smoothstep(0.,.45,h));
 sky+=vec3(.35,.18,.105)*exp(-sunDist*5.);
 vec2 q=vec2(offset*2.4+t,h*13.);
 float cloud=noise(q)*.58+noise(q*2.3)*.29+noise(q*5.)*.13;
 sky=mix(sky,mix(peach,gold,cloud),smoothstep(.52,.7,cloud)*.59);
 sky+=vec3(1.,.45,.18)*exp(-sunDist*7.);
 sky=mix(sky,vec3(1.,.99,.75),1.-smoothstep(.086,.089,sunDist));
 for(int i=0;i<3;i++){
 float f=float(i);
 float spine=noise(vec2(offset*(5.+3.*f)+t*.22,3.+f))*.11+.024*noise(vec2(offset*42.+t,10.+f))-.023*f;
 sky=mix(sky,mix(vec3(.98,.49,.46),vec3(.31,.24,.51),f*.36),1.-smoothstep(spine,spine+.003,h));
 }
 vec3 color=sky;
 if(h<0.){
 float z=(camera.w+2.)/max(.018,-h);
 vec2 wave=vec2(offset*z*.23-azimuth*.16,(z+camera.z)*.42);
 float crest=noise(wave)+.42*noise(wave*2.6)+.16*noise(wave*7.1);
 float sparkle=smoothstep(.78,.89,noise(wave*4.5));
 color=mix(vec3(.08,.28,.53),vec3(.015,.61,.72),smoothstep(0.,.77,-h+.13*crest));
 color+=vec3(.13,.32,.37)*smoothstep(.93,1.11,crest);
 float light=exp(-abs(offset-sunX+.18*(crest-.7))*9.);
 color=mix(color,vec3(.97,.52,.40),.69*exp(13.*h));
 color+=gold*(.19+.52*smoothstep(.73,.94,crest))*light;
 color+=gold*(.33+.54*light)*sparkle*smoothstep(.018,.17,-h);
 color+=vec3(.12,.20,.18)*smoothstep(.94,.99,crest)*sin(crest*64.)*smoothstep(.02,.16,-h);
 }
 finalColor=vec4(color,1.);
}
