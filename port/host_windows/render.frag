#version 450
#ifdef SKIN_TABLE
#extension GL_EXT_nonuniform_qualifier : require
#endif
/* port/host_windows/render.frag: the renderer's pixel arithmetic up to the target (vk.c): texturing with the wrap
   modes and filter the game's data asks for, the texture function, fog, alpha test. A documented exception to the
   renderer speaking by name: the arithmetic that defines the pixels is the PS2 drawing chip's, kept exactly
   (Daniel's pixel-identical decision): the values are its integers (0..255, alpha 0x80 = 1.0) kept in floats and
   truncated where it truncates; the blend is (A - B) x C / 128 + D (vk.c blend_for).

   Outputs: colour 0 is what the target gets (alpha as min(A, 0x80) / 0x80, which makes the destination-alpha blend
   factor Ad / 0x80); colour 1 (the second blend source) carries the blend coefficient As. The flags word is vk.c's
   (draw_flags: the draw's material, dw2_gpu_draw, in bits). */
layout(location = 0) in vec4 v_col;
layout(location = 1) in vec3 v_stq;
layout(location = 2) in float v_fog;

layout(location = 0, index = 0) out vec4 o_col;
layout(location = 0, index = 1) out vec4 o_coef;

#ifdef SKIN_TABLE
layout(location = 3) flat in uint v_texture;
layout(location = 4) flat in uvec2 v_wrap;
layout(set = 2, binding = 0) uniform sampler2D materials[32];   /* SKIN_IMAGES in vk.c */
#define tex materials[nonuniformEXT(v_texture)]
#else
layout(set = 0, binding = 0) uniform sampler2D tex;
#endif

layout(push_constant) uniform PC {
    vec4 xf;
    vec4 fogcol;                        /* 0..255 */
    ivec4 clampv;                       /* MINU, MAXU, MINV, MAXV */
    ivec2 tsize;
    int flags;
    int aref;
} pc;

/* 0 in the pipelines of draws without an alpha test (vk.c PIPE_ATEST): a shader that never discards lets the GPU
   settle depth before it */
layout(constant_id = 0) const bool ALPHA_TEST = true;

/* flags */
const int F_TME = 1, F_FST = 2, F_TCC = 16, F_FGE = 32, F_LINEAR = 64, F_ATE = 2048, F_FAILED = 1 << 15,
          F_FBA = 1 << 17, F_A16 = 1 << 18, F_PABE = 1 << 19, F_DATE = 1 << 24,
          F_HIRES = 1 << 25,            /* the texture has several pixels for each of the GS's texels */
          F_FBTEX = 1 << 26,            /* its alpha is a frame buffer's: made the texture format's (fogcol) */
          F_RAWA = 1 << 27,             /* the output is a texture: alpha as the GS's value / 255 */
          F_GRAY = 1 << 29,             /* the texel's red and blue go aref steps toward its green (dw2_gpu_draw.gray) */
          F_PIXEL_UV = 1 << 30;         /* MSAA screen primitives keep the GS sample position */

int wrapc(int c, int size, int mode, int lo, int hi)
{
    if (mode == 0) return c & (size - 1);
    if (mode == 1) return clamp(c, 0, size - 1);
    if (mode == 2) return clamp(c, lo, hi);
    return (c & lo) | hi;
}

vec4 texel(ivec2 p)
{
    int wms = (pc.flags >> 7) & 3, wmt = (pc.flags >> 9) & 3;
    ivec4 bounds = pc.clampv;
    ivec2 size = pc.tsize;
#ifdef SKIN_TABLE
    if ((v_wrap.x & 0x80000000u) != 0u) {
        if ((v_wrap.x & v_wrap.y & (1u << 26)) != 0u)
            size = ivec2(1) << ivec2((v_wrap >> 22) & 15u);
        wms = int(v_wrap.x >> 20) & 3;
        wmt = int(v_wrap.y >> 20) & 3;
        bounds = ivec4(v_wrap.x, v_wrap.x >> 10, v_wrap.y, v_wrap.y >> 10) & 1023;
    }
#endif
    ivec2 q = ivec2(wrapc(p.x, size.x, wms, bounds.x, bounds.y),
                    wrapc(p.y, size.y, wmt, bounds.z, bounds.w));
    return floor(texelFetch(tex, q, 0) * 255.0 + 0.5);
}

