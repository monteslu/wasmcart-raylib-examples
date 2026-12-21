#version 300 es
precision highp float;
in vec3 vertexPosition;
in vec3 vertexNormal;
in vec2 vertexTexCoord;
out vec3 curved;
in vec4 vertexColor;
uniform mat4 mvp;
uniform vec4 race;
out vec3 pos;
out vec4 tint;
out vec2 slope;
void main() {
    curved = vertexTexCoord.x < -7. ? vertexNormal : vec3(0.);
    tint = vertexColor;
    pos = vertexPosition;
    slope = vec2(0.);
    if (tint.r > .999 && tint.g < .001 && tint.b > .999) {
        vec2 p = vec2(pos.x, race.x - pos.z);
        vec3 phase =
            vec3(dot(p, vec2(.61, .83)), dot(p, vec2(-.43, .49)), dot(p, vec2(.27, 1.63))) +
            vec3(-2.4, 1.8, -3.3) * race.y;
        pos.y = dot(sin(phase), vec3(.146, .24, .069));
        vec3 a = cos(phase) * vec3(.146, .24, .069);
        slope = vec2(-dot(a, vec3(.61, -.43, .27)), dot(a, vec3(.83, .49, 1.63)));
    }
    gl_Position = mvp * vec4(pos, 1.);
}
