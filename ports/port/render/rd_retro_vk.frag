#version 450
/* the retro filters for Vulkan (SPIR-V; SDL_GPU's slots: the sampler in set 2, the uniforms in set 3) */
layout(set = 2, binding = 0) uniform sampler2D src;
layout(set = 3, binding = 0) uniform U {
    vec4 u0;
    vec4 u1;
    vec4 u2;
};
layout(location = 0) out vec4 outc;
#define TEX(s, c) texture(s, c)
#include "rd_retro_body.glsl"
void main() {
    outc = retro(gl_FragCoord.xy);
}
