#version 300 es
precision highp float;
in vec3 vertexPosition;
in vec4 vertexColor;
uniform mat4 mvp;
out vec4 tint;
out vec3 pos;
void main() {
    pos = vertexPosition;
    tint = vertexColor;
    gl_Position = mvp * vec4(pos, 1.);
}
