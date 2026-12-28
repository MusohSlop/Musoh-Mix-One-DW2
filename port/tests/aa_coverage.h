#include "stage_layers.h"

/* A bilinear sprite uses half-texel UVs. One texel per pixel is an
   identity copy, even at a screen tile boundary or the quad diagonal. */
static void aa_sprite(int texture, const uint32_t *check)
{
    dw2_gpu_vertex v[6] = { 0 };
    uint32_t result[16 * 16];
    dw2_gpu_draw d = { .target = 28, .ztarget = -1, .textured = 1, .texfunc = 1, .tw = 16, .th = 16,
                       .texture = texture, .texels = 1, .linear = 1, .texture_alpha = 1,
                       .sc = {0, 0, 15, 15}, .wmask = 15, .v = v, .nv = 6 };
    for (int j = 0; j < 6; ++j) {
        v[j].x = (j == 1 || j == 3 || j == 4) ? 16 : 0;
        v[j].y = (j == 2 || j == 4 || j == 5) ? 16 : 0;
        v[j].s = v[j].x + 0.5f;
        v[j].t = v[j].y + 0.5f;
        v[j].q = 1;
        v[j].rgba = 0xffffffff;
    }
    gpu_target(d.target, 16, 16, 1, 0);
    gpu_draw(&d);
    assert(present_image(&T[d.target], 0, 0, 16, 16) == &T[d.target].i);
    gpu_read(d.target, 0, 0, 16, 16, result);
    for (int i = 0; i < 16 * 16; ++i) assert((result[i] & 0xffffff) == (check[i] & 0xffffff));
}

/* Draw a sloping silhouette into real color + depth images. An unfiltered
   edge is binary. MSAA should expose only its fractional coverages. FXAA
   must leave the source unfiltered for a later framebuffer texture copy. */
