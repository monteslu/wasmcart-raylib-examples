#version 300 es
precision highp float;
in vec3 curved;
vec3 surfaceNormal(vec3 p) {
    vec3 face = normalize(cross(dFdx(p), dFdy(p)));
    if(dot(curved,curved)<.01) return face;
    vec3 unit = normalize(curved);
    return dot(unit,face)<0. ? -unit : unit;
}
in vec3 pos;
in vec4 tint;
uniform vec3 eye;
uniform vec3 gunSide;
uniform vec4 power;
uniform vec4 beam;
uniform vec3 irisA,irisB;
uniform vec4 pulse;
uniform vec4 legAnchors;
out vec4 finalColor;
float hash(vec2 p){
 vec3 a=fract(p.xyx*vec3(.1031,.103,.0973));a+=dot(a,a.yzx+33.33);
 return fract((a.x+a.y)*a.z);
}
float noise(vec2 p){
 vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);
 return mix(mix(hash(i),hash(i+vec2(1,0)),f.x),mix(hash(i+vec2(0,1)),hash(i+1.),f.x),f.y);
}
vec3 lamp(vec3 src,vec3 n,vec3 r,vec3 color){
 vec3 d=src-pos;
 vec3 l=normalize(d);
 return color*(.13+max(0.,dot(n,l))+2.6*pow(max(dot(r,l),0.),29.))/(1.+.084*dot(d,d));
}
// Glass parallax uses independent skyline silhouettes at three depths.
vec3 port(vec3 v){
 vec3 col=mix(vec3(.39,.138,.062),vec3(.009,.036,.132),smoothstep(-.14,.25,-v.y));
 float star=hash(floor(v.yz*470.));
 col+=.62*smoothstep(.998,1.,star);
 for(int j=0;j<3;j++){
 float depth=62.-float(j)*19.;
 vec3 q=pos-v*(depth/max(.01,abs(v.x)));
 float x=q.z*.19+float(j)*13.;
 float id=floor(x);
 float h=hash(vec2(id,13.+float(j)));
 float y=q.y+9.-17.*h;
 if(y<0.&&abs(fract(x)-.5)<.32+h*.13){
 vec2 b=vec2(x*7.,q.y*1.72);
 vec2 f=abs(fract(b)-.5);
 float windowLight=hash(floor(b)+vec2(0.,float(j)));
 col=vec3(.026,.061,.135)*(1.42-.31*float(j));
 col+=mix(vec3(.07,.68,1.),vec3(1.,.43,.1),step(.59,h))*
      step(.62,windowLight)*step(f.x,.33)*step(f.y,.26);
 col+=vec3(.59,.029,.019)*step(-.22,y);
 }
 }
 return col;
}
// Portrait strip lights and copper bus rails reflected from the opposite wall.
// Project the reflection onto the ceiling and the two service galleries.
vec3 bounce(vec3 r,vec3 cold,vec3 hot,float grain) {
    vec3 top=pos+r*(5.72/max(.012,r.y));
    float lane=abs(abs(top.x)-4.48);
    vec3 indirect=mix(cold,hot,step(0.,top.x));
    if(top.z<-13. && top.z>-28.)indirect=mix(hot,cold,step(0.,top.x));
    float light=exp(-lane*2.7)+.25*exp(-lane*.63);
    light*=1.-smoothstep(13.,42.,abs(top.z-eye.z));
    vec3 side=pos+r*((6.74*sign(r.x)-pos.x)/max(.01,abs(r.x))*sign(r.x));
    float lamp=exp(-abs(side.y-.57)*8.);
    float port=smoothstep(1.,2.,side.y)*(1.-smoothstep(2.,4.3,side.y));
    port*=smoothstep(-13.,-8.,side.z)*step(0.,side.x);
    vec3 c=indirect*light+.53*lamp*mix(cold,hot,step(0.,r.x));
    c+=vec3(.36,.59,.98)*port;
    return grain*c;
}
void main(){
    vec3 n=surfaceNormal(pos);
    vec3 v=normalize(eye-pos);
    float d=length(pos-eye), t=power.x;
    vec3 copper=vec3(1.9,.29,.058), blue=vec3(.044,.73,1.52);
    float rim=pow(max(0.,1.-abs(dot(v,n))),3.);
    if(tint.a<.6){
        float patina=noise(pos.zy*vec2(105.,1.8));
        vec3 sky=port(v)*(.79+.19*patina)+rim*vec3(.16,.43,.57);
        sky+=.18*vec3(.47,.82,1.)*exp(-abs(pos.y-4.03)*9.);
        finalColor=vec4(sky,1.);
        return;
    }
    vec3 c;
    if(tint.a<.86){
 vec3 a=pos-vec3(0,1.6,-44);
 vec2 q=a.xy*1.53+a.z*.38;
 float w=noise(q+vec2(-t*.3,t*.62));
 q+=vec2(w,noise(q.yx+w*2.-t))*.84;
 float k=noise(q)+.47*noise(2.37*q+t*.58)+.19*noise(5.92*q-t);
 float fire=smoothstep(.22,.98,k-.45*w);
 float spark=exp(-abs(k-.931)*21.);
 c=mix(vec3(.05,.38,1.24),vec3(1.47,.28,.028),tint.a<.7?1.:power.z)*(.13+.89*fire);
 c+=vec3(.72,.93,1.)*(rim+.52*spark+.23*fire*fire);

    } else if(tint.a<.91){
        vec3 origin=tint.g>.5?irisB:irisA;
        vec3 normal=normalize(pos-origin);
        vec3 f=normalize(eye-origin);
        vec3 side=normalize(cross(vec3(0,1,0),f));
        vec2 q=vec2(dot(normal,side),normal.y);
        float rho=length(q), theta=atan(q.y,q.x);
        float stopRadius=.46-.31*tint.r;
        float groove=noise(vec2(theta*39.,rho*4.));
        float fiber=.5+.5*sin(theta*95.+groove*6.);
        vec3 hot=mix(vec3(1.9,.12,.013),vec3(1.45,.88,.37),tint.r);
        c=vec3(.012,.021,.057)+hot*(.19+fiber*.40+.42*groove)
             *smoothstep(stopRadius-.011,stopRadius+.011,rho)*(1.-smoothstep(.74,.92,rho));
        c+=hot*(1.2*exp(-98.*abs(rho-stopRadius))+.9*exp(-122.*abs(rho-.81)));
        c+=vec3(.4,.8,1.3)*pow(1.-clamp(dot(normal,v),0.,1.),2.);
        vec3 d=reflect(-v,normal);
        c+=vec3(1.7,1.9,2.)*pow(max(0.,dot(d,normalize(f+vec3(.28,.69,0.)))),47.);
        c+=vec3(.37,.8,1.2)*smoothstep(.39,.84,d.y)*(.5+.5*sin(18.*d.x));
    } else if(tint.a<.98){
        c=1.44*tint.rgb;
    } else {
        vec2 uv=abs(n.y)>.75?pos.xz:vec2(abs(n.x)>.6?pos.z:pos.x,pos.y);
        bool receiver=tint.a<.995;
        if(receiver){
            vec3 q=pos-eye;
            uv=vec2(dot(q,gunSide)+.21*q.y,dot(q,cross(vec3(0.,1.,0.),gunSide))+.57*q.y);
            uv*=4.8;
        }
        float grain=noise(uv*vec2(29.,171.));
        float wear=noise(uv*vec2(2.9,4.4));
        float scars=noise(uv*vec2(1.9,54.)+wear*.17);
        float f=grain*.41+wear*.34+scars*.25;
        vec3 base=tint.rgb;
        float occlusion=1.;
        float floorReflect=0.;
        if(pos.y<.018 && n.y>.95){
            vec2 s=pos.xz;
            // Long sheets have offset expansion joints and pools of condensation.
            float side=abs(s.x);
            float key=floor((side+.83)/1.66);
            float offset=hash(vec2(key,sign(s.x)))*2.98;
            vec2 cell=vec2((side+.83)/1.66,(s.y+offset)/(2.4+.46*key));
            vec2 edge=.5-abs(fract(cell)-.5);
            float seam=min(edge.x,edge.y*1.7);
            float stain=noise(s*vec2(.46,.34)+wear*.16);
            float wet=smoothstep(.27,.67,stain+grain*.13);
            n=normalize(n+vec3((scars-.5)*.071,0.,(grain-.5)*.028));
            floorReflect=.34+.55*wet;
            base*=.37+.42*hash(floor(cell))+.19*grain;
            float lane=abs(side-2.73);
            if(lane<.125){
                float stripe=step(.5,fract(.96*s.y-s.x));
                base=mix(base,vec3(1.,.54,.095),.7*stripe);
            }
            float gate=min(abs(s.y+13.),abs(s.y+28.));
            if(abs(gate-1.25)<.126 && side<3.)
                base=mix(vec3(.023),vec3(.92,.4,.037),step(.38,fract(s.x*1.69+s.y*1.35)));
            occlusion*=.38+.62*smoothstep(.001,.014,seam);
            base+=vec3(.135,.2,.23)*exp(-abs(seam-.018)*180.);
            occlusion*=.41+.59*smoothstep(.05,1.5,6.86-side);
            occlusion*=1.-.61*exp(-abs(gate)*1.8)*step(2.68,side);
            occlusion*=1.-.95*exp(-4.51*dot(s-legAnchors.xy,s-legAnchors.xy));
            occlusion*=1.-.95*exp(-4.51*dot(s-legAnchors.zw,s-legAnchors.zw));
        }else if(abs(n.y)<.2 && d>1.3 && abs(pos.x)>6.1){
            vec2 cut=.5-abs(fract(uv*vec2(.39,.63))-.5);
            float joint=min(cut.x,cut.y);
            base*=.47+.53*smoothstep(.001,.014,joint);
            base+=vec3(.28,.26,.22)*smoothstep(.6,.87,scars)*exp(-joint*8.);
            occlusion=.53+.47*smoothstep(.02,.52,pos.y);
        }
        vec3 r=reflect(-v,n);
        float spec=pow(max(0.,dot(r,normalize(vec3(-.24,.52,.57)))),24.);
        c=base*(vec3(.09,.156,.24)+.11*n.y+.29*f);
        c+=vec3(.24,.46,.63)*rim*(.18+.59*f);
        c+=vec3(.5,.71,.88)*exp(-abs(r.y-.48)*35.)*(.08+.57*grain);
        c+=vec3(.89,.31,.087)*exp(-abs(r.x+.65)*21.)*(.087+.37*scars);
        c+=spec*vec3(.72,.95,1.12);
        if(floorReflect>0.) c+=bounce(r,blue,copper,floorReflect*.65);
        for(int i=0;i<3;i++){
            float z=i==0?-5.:i==1?-21.:-37.;
            c+=.58*(base+.13)*(lamp(vec3(-4.,3.8,z+3.),n,r,i==1?copper:blue)
                +lamp(vec3(4.3,4.7,z-1.),n,r,i==1?blue:copper));
        }
        c+=lamp(vec3(0,2,-44),n,r,mix(blue,copper,power.z)*.74);
        c+=.32*power.y*lamp(eye+vec3(0,-.25,0),n,r,vec3(.11,.59,.88));
        c+=pulse.w*lamp(pulse.xyz,n,r,vec3(1.44,.23,.037))*.77;
        if(receiver){
            c+=base*vec3(.29,.34,.43)*(.48+1.27*grain);
            c+=vec3(.21,.17,.12)*smoothstep(.71,.89,scars)*smoothstep(.41,.82,wear);
            c+=.24*rim*vec3(.17,.72,.96);
        }
        c*=occlusion;
    }
    if(beam.w>0. && pos.z < -13. && pos.z > -28.) {
        float rail=abs(abs(pos.x)-2.65);
        float field=exp(-1.4*abs(pos.y)-rail*1.8);
        c+=beam.w*vec3(.04,.68,1.3)*(field+.65*exp(-.38*distance(pos,vec3(0.,4.47,-21.))));
    }
    if(beam.z>0.){
        float range=length(pos.xz-beam.xy);
        float flash=exp(-.72*range)+.54*exp(-abs(range-2.16)*3.-abs(pos.y));
        // Leave the pupil dark enough to read through the targeting light.
        float housing = tint.a>.86 && tint.a<.91 ? .04 : .27+.73*exp(-abs(pos.y)*1.6);
        c+=vec3(1.92,.067,.17)*beam.z*flash*housing;
    }
    float fog=1.-exp(-d*.026);
    vec3 haze=mix(vec3(.014,.109,.192),vec3(.18,.049,.043),smoothstep(-2.,4.,pos.x));
    haze+=vec3(.13,.33,.43)*exp(-abs(pos.y-.49)*1.5)*noise(pos.xz*.41+t*.09);
    c=mix(c,haze,fog);
    c=c/(.91+.36*c);
    finalColor=vec4(c+vec3(1.,.38,.1)*power.w,1.);
}
