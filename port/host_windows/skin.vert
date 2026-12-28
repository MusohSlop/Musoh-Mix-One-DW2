#version 450
/* port/host_windows/skin.vert: a skinned batch computed by the GPU (vk.c gpu_skin_draw; dw2_host.h dw2_gpu_skin).

   Daniel, 2026-12-10, for the crowds of EVERY UNIT DRAWN and NO FOG: "Move it to the GPU". The vector unit's two
   programs for the battle's models, DRAW_POLY (a body: two bones a vertex) and DRAW_POLY_NW (a weapon: one bone),
   as port/src/native_model.c computes them on the CPU (draw_batch, draw_batch_nw): the same steps in the same
   order, in the GPU's own rounding (the CPU path keeps the EE's: this path is not pixel-identical, by that
   decision), and then what the renderer's drawing thread does with the vertex the vector unit kicked (render_gpu.c
   gpu_vertex: the drawing area's origin, the depth scale) and with its triangles (g_step: a strip, a list or a fan,
   a triangle drawn unless the vertex that ends it has the "no triangle ends here" bit).

   No vertex buffer: the vertex index is a triangle and a corner. A draw is several batches with the same drawing
   state, each a row of a table in the ring (vk.c gpu_skin_draw: its first triangle, its mesh's word offset, its
   unit's block's, and count | kind << 9 | prim << 10 | bone << 16), found by the triangle. Each corner computes its
   own vertex and what the triangle's last vertex decides (its bit, and with flat shading its colour); a triangle
   not drawn has all three corners at the same place outside the picture. The batch's quadwords are the model
   file's, in `mesh`; the unit's block is in the ring (native_model.c skin_ready):
     qw 0      fog, the alpha (its bits), the near cut of the body's vertices (|depth|), the bones
     qw 1      weapon near cuts (first vertex, remaining vertices), pose tag, wide event camera
     qw 2-5    the light colours (c12 .. c15)
     qw 6 ..   four rows to the screen per bone, then four rows of the normal transform per bone */
layout(push_constant) uniform PC {
    vec4 xf;                            /* clip = window xy * xf.xy + xf.zw (vk.c, as render.vert's) */
    vec4 fogcol;
    ivec4 clampv;
    ivec2 tsize;
    int flags;
    int aref;
    uint table;                         /* the table's word offset in the ring */
    int ubase;                          /* a row's unit offset counts from this word of the ring */
    int nrows;
    int mode;                           /* fst 32, iip 64, thalf 128 */
    int ofx, ofy;
    uint zmax;
    float zscale;
    uint wraps;
    uint commands;
    uint indices;
    float guard_right;
} pc;

#ifdef VISIBILITY
layout(local_size_x=128) in;
layout(std430, set = 0, binding = 0) readonly buffer Mesh { uint m[]; };
layout(std430, set = 0, binding = 1) readonly buffer Ring { uint r[]; };
layout(std430, set = 0, binding = 2) buffer Poses { uint words[]; };
#else
layout(std430, set = 1, binding = 0) readonly buffer Mesh { uint m[]; };
layout(std430, set = 1, binding = 1) readonly buffer Ring { uint r[]; };
layout(std430, set = 1, binding = 2) readonly buffer Poses { uvec4 poses[]; };

layout(location = 0) out vec4 v_col;
layout(location = 1) out vec3 v_stq;
layout(location = 2) out float v_fog;
layout(location = 4) flat out uvec2 v_wrap;
layout(location = 3) flat out uint v_texture;
#endif

/* the batch of this vertex's triangle (main) */
uint b_mesh, b_unit;
int b_count, b_kind, b_prim, b_bone;

