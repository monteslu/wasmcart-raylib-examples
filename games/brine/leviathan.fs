#version 300 es
precision highp float;
uniform vec4 animal; // bite point, direction, clock
uniform vec4 attack; // mouth opening, proximity, sonar illumination, searchlight
out vec4 finalColor;
float hash(vec2 p){
    vec3 q=fract(p.xyx*vec3(.113,.127,.163));
    q+=dot(q,q.yxz+37.65);
    return fract((q.x+q.z)*q.y);
}
float noise(vec2 p){
    vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);
    return mix(mix(hash(i),hash(i+vec2(1.,0.)),f.x),mix(hash(i+vec2(0.,1.)),hash(i+1.),f.x),f.y);
}
float salt(vec2 p){
    float f=0.,a=.53;
    for(int i=0;i<5;i++){ f+=a*noise(p);p=mat2(1.67,1.21,-1.21,1.67)*p+5.;a*=.5;}
    return f;
}
float sq(float x){return x*x;}
void main(){
    float t=animal.w;
    vec2 p=vec2(gl_FragCoord.x,1080.-gl_FragCoord.y)/2.4-animal.xy;
    p.x*=-animal.z;
    p.y-=.0011*sq(max(0.,p.x-88.))*sin(p.x*.016-4.5*t);
    float x=p.x,y=p.y;
    if(x< -52.||x>591.||abs(y)>238.)discard;
    float gape=attack.x;
    float width=111.+19.*gape;
    float head=length(vec2((x-148.)/168.,(y+4.)/width))-1.;
    float spine=abs(y-9.*sin(x*.019-2.*t))-(102.-.264*(x-168.));
    float flesh=min(head*125.,max(max(180.-x,x-541.),spine));
    float vane=sin(3.73*t+x*.016);
    float fluke=x-256.-y*(.81+.081*vane);
    float fin=max(abs(fluke+sin(y*.04)*7.)-max(1.,42.-abs(y)*.18),abs(y)-202.);
    float sail=max(abs(x-241.+y*.45)-max(1.,92.+y*.45+16.*noise(vec2(x*.084,1.))),abs(y+81.)-97.);
    float margin=min(flesh,min(fin,sail));
    float u=clamp((x+16.)/193.,0.,1.);
    float lips=(16.+gape*59.)*sqrt(1.-u)+6.*sin(u*3.14159265);
    float center=10.+sin(5.*u)*9.+3.*u;
    float mouth=abs(y-center)-lips;
    if(margin>6.)discard;
    float scales=salt(p*.057+vec2(.02*t,0.));
    float rind=salt(p*vec2(.021,.085)+vec2(scales*.68,.0));
    margin+=6.*(rind-.48);
    if(margin>0.)discard;
    float rim=exp(min(margin,0.)*.051);
    float gill=max(0.,1.-abs(sin((x-.13*y+.002*sq(y)+scales*3.)*.184))*.98);
    gill=pow(gill,5.)*smoothstep(146.,190.,x)*(1.-smoothstep(282.,339.,x))*exp(-sq(y*.012));
    vec3 body=mix(vec3(.022,.019,.064),vec3(.24,.23,.28),rind*scales);
    body+=vec3(.05,.13,.17)*exp(-sq(.021*(y+67.)))*rind;
    body*=.23+.68*scales+.74*attack.w;
    body+=vec3(.03,.57,.64)*rim*(.22+.75*rind+.58*attack.z);
    body+=vec3(.65,.114,.091)*gill*(.36+.41*gape+.21*attack.z);
    if(flesh>0.)body*=.4+.37*abs(cos((x+y*.34)*.22));
    float pores=hash(floor(p*.39));
    float spots=smoothstep(.89,.99,pores)*exp(-sq(.105*(y+61.-.041*x+8.*sin(x*.047))));
    body+=vec3(.13,.85,.83)*spots*step(56.,x);
    if(x<177.){
        body+=vec3(.42,.049,.045)*exp(-abs(mouth)*.096);
        if(mouth<0.){
            body=vec3(.39,.032,.036)*exp(mouth*.073)*(.42+.56*rind);
            float v=(x+24.)*(y>center?.069:.081)+sin(x*.074)*.14;
            float tip=hash(vec2(floor(v),sign(y-center)));
            float lengthT=(.18+.82*tip)*min(61.,lips*1.36);
            float tooth=abs(fract(v+mouth*.008*sign(y-center))-.5);
            float taper=.405*(1.+mouth/max(.01,lengthT));
            if(tooth<taper)
                body=mix(vec3(.51,.162,.08),vec3(.88,.89,.72),smoothstep(.0,.36,-mouth/max(.01,lengthT)))*(.53+scales*.49-tooth*.79);
        }
    }
    vec2 eye=p-vec2(95.,-63.-gape*17.);
    float r=length(eye);
    body+=vec3(.61,.113,.038)*exp(-r*.058);
    if(r<18.)body=vec3(.019,.007,.023);
    if(r<12.){
        body=vec3(1.3,.58,.08)*(.59+.59*noise(eye*1.82));
        if(abs(eye.x+3.)<2.45*(1.-sq(eye.y*.086)))body=vec3(.017,.026,.015);
        if(length(eye+vec2(5.,5.))<2.6)body=vec3(1.);
    }
    vec3 mist=vec3(.017,.14,.173);
    float fade=clamp(attack.y+.22*attack.z,.19,1.);
    finalColor=vec4(mix(mist,body,fade),.48+.52*fade);
}
