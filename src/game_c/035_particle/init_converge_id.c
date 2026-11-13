extern void *part_convP[];
int init_converge_id(void)
{
    int i;
    for (i = 0; part_convP[i] && i < 20; i++)
        ;
    if (i >= 20)
        return -1;
    return i;
}
