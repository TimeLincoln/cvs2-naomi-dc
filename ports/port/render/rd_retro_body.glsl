/*
 * rd_retro_body.glsl  The retro filters (sdl/post_filter.c) on the GPU: the game's 640 by 480 frame (src) through 2xSaI or
 * xBR, scanlines, the phosphor mask and the bulge, a pixel at a time. Shared by the Vulkan/Direct3D shader
 * (rd_retro_vk.frag) and the OpenGL one (rd_retro_gl.frag): the wrappers give TEX, src, u0 and u1 and call retro().
 * port/tools/retro_shaders.sh builds rd_retro_shaders.h from these.
 *
 *   u0 = (scaler: 0 off, 1 sharp, 2 2xSaI, 3 xBR; scanlines' dark line's brightness 0..1; scanline size; mask's other
 *         two colours' brightness 0..1)
 *   u1 = (target width, target height, bulge k (0 flat), flags: 1 scanlines, 2 mask)
 *   u2 = (the frame's width, height)
 *
 * The scalers work on the game's 640 by 480 frame (src), so for them it must be that size. The filter works on a 1280 by 960 grid
 * of the frame's pixels made two by two; the target, at any size, takes each pixel
 * from the grid's pixel it falls in, so at 1280 by 960 it is post_filter.c's frame.
 */

vec3 S(float x, float y) {
    x = clamp(x, 0.0, 639.0);
    y = clamp(y, 0.0, 479.0);
    return TEX(src, vec2((x + 0.5) / 640.0, (y + 0.5) / 480.0)).rgb;
}

bool same(vec3 a, vec3 b) {
    return all(equal(a, b));
}

vec3 q8(vec3 c) {
    return floor(c * 255.0 + 0.5);
}

vec3 mix2(vec3 a, vec3 b) {
    return floor((q8(a) + q8(b)) * 0.5) / 255.0;
}

vec3 mix4(vec3 a, vec3 b, vec3 c, vec3 d) {
    return floor((q8(a) + q8(b) + q8(c) + q8(d)) * 0.25) / 255.0;
}

/* ---- 2xSaI ---- */

float sai_one(vec3 a, vec3 b, vec3 c, vec3 d) {
    float x = 0.0, y = 0.0, r = 0.0;
    if (same(a, c)) { x += 1.0; } else if (same(b, c)) { y += 1.0; }
    if (same(a, d)) { x += 1.0; } else if (same(b, d)) { y += 1.0; }
    if (x <= 1.0) { r += 1.0; }
    if (y <= 1.0) { r -= 1.0; }
    return r;
}

float sai_two(vec3 a, vec3 b, vec3 c, vec3 d) {
    return -sai_one(a, b, c, d);
}

/* the pixel (x, y)'s corner cx, cy (each 0 or 1) */
vec3 sai(float x, float y, float cx, float cy) {
    vec3 I = S(x - 1.0, y - 1.0), E = S(x, y - 1.0), F = S(x + 1.0, y - 1.0), J = S(x + 2.0, y - 1.0);
    vec3 G = S(x - 1.0, y), A = S(x, y), B = S(x + 1.0, y), K = S(x + 2.0, y);
    vec3 H = S(x - 1.0, y + 1.0), C = S(x, y + 1.0), D = S(x + 1.0, y + 1.0), L = S(x + 2.0, y + 1.0);
    vec3 M = S(x - 1.0, y + 2.0), N = S(x, y + 2.0), O = S(x + 1.0, y + 2.0);
    vec3 p0, p1, p2;     /* right of A, below A, below right */
    if (cx < 0.5 && cy < 0.5) {
        return A;
    }
    if (same(A, D) && !same(B, C)) {
        p0 = (same(A, E) && same(B, L)) || (same(A, C) && same(A, F) && !same(B, E) && same(B, J)) ? A : mix2(A, B);
        p1 = (same(A, G) && same(C, O)) || (same(A, B) && same(A, H) && !same(G, C) && same(C, M)) ? A : mix2(A, C);
        p2 = A;
    } else if (same(B, C) && !same(A, D)) {
        p0 = (same(B, F) && same(A, H)) || (same(B, E) && same(B, D) && !same(A, F) && same(A, I)) ? B : mix2(A, B);
        p1 = (same(C, H) && same(A, F)) || (same(C, G) && same(C, D) && !same(A, H) && same(A, I)) ? C : mix2(A, C);
        p2 = B;
    } else if (same(A, D) && same(B, C)) {
        if (same(A, B)) {
            p0 = A, p1 = A, p2 = A;
        } else {
            float r = sai_one(A, B, G, E) + sai_two(B, A, K, F) + sai_two(B, A, H, N) + sai_one(A, B, L, O);
            p2 = r > 0.0 ? A : r < 0.0 ? B : mix4(A, B, C, D);
            p0 = mix2(A, B), p1 = p0;
        }
    } else {
        p2 = mix4(A, B, C, D);
        p0 = (same(A, C) && same(A, F) && !same(B, E) && same(B, J)) ? A
             : (same(B, E) && same(B, D) && !same(A, F) && same(A, I)) ? B : mix2(A, B);
        p1 = (same(A, B) && same(A, H) && !same(G, C) && same(C, M)) ? A
             : (same(C, G) && same(C, D) && !same(A, H) && same(A, I)) ? C : mix2(A, C);
    }
    return cx > 0.5 && cy < 0.5 ? p0 : cx < 0.5 ? p1 : p2;
}