uvec4 mu(int q) { uint b = b_mesh + uint(q) * 4u; return uvec4(m[b], m[b + 1u], m[b + 2u], m[b + 3u]); }
vec4 mq(int q) { return uintBitsToFloat(mu(q)); }
vec4 rq(int q) {
    uint b = b_unit + uint(q) * 4u;
#ifdef VISIBILITY
    return uintBitsToFloat(uvec4(words[b], words[b+1u], words[b+2u], words[b+3u]));
#else
    if ((pc.mode & 256) != 0) return uintBitsToFloat(poses[b >> 2]);
    return uintBitsToFloat(uvec4(r[b], r[b + 1u], r[b + 2u], r[b + 3u]));
#endif
}

int nbones() { return int(floatBitsToUint(rq(0).w)); }
vec4 srow(int k) { return rq(6 + k); }
vec4 lrow(int k) { return rq(6 + nbones() * 4 + k); }

/* the VU's FTOI: truncated, the positive overflow saturated (and here the negative too) */
int ftoi(float x) { return int(clamp(x, -2147483648.0, 2147483520.0)); }

/* the VU's division of 1 by w: by zero the largest value with w's sign */
float recip(float w)
{
    return w == 0.0 ? (floatBitsToUint(w) >= 0x80000000u ? -3.4028235e38 : 3.4028235e38) : 1.0 / w;
}

struct V {
    vec4 pos;                           /* before the division */
    vec3 col;                           /* 0..255 */
    vec2 st;
    float w18;                          /* fog and the fog offset (the "no triangle" bit not yet added) */
    bool beyond;                        /* body: z beyond the near cut; weapon: its own bit (beyond or outside) */
};

V body(int j)
{
    V v;
    uvec4 e = mu(4 + j);
    int d = 4 + b_count + 4 * j, n4 = nbones() * 4;
    int a = min(int(e.z & 0xffffu), max(n4 - 4, 0)), b = min(int(e.w & 0xffffu), max(n4 - 4, 0));
    vec4 n0 = mq(d), n1 = mq(d + 1), p0 = mq(d + 2), p1 = mq(d + 3);
    vec4 nrm = lrow(a) * n0.x;
    nrm = nrm + lrow(a + 1) * n0.y;
    nrm = nrm + lrow(a + 2) * n0.z;
    nrm = nrm + lrow(b) * n1.x;
    nrm = nrm + lrow(b + 1) * n1.y;
    nrm = nrm + lrow(b + 2) * n1.z;
    nrm = max(nrm, vec4(0.0));
    vec4 col = rq(2) * nrm.x;
    col = col + rq(3) * nrm.y;
    col = col + rq(4) * nrm.z;
    col = col + rq(5);
    v.col = min(col.rgb, vec3(255.0));
    vec4 pos = srow(a) * p0.x;
    pos = pos + srow(a + 1) * p0.y;
    pos = pos + srow(a + 2) * p0.z;
    pos = pos + srow(a + 3) * p0.w;
    pos = pos + srow(b) * p1.x;
    pos = pos + srow(b + 1) * p1.y;
    pos = pos + srow(b + 2) * p1.z;
    pos = pos + srow(b + 3) * p1.w;
    v.pos = pos;
    v.st = uintBitsToFloat(e.xy);
    v.w18 = rq(0).x + n0.w;
    v.beyond = pos.z > rq(0).z;
    return v;
}

float body_z(int j)                     /* (the near test of a vertex before: its z alone) */
{
    uvec4 e = mu(4 + j);
    int d = 4 + b_count + 4 * j, n4 = nbones() * 4;
    int a = min(int(e.z & 0xffffu), max(n4 - 4, 0)), b = min(int(e.w & 0xffffu), max(n4 - 4, 0));
    vec4 p0 = mq(d + 2), p1 = mq(d + 3);
    float z = srow(a).z * p0.x;
    z = z + srow(a + 1).z * p0.y;
    z = z + srow(a + 2).z * p0.z;
    z = z + srow(a + 3).z * p0.w;
    z = z + srow(b).z * p1.x;
    z = z + srow(b + 1).z * p1.y;
    z = z + srow(b + 2).z * p1.z;
    z = z + srow(b + 3).z * p1.w;
    return z;
}

