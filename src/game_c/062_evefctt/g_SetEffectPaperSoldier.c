/* Paper soldiers: 20 force positions x 5 x 5 sheets on the ground. */
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef union { u128 value; float element[4]; } Vector;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Sheet {
    char prefix[8]; void *dw2_p8[2]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_10[416];
    float rotation[3];          /* 0x1b0 */
    int pad1bc;
    float texcoord[4][2];       /* 0x1c0 */
    char pad1e0[0x10];
    unsigned short kind;        /* 0x1f0 */
    unsigned short pad1f2;
    unsigned short enabled;     /* 0x1f4 */
    char pad1f6[0xe];
    unsigned short frame, start, end, width, x, height, limit; /* 0x204 */
    char pad212[0x4e];
    void (*update)(struct Sheet *); /* 0x260 */
} Sheet;
#else
typedef struct Sheet {
    char prefix[0x1b0];
    float rotation[3];          /* 0x1b0 */
    int pad1bc;
    float texcoord[4][2];       /* 0x1c0 */
    char pad1e0[0x10];
    unsigned short kind;        /* 0x1f0 */
    unsigned short pad1f2;
    unsigned short enabled;     /* 0x1f4 */
    char pad1f6[0xe];
    unsigned short frame, start, end, width, x, height, limit; /* 0x204 */
    char pad212[0x4e];
    void (*update)(struct Sheet *); /* 0x260 */
} Sheet;
#endif

extern u64 HEI_TEX;
extern int _arnForcePos[20][2];
extern int rand(void);
extern Sheet *getList(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern float get_height2(Vector *, Vector *, void *, int);   /* PC (64-bit): the ground out-pointer (0 here) */
#else
extern float get_height2(Vector *, Vector *, int, int);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_sheet_obj(Sheet *, Vector *, u64, unsigned short, float, float);
#define set_sheet_obj(s, p, w, h, t, a) (set_sheet_obj)(s, p, t, a, w, h)   /* PC: the definition takes the texture and alpha before the floats, as most callers pass them */
#else
extern void set_sheet_obj(Sheet *, Vector *, float, float, u64, unsigned short);
#endif
extern void _ControlEffectPaperSoldier(Sheet *);

void g_SetEffectPaperSoldier(const float *base)
{
    Vector position, normal;
    Sheet *sheet;
    int i, j, k, side;
    float u0, u1;

    for (i = 0; i < 20; i++) {
        for (j = 0; j < 5; j++) {
            position.element[1] = 1.0f;
            k = 0;
            position.element[3] = 1.0f;
            for (; k < 5; k++) {
                int r;
                position.element[0] = (float)_arnForcePos[i][0] + (float)j * 165.0f + base[0];
                r = rand() % 100;
                position.element[2] = (float)_arnForcePos[i][1] + (float)(k * 2) * 181.0f + base[2];
                position.element[0] += (float)(r - 50);
                position.element[2] += (float)(rand() % 100 - 50);
                position.element[1] = get_height2(&position, &normal, 0, 1);
                side = rand(); side %= 2;
                sheet = getList(2);
                if (sheet) {
                    position.element[0] += 100.0f;
                    position.element[1] -= 100.0f;
                    set_sheet_obj(sheet, &position, 300.0f, 200.0f, HEI_TEX, 255);
                    u0 = (float)(side * 32) * 0.00390625f + 0.001953125f;
                    u1 = (float)(side * 32 + 96) * 0.00390625f + 0.001953125f;
                    sheet->enabled = 1;
                    sheet->height = 32;
                    sheet->limit = 64;
                    sheet->kind = 0;
                    sheet->rotation[0] = 0.0f;
                    sheet->rotation[1] = 0.0f;
                    sheet->rotation[2] = 0.0f;
                    sheet->frame = 0;
                    sheet->start = 0;
                    sheet->end = 0;
                    sheet->width = 0;
                    sheet->x = 0;
                    sheet->update = _ControlEffectPaperSoldier;
                    sheet->texcoord[0][0] = u0;
                    sheet->texcoord[0][1] = 0.501953125f;
                    sheet->texcoord[1][0] = u0;
                    sheet->texcoord[1][1] = 0.751953125f;
                    sheet->texcoord[2][0] = u1;
                    sheet->texcoord[2][1] = 0.501953125f;
                    sheet->texcoord[3][0] = u1;
                    sheet->texcoord[3][1] = 0.751953125f;
                }
            }
        }
    }
}
