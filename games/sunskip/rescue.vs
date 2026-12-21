#version 300 es
precision highp float;
in vec3 vertexPosition;
in vec4 vertexColor;
uniform mat4 mvp;
uniform vec4 search;
out vec4 tint;
out vec3 pos;
out vec2 normalXY;
void main() {
    pos = vertexPosition;
    tint = vertexColor;
    normalXY = vec2(0.);
    if (tint.b > .999 && tint.r > .999 && tint.g < .001) {
        vec3 phase = vec3(dot(pos.xz, vec2(.51, .61)), dot(pos.xz, vec2(-.64, .37)),
                          dot(pos.xz, vec2(.11, .29))) +
                     vec3(1.8, -2.3, 1.3) * search.w;
        vec2 deform = vec2(sin(dot(pos.xz, vec2(.123, .062)) + .57 * search.w),
                           cos(dot(pos.xz, vec2(.102, -.23)) - .313 * search.w));
        phase += vec3(deform * .82, deform.x + deform.y);
        vec3 h = vec3(.07, .09, .19);
        pos.y = dot(h, sin(phase));
        vec3 a = h * cos(phase);
        normalXY = -vec2(dot(a, vec3(.51, -.64, .11)), dot(a, vec3(.61, .37, .29)));
    }
    gl_Position = mvp * vec4(pos, 1.);
}