V weapon(int j)
{
    V v;
    uvec4 st = mu(4 + j);
    int d = 4 + b_count + 2 * j, k = b_bone;
    vec4 n = mq(d), p = mq(d + 1);
    vec4 pos = srow(k) * p.x;
    pos = pos + srow(k + 1) * p.y;
    pos = pos + srow(k + 2) * p.z;
    pos = pos + srow(k + 3) * p.w;
    vec4 nrm = lrow(k) * n.x;
    nrm = nrm + lrow(k + 1) * n.y;
    nrm = nrm + lrow(k + 2) * n.z;
    float near = j == 0 ? rq(1).x : rq(1).y;
    bool beyond = !(pos.z - near < 0.0);
    float qv = recip(pos.w);
    nrm = max(nrm, vec4(0.0));
    vec2 scr = pos.xy * qv;
    vec4 col = rq(2) * nrm.x;
    col = col + rq(3) * nrm.y;
    col = col + rq(4) * nrm.z;
    col = col + rq(5);
    v.col = min(col.rgb, vec3(255.0));
    /* Only the positive X guard crosses the widened picture centred at 2048. */
    bool out_ = scr.x < -1708.0 || scr.y < -1708.0 || scr.x > pc.guard_right || scr.y > 2388.0;
    v.pos = pos;
    v.st = uintBitsToFloat(st.xy);
    v.w18 = rq(0).x + n.w;
    v.beyond = beyond || out_;
    return v;
}

/* the vertex at index j of the batch, and the "no triangle ends here" bit of its fog word */
V vtx(int j) { return b_kind != 0 ? weapon(j) : body(j); }

bool no_triangle(int j, V v)
{
    bool far_ = v.beyond;
    if (b_kind == 0)                    /* a body: this vertex or either of the two before it beyond the near cut
                                           (fcand: any of the flags). With all three asked for, a triangle with a
                                           corner almost at the camera stayed, stretched over the picture */
        far_ = j >= 2 && (v.beyond || body_z(j - 1) > rq(0).z || body_z(j - 2) > rq(0).z);
    int f = ftoi((far_ ? v.w18 + 2048.0 : v.w18) * 16.0);
    return ((f >> 15) & 1) != 0;
}

uint select_row(uint index)
{
    uint k = pc.table + index * 4u, w = r[k + 3u];
    b_mesh = r[k + 1u];
    uint unit = r[k + 2u];
    b_unit = uint(pc.ubase) + (unit & 0x07ffffffu) * ((pc.mode & (256 | 2048)) == 256 ? 2u : 1u);
    b_count = int(w & 0x1ffu);
    b_kind = int((w >> 9) & 1u);
    b_prim = int((w >> 10) & 7u);
    b_bone = int(w >> 16);
    return unit >> 27;
}

/* A cinematic close-up can put a blade or shoulder across the camera.
   Keep signed homogeneous positions until Vulkan clips the triangle.
   SetView maps the near plane at 64 to Z16's upper limit. Dividing or
   packing XY here would fold an offscreen corner across the picture. */
vec4 event_clip(vec4 p)
{
    vec2 origin = vec2(pc.ofx, pc.ofy) / 16.0;
    vec2 xy = p.xy - origin * p.w;
    return vec4(xy * pc.xf.xy + pc.xf.zw * p.w, p.z * pc.zscale, p.w);
}

#ifdef VISIBILITY
/* Check the same packed coordinates as the vertex shader. A row survives
   unless every vertex lies beyond a common clip edge. Keep a guard band,
   and keep uncertain projections. The first vertex inside ends the test. */
