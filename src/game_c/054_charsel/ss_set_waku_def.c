extern short ss_init_data[];
extern int gResV_div;
extern void g_ivector_ADD_gScreen(int *vector);

void ss_set_waku_def(int *rect)
{
    rect[0] = ss_init_data[99] - 8;
    rect[1] = (ss_init_data[100] - 8) / gResV_div;
    rect[2] = ss_init_data[101] + 8;
    rect[3] = (ss_init_data[102] + 8) / gResV_div;
    g_ivector_ADD_gScreen(rect);
}
