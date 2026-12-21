#version 300 es
precision highp float;
in vec2 fragTexCoord;
uniform sampler2D texture0;
uniform float seconds;
uniform float coverage;
out vec4 finalColor;
float hash(vec2 q) {
    vec3 p=fract(q.xyx*vec3(.1031,.11369,.13787));
    p+=dot(p,p.yzx+19.19);
    return fract((p.x+p.y)*p.z);
}
float n(vec2 p) {
    vec2 i=floor(p),u=fract(p);
    u=u*u*(3.-2.*u);
    return mix(mix(hash(i),hash(i+vec2(1,0)),u.x),
               mix(hash(i+vec2(0,1)),hash(i+1.),u.x),u.y);
}
float cloud(vec2 p) {
    mat2 m=mat2(1.51,1.46,-1.46,1.51);
    return .55*n(p)+.27*n(m*p)+.13*n(m*m*p)+.05*n(m*m*m*p);
}
void main(){
    float t=seconds;
    vec2 uv=fragTexCoord;
    vec2 q=uv*vec2(800.,450.);
    float drift=cloud(q*.012+vec2(.04,-.18)*t);
    float ripple=cloud(q*.034+drift*2.+vec2(.06,.15)*t);
    float beam=cloud(vec2(q.x*.021+q.y*.008+.23*ripple-t*.088,q.y*.0018));
    vec3 sea=mix(vec3(.026,.052,.172),vec3(.016,.51,.57),
                 (1.-smoothstep(-.17,.9,uv.y))*(.46+.92*beam));
    sea+=vec3(.11,.39,.32)*pow(beam,4.)*(1.-uv.y)*2.;
    for(int i=0;i<3;i++){
        float k=float(i);
        float x=q.x*.006+43.1*k;
        float crest=.59+.12*k-.31*pow(abs(2.*uv.x-1.),1.7)
           +.38*(n(vec2(x,k+3.))-.41)+.096*n(vec2(x*6.7,k));
        vec3 reef=mix(vec3(.033,.17,.29),vec3(.052,.023,.147),k*.5);
        sea=mix(sea,reef*(.51+ripple*.84),.73*smoothstep(crest-.005,crest+.01,uv.y));
    }
    float sparkle=exp(-32.*abs(ripple+.37*drift-.67));
    sea+=sparkle*vec3(.021,.106,.13);
    if(coverage>.5 && q.y>=58.) {
        // Sample the actual score field. Restrict refraction to the width
        // of a single sample so aim and painted boundaries stay aligned.
        vec2 pos=(q-vec2(0,58)+5.*(vec2(drift,ripple)-.5))/vec2(800,392);
        vec4 dye=texture(texture0,pos);
        vec2 texel=1./vec2(200,98);
        // Smooth single-sample flecks into a liquid meniscus.
        vec2 diag=.77*texel;
        dye=dye*.42+.145*(texture(texture0,pos+diag)+texture(texture0,pos-diag)
              +texture(texture0,pos+vec2(diag.x,-diag.y))+texture(texture0,pos+vec2(-diag.x,diag.y)));
        vec4 gx=texture(texture0,pos+vec2(texel.x,0))-texture(texture0,pos-vec2(texel.x,0));
        vec4 gy=texture(texture0,pos+vec2(0,texel.y))-texture(texture0,pos-vec2(0,texel.y));
        float border=clamp(length(gx)+length(gy),0.,1.);
        vec3 color=dye.rgb/max(.01,dye.a);
        float foam=.63*smoothstep(.01,1.,border)*(.27+.79*ripple);
        vec3 ink=pow(color,vec3(1.8))*(.16+.46*drift+.30*ripple);
        ink+=color*(foam+.14*sparkle);
        ink+=vec3(.24,.31,.36)*smoothstep(.35,1.05,gy.a+.25*gx.a);
        ink+=pow(ripple,5.)*.32*vec3(.34,.71,.92);
        sea=mix(sea,ink+.19*sea,smoothstep(.06,.86,dye.a));
    }
    finalColor=vec4(sea,1.);
}