static void aa_test(void)
{
    static uint32_t pixels[128 * 128], ref[128 * 128];
    unsigned int have = vk_aa_modes();
    const unsigned int white_pixel = 0x80ffffff;
    const unsigned int marker = 0xff123456;
    uint32_t check[16 * 16];
    int texture, copy;
    const dw2_gpu_texalpha alpha = { 32, 0, 0, 0 };
    dw2_gpu_vertex tri[3] = {
        {  12,  15, .8f, 0xffffffff, .5f, .5f, 1, 0 },
        { 113,  47, .8f, 0xffffffff, .5f, .5f, 1, 0 },
        {  35, 106, .8f, 0xffffffff, .5f, .5f, 1, 0 },
    };
    dw2_gpu_draw d = { .target = 29, .ztarget = 30, .textured = 1, .texfunc = 1, .tw = 1, .th = 1,
                       .ztest_on = 1, .ztest = R_GEQUAL, .zwrite = 1, .texture_alpha = 1,
                       .sc = {0, 0, 127, 127}, .wmask = 15, .v = tri, .nv = 3 };
    struct tgt *t = &T[d.target];
    vk_set_scale(1);
    vk_set_pad(0);
    rescale();
    gpu_target(d.target, 128, 128, 1, 0);
    gpu_target(d.ztarget, 128, 128, 1, 1);
    d.texture = gpu_texture(-1, 1, 1, &white_pixel);
    for (int j = 0; j < 16 * 16; ++j) check[j] = ((j ^ (j >> 4)) & 1) ? 0x80cc1133 : 0x8022ffee;
    texture = gpu_texture(-1, 16, 16, check);
    copy = gpu_texture(-1, 16, 16, check);
    assert(dw2_aa_parse("2x") == DW2_AA_MSAA2 && dw2_aa_parse("4X") == DW2_AA_MSAA4);
    assert(dw2_aa_parse("FXAA") == DW2_AA_FXAA && dw2_aa_parse("unknown") == DW2_AA_OFF);
    assert(dw2_aa_supported(DW2_AA_MSAA2, 11) == DW2_AA_FXAA);
    assert(dw2_aa_supported(DW2_AA_MSAA4, 7) == DW2_AA_MSAA2);
    for (int mode = 0; mode < DW2_AA_COUNT; ++mode) {
        int partial = 0, quarter = 0;
        assert(dw2_aa_parse(dw2_aa_name(mode)) == mode);
        vk_set_aa(mode);
        assert(vk_aa_mode() == dw2_aa_supported(mode, have));
        if (!(have & (1u << mode))) continue;
        aa_apply();
        assert(V.aa == mode && vk_scale() == 1);
        if (V.pose_pipeline) stage_layers_test();
        aa_sprite(texture, check);
        memset(ref, 0, sizeof ref);
        gpu_write(d.target, 0, 0, 128, 128, ref);
        assert(present_image(t, 0, 0, 128, 128) == &t->i); /* flat screen */
        gpu_draw(&d);
        assert(!!t->resolve == (mode >= DW2_AA_MSAA2));
        img *out = present_image(t, 0, 0, 128, 128);
        assert(out->w == 128 && out->h == 128 && (out != &t->i) == (mode == DW2_AA_FXAA));
        img_get(out, 0, 0, 128, 128);
        submit(1, 0, 0);
        memcpy(pixels, V.rbuf_map, sizeof pixels);
        assert(!t->resolve && (pixels[50 * 128 + 50] & 255) == 255 && pixels[1] == 0);
        for (int i = 0; i < 128 * 128; ++i) {
            int c = pixels[i] & 255;
            if (!c || c == 255) continue;
            ++partial;
            if (c == 64 || c == 191) ++quarter;
            else if (mode >= DW2_AA_MSAA2) assert(c == 127 || c == 128);
        }
        assert(mode == DW2_AA_OFF ? partial == 0 : partial > 64);
        if (mode == DW2_AA_MSAA4) assert(quarter > 16);
        if (mode == DW2_AA_MSAA2) assert(quarter == 0);
        gpu_read(d.target, 0, 0, 128, 128, ref);
        if (mode == DW2_AA_FXAA) {
            for (int i = 0; i < 128 * 128; ++i)
                assert((ref[i] & 255) == 0 || (ref[i] & 255) == 255);
        } else assert(memcmp(ref, pixels, sizeof ref) == 0);

        /* Only a resolved 1x image can be copied into a game texture.
           The target's new opaque interior must be visible to the copy.
           Only the copied part is resolved: the rest stays pending. */
        gpu_draw(&d);
        gpu_texture_copy(copy, 0, 0, 16, 16, d.target, 32, 32, &alpha);
        assert(!!t->resolve == (mode >= DW2_AA_MSAA2) && TX[copy].hires);
        img_get(&TX[copy].hi, 0, 0, 16, 16);
        submit(1, 0, 0);
        assert(V.rbuf_map[(8 * 16 + 8) * 4] == 255);

        /* Force a dirty color target, then upload a small piece and draw
           again. Neither the upload nor the earlier draw may disappear. */
        gpu_draw(&d);
        gpu_write(d.target, 2, 2, 1, 1, &marker);
        gpu_draw(&d);    /* redrawing identical coverage must leave all untouched edges intact */
        gpu_read(d.target, 0, 0, 128, 128, pixels);
        ref[2 * 128 + 2] = marker;
        assert(!memcmp(ref, pixels, sizeof ref));
        printf("AA %s: %d partial pixels, %d quarter samples at 128x128\n", dw2_aa_name(mode), partial, quarter);
    }
    vk_set_aa(DW2_AA_OFF);
    aa_apply();
    assert(!t->multi.im && !T[d.ztarget].multi.im && !V.filtered.im);
    gpu_read(d.target, 0, 0, 128, 128, pixels);
    assert(!memcmp(ref, pixels, sizeof ref));

    /* Resize while the draw is still pending. Verify the saved picture
       and that the next draw recreates attachments of the right size. */
    for (int mode = DW2_AA_FXAA; mode < DW2_AA_COUNT; ++mode) {
        if (!(have & (1u << mode))) continue;
        vk_set_aa(mode);
        aa_apply();
        gpu_draw(&d);
        vk_set_pad(12);
        vk_set_scale(2);
        rescale();
        assert(!t->multi.im && !V.filtered.im && t->i.w == 304 && t->i.h == 256);
        gpu_read(d.target, 50, 50, 1, 1, pixels);
        assert((pixels[0] & 0xffffff) == 0xffffff);
        gpu_draw(&d);
        img *out = present_image(t, 0, 0, 304, 256);
        assert(out->w == 304 && out->h == 256);
        if (mode == DW2_AA_FXAA) {
            assert(out == &V.filtered);
        } else {
            assert(t->multi.w == 304 && T[d.ztarget].multi.h == 256);
            gpu_draw(&d);
            puts("AA test: simulating allocation failure during an active draw");
            aa_fallback(VK_ERROR_OUT_OF_DEVICE_MEMORY);
            assert(vk_aa_mode() == DW2_AA_FXAA && !t->multi.im && !T[d.ztarget].multi.im);
        }
        vk_set_scale(1);
        vk_set_pad(0);
        rescale();
    }
    vk_set_aa(DW2_AA_OFF);
    aa_apply();
    puts("AA coverage, uploads, resolution and mode changes passed");
}
