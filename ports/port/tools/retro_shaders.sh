#!/bin/sh
# retro_shaders.sh: the retro filters' shaders (port/render/rd_retro_body.glsl with rd_retro_vk.frag, rd_retro.vert and
# rd_retro_gl.frag) into rd_retro_shaders.h: SPIR-V for Vulkan, and the OpenGL 2.1 shader's text. Run from ports/ after
# changing them, and commit the header. Needs glslc (the Vulkan SDK or shaderc) and spirv-val. There is no DXBC: Direct3D
# 12 has no GPU filters yet (fxc builds the HLSL ones, tools/gpu_shaders.sh).
set -e
R=port/render
OUT=$R/rd_retro_shaders.h
TMP=$(mktemp -d)
glslc -fshader-stage=vert --target-env=vulkan1.0 -O "$R/rd_retro.vert" -o "$TMP/vs.spv"
glslc -fshader-stage=frag --target-env=vulkan1.0 -O "$R/rd_retro_vk.frag" -o "$TMP/ps.spv"
spirv-val --target-env vulkan1.0 "$TMP/vs.spv"
spirv-val --target-env vulkan1.0 "$TMP/ps.spv"
# the OpenGL one, its include written in
awk -v body="$R/rd_retro_body.glsl" '/^#include "rd_retro_body.glsl"/ { while ((getline l < body) > 0) print l; next } { print }' \
    "$R/rd_retro_gl.frag" > "$TMP/gl.frag"
glslangValidator -S frag "$TMP/gl.frag" > /dev/null
glslangValidator -S vert "$R/rd_retro_gl.vert" > /dev/null

array() {
    echo "static const unsigned char $1[] = {"
    od -An -v -tu1 "$2" | sed 's/  */ /g; s/^ //; s/ $//; s/ /, /g; s/$/,/; s/^/    /'
    echo "};"
}

{
    echo "/* rd_retro_shaders.h  the retro filters' shaders, built by port/tools/retro_shaders.sh with glslc: do not edit */"
    echo
    array rd_retro_vs_spirv "$TMP/vs.spv"
    echo
    array rd_retro_ps_spirv "$TMP/ps.spv"
    echo
    echo "static const char rd_retro_gl_ps[] ="
    sed -e 's/\\/\\\\/g' -e 's/"/\\"/g' -e 's/^/    "/' -e 's/$/\\n"/' "$TMP/gl.frag"
    echo "    ;"
    echo
    echo "static const char rd_retro_gl_vs[] ="
    sed -e 's/\\/\\\\/g' -e 's/"/\\"/g' -e 's/^/    "/' -e 's/$/\\n"/' "$R/rd_retro_gl.vert"
    echo "    ;"
} > "$OUT"
rm -rf "$TMP"
echo "$OUT"
