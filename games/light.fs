#version 300 es
precision highp float;
in vec2 fragTexCoord;
uniform sampler2D texture0;
uniform sampler2D halo;
uniform float clockTime;
uniform int scene;
uniform vec4 sources[4], waves[4], hues[4];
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
 // The origin is the top left, independent of the render target's GL orientation.
 vec2 px=p*vec2(800.,450.);
 vec3 radiance=vec3(0.);
 if(scene==1 && px.y>56. && px.y<418.){
   for(int i=0;i<4;i++){
     vec2 d=px-sources[i].xy;
     if(sources[i].w>0.){
       // The submarine headlamp widens with distance from its lens.
       float reach=d.x*sources[i].z-17.;
       float cone=abs(d.y)/(5.+max(0.,reach)*.34);
       float beam=smoothstep(0.,9.,reach)*(1.-smoothstep(20.,210.,reach));
       float dust=.84+.16*sin(cone*32.+sin(t*1.6+reach*.03));
       radiance+=vec3(1.,.83,.41)*beam*(1.-smoothstep(.1,1.,cone))*.66*dust;
     }else{
       float r=length(d);
       float power=.32+.05*sources[i].z;
       radiance+=hues[i].rgb*power*smoothstep(14.,26.,r)/(1.+dot(d,d)*.0007);
       // A segmented wake shows how much cargo a diver is carrying.
       if(sources[i].z>0. && abs(r-32.)<2.){
         float angle=atan(d.y,d.x)+1.570796;
         float segment=floor(fract(angle/6.283185)*6.);
         if(segment<sources[i].z && abs(sin(angle*3.))>.22)
           radiance+=vec3(1.,.68,.21)*(1.-smoothstep(.6,2.,abs(r-32.)));
       }
     }
     if(waves[i].w>0.){
       float dr=length(px-waves[i].xy)-waves[i].z;
       float band=exp(-abs(dr)*.13)+.34*exp(-abs(dr+14.)*.28);
       radiance+=mix(hues[i].rgb,vec3(.35,1.,1.),.6)*band;
     }
   }
 }else if(scene==3){
   vec2 d=px-sources[0].xy;
   vec3 fire=mix(vec3(1.,.48,.15),vec3(.35,.83,1.),sources[0].z);
   radiance+=fire*(.44/(1.+dot(d,d)*.00043)+.52*exp(-abs(d.y)*.37-abs(d.x)*.019));
   if(px.y>388.){
     // Compress the mirror image into the polished floor. Keep the gauges legible.
     float depth=px.y-388.;
     vec2 q=vec2(uv.x+.001*sin(depth*4.+t),1.-(382.-depth*1.95)/450.);
     vec3 reflection=texture(texture0,q).rgb*.54;
     reflection+=.23*(texture(texture0,q+vec2(.004,0.)).rgb+texture(texture0,q-vec2(.004,0.)).rgb);
     radiance+=reflection*.52*exp(-depth*.033);
     radiance+=fire*.43*exp(-abs(d.x)*.019-depth*.026);
   }
 }else if(scene==4 && px.y>66. && px.y<412.){
   // Moving point lights catch the beveled edges of adjacent tiles.
   vec2 cell=mod(px,32.)-15.;
   vec2 edgeLight=sign(cell)*smoothstep(vec2(12.),vec2(15.),abs(cell));
   for(int i=0;i<4;i++){
     if(sources[i].w<1.)continue;
     vec2 d=sources[i].xy-px;
     float height=30.+max(0.,sources[i].z-32.)*1.2;
     vec3 l=normalize(vec3(d,height));
     float spec=pow(max(0.,dot(normalize(vec3(edgeLight*.64,1.)),l)),6.);
     float falloff=1./(1.+dot(d,d)*.00029);
     float lift=max(0.,sin(clamp((58.-sources[i].z)/26.,0.,1.)*3.14159))*33.;
     float mask=smoothstep(21.,33.,length(d-vec2(0.,lift)));
     radiance+=hues[i].rgb*falloff*(.37+spec*.62)*mask;
   }
 }else if(scene==5){
   // Lantern light tracks the selected tile. The lake mirrors the tree canopy.
   vec2 d=px-sources[0].xy;
   float r=length(d)/sources[0].z;
   radiance+=vec3(.23,.94,.82)*.31/(1.+r*r*2.);
   if(sources[0].w>0.)
     radiance+=vec3(1.,.72,.28)*exp(-abs(length(d)-sources[0].w*8.)*.02);
   if(abs(px.x-400.)>183. && px.y>269. && px.y<361.){
     float depth=px.y-269.;
     float ripple=sin(depth*3.6+sin(px.x*.065+t*2.)+t)*sin(depth*.7-t);
     vec2 q=vec2(uv.x+ripple*.008,1.-(267.-depth*1.43+ripple*5.)/450.);
     float mask=smoothstep(0.,8.,depth)*(1.-smoothstep(40.,92.,depth));
     radiance+=texture(texture0,q).rgb*.40*mask;
   }
 }
 c+=radiance*(1.-c);
 // Screen blend protects highlights from clipping as halos overlap.
 c+=bloom*(1.-c)*(scene==4||scene==3?.89:scene==2?.35:.66);
 if(scene>=6){
   // Lens diffusion: blur the already isolated quarter-resolution highlights,
   // leaving the primary image sharp. Blue-hour signs and flares scatter
   // horizontally through the anamorphic lens.
   vec3 scatter=vec3(0.), streak=vec3(0.);
   for (int j=0;j<8;j++){
     float a=float(j)*2.399963;
     vec2 tap=vec2(.6*cos(a),sin(a))*(.008+.004*float(j));
     scatter+=texture(halo,uv+tap).rgb*.125;
     if(scene==7||scene==10){
       vec2 u=vec2(.007*float(j+1),0.);
       streak+=(texture(halo,uv-u).rgb+texture(halo,uv+u).rgb)*(.10-.011*float(j));
     }
   }
   // Keep bright surfaces distinct and preserve deep blacks.
   float strength=scene==7?.36:scene==10?.33:scene==8?.22:.17;
   c+=(1.-c)*(scatter*strength+streak*vec3(.23,.19,.16));
   if(scene==7)c=mix(vec3(.015,.032,.052),c,smoothstep(.0,.13,max(c.r,max(c.g,c.b))));
 }
 if(scene==4){
   c+=.031*sin(3.1415926*gl_FragCoord.y);
   c+=vec3(.065,.03,.085)*dark*pow(.5+.5*sin(p.x*11.+p.y*4.-t),4.);
 }
 c=mix(vec3(dot(c,vec3(.24,.65,.11))),c,scene==7?1.02:1.12);
 c*=1.065-.49*edge;
 finalColor=vec4(c,1.);
}
