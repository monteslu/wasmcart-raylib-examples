#version 300 es
precision highp float;
uniform vec4 season; // Seconds, garden, moon x, completion
uniform vec4 lantern; // Cursor, ripple age, night flight
out vec4 finalColor;
float hash(vec2 p) {
    vec3 h=fract(p.xyx*vec3(.107,.133,.099));
    h+=dot(h,h.yzx+37.6);
    return fract((h.x+h.z)*h.y);
}
float field(vec2 p) {
    vec2 n=floor(p),f=fract(p);
    f=f*f*(3.-2.*f);
    return mix(mix(hash(n),hash(n+vec2(1.,0.)),f.x),
               mix(hash(n+vec2(0.,1.)),hash(n+1.),f.x),f.y);
}
float cloud(vec2 p) {
    float w=.53,f=0.;
    for(int i=0;i<5;i++) {
        f+=field(p)*w;
        p=mat2(1.65,1.24,-1.24,1.65)*p+27.15;
        w*=.51;
    }
    return f;
}
mat2 rot(float a) {return mat2(cos(a),sin(a),-sin(a),cos(a));}
float oval(vec2 p,vec2 r){return 1.-smoothstep(.92,1.03,length(p/r));}
// Bend each fish further towards the tail. The two fins beat independently.
vec3 koi(vec2 p,float t,float id,vec3 water) {
    if(abs(p.x)>82.||abs(p.y)>52.)return water;
    float u=clamp((p.x+40.)/104.,0.,1.);
    p.y+=sin(t*3.8-u*4.)*(1.1+u*u*18.);
    vec2 tail=rot(.31*sin(4.*t))*(p-vec2(44.,0.));
    float fin=0.;
    for(int j=0;j<2;j++){
        float s=j==0?-1.:1.;
        vec2 side=rot(s*(-.63+.32*sin(t*4.+s)))*(p-vec2(-3.,s*17.));
        fin+=oval(side,vec2(15.,6.))*.86;
        fin+=oval(rot(s*-.48)*(tail-vec2(13.,s*6.)),vec2(18.,6.5));
    }
    float veins=.6+.22*sin(length(p-vec2(-12.,0.))*1.76+p.y*.24);
    vec3 cream=vec3(.92,.82,.68);
    vec3 pigment=mix(vec3(1.,.19,.064),vec3(1.,.69,.11),id);
    vec3 c=mix(water,cream,clamp(fin*veins,0.,1.));
    float radius=15.-u*9.+2.*cos(u*4.);
    vec2 body=vec2(p.x/46.,p.y/radius);
    float b=length(body);
    float paint=field(p*.069+id*31.)+.21*field(p*.14);
    vec3 scales=mix(cream,pigment,smoothstep(.49,.56,paint));
    scales*=.47+.53*sqrt(max(0.,1.-b*b));
    scales+=vec3(.19,.17,.15)*exp(-abs(p.y+3.)*.55);
    scales*=1.-oval(vec2(p.x+32.,abs(p.y)-7.),vec2(2.5,2.4));
    return mix(c,scales,1.-smoothstep(.94,1.,b));
}
void main() {
    vec2 p=vec2(gl_FragCoord.x,1080.-gl_FragCoord.y)/2.4;
    float t=season.x,k=season.y;
    float d=length(p-lantern.xy);
    vec2 seed=vec2(14.3*k,7.1*k);
    vec2 uv=p*vec2(.012,.033)+seed;
    float wind=cloud(uv*.45+vec2(.06,-.09)*t);
    float eddy=cloud(uv+wind*2.+vec2(-.11,.18)*t);
    float wave=sin((wind+eddy)*14.+p.y*.07+t);
    float ripple=sin(d*.29-t*8.)*exp(-abs(d-lantern.z*4.)*.047)*step(.1,lantern.z);
    vec2 q=p+vec2(11.*(eddy-.52),2.7*wave)+ripple*normalize(p-lantern.xy+.001)*6.;
    float bank=cloud(q*.008+seed);
    float dusk=.5+.5*cos(k*.9+.6);
    vec3 abyss=mix(vec3(.012,.037,.12),vec3(.061,.014,.094),dusk);
    vec3 lagoon=mix(vec3(.013,.42,.44),vec3(.16,.18,.41),.5+.5*sin(k*.59));
    float reach=fract(k*.383);
    if(k<3.) {
        abyss=vec3(.061,.013,.132);
        lagoon=mix(vec3(.14,.38,.57),vec3(.46,.12,.42),reach);
    }else if(k<6.){
        abyss=vec3(.074,.016,.062);
        lagoon=mix(vec3(.54,.12,.073),vec3(.15,.31,.25),bank);
    }else if(k<9.){
        abyss=vec3(.014,.065,.087);
        lagoon=mix(vec3(.048,.44,.34),vec3(.46,.29,.05),wind);
    }else{
        abyss=vec3(.025,.068,.148);
        lagoon=mix(vec3(.18,.34,.54),vec3(.87,.34,.29),smoothstep(8.,421.,450.-p.y));
    }
    vec3 water=mix(abyss,lagoon,bank*bank+.24*wind);
    vec2 a=vec2(394.+314.*cos(t*.21+k),223.+134.*sin(t*.42+k*2.));
    vec2 v=vec2(-66.*sin(t*.21+k),56.*cos(t*.42+k*2.));
    vec2 b=vec2(390.+326.*cos(t*.17+2.7),239.+137.*sin(t*.17+2.7));
    vec3 fish=koi(rot(3.14159-atan(v.y,v.x))*(q-a),t,0.,water);
    fish=koi(rot(1.5708-t*.17-2.7)*(q-b)*1.23,t+1.,1.,fish);
    water=mix(water,fish,.47+.16*wind);
    // Trailing glints, submerged stones and a moon broken by the wind.
    float sparkle=pow(max(0.,wave)*smoothstep(.26,.72,eddy),5.);
    vec3 moon=mix(vec3(.36,.86,1.),vec3(1.,.56,.32),dusk);
    vec2 dist=q-vec2(season.z,126.+42.*sin(k*3.));
    if(lantern.w>0.)dist.y=q.y-(78.+23.*sin(k));
    float r=length(dist);
    float path=exp(-abs(dist.x+26.*(wind-.4))*.023);
    float pool=exp(-r*.012);
    float crescent=1.-smoothstep(33.,38.,r);
    if(k<3.)crescent*=smoothstep(32.,36.,length(dist-vec2(13.,-9.)));
    water+=moon*(.25*pool+.34*crescent+.21*path*wind);
    if(k>=9.)water+=vec3(.48,.14,.08)*exp(-abs(q.y-66.)*.011)*(wind+.17);
    water+=sparkle*mix(vec3(.06,.26,.31),moon,.7*path+.2*pool);
    water+=vec3(.39,.8,.86)*max(0.,ripple)*.39;
    float margin=min(min(p.x,800.-p.x),min(p.y,450.-p.y));
    water*=.56+.44*smoothstep(-12.,61.,margin+(bank-.5)*115.);
    water+=.13*season.w*lagoon;
    finalColor=vec4(water+.02*(hash(floor(gl_FragCoord.xy))-.5),1.);
}
