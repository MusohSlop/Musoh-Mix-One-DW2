/* briefing.c: g_ivector_ADD_gScreen */
extern volatile int gScreenX;
extern volatile int gScreenY;

void g_ivector_ADD_gScreen(int *v)
{
    v[0] += gScreenX;
    v[1] += gScreenY;
    v[2] += gScreenX;
    v[3] += gScreenY;
}
