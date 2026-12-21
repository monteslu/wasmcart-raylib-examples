#version 300 es
precision highp float;
in vec3 pos;
in vec4 tint;
uniform vec3 eye;
out vec4 finalColor;
uniform vec4 pulse;
uniform float cabin;
float hash(vec2 q){
 vec3 a=fract(q.xyx*vec3(.1031,.103,.0973));
 a+=dot(a,a.yzx+33.33);
 return fract((a.x+a.y)*a.z);
}
float noise(vec2 p){
 vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);
 return mix(mix(hash(i),hash(i+vec2(1,0)),f.x),mix(hash(i+vec2(0,1)),hash(i+1.),f.x),f.y);
}
vec3 city(vec3 n,vec3 sky,float rim,float glint) {
    vec2 uv=vec2(abs(n.x)>.5?pos.z:pos.x,pos.y);
    if(abs(n.y)>.5)uv=pos.xz;
    float id=tint.r*127.;
    float model=round(tint.g*8.5);
    vec2 grid=uv*vec2(.42+.28*fract(id),.57+.33*fract(id*1.43));
    vec2 tile=floor(grid),f=abs(fract(grid)-.5);
    float block=hash(floor(grid/vec2(4,6))+id);
    float power=hash(tile+id);
    vec3 win=mix(vec3(.21,.75,1.),vec3(1.14,.54,.26),smoothstep(.55,.79,block));
    vec3 wall=mix(vec3(.026,.036,.071),vec3(.105,.16,.23),block);
    float glass=(1.-smoothstep(.28,.38,f.x))*(1.-smoothstep(.17,.22+fract(id)*.19,f.y));
    if(model==2.)glass=1.-smoothstep(.32,.43,length(f));
    if(model==4.)glass=1.-smoothstep(.18,.23,f.y);
    if(model==3.)glass*=.45+.55*step(.23,fract(grid.x*2.));
    float frame=step(.485,max(f.x,f.y));
    float room=hash(floor(grid*vec2(.42,1.))+id);
    vec3 mirror=sky*.22+vec3(.23,.14,.32)*noise(uv*.09);
    wall+=glass*mix(mirror,win*(.32+.74*power),step(.55,room));
    wall+=.24*vec3(.32,.42,.55)*frame;
    vec2 lines=fract(grid*vec2(.22,.14));
    float seam=step(.956,max(lines.x,lines.y));
    if(model==1.||model==3.)wall*=1.-seam*.68;
    float spec=exp(-abs(noise(uv*.043+id)-.54)*16.);
    wall+=sky*spec*glass*(.42+rim*.93);
    wall+=vec3(.46,.19,.036)*exp(-abs(pos.y-15.)*.14)*.26;
    wall*=.69+.27*max(n.x,0.)+.14*n.z;
    wall+=vec3(.28,.36,.43)*rim+.52*pow(glint,11.);
    if(abs(n.y)>.5) {
        wall=vec3(.089,.14,.19)*(.56+power*.25)+vec3(.065)*frame;
        wall*=1.-.61*seam;
        wall+=.26*sky*noise(uv*3.7);
        wall+=vec3(.14,.47,.51)*smoothstep(.977,.989,max(lines.x,lines.y));
        wall+=.29*vec3(.72,.25,.08)*step(.973,power);
    }
    return wall;
}
vec3 floorCity(vec2 p){
    vec2 cells=p*.046;
    cells.x+=.62*noise(vec2(cells.y*.71,87.));
    cells.y+=.24*noise(vec2(cells.x*.31,61.));
    vec2 block=floor(cells), f=fract(cells);
    vec2 road=min(f,1.-f);
    float id=hash(block);
    vec3 col=vec3(.04,.073,.117)*(.42+id);
    float grid=min(road.x,road.y);
    if(grid<.156){
        col*=.32;
        col+=vec3(.04,.52,.83)*exp(-abs(grid-.14)*255.)*.72;
        float axis=road.x<road.y?p.y:p.x;
        float car=fract(axis*.023+pulse.x*.37*sign(id-.5)+id*8.);
        col+=vec3(1.,.35,.12)*exp(-abs(grid-.073)*145.)*smoothstep(.71,.99,car);
    }else {
        vec2 tile=floor(p*.46);
        vec2 seam=abs(fract(p*.46)-.5);
        col+=.155*vec3(.38,.58,.82)*hash(tile);
        col+=.117*vec3(.31,.46,.71)*step(.46,max(seam.x,seam.y));
        col+=.39*vec3(.42,.76,.84)*step(.859,hash(floor(tile*.47)))*step(.43,min(.5,seam.x));
        col+=.28*vec3(.74,.51,.34)*step(.93,hash(tile))*step(.45,seam.y);
    }
    return col;
}
void main(){
 if(tint.a>.8&&tint.a<.99){
    finalColor=vec4(mix(tint.rgb,vec3(.15,.23,.38),smoothstep(90.,360.,length(eye-pos))),1.);return;
 }
 vec3 n=normalize(cross(dFdx(pos),dFdy(pos)));
 vec3 v=normalize(eye-pos), r=reflect(-v,n);
 vec3 sun=normalize(vec3(.77,.52,-.34));
 float rim=pow(max(0.,1.-abs(dot(v,n))),3.);
 float glint=max(dot(r,sun),0.);
 vec3 sky=mix(vec3(.05,.038,.13),vec3(.23,.44,.69),smoothstep(-.1,.06,r.y));
 float dist=length(pos-eye);
 float haze=1.-exp(-dist*.0067);
 vec3 mist=vec3(.094,.17,.282)+vec3(.22,.138,.09)*max(-v.z,0.)*max(-v.x,0.);
 if(cabin>.5) {
   vec2 grain=pos.xy*vec2(624.,2139.);
   float scratch=.5*noise(grain)+.5*hash(floor(grain*.91));
   float glow=pulse.y*.35+pulse.w*.28;
   vec3 panel=tint.rgb*(vec3(.26,.41,.67)+.55*n.y+.29*scratch);
   panel+=vec3(.43,.53,.72)*pow(max(dot(r,sun),0.),17.);
   panel+=vec3(.29,.65,.84)*exp(-abs(r.y-.24)*26.)*.44;
   panel+=vec3(.64,.215,.069)*exp(-abs(r.x-.61)*11.)*.65;
   panel+=vec3(.23,.33,.41)*rim+glow*vec3(.02,.45,.87)*max(0.,n.z);
   panel+=vec3(.81,.09,.03)*pulse.z*pulse.z;
   finalColor=vec4(panel,1.);return;
 }
 if(tint.a<.52){
   vec3 structures=tint.a<.35?floorCity(pos.xz):city(n,sky,rim,glint);
   finalColor=vec4(mix(structures,mist,haze),1.);
   return;
 }
 vec3 base=tint.rgb*(vec3(.31,.36,.58)+vec3(1.2,.84,.66)*max(dot(n,sun),0.));
 vec3 lit=base+sky*(.35+.6*rim)+vec3(1.,.67,.39)*(pow(glint,24.)+.28*pow(glint,4.)+.58*rim);
 if(tint.a>.58 && tint.a<.8){
   bool shield=tint.a>.75;
   vec3 q=pos+vec3(.43,.71,.91)*pulse.x*3.8;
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

 finalColor=vec4(mix(lit,mist,haze*.84),1.);
}
