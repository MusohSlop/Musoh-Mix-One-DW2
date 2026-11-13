typedef struct SsBuffer {
    char pad[11896];
    int current;
} SsBuffer;

extern SsBuffer *ssel_buff;
extern short ss_init_data[];
extern short stage_point_data[][2];
extern int gResV_div;
extern void g_ivector_ADD_gScreen(int *vector);

void ss_set_stname_marker_def(int *rect, int index)
{
    short *init = &ss_init_data[index * 9];

    rect[0] = init[0] + stage_point_data[ssel_buff->current][0];
    rect[1] = (init[1] + stage_point_data[ssel_buff->current][1]) / gResV_div;
    rect[2] = init[2] + stage_point_data[ssel_buff->current][0];
    rect[3] = (init[3] + stage_point_data[ssel_buff->current][1]) / gResV_div;
    g_ivector_ADD_gScreen(rect);
}