/* ---- xBR ---- */

float dist(vec3 a, vec3 b) {
    vec3 A = q8(a), B = q8(b);
    float rm = floor((A.r + B.r) * 0.5), dr = A.r - B.r, dg = A.g - B.g, db = A.b - B.b;
    return floor((512.0 + rm) * dr * dr / 256.0) + 4.0 * dg * dg + floor((767.0 - rm) * db * db / 256.0);
}

vec3 blend(vec3 a, vec3 b, float q) {   /* a, and b by q of 4 */
    return floor((q8(a) * (4.0 - q) + q8(b) * q + 2.0) * 0.25) / 255.0;
}

vec3 xbr(float x, float y, float cx, float cy) {
    float sx = cx * 2.0 - 1.0, sy = cy * 2.0 - 1.0;
    vec3 E = S(x, y), F = S(x + sx, y), H = S(x, y + sy);
    vec3 C, G, I, B, D, F4, H5, I4, I5;
    float e_, i_, dF, dH;
    if (dist(E, F) < 600.0 || dist(E, H) < 600.0) {
        return E;
    }
    C = S(x + sx, y - sy), G = S(x - sx, y + sy), I = S(x + sx, y + sy);
    B = S(x, y - sy), D = S(x - sx, y);
    F4 = S(x + 2.0 * sx, y), H5 = S(x, y + 2.0 * sy);
    I4 = S(x + 2.0 * sx, y + sy), I5 = S(x + sx, y + 2.0 * sy);
    e_ = dist(E, C) + dist(E, G) + dist(I, F4) + dist(I, H5) + 4.0 * dist(H, F);
    i_ = dist(H, D) + dist(H, I5) + dist(F, I4) + dist(F, B) + 4.0 * dist(E, I);
    if (e_ >= i_) {
        return E;
    }
    dF = dist(E, F), dH = dist(E, H);
    return blend(E, dF <= dH ? F : H, e_ * 2.0 <= i_ ? 3.0 : 2.0);
}

/* ---- the picture: fc is the target pixel's centre, from the top left ---- */

vec4 retro(vec2 fc) {
    float scaler = u0.x, dark = u0.y, size = u0.z, moff = u0.w;
    float k = u1.z, flags = u1.w;
    vec2 uv = fc / u1.xy;
    vec2 m, sp, cc;
    vec3 col;
    if (k > 0.0) {      /* a barrel: further out, a place further out still; what runs off the frame is black */
        vec2 c = uv * 2.0 - 1.0;
        vec2 s = c * (1.0 + k * c.yx * c.yx);
        uv = s * 0.5 + 0.5;
        if (uv.x < 0.0 || uv.x >= 1.0 || uv.y < 0.0 || uv.y >= 1.0) {
            return vec4(0.0, 0.0, 0.0, 1.0);
        }
    }
    m = floor(uv * vec2(1280.0, 960.0));
    sp = floor(m * 0.5);
    cc = m - sp * 2.0;
    if (scaler > 1.5 && scaler < 2.5) {
        col = sai(sp.x, sp.y, cc.x, cc.y);
    } else if (scaler > 2.5) {
        col = xbr(sp.x, sp.y, cc.x, cc.y);
    } else {
        col = TEX(src, (floor(uv * u2.xy) + 0.5) / u2.xy).rgb;     /* any size of frame, its own pixels: not mixed by a filter */
    }
    if (mod(flags, 2.0) >= 1.0 && mod(floor(m.y / size), 2.0) > 0.5) {     /* the lines in turn: size bright, size dark */
        col *= dark;
    }
    if (flags >= 2.0) {
        float kx = mod(m.x, 3.0);
        col *= vec3(kx < 0.5 ? 1.0 : moff, kx > 0.5 && kx < 1.5 ? 1.0 : moff, kx > 1.5 ? 1.0 : moff);
    }
    return vec4(col, 1.0);
}
