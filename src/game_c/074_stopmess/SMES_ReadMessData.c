/* stopmess.c: SMES_ReadMessData */
typedef unsigned long long u64;

typedef struct MainData {
    unsigned char pad0[0x3e90];
    unsigned char character;    /* 0x3e90 */
    unsigned char stage;        /* 0x3e91 */
    unsigned char pad3e92[6];
    int side;                   /* 0x3e98 */
} MainData;

typedef struct TexData {
    unsigned char pad0[0x620];
    u64 clut;                   /* 0x620 */
} TexData;

extern MainData maindata;
extern TexData game_gulTexData;
extern int SMES_ForceExchageTable[][2];
extern u64 SMES_Tex0[6];
extern int *sec_read(int sector, int size);
extern u64 load_tim(int *data, int cbp, int x, int psm, int flag, int count);
extern u64 load_color_to_adr(int *data, u64 adr, u64 tex0, int *work);
extern void free(void *);

void SMES_ReadMessData(void)
{
    int work[4];
    int force, sector, i;
    int *data;
    u64 tex0;

    force = SMES_ForceExchageTable[maindata.stage][maindata.side];
    if (maindata.character == 15) {
        if (force == 7)
            force = 8;
    }
    for (i = 0, sector = maindata.character * 10 + 0xe833; i < 2; i++, sector += 5) {
        data = sec_read(sector, 5);
        tex0 = load_tim(data, (i << 8) & 0xff00, 64, 49, 0, 1);
        SMES_Tex0[i] = tex0;
        SMES_Tex0[i] = load_color_to_adr(data, game_gulTexData.clut + (i << 6), tex0, work);
        free(data);
    }
    for (i = 0, sector = force * 10 + 0xe94b; i < 2; i++, sector += 5) {
        data = sec_read(sector, 5);
        tex0 = load_tim(data, (i << 8) & 0xff00, 128, 49, 0, 1);
        SMES_Tex0[2 + i] = tex0;
        SMES_Tex0[2 + i] = load_color_to_adr(data, game_gulTexData.clut + 128 + (i << 6), tex0, work);
        free(data);
    }
    for (i = 0, sector = force * 10 + 0xe9a5; i < 2; i++, sector += 5) {
        data = sec_read(sector, 5);
        tex0 = load_tim(data, (i << 8) & 0xff00, 192, 49, 0, 1);
        SMES_Tex0[4 + i] = tex0;
        SMES_Tex0[4 + i] = load_color_to_adr(data, game_gulTexData.clut + 256 + (i << 6), tex0, work);
        free(data);
    }
}
