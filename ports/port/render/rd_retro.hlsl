/*
 * rd_retro.hlsl  The retro filters on the GPU for Direct3D 12 (DXBC): rd_retro_body.glsl's code in HLSL, kept in step with it
 * by hand. Its vertex shader is rd_gpu_resolve.hlsl's vs_full. port/tools/retro_shaders.sh builds it with vkd3d-compiler
 * (not fxc: the project's other DXBC is fxc's), and rd_retro_shaders.h has the bytes.
 *
 * The slots are SDL_GPU's: the frame in space 2, the uniforms in space 3 (as rd_gpu_resolve.hlsl).
 *   u0 = (scaler: 0 off, 1 sharp, 2 2xSaI, 3 xBR; scanlines' dark line's brightness 0..1; scanline size; mask's other
 *         two colours' brightness 0..1)
 *   u1 = (target width, target height, bulge k (0 flat), flags: 1 scanlines, 2 mask)
 *   u2 = (the frame's width, height)
 */

Texture2D<float4> frame : register(t0, space2);
SamplerState s0 : register(s0, space2);

cbuffer Retro : register(b0, space3) {
    float4 u0;
    float4 u1;
    float4 u2;
};

float mod1(float x, float y) {
    return x - y * floor(x / y);
}

float3 S(float x, float y) {
    int2 p = clamp(int2((int)floor(x), (int)floor(y)), int2(0, 0), int2(639, 479));
    return frame.Load(int3(p, 0)).rgb;
}

bool same(float3 a, float3 b) {
    return all(a == b);
}

float3 q8(float3 c) {
    return floor(c * 255.0 + 0.5);
}

float3 mix2(float3 a, float3 b) {
    return floor((q8(a) + q8(b)) * 0.5) / 255.0;
}

float3 mix4(float3 a, float3 b, float3 c, float3 d) {
    return floor((q8(a) + q8(b) + q8(c) + q8(d)) * 0.25) / 255.0;
}

/* ---- 2xSaI ---- */

float sai_one(float3 a, float3 b, float3 c, float3 d) {
    float x = 0.0, y = 0.0, r = 0.0;
    if (same(a, c)) { x += 1.0; } else if (same(b, c)) { y += 1.0; }
    if (same(a, d)) { x += 1.0; } else if (same(b, d)) { y += 1.0; }
    if (x <= 1.0) { r += 1.0; }
    if (y <= 1.0) { r -= 1.0; }
    return r;
}

float sai_two(float3 a, float3 b, float3 c, float3 d) {
    return -sai_one(a, b, c, d);
}

/* the pixel (x, y)'s corner cx, cy (each 0 or 1) */
float3 sai(float x, float y, float cx, float cy) {
    float3 I = S(x - 1.0, y - 1.0), E = S(x, y - 1.0), F = S(x + 1.0, y - 1.0), J = S(x + 2.0, y - 1.0);
    float3 G = S(x - 1.0, y), A = S(x, y), B = S(x + 1.0, y), K = S(x + 2.0, y);
    float3 H = S(x - 1.0, y + 1.0), C = S(x, y + 1.0), D = S(x + 1.0, y + 1.0), L = S(x + 2.0, y + 1.0);
    float3 M = S(x - 1.0, y + 2.0), N = S(x, y + 2.0), O = S(x + 1.0, y + 2.0);
    float3 p0, p1, p2;     /* right of A, below A, below right */
    if (cx < 0.5 && cy < 0.5) {
        return A;
    }
    if (same(A, D) && !same(B, C)) {
        p0 = ((same(A, E) && same(B, L)) || (same(A, C) && same(A, F) && !same(B, E) && same(B, J))) ? A : mix2(A, B);
        p1 = ((same(A, G) && same(C, O)) || (same(A, B) && same(A, H) && !same(G, C) && same(C, M))) ? A : mix2(A, C);
        p2 = A;
    } else if (same(B, C) && !same(A, D)) {
        p0 = ((same(B, F) && same(A, H)) || (same(B, E) && same(B, D) && !same(A, F) && same(A, I))) ? B : mix2(A, B);
        p1 = ((same(C, H) && same(A, F)) || (same(C, G) && same(C, D) && !same(A, H) && same(A, I))) ? C : mix2(A, C);
        p2 = B;
    } else if (same(A, D) && same(B, C)) {
        if (same(A, B)) {
            p0 = A;
            p1 = A;
            p2 = A;
        } else {
            float r = sai_one(A, B, G, E) + sai_two(B, A, K, F) + sai_two(B, A, H, N) + sai_one(A, B, L, O);
            p2 = r > 0.0 ? A : (r < 0.0 ? B : mix4(A, B, C, D));
            p0 = mix2(A, B);
            p1 = p0;
        }
    } else {
        p2 = mix4(A, B, C, D);
        p0 = (same(A, C) && same(A, F) && !same(B, E) && same(B, J)) ? A
             : ((same(B, E) && same(B, D) && !same(A, F) && same(A, I)) ? B : mix2(A, B));
        p1 = (same(A, B) && same(A, H) && !same(G, C) && same(C, M)) ? A
             : ((same(C, G) && same(C, D) && !same(A, H) && same(A, I)) ? C : mix2(A, C));
    }
    return (cx > 0.5 && cy < 0.5) ? p0 : (cx < 0.5 ? p1 : p2);
}

