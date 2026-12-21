#version 300 es
precision highp float;
uniform sampler2D texture0;
uniform vec4 matchState; // clock, rally, serving, power
uniform vec4 flight; // ball coordinates and velocity
uniform vec4 players; // two teams' scores and last contact side
in vec2 fragTexCoord;
out vec4 finalColor;
float hash(vec2 p){
    vec3 q=fract(p.xyx*vec3(.1637,.1093,.1379));
    q+=dot(q,q.yxz+29.94);
    return fract((q.x+q.z)*q.y);
}
float noise(vec2 p){
    vec2 i=floor(p),f=fract(p);
    f=f*f*(3.-2.*f);
    return mix(mix(hash(i),hash(i+vec2(1.,0.)),f.x),mix(hash(i+vec2(0.,1.)),hash(i+1.),f.x),f.y);
}
float cloud(vec2 p){
    float f=0.,w=.5;
    for(int i=0;i<5;i++){
        f+=w*noise(p);w*=.51;
        p=mat2(1.65,1.23,-1.23,1.65)*p+9.;
    }
    return f;
}
const vec3 teal=vec3(.07,.83,.94),magenta=vec3(1.,.14,.49);
void main(){
    vec2 uv=fragTexCoord,p=uv*vec2(800.,450.);
    float t=matchState.x;
    vec3 base=texture(texture0,uv).rgb;
    vec3 color=base;
    vec3 home=p.x<400.?teal:magenta;
    float cheer=min(1.,matchState.y*.115+matchState.w*.5+matchState.z*.69);
    float score=players.x+players.y;
    float late=clamp(score*.1,0.,1.);
    float arc=pow((p.x-400.)*.0025,2.);
    float rows=p.y+33.*arc;
    if(p.y<280.){
        float mask=1.-smoothstep(.30,.57,uv.y);
        vec2 drift=uv*vec2(4.,9.)+vec2(.064*t,.43*sin(t*.47+uv.x*4.));
        float vapour=cloud(drift);
        float haze=cloud(drift*2.+vapour*3.6);
        float curtain=sin(8.*uv.x+t*.54+3.*vapour)*.065+.17;
        float folds=.14+.86*cloud(vec2(28.*uv.x+vapour,.8*uv.y+.11*t));
        vec3 aurora=mix(vec3(.16,.48,.91),vec3(.066,.82,.68),late);
        color*=1.-.4*mask;
        color+=mask*(aurora*folds*exp(-abs(uv.y-curtain)*10.)+
                     mix(magenta,teal,haze)*vapour*haze*.46);
        color*=1.-.47*late*mask;
        color+=.29*mask*vec3(.54,.32,.91)*pow(max(0.,haze),3.);
        // High wisps cross the disc without obscuring the ball.
        float veil=exp(-abs(uv.y-.36-.086*vapour)*38.);
        color=mix(color,vec3(.76,.2,.53),.55*haze*veil);
        color+=step(.9994,hash(floor(p*.83)))*mask*(.52+.34*sin(t*3.+p.x));
    }
    if(p.y>130.){
        float side=sign(p.x-400.);
        float beam=abs(p.x-400.-side*(329.-(339.-p.y)*(.48+.21*sin(t*.63+side))));
        color+=home*(.095+cheer*.13)*exp(-beam*.041)*smoothstep(134.,320.,p.y);
    }
    if(rows>311.){
        // Seated spectators have independent bob, jersey hue and glowsticks.
        color=vec3(.028,.023,.082)+.05*home;
        if(rows<314.)color+=home*.81;
        float band=floor((rows-314.)/13.);
        float stride=8.8+band*.88;
        float x=p.x/stride+hash(vec2(band,7.))*13.;
        vec2 seat=vec2(floor(x),band);
        float id=hash(seat);
        float wave=sin(t*4.8+id*7.+p.x*.009);
        vec2 q=vec2(fract(x)-.5,fract((rows-314.)/13.)-.55);
        q.y+=.096*wave+.14*cheer*wave;
        float stripe=hash(seat+128.);
        if(rows>314.&&stripe>.056){
            float helmet=length(q*vec2(1.,1.17));
            vec3 helmetColor=mix(vec3(.063,.06,.19),home,id*.48+.15);
            if(helmet<.35)color=helmetColor*(1.-q.y*1.7);
            if(q.y>.23&&abs(q.x)<.41)color=helmetColor*.57;
            if(abs(q.x)<.26&&abs(q.y)<.079)color=vec3(.016,.022,.08);
            if(abs(abs(q.x)-.117)<.041 && abs(q.y)<.043)color=home*.91;
            if(stripe>.58&&abs(q.x-.39)<.06&&abs(q.y+.17)<.21)
                color=mix(home,vec3(1.,.89,.48),id)*(.7+.27*wave);
        }
        color*=.57+cheer*.17;
        if(rows>371.) color*=exp(-(rows-371.)*.07);
    }
    float reflected=abs(flight.x-p.x)+.58*abs(384.-p.y);
    color+=vec3(.66,.39,.09)*exp(-reflected*.023)*smoothstep(140.,380.,flight.y);
    finalColor=vec4(color,1.);
}
