#version 450
/* port/host_windows/render.vert: the renderer's vertex shader (vk.c).

   Vertices arrive in the game's window coordinates (pixels of the draw buffer, the origin taken off), with the depth
   as a fraction of the depth buffer's range. There is no W (the game's projected vertices, the PS2's arithmetic kept
   as Daniel's pixel-identical decision asks): everything is interpolated linearly on the screen, and texture
   coordinates are divided by Q per pixel (render.frag). */
layout(location = 0) in vec3 pos;
layout(location = 1) in vec4 col;       /* 0..1 of 0..255 */
layout(location = 2) in vec3 stq;       /* S x width, T x height, Q (or U, V, 1) */
layout(location = 3) in float fog;      /* 0..255 */

layout(push_constant) uniform PC {
    vec4 xf;                            /* clip = pos.xy * xf.xy + xf.zw */
    vec4 fogcol;
    ivec4 clampv;
    ivec2 tsize;
    int flags;
    int aref;
} pc;

layout(location = 0) out vec4 v_col;
layout(location = 1) out vec3 v_stq;
layout(location = 2) out float v_fog;

void main()
{
    gl_Position = vec4(pos.xy * pc.xf.xy + pc.xf.zw, pos.z, 1.0);
    v_col = col * 255.0;
    v_stq = stq;
    v_fog = fog;
}
