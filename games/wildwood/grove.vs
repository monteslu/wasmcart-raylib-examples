#version 300 es
precision highp float;
in vec3 vertexPosition;
in vec4 vertexColor;
uniform mat4 mvp;
uniform float t;
out vec4 tint;
out vec3 p;
void main(){
    p=vertexPosition;
    tint=vertexColor;
    if (vertexColor.a>.68&&vertexColor.a<.85){
        p.x+=min(p.y,.95)*(.16*sin(t*1.9+p.z*.32)+.06*sin(t*4.1+p.x*2.));
    }
    gl_Position=mvp*vec4(p,1.);
}
