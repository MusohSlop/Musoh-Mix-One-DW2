#version 450
/* FXAA on the presented image, or a one-to-one load of a GS upload into all
   samples of an MSAA attachment. Never filter the image used as a GS texture. */
layout(set = 0, binding = 0) uniform sampler2D picture;
layout(location = 0) out vec4 color;
layout(push_constant) uniform AA {
    ivec4 area;      // first and last visible pixels, inclusive
    int filterEdges;
} pc;

float luma(vec3 c)
{
    // The port's UNORM targets already hold display-encoded colours.
    return dot(c, vec3(0.299, 0.587, 0.114));
}

float neighbor(ivec2 p)
{
    return luma(texelFetch(picture, clamp(p, pc.area.xy, pc.area.zw), 0).rgb);
}

vec3 sampleAt(vec2 p, vec2 pixel)
{
    vec2 at = clamp(p, vec2(pc.area.xy) + 0.5, vec2(pc.area.zw) + 0.5);
    return textureLod(picture, at * pixel, 0.0).rgb;
}

void main()
{
    ivec2 p = ivec2(gl_FragCoord.xy);
    color = texelFetch(picture, p, 0);
    if (pc.filterEdges == 0) return;

    float m = luma(color.rgb);
    float n = neighbor(p + ivec2( 0,-1));
    float s = neighbor(p + ivec2( 0, 1));
    float w = neighbor(p + ivec2(-1, 0));
    float e = neighbor(p + ivec2( 1, 0));
    float hi = max(m, max(max(n, s), max(e, w)));
    float lo = min(m, min(min(n, s), min(e, w)));
    float range = hi - lo;
    if (range < max(0.045, hi * 0.125)) return;

    float nw = neighbor(p + ivec2(-1,-1));
    float ne = neighbor(p + ivec2( 1,-1));
    float sw = neighbor(p + ivec2(-1, 1));
    float se = neighbor(p + ivec2( 1, 1));
    // Score curvature across the edge. The stronger gradient picks its side.
    float h = 2.0 * abs(n + s - 2.0 * m) + abs(nw + sw - 2.0 * w) + abs(ne + se - 2.0 * e);
    float v = 2.0 * abs(w + e - 2.0 * m) + abs(nw + ne - 2.0 * n) + abs(sw + se - 2.0 * s);
    bool horizontal = h >= v;
    float a = (horizontal ? n : w) - m;
    float b = (horizontal ? s : e) - m;
    bool negative = abs(a) >= abs(b);
    float stepL = negative ? a : b;
    vec2 along = horizontal ? vec2(1, 0) : vec2(0, 1);
    vec2 across = along.yx * (negative ? -1.0 : 1.0);

    // Look both ways along the half-pixel boundary. Only move towards the
    // nearer endpoint if its contrast has the opposite sign to this pixel.
    vec2 pixel = 1.0 / vec2(textureSize(picture, 0));
    vec2 edge = gl_FragCoord.xy + 0.5 * across;
    float mean = m + 0.5 * stepL;
    float threshold = max(0.001, abs(stepL) * 0.25);
    const float offsets[7] = float[](1.0, 2.0, 3.0, 4.5, 6.5, 9.0, 13.0);
    float left = 17.0, right = 17.0, dl = 0.0, dr = 0.0;
    for (int i = 0; i < 7; ++i) {
        float d = offsets[i];
        if (left == 17.0) {
            dl = luma(sampleAt(edge - along * d, pixel)) - mean;
            if (abs(dl) >= threshold) left = d;
        }
        if (right == 17.0) {
            dr = luma(sampleAt(edge + along * d, pixel)) - mean;
            if (abs(dr) >= threshold) right = d;
        }
        if (left < 17.0 && right < 17.0) break;
    }
    float nearDelta = left < right ? dl : dr;
    float shift = (nearDelta * stepL > 0.0) ? 0.5 - min(left, right) / (left + right) : 0.0;

    // A limited subpixel term also catches isolated high-contrast steps.
    float avg = (2.0 * (n + s + w + e) + nw + ne + sw + se) / 12.0;
    float sub = smoothstep(0.0, 1.0, abs(avg - m) / range);
    shift = max(shift, 0.5 * sub * sub);
    color.rgb = sampleAt(gl_FragCoord.xy + across * shift, pixel);
}
