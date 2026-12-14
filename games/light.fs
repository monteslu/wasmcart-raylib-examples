#version 300 es
precision highp float;
in vec2 fragTexCoord;
uniform sampler2D texture0;
uniform sampler2D halo;
uniform float clockTime;
uniform int scene;
out vec4 finalColor;

void main(){
 vec2 uv=fragTexCoord;
 vec2 p=vec2(uv.x,1.-uv.y);
 float t=clockTime;
 vec3 c=texture(texture0,uv).rgb;
 vec3 bloom=texture(halo,uv).rgb;
 float edge=dot(uv-.5,uv-.5);
 float dark=1.-smoothstep(.32,.85,max(c.r,max(c.g,c.b)));
 if(scene==1){
   // Overlapping refracted light shafts, strongest just under the surface.
   float x=p.x+.24*p.y+.009*sin(p.y*13.+t);
   float beam=.5+.5*sin(x*38.+2.*sin(x*17.-t*.61)+t*.33);
   float caustic=abs(sin(46.*x+sin(18.*p.y+t))+sin(31.*p.y+4.*sin(16.*x+t)));
   c+=vec3(.13,.47,.40)*dark*(1.-p.y)*(.36*pow(beam,3.)+.22*exp(-8.*caustic));
 }else if(scene==2){
   float sea=smoothstep(.05,.22,c.b-c.r)*smoothstep(.43,.75,p.y);
   float ripple=sin(530.*p.y+sin(71.*p.x+t*1.4)+t*5.);
   c+=sea*vec3(.28,.19,.12)*pow(.5+.5*ripple,7.)*exp(-abs(p.x-.69)*8.);
   c+=vec3(.16,.075,.025)*exp(-14.*abs(p.y-.415))*dark;
 }else if(scene==5){
   float wind=sin(8.*p.x+t*.32+sin(p.y*6.+t*.4));
   c+=vec3(.04,.25,.16)*dark*(1.-p.y)*(.5+.5*wind)*smoothstep(.14,.38,abs(p.x-.5));
 }
 // Screen blend protects highlights from clipping as halos overlap.
 c+=bloom*(1.-c)*(scene==4||scene==3?.89:scene==2?.35:.66);
 if(scene==4){
   c+=.031*sin(3.1415926*gl_FragCoord.y);
   c+=vec3(.065,.03,.085)*dark*pow(.5+.5*sin(p.x*11.+p.y*4.-t),4.);
 }
 c=mix(vec3(dot(c,vec3(.24,.65,.11))),c,1.12);
 c*=1.065-.49*edge;
 finalColor=vec4(c,1.);
}
