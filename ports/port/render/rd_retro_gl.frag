#version 120
/* the retro filters for OpenGL 2.1: gl_FragCoord's origin is the bottom left, the filter's the top */
uniform sampler2D src;
uniform vec4 u0;
uniform vec4 u1;
#define TEX(s, c) texture2D(s, c)
#include "rd_retro_body.glsl"
void main() {
    gl_FragColor = retro(vec2(gl_FragCoord.x, u1.y - gl_FragCoord.y));
}