bool visible()
{
    /* Scripted casts are small. The packed-XY reject below is invalid
       for a primitive intersecting the homogeneous near plane. */
    if (rq(1).w != 0.0) return true;
    uint outside = 15u;
    for (int j = 0; j < b_count; j++) {
        vec4 p = vtx(j).pos;
        vec2 screen = p.xy * recip(p.w);
        if (any(isnan(screen)) || any(isinf(screen)) || abs(p.w) < 0.001 ||
            any(greaterThan(abs(screen), vec2(16384)))) return true;
        vec2 xy = vec2((ivec2(screen * 16.0) & 65535) - ivec2(pc.ofx, pc.ofy)) / 16.0;
        vec2 q = xy * pc.xf.xy + pc.xf.zw;
        outside &= (q.x < -1.01 ? 1u : 0u) | (q.x > 1.01 ? 2u : 0u) |
                  (q.y < -1.01 ? 4u : 0u) | (q.y > 1.01 ? 8u : 0u);
        if (outside == 0u) return true;
    }
    return false;
}

/* One indirect command per 128 consecutive rows. Alternate shared banks
   so each stable prefix step needs only one workgroup barrier. */
shared uint prefix[256];
void main()
{
    uint block = gl_WorkGroupID.x, lane = gl_LocalInvocationIndex;
    uint first = block * 128u, row = first + lane, count = 0u;
    if (row < uint(pc.nrows)) {
        select_row(row);
        if (visible()) count = uint(b_prim == 3 ? b_count / 3 : b_count - 2);
    }
    uint bank = 0u;
    prefix[lane] = count;
    barrier();
    for (uint width = 1u; width < 128u; width *= 2u) {
        uint delta = lane >= width ? prefix[bank + lane - width] : 0u;
        prefix[(bank ^ 128u) + lane] = prefix[bank + lane] + delta;
        bank ^= 128u;
        barrier();
    }
    uint total = prefix[bank + 127u];
    /* The first unculled triangle bounds the group's output range.
       Draw exactly the surviving vertices, including a partial last
       group, without writing or shading padding. */
    uint start = pc.indices + r[pc.table + first * 4u];
    uint offset = start + prefix[bank + lane] - count;
    for (uint i = 0u; i < count; i++) words[offset + i] = (row << 8) | i;
    if (lane == 0u) {
        uint dst = pc.commands + block * 4u;
        words[dst] = total * 3u;
        words[dst + 1u] = total == 0u ? 0u : 1u;
        words[dst + 2u] = start * 3u;
        words[dst + 3u] = 0u;
    }
}
#else
void main()
{
    int t = gl_VertexIndex / 3, c = gl_VertexIndex - t * 3, prim;
    int last, mine, lo = 0, hi = pc.nrows - 1;
    if ((pc.mode & 1024) != 0) {
        uint at = uint(t);
        uint packed = poses[at >> 2][at & 3u];
        lo = int(packed >> 8);
        t = int(packed & 255u);
    } else {
        while (lo < hi) {
            int mid = (lo + hi + 1) >> 1;
            if (r[pc.table + uint(mid) * 4u] <= uint(t))
                lo = mid;
            else
                hi = mid - 1;
        }
        t -= int(r[pc.table + uint(lo) * 4u]);
    }
    {
        v_texture = select_row(uint(lo));
        v_wrap = uvec2(0);
        if ((pc.mode & 512) != 0) {
            uint at = pc.wraps + v_texture * 2u;
            v_wrap = uvec2(r[at] | 0x80000000u, r[at + 1u]);
        }
    }
    prim = b_prim;
    if (prim == 3) {                    /* a list */
        last = t * 3 + 2;
        mine = t * 3 + c;
    } else if (prim == 5) {             /* a fan: the first vertex, the one before and this */
        last = t + 2;
        mine = c == 0 ? 0 : t + c;
    } else {                            /* a strip */
        last = t + 2;
        mine = t + c;
    }
    if ((pc.mode & 2048) != 0) {
        uint base = (b_unit >> 2) + 2u * uint(b_bone);
        uvec4 st = poses[base + 2u * uint(mine)];
        uvec4 xyz = poses[base + 2u * uint(mine) + 1u];
        uint end = poses[base + 2u * uint(last) + 1u].w;
        /* A camera sample can take an offscreen corner past the edge
           of the original 12.4 range. Keep the signed projected position
           so the rasterizer clips the triangle on the correct side. */
        ivec2 fixedXY = ivec2(xyz.xy);
        if ((pc.mode & 4096) == 0) fixedXY &= 65535;
        vec2 xy = (vec2(fixedXY) - vec2(pc.ofx, pc.ofy)) / 16.0;
        float z = min(uintBitsToFloat(xyz.z), float(pc.zmax)) * pc.zscale;
        gl_Position = (end & 32768u) != 0u ? vec4(-2, -2, 0, 1) : vec4(xy * pc.xf.xy + pc.xf.zw, z, 1);
        /* Match the stage pipeline's R8G8B8A8_UNORM fetch and render.vert
           expansion before interpolation, including the intervening round. */
        precise vec4 normalized = vec4(uvec4(st.w, st.w >> 8, st.w >> 16, st.w >> 24) & 255u) * (1.0 / 255.0);
        v_col = normalized * 255.0;
        v_stq = uintBitsToFloat(st.xyz);
        ivec2 size = pc.tsize;
        if ((v_wrap.x & v_wrap.y & (1u << 26)) != 0u)
            size = ivec2(1) << ivec2((v_wrap >> 22) & 15u);
        v_stq.xy *= vec2(size);
        if (v_stq.z == 0) v_stq.z = 1;
        if ((pc.mode & 128) != 0) v_stq.y += 0.5 * v_stq.z;
        v_fog = float((xyz.w >> 4) & 255u);
        return;
    }
    V e = vtx(last);
    bool cinematic = rq(1).w != 0.0;
    /* Preserve authored strip breaks. Geometric cuts for the cinematic
       camera go through the rasterizer, including all weapon corners. */
    if (cinematic ? (ftoi(e.w18 * 16.0) & 32768) != 0 : no_triangle(last, e)) {
        gl_Position = vec4(-2.0, -2.0, 0.0, 1.0);
        v_col = vec4(0.0);
        v_stq = vec3(0.0, 0.0, 1.0);
        v_fog = 0.0;
        return;
    }
    V v = mine == last ? e : vtx(mine);
    if (cinematic) {
        gl_Position = event_clip(v.pos);
    } else {
        vec3 scr = v.pos.xyz * recip(v.pos.w);
        int X = ftoi(scr.x * 16.0) & 0xffff, Y = ftoi(scr.y * 16.0) & 0xffff;
        vec2 xy = vec2(float(X - pc.ofx) / 16.0, float(Y - pc.ofy) / 16.0);
        /* Use the same unrounded depth as the ground under distant actors. */
        float z = clamp(scr.z, 0.0, float(pc.zmax)) * pc.zscale;
        gl_Position = vec4(xy * pc.xf.xy + pc.xf.zw, z, 1.0);
    }
    int F = ftoi(v.w18 * 16.0);
    vec3 col = (pc.mode & 64) != 0 ? v.col : e.col;             /* (flat: the triangle's last vertex's colour) */
    vec3 rgb = vec3(float(ftoi(col.r) & 0xff), float(ftoi(col.g) & 0xff), float(ftoi(col.b) & 0xff));
    float alpha = float(floatBitsToUint(rq(0).y) & 0xffu);
    vec3 stq;
    if ((pc.mode & 32) != 0)
        stq = vec3(float(ftoi(v.st.x * 16.0) & 0x3fff) / 16.0, float(ftoi(v.st.y * 16.0) & 0x3fff) / 16.0, 1.0);
    else
        stq = vec3(v.st.x * float(pc.tsize.x), v.st.y * float(pc.tsize.y), 1.0);
    if ((pc.mode & 128) != 0)
        stq.y += 0.5 * stq.z;
    v_col = vec4(rgb, alpha);
    v_stq = stq;
    v_fog = float((F >> 4) & 0xff);
}
#endif
