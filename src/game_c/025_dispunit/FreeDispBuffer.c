/* dispunit.c: FreeDispBuffer */
typedef struct DispData { char pad0[38]; signed char used; char pad27[0x21e0 - 39]; } DispData;
extern DispData *gDData;
extern void ClearDispModel(DispData *);
extern void FreeDispData(DispData *);
extern void free(void *);

void FreeDispBuffer(void)
{
    int i;
    DispData *data = gDData + 55;

    for (i = 55; i >= 0; i--) {
        if (data->used)
            ClearDispModel(data);
        data--;
    }
    data = gDData;
    for (i = 55; i >= 0; i--) {
        FreeDispData(data);
        data++;
    }
    free(gDData);
}
