#version 300 es
precision highp float;
in vec2 fragTexCoord;
uniform sampler2D texture0;
uniform float clockTime;
uniform int scene;
out vec4 finalColor;

vec3 glare(vec2 p){
 vec3 c=texture(texture0,p).rgb;
 return max(c-0.55,0.0)*smoothstep(.53,1.,max(c.r,max(c.b,c.g)));
}
void main(){
 vec2 uv=fragTexCoord;
 vec2 p=vec2(uv.x,1.-uv.y);
 float t=clockTime;
 vec3 c=texture(texture0,uv).rgb;
 vec2 a=vec2(.0035,.006);
 vec3 bloom=glare(uv+a)+glare(uv-a)+glare(uv+vec2(a.x,-a.y))+glare(uv-vec2(a.x,-a.y));
 vec2 b=a*2.75;
 bloom+=.48*(glare(uv+b)+glare(uv-b)+glare(uv+vec2(b.x,-b.y))+glare(uv-vec2(b.x,-b.y)));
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
 c+=bloom*(scene==4||scene==3?.19:.115);
 c=mix(vec3(dot(c,vec3(.24,.65,.11))),c,1.12);
 c*=1.065-.49*edge;
 finalColor=vec4(c,1.);
}
