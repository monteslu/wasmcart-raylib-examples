#version 300 es
precision highp float;
in vec3 vertexPosition;
in vec4 vertexColor;
uniform mat4 mvp;
uniform float overlayDepth;
out vec3 p;
out vec4 tint;
void main() {
    tint = vertexColor;
    p = vertexPosition;
    gl_Position = mvp * vec4(p, 1.);
    if (overlayDepth > .5)
        gl_Position.z = -.994 + .005 * gl_Position.z;
}