/* A texture kept at the internal resolution (a piece of the screen copied into it, vk.c gpu_texture_copy): k
   pixels for each texel, of which the first is the texel's own sample, as in a render target. The GS's wrap
   modes apply to the texel, the filter is bilinear between the pixels. */
vec4 hpixel(ivec2 p, ivec2 k)
{
    int wms = (pc.flags >> 7) & 3, wmt = (pc.flags >> 9) & 3;
    ivec2 q;
    if (wms == 1) q.x = clamp(p.x, 0, pc.tsize.x * k.x - 1);
    else if (wms == 2) q.x = clamp(p.x, pc.clampv.x * k.x, (pc.clampv.y + 1) * k.x - 1);
    else { int t = int(floor(float(p.x) / float(k.x))); q.x = wrapc(t, pc.tsize.x, wms, pc.clampv.x, pc.clampv.y) * k.x + (p.x - t * k.x); }
    if (wmt == 1) q.y = clamp(p.y, 0, pc.tsize.y * k.y - 1);
    else if (wmt == 2) q.y = clamp(p.y, pc.clampv.z * k.y, (pc.clampv.w + 1) * k.y - 1);
    else { int t = int(floor(float(p.y) / float(k.y))); q.y = wrapc(t, pc.tsize.y, wmt, pc.clampv.z, pc.clampv.w) * k.y + (p.y - t * k.y); }
    return texelFetch(tex, q, 0) * 255.0;
}

vec4 hires(vec2 uv)
{
    ivec2 k = max(textureSize(tex, 0) / pc.tsize, ivec2(1));
    vec2 g = (uv - 0.5) * vec2(k);
    ivec2 i = ivec2(floor(g));
    vec2 w = g - vec2(i);
    vec4 top = mix(hpixel(i, k), hpixel(i + ivec2(1, 0), k), w.x);
    vec4 bot = mix(hpixel(i + ivec2(0, 1), k), hpixel(i + ivec2(1, 1), k), w.x);
    vec4 t = mix(top, bot, w.y);
    if ((pc.flags & F_FBTEX) != 0) {
        /* fogcol: the texture's format (0 32 bits, 1 24 bits, 2 16 bits), TA0, TA1, AEM (the TEXA register) */
        int mode = int(pc.fogcol.x);
        bool gone = pc.fogcol.w != 0.0 && t.rgb == vec3(0.0);
        if (mode == 2) t.a = t.a >= 128.0 ? pc.fogcol.z : gone ? 0.0 : pc.fogcol.y;
        else if (mode == 1) t.a = gone ? 0.0 : pc.fogcol.y;
        else t.a = floor(t.a * 128.0 / 255.0 + 0.5);
    }
    return t;
}

