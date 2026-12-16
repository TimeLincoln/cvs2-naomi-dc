#version 120
/* the retro filters for OpenGL 2.1. The picture is drawn into a texture whose row 0 is the picture's top (as SDL takes
   a texture's rows), so gl_FragCoord's rows from 0 are the filter's */
uniform sampler2D src;
uniform vec4 u0;
uniform vec4 u1;
uniform vec4 u2;
#define TEX(s, c) texture2D(s, c)
#include "rd_retro_body.glsl"
void main() {
    gl_FragColor = retro(gl_FragCoord.xy);
}
