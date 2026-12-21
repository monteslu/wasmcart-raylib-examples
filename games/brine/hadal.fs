#version 300 es
precision highp float;
uniform vec4 survey; // camera, clock, danger
uniform vec4 keel;   // pilot screen coords, heading, lamp power
uniform vec4 sonar;  // pulse origin, radius, strength
uniform vec2 contours[21];
out vec4 finalColor;
float hash(vec2 p){
    vec3 q=fract(p.xyx*vec3(.127,.153,.121));
    q+=dot(q,q.zyx+31.76);
    return fract((q.x+q.y)*q.z);
}
float noise(vec2 p){
    vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);
    return mix(mix(hash(i),hash(i+vec2(1.,0.)),f.x),mix(hash(i+vec2(0.,1.)),hash(i+1.),f.x),f.y);
}
float fbm(vec2 p){
    float a=.51,f=0.;
    for(int i=0;i<5;i++){f+=a*noise(p);p=mat2(1.54,-1.37,1.37,1.54)*p+17.3;a*=.51;}
    return f;
}
void main(){
    vec2 p=vec2(gl_FragCoord.x,1080.-gl_FragCoord.y)/2.4;
    vec2 w=p+survey.xy;
    float t=survey.z,panic=survey.w;
    vec2 offset=p-keel.xy;
    float dist=length(offset);
    float ahead=offset.x*keel.z-69.;
    float cone=abs(offset.y-2.)/(8.+max(0.,ahead)*.31);
    float lamp=smoothstep(-4.,7.,ahead)*exp(-abs(ahead)*.0055)*(1.-smoothstep(.54,1.3,cone))*keel.w;
    float shaft=w.x*.016+w.y*.005;
    float f=fbm(w*.008+vec2(.07*t,-.13*t));
    float fog=fbm(w*.015+2.*f+.04*t);
    float ray=fbm(vec2(shaft+f*.3,.09*t));
    float depth=clamp(w.y/1130.,0.,1.);
    vec3 top=mix(vec3(.008,.36,.42),vec3(.02,.05,.15),depth);
    vec3 col=mix(vec3(.002,.018,.056),top,clamp(.22+.72*f+.18*fog,0.,1.));
    col+=vec3(.16,.64,.77)*(1.18-depth)*pow(ray,3.)*(1.-.57*p.y/450.);
    col+=.23*vec3(.26,.6,.7)*pow(max(0.,sin(shaft*1.8+f*1.22+.72*t)),13.)*ray;
    // Far volcanic ridges and isolated basalt needles recede into the silt.
    vec2 far=p+survey.xy*.36;
    for(int j=0;j<3;j++){
        float a=float(j);
        float x=far.x*.007*(1.+a*.56)+57.*a;
        float ridge=289.+95.*a-110.*fbm(vec2(x,41.));
        ridge-=116.*pow(noise(vec2(3.*x,118.)),4.);
        if(far.y-survey.y*.27>ridge){
            col=mix(col,vec3(.012,.032,.09)+.063*ray*vec3(.34,.8,.85),.34+.2*a);
        }
    }
    float pingDist=distance(p,sonar.xy)-sonar.z;
    float echo=sonar.w*(exp(-abs(pingDist)*.094)+.21*exp(-abs(pingDist+26.)*.07));
    float glimmer=pow(max(fog,0.),4.);
    col+=vec3(.47,.83,.82)*lamp*(.29+.54*fog);
    col+=vec3(.05,.31,.31)*glimmer;
    col+=vec3(.16,.46,.54)*exp(-dist*.011)*keel.w;
    float u=min(p.x/40.,19.999);
    int seg=int(u);
    vec2 section=mix(contours[seg],contours[seg+1],fract(u));
    float roof=w.y-section.x;
    float floorDist=section.y-w.y;
    float edge=min(roof,floorDist);
    vec2 q=w*vec2(.017,.029);
    float fracture=fbm(q+vec2(0.,3.*noise(q*.39)));
    float cut=edge+18.*(fracture-.5)+7.*(noise(w*.207)-.5);
    if(cut<30.){
        float rough=fbm(q*3.+fracture);
        float vein=abs(rough-.47);
        float hot=max(0.,1.-36.*vein)*smoothstep(.59,.75,fracture);
        col*=.44+.56*smoothstep(-12.,30.,cut);
        if(cut<0.){
            float sheen=pow(1.-smoothstep(.01,.064,vein),4.);
            float rim=exp(cut*.068);
            vec3 rock=mix(vec3(.008,.012,.03),vec3(.155,.23,.28),rough*fracture);
            rock*=.13+.44*rim+lamp;
            rock+=vec3(.047,.27,.31)*(rim*(.14+.29*sheen)+.42*sheen*fracture);
            rock+=hot*mix(vec3(.09,.79,.78),vec3(1.,.21,.068),smoothstep(660.,850.,w.y));
            rock+=vec3(.12,.44,.5)*echo;
            col=rock;
        }
    }
    // Suspended detritus at three parallax depths.
    for(int i=0;i<3;i++){
        float k=float(i)+1.;
        vec2 s=(w-p*(.12*k-.29))*vec2(.07,.11)/k+vec2(t*.26,t*.55);
        vec2 g=floor(s);
        float sparkle=hash(g);
        vec2 b=fract(s)-.13-.74*vec2(hash(g+88.),hash(g+11.));
        float v=smoothstep(.86,.99,sparkle)*exp(-dot(b,b)*257.);
        col+=v*vec3(.49,.91,1.)*(.16+lamp*.74+echo);
    }
    col+=vec3(.062,.54,.45)*echo*(.27+.58*fracture);
    col+=vec3(.44,.07,.032)*panic*pow(length((p-vec2(400.,225.))/vec2(467.,303.)),2.)*(.52+.19*sin(6.*t));
    col*=1.11-.41*length((p-vec2(400.,225.))/vec2(415.,319.));
    finalColor=vec4(col,1.);
}