void main()
{
    vec4 c = floor(v_col + 1.0 / 64.0);          /* the vertex colour, truncated */
    int f = pc.flags;
    if ((f & F_TME) != 0) {
        vec2 uv = (f & F_FST) != 0 ? v_stq.xy : v_stq.xy / v_stq.z;
        /* Aligning tiled sprites to pixel boundaries moves their screen
           position half a pixel. Undo only the change of texture origin.
           The flag is uniform over the draw, so gradients are well defined. */
        if ((f & F_PIXEL_UV) != 0)
            uv -= 0.5 * (dFdx(uv) + dFdy(uv));
        vec4 t;
        if ((f & F_HIRES) != 0) {
            t = hires(uv);
        } else if ((f & F_LINEAR) != 0) {
            vec2 g = uv - 0.5;
            ivec2 i = ivec2(floor(g));
            vec2 w = floor((g - vec2(i)) * 256.0);
            vec4 top = texel(i) * (256.0 - w.x) + texel(i + ivec2(1, 0)) * w.x;
            vec4 bot = texel(i + ivec2(0, 1)) * (256.0 - w.x) + texel(i + ivec2(1, 1)) * w.x;
            t = floor((top * (256.0 - w.y) + bot * w.y) / 65536.0);
        } else {
            /* (a 256th of a texel further: a sprite's first column samples exactly on a texel's edge, and
               coordinates interpolated a hair short of it gave the texel before: a thin line of the neighbouring
               texel along the left edge of the character select's portrait and its arrows) */
            t = texel(ivec2(floor(uv + 1.0 / 256.0)));
        }
        if ((f & F_GRAY) != 0) {
            /* the game's own loop (CGrayOut::GrayOut) on the bytes, aref's low byte times with the step in its
               second byte: red and blue go toward green while they differ, overshoot and wrap */
            int n = pc.aref & 255, s = (pc.aref >> 8) & 255;
            int r = int(floor(t.r + 0.5)), g = int(floor(t.g + 0.5)), b = int(floor(t.b + 0.5));
            for (int i = 0; i < n; i++) {
                if (r != g) r = (r < g ? r + s : r - s) & 255;
                if (b != g) b = (b < g ? b + s : b - s) & 255;
            }
            t.r = float(r);
            t.b = float(b);
        }
        int tfx = (f >> 2) & 3;
        bool tcc = (f & F_TCC) != 0;
        vec3 m = floor(t.rgb * c.rgb / 128.0);
        float a;
        if (tfx == 0) { c.rgb = m; a = tcc ? floor(t.a * c.a / 128.0) : c.a; }
        else if (tfx == 1) { c.rgb = t.rgb; a = tcc ? t.a : c.a; }
        else if (tfx == 2) { c.rgb = m + c.a; a = tcc ? t.a + c.a : c.a; }
        else { c.rgb = m + c.a; a = tcc ? t.a : c.a; }
        c = min(vec4(c.rgb, a), 255.0);
    }
    if (ALPHA_TEST && (f & F_ATE) != 0) {
        int atst = (f >> 12) & 7, a = int(c.a), r = pc.aref;
        bool pass = atst == 0 ? false : atst == 1 ? true : atst == 2 ? a < r : atst == 3 ? a <= r : atst == 4 ? a == r :
                    atst == 5 ? a >= r : atst == 6 ? a > r : a != r;
        /* a draw is sent once for the pixels that pass and, when the fail action still writes something, once
           more for those that fail (F_FAILED), with that action's write masks */
        if (pass == ((f & F_FAILED) != 0))
            discard;
    }
    if ((f & F_FGE) != 0) {
        float fg = floor(v_fog + 1.0 / 64.0);
        c.rgb = floor((c.rgb * fg + pc.fogcol.rgb * (255.0 - fg)) / 256.0);
    }
    /* the blend coefficient, and what the equation needs done to the source colour before the blender
       (vk.c blend_for): 1 colour x coefficient, 2 colour x (1 + coefficient), 3 the coefficient itself */
    int pre = (f >> 20) & 3;
    float coef = (f & (1 << 22)) != 0 ? pc.fogcol.a / 128.0 : c.a / 128.0;
    vec3 rgb = c.rgb / 255.0;
    if (pre == 1) rgb *= coef;
    else if (pre == 2) rgb *= 1.0 + coef;
    else if (pre == 3) rgb = vec3(coef);
    if ((f & F_PABE) != 0 && c.a < 128.0)
        coef = (f & (1 << 23)) != 0 ? 0.0 : 1.0;     /* no blending for this pixel: the source as it is */
    float aout;
    if ((f & F_A16) != 0)
        aout = (c.a >= 128.0 || (f & F_FBA) != 0) ? 1.0 : 0.0;
    else
        aout = (f & F_FBA) != 0 ? 1.0 : min(c.a, 128.0) / 128.0;
    if ((f & F_RAWA) != 0)
        aout = c.a / 255.0;
    o_col = vec4(rgb, aout);
    o_coef = vec4(min(coef, 1.0));
}
