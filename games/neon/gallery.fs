#version 300 es
precision highp float;
in vec3 curved;
vec3 surfaceNormal(vec3 p) {
    vec3 face = normalize(cross(dFdx(p), dFdy(p)));
    if(dot(curved,curved)<.01) return face;
    vec3 unit = normalize(curved);
    return dot(unit,face)<0. ? -unit : unit;
}
in vec4 tint;
in vec3 pos,eyeOffset;
uniform vec3 eye;
uniform vec4 status; // time, gate centre, seconds remaining, alarm
uniform sampler2D reflection;
out vec4 finalColor;
const vec3 amber=vec3(1.,.32,.035), cyan=vec3(.018,.74,1.), coral=vec3(1.,.036,.18);
float hash(vec2 p){
    vec3 q=fract(p.xyx*vec3(.1337,.1081,.1544));
    q+=dot(q,q.zyx+27.7);
    return fract((q.x+q.y)*q.z);
}
float noise(vec2 p){
    vec2 a=floor(p),u=fract(p);u=u*u*(3.-2.*u);
    return mix(mix(hash(a),hash(a+vec2(1.,0.)),u.x),mix(hash(a+vec2(0.,1.)),hash(a+1.),u.x),u.y);
}
float mineral(vec2 p){
    mat2 rot=mat2(1.63,1.31,-1.31,1.63);
    float m=0.,w=.5;
    for(int i=0;i<5;i++){m+=w*noise(p);p=rot*p+12.97;w*=.51;}
    return m;
}
// Closest approach to a luminous rod running parallel to the x axis.
float beam(vec2 centre){
    vec2 ray=eyeOffset.yz;
    vec2 delta=centre-eye.yz;
    vec2 d=delta-ray*clamp(dot(delta,ray)/max(.0001,dot(ray,ray)),0.,1.);
    return .18/(1.+130.*dot(d,d));
}
// Integrate the narrow shaft of a case spotlight along the visible ray.
float shaft(vec2 at) {
    vec2 ray=eyeOffset.xz;
    float k=clamp(dot(at-eye.xz,ray)/max(dot(ray,ray),.001),0.,1.);
    vec3 p=eye+k*eyeOffset;
    float w=max(.13,1.09-.105*p.y);
    float r=length(p.xz-at)/w;
    return smoothstep(0.,.65,k*length(eyeOffset))*(.06*exp(-r*r)+.046*exp(-abs(r-.84)*12.));
}
void main(){
    vec3 view=normalize(-eyeOffset);
    vec3 n=surfaceNormal(pos);
    vec3 rv=reflect(-view,n);
    float t=status.x;
    vec3 col=tint.rgb;
    float f=pow(1.-clamp(dot(n,view),0.,1.),3.);
    vec3 light=vec3(.26,.19,.39)+.7*cyan*exp(-.12*abs(pos.z-1.))+
               .76*amber*exp(-.21*abs(pos.z-6.))+.53*coral*exp(-.21*abs(pos.z+7.));
    if(tint.g<.01&&tint.b>.99&&tint.r>.99){
        float grain=mineral(pos.xz*1.64);
        float vein=abs(mineral(pos.xz*.24+grain*.07)-.49);
        vec2 uv=gl_FragCoord.xy/vec2(1920.,1080.);
        uv.y=1.-uv.y;
        vec3 mirror=texture(reflection,uv+(grain-.5)*.003).rgb;
        col=mix(vec3(.04,.025,.09)*light,mirror,.37+.41*f);
        col+=vec3(.25,.14,.1)*exp(-vein*120.);
        col+=amber*.31*exp(-abs(pos.z-6.)*1.8)+cyan*.19*exp(-abs(pos.z-1.));
        col+=coral*.34*exp(-abs(pos.z+7.)*1.5)*smoothstep(1.,2.,abs(pos.x-status.y));
    }else if(tint.g>.99&&tint.b<.01&&tint.r<.01){
        // A continuous silk mural wraps each side wall. The east and west
        // pieces have different pigments, flow and points of origin.
        vec2 q=vec2(pos.z*.17+sign(pos.x)*7.,pos.y*.21);
        float m=mineral(q+vec2(.017*t,0.));
        float wave=mineral(q*2.6+m*2.1);
        float ink=sin(wave*13.+m*7.+q.x);
        col=mix(vec3(.023,.011,.075),pos.x>0.?vec3(.41,.037,.19):vec3(.059,.19,.45),.5+.5*ink);
        col+=mix(amber,cyan,m)*.64*pow(abs(ink),36.)*wave;
        col*=.39+.61*smoothstep(.1,3.,pos.y);
    }else if(tint.a<.98){
        col*=1.31;
    }else {
        vec3 spec=mix(vec3(.033,.024,.092),vec3(.99,.7,.34),smoothstep(.74,1.,rv.y));
        spec+=cyan*pow(max(0.,dot(rv,normalize(vec3(1.,.4,-.5)))),16.);
        spec+=coral*pow(max(0.,dot(rv,normalize(vec3(-.9,.21,1.)))),11.);
        col=col*(.27+.57*light)+spec*(.45+f);
        if(tint.b>.8&&tint.g>.3){
            // Independent reflective and internal facets with sharp caustics.
            vec3 bend=refract(-view,n,.47);
            vec3 axis=normalize(vec3(.42,.82,-.34));
            float facet=.5+.5*sin(12.*dot(bend,axis)+6.*rv.z);
            float shine=pow(abs(dot(rv,axis)),18.);
            vec3 body=tint.r>.8?vec3(.78,.014,.11):vec3(.032,.22,.85);
            vec3 edge=tint.r>.8?vec3(1.,.38,.09):vec3(.02,.88,1.);
            col=mix(.26*body,edge,.09+.72*facet)+f*body+.25*body;
            col+=vec3(1.)*(.84*shine+.63*pow(abs(cos(4.*rv.x+7.*rv.y+rv.z)),38.));
        }
    }
    col+=amber*beam(vec2(.46,6.))+cyan*beam(vec2(1.28,1.));
    col+=cyan*shaft(vec2(0.,-11.))+coral*shaft(vec2(-5.6,-4.5));
    col+=coral*status.w*.23;
    if(status.z>0.&&status.z<6.)col+=coral*(.06+.06*sin(t*13.));
    finalColor=vec4(col,1.);
}
