/* Reversed-Z, GEQUAL. Draw a nearer panel and then its backing wall,
   separated by less than a legacy depth bin. Each side also has a
   control pixel where only one of the two layers reaches the target. */
static void stage_layers_test(void)
{
    typedef union { float f[4]; uint32_t u[4]; } layer_vec;
    static uint32_t panel[128 * 128];
    dw2_gpu_draw d = { .textured = 1, .texfunc = 1, .tw = 1, .th = 1,
                       .texture_alpha = 1, .sc = {0, 0, 127, 127}, .wmask = 15 };
    dw2_gpu_skin s = {0};
    layer_vec cell[18 + 4 * 3] = {0};
    dw2_gpu_skin_row row = {0, 0, 3, 2, 3, 0, 0};
    const uint32_t paint[2] = {0x8060d020u, 0x80304980u};
    int layer[2];
    for (int i = 0; i < 2; ++i) layer[i] = gpu_texture(-1, 1, 1, &paint[i]);
    d.target = 26;
    d.ztarget = 27;
    d.ztest_on = d.zwrite = 1;
    d.ztest = R_GEQUAL;
    gpu_target(d.target, 128, 128, 1, 0);
    gpu_target(d.ztarget, 128, 128, 1, 1);
    memset(panel, 0, sizeof panel);
    gpu_write(d.target, 0, 0, 128, 128, panel);
    s.ntextures = 1;
    s.zscale = 1.0f/65536;
    s.zmax = 65535;
    cell[0].u[3] = 3;
    cell[1].u[2] = DW2_RAW_STAGE;
    cell[1].f[0] = 255;
    cell[2].f[0] = 128;
    cell[3].f[0] = cell[4].f[1] = cell[6].f[3] = cell[17].f[3] = 1;
    for (int j = 0; j < 3; ++j) {
        layer_vec *v = cell + 18 + 4*j;
        v[0] = (layer_vec){.f = {j == 1 ? 72 : 0, j == 2 ? 16 : 0, 0, j}};
        v[3].f[3] = 1;
    }
    for (int band = 0; band < 8; ++band) {
        cell[6].f[1] = band * 16;
        for (int i = 0; i < 2; ++i) {
            int wall = i ^ (band & 1);
            d.texture = layer[wall];
            cell[6].f[0] = wall ? 32 : 0;
            cell[6].f[2] = 32 + band * .125f + (wall ? .01f : .015f);
            gpu_skin_draw(&d, 0, &s, &row, 1, cell, sizeof cell);
        }
    }
    gpu_read(d.target, 0, 0, 128, 128, panel);
    for (int band = 0; band < 8; ++band) {
        const uint32_t *line = panel + 128*(band*16 + 2);
        assert(line[8] && line[80] && line[8] != line[80]);
        assert(line[40] == line[8]);
    }
    puts("GPU kept the front layer in both orders at 8 fractional depths");
}
