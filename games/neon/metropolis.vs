#version 300 es
precision highp float;
in vec3 vertexPosition;
in vec4 vertexColor;
uniform mat4 mvp;
out vec4 tint;
uniform vec3 eye;
out vec3 pos, eyeOffset;
void main() {
    pos = vertexPosition;
    eyeOffset = vertexPosition - eye;
    tint = vertexColor;
    gl_Position = mvp * vec4(pos, 1.);
}
