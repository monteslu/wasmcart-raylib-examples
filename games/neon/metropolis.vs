#version 300 es
precision highp float;
in vec3 vertexPosition;
in vec3 vertexNormal;
in vec2 vertexTexCoord;
out vec3 curved;
in vec4 vertexColor;
uniform mat4 mvp;
out vec4 tint;
uniform vec3 eye;
out vec3 pos, eyeOffset;
void main() {
    curved = vertexTexCoord.x < -7. ? vertexNormal : vec3(0.);
    pos = vertexPosition;
    eyeOffset = vertexPosition - eye;
    tint = vertexColor;
    gl_Position = mvp * vec4(pos, 1.);
}
