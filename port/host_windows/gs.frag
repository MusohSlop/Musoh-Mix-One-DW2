#version 450
/* port/host_windows/gs.frag: the GS pixel pipeline up to the frame buffer (vk.c): texturing with the GS's own
   wrap modes and filter, TFX, fog, alpha test. The values are the GS's integers (0..255, alpha 0x80 = 1.0) kept in
   floats and truncated where the GS truncates, as port/src/gs.c does it (the reference).

   Outputs: colour 0 is what the frame buffer gets (alpha as min(A, 0x80) / 0x80, which makes the destination-alpha
   blend factor the GS's Ad / 0x80); colour 1 (the second blend source) carries the GS's blend coefficient As. */
layout(location = 0) in vec4 v_col;
layout(location = 1) in vec3 v_stq;
layout(location = 2) in float v_fog;

layout(location = 0, index = 0) out vec4 o_col;
layout(location = 0, index = 1) out vec4 o_coef;

layout(set = 0, binding = 0) uniform sampler2D tex;

layout(push_constant) uniform PC {
    vec4 xf;
    vec4 fogcol;                        /* 0..255 */
    ivec4 clampv;                       /* MINU, MAXU, MINV, MAXV */
    ivec2 tsize;
    int flags;
    int aref;
} pc;

/* flags */
const int F_TME = 1, F_FST = 2, F_TCC = 16, F_FGE = 32, F_LINEAR = 64, F_ATE = 2048, F_FAILED = 1 << 15,
          F_FBA = 1 << 17, F_A16 = 1 << 18, F_PABE = 1 << 19, F_DATE = 1 << 24;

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
    ivec2 q = ivec2(wrapc(p.x, pc.tsize.x, wms, pc.clampv.x, pc.clampv.y),
                    wrapc(p.y, pc.tsize.y, wmt, pc.clampv.z, pc.clampv.w));
    return floor(texelFetch(tex, q, 0) * 255.0 + 0.5);
}

void main()
{
    vec4 c = floor(v_col + 1.0 / 64.0);          /* the vertex colour, truncated */
    int f = pc.flags;
    if ((f & F_TME) != 0) {
        vec2 uv = (f & F_FST) != 0 ? v_stq.xy : v_stq.xy / v_stq.z;
        vec4 t;
        if ((f & F_LINEAR) != 0) {
            vec2 g = uv - 0.5;
            ivec2 i = ivec2(floor(g));
            vec2 w = floor((g - vec2(i)) * 256.0);
            vec4 top = texel(i) * (256.0 - w.x) + texel(i + ivec2(1, 0)) * w.x;
            vec4 bot = texel(i + ivec2(0, 1)) * (256.0 - w.x) + texel(i + ivec2(1, 1)) * w.x;
            t = floor((top * (256.0 - w.y) + bot * w.y) / 65536.0);
        } else {
            t = texel(ivec2(floor(uv)));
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
    if ((f & F_ATE) != 0) {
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
    o_col = vec4(rgb, aout);
    o_coef = vec4(min(coef, 1.0));
}
