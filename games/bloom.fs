#version 300 es
precision highp float;
in vec2 fragTexCoord;
uniform sampler2D texture0;
uniform vec2 delta;
out vec4 finalColor;
vec3 sampleLight(vec2 p) {
    vec3 c=texture(texture0,p).rgb;
    float peak=max(c.r,max(c.g,c.b));
    return delta.y==0. ? c*smoothstep(.58,1.,peak) : c;
}
void main() {
    vec2 p=fragTexCoord;
    vec3 sum=sampleLight(p)*.227027;
    sum+=.316216*(sampleLight(p+delta*1.384615)+sampleLight(p-delta*1.384615));
    sum+=.070270*(sampleLight(p+delta*3.230769)+sampleLight(p-delta*3.230769));
    finalColor=vec4(sum,1.);
}
