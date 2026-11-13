extern volatile int gResH;
extern int sceGsSetDefLoadImage(void *, short, short, short, short, short, short, short);
extern int sceGsExecLoadImage(void *, void *);
extern int sceGsSyncPath(int, int);
extern void FlushCache(int);
extern void free(void *);
extern void *memalign(unsigned int, unsigned int);
extern void *memset(void *, int, unsigned int);

void FillFB16Extra(int x, int y, int width, int height)
{
    char image[96] __attribute__((aligned(16)));
    int i;
    void *data;

    for (i = 0; i < height; i++) {
        sceGsSetDefLoadImage(image, 0, gResH / 64, 2, x, y + i, width, 1);
        data = memalign(16, width * 2);
        memset(data, 255, width * 2);
        FlushCache(0);
        sceGsExecLoadImage(image, data);
        sceGsSyncPath(0, 0);
        free(data);
    }
}
