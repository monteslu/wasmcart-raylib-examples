#version 300 es
precision highp float;
in vec3 vertexPosition;
in vec4 vertexColor;
uniform mat4 mvp;
uniform float bend;
out vec4 tint;
out vec3 pos;
void main() {
    pos = vertexPosition;
    tint = vertexColor;
    vec3 road = pos;
    if (pos.z > -160.) {
        float d = max(0., -pos.z);
        road.x += bend * d * d / (1. + .012 * d);
    }
    gl_Position = mvp * vec4(road, 1.);
}
