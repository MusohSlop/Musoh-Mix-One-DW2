extern void *part_convP[];

int init_converge_id(void)
{
    int i;

    for (i = 0; i < 20; i++) {
        if (!part_convP[i])
            break;
    }
    if (i < 20)
        return i;
    return -1;
}