/* ---- xBR ---- */

float dist(float3 a, float3 b) {
    float3 A = q8(a), B = q8(b);
    float rm = floor((A.r + B.r) * 0.5), dr = A.r - B.r, dg = A.g - B.g, db = A.b - B.b;
    return floor((512.0 + rm) * dr * dr / 256.0) + 4.0 * dg * dg + floor((767.0 - rm) * db * db / 256.0);
}

float3 blend(float3 a, float3 b, float q) {   /* a, and b by q of 4 */
    return floor((q8(a) * (4.0 - q) + q8(b) * q + 2.0) * 0.25) / 255.0;
}

float3 xbr(float x, float y, float cx, float cy) {
    float sx = cx * 2.0 - 1.0, sy = cy * 2.0 - 1.0;
    float3 E = S(x, y), F = S(x + sx, y), H = S(x, y + sy);
    float3 C, G, I, B, D, F4, H5, I4, I5;
    float e_, i_, dF, dH;
    if (dist(E, F) < 600.0 || dist(E, H) < 600.0) {
        return E;
    }
    C = S(x + sx, y - sy);
    G = S(x - sx, y + sy);
    I = S(x + sx, y + sy);
    B = S(x, y - sy);
    D = S(x - sx, y);
    F4 = S(x + 2.0 * sx, y);
    H5 = S(x, y + 2.0 * sy);
    I4 = S(x + 2.0 * sx, y + sy);
    I5 = S(x + sx, y + 2.0 * sy);
    e_ = dist(E, C) + dist(E, G) + dist(I, F4) + dist(I, H5) + 4.0 * dist(H, F);
    i_ = dist(H, D) + dist(H, I5) + dist(F, I4) + dist(F, B) + 4.0 * dist(E, I);
    if (e_ >= i_) {
        return E;
    }
    dF = dist(E, F);
    dH = dist(E, H);
    return blend(E, dF <= dH ? F : H, e_ * 2.0 <= i_ ? 3.0 : 2.0);
}

/* ---- the picture ---- */

float4 ps_retro(float4 pos : SV_Position) : SV_Target0 {
    float scaler = u0.x, dark = u0.y, size = u0.z, moff = u0.w;
    float k = u1.z, flags = u1.w;
    float2 uv = pos.xy / u1.xy;
    float2 m, sp, cc;
    float3 col;
    if (k > 0.0) {      /* a barrel: further out, a place further out still; what runs off the frame is black */
        float2 c = uv * 2.0 - 1.0;
        float2 s = c * (1.0 + k * c.yx * c.yx);
        uv = s * 0.5 + 0.5;
        if (uv.x < 0.0 || uv.x >= 1.0 || uv.y < 0.0 || uv.y >= 1.0) {
            return float4(0.0, 0.0, 0.0, 1.0);
        }
    }
    m = floor(uv * float2(1280.0, 960.0));
    sp = floor(m * 0.5);
    cc = m - sp * 2.0;
    if (scaler > 1.5 && scaler < 2.5) {
        col = sai(sp.x, sp.y, cc.x, cc.y);
    } else if (scaler > 2.5) {
        col = xbr(sp.x, sp.y, cc.x, cc.y);
    } else {
        float2 t = clamp(floor(uv * u2.xy), float2(0.0, 0.0), u2.xy - 1.0);     /* any size of frame, its own pixels */
        col = frame.Load(int3((int)t.x, (int)t.y, 0)).rgb;
    }
    if (mod1(flags, 2.0) >= 1.0 && mod1(floor(m.y / size), 2.0) > 0.5) {     /* the lines in turn: size bright, size dark */
        col *= dark;
    }
    if (flags >= 2.0) {
        float kx = mod1(m.x, 3.0);
        col *= float3(kx < 0.5 ? 1.0 : moff, (kx > 0.5 && kx < 1.5) ? 1.0 : moff, kx > 1.5 ? 1.0 : moff);
    }
    return float4(col, 1.0);
}
