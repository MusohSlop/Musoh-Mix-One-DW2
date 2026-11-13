/* briefing.c: g_get_smallmap_height */
float g_get_smallmap_height(int kind, float x, float z)
{
    float height = 0.0f;

    switch (kind) {
    case 4:
        height = -12.0f;
        break;
    case 1:
        height = -10.0f;
        break;
    case 0:
        height = -8.0f;
        break;
    default:
        height -= 6.0f;
        break;
    }
    return height;
}
