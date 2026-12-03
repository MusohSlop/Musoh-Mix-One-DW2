#include "frame_parity.h"
#include "region.h"
#if DW2_REGION == DW2_REGION_FR
#define SSEL_TITLE_N 6
#define SSEL_SUB_N 12
#define SSEL_MODE_N 10
#elif DW2_REGION == DW2_REGION_DE
#define SSEL_TITLE_N 9
#define SSEL_SUB_N 6
#define SSEL_MODE_N 12
#else
#define SSEL_TITLE_N 5    /* 144-byte font packets per frame (as 054_charsel.h) */
#define SSEL_SUB_N 6
#define SSEL_MODE_N 10
#endif
#define SSEL_MODE_OFS (5440 + 288 * (SSEL_TITLE_N + SSEL_SUB_N))
#define SSEL_TIMER_OFS (SSEL_MODE_OFS + 288 * SSEL_MODE_N + 400)   /* 11888 in JP/US/EU */
typedef unsigned char u8;
typedef struct {u8 data[32];} VifPacket;
typedef struct {u8 prefix[5440];u8 fonts_a[2][SSEL_TITLE_N][144];u8 fonts_b[2][SSEL_SUB_N][144];} FontBlocks;
extern VifPacket gVif1Packet[2];
extern u8 *ssel_buff;
extern void kiri_move(void *,void *,int,int),g_SelLR_move(void *,int,int,int);
extern void sceVif1PkRef(void *,void *,int,int,int,int),g_draw_mode_moji_vifgt(void *,void *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the screen's packet as the renderer's draws, in the order of its words (port/include/dw2_draw2d.h;
   docs/pc_port/native/layouts/menus.md; init_stagesel): the back sprite, the frame (Gouraud), 11 sprites, 4 textured
   quads, the marker (a flat triangle), 12 fog sprites, the 4 side arrows (Gouraud), each group under its own tag. */
#include "dw2_setprim_rec.h"
static void ssel_record(VifPacket *vif, const unsigned char *pkt)
{
    const d2_u64 *w = (const d2_u64 *)pkt + 2;
    int k;
    d2_open(pkt, 161);
    d2_tag(0, 0); w += 2; d2s_sprite_words(w); w += 8; d2_tag_end();
    d2_tag(0, 0); w += 2; d2s_gour_words(w); w += 10; d2_tag_end();
    d2_tag(0, 0); w += 2; for (k = 0; k < 11; k++, w += 8) d2s_sprite_words(w); d2_tag_end();
    d2_tag(0, 0); w += 2; for (k = 0; k < 4; k++, w += 14) d2s_gourtex_words(w); d2_tag_end();
    d2_tag(0, 0); w += 2; d2s_flat3_words(w); w += 8; d2_tag_end();
    d2_tag(0, 0); w += 2; for (k = 0; k < 12; k++, w += 8) d2s_sprite_words(w); d2_tag_end();
    d2_tag(0, 0); w += 2; for (k = 0; k < 4; k++, w += 10) d2s_gour_words(w); d2_tag_end();
    d2_close(vif);
}
#endif
void draw_stagesel(void) {
    int i,qwc=9;
    VifPacket *vif;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    kiri_move((void *)(DW2_FRAME_PARITY*2576+(__UINTPTR_TYPE__)ssel_buff+1760),ssel_buff+SSEL_TIMER_OFS+88,*(int *)(ssel_buff+SSEL_TIMER_OFS+16),65524);
#else
    kiri_move((void *)(DW2_FRAME_PARITY*2576+(unsigned int)ssel_buff+1760),ssel_buff+SSEL_TIMER_OFS+88,*(int *)(ssel_buff+SSEL_TIMER_OFS+16),65524);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    g_SelLR_move((void *)(DW2_FRAME_PARITY*2576+(__UINTPTR_TYPE__)ssel_buff+2544),*(int *)(ssel_buff+SSEL_TIMER_OFS),10,*(int *)(ssel_buff+SSEL_TIMER_OFS+12));
#else
    g_SelLR_move((void *)(DW2_FRAME_PARITY*2576+(unsigned int)ssel_buff+2544),*(int *)(ssel_buff+SSEL_TIMER_OFS),10,*(int *)(ssel_buff+SSEL_TIMER_OFS+12));
#endif
    vif=&gVif1Packet[DW2_FRAME_PARITY];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    d2s_ref_env(vif,ssel_buff+DW2_FRAME_PARITY*144,7);
    ssel_record(vif,ssel_buff+288+DW2_FRAME_PARITY*2576);
    for(i=0;i<SSEL_TITLE_N;++i)d2s_ref_glyph(vif,((FontBlocks *)ssel_buff)->fonts_a[DW2_FRAME_PARITY][i]);
    for(i=0;i<SSEL_SUB_N;++i)d2s_ref_glyph(vif,((FontBlocks *)ssel_buff)->fonts_b[DW2_FRAME_PARITY][i]);
#else
    sceVif1PkRef(vif,ssel_buff+DW2_FRAME_PARITY*144,9,0,0,0);
    sceVif1PkRef(vif,ssel_buff+288+DW2_FRAME_PARITY*2576,161,0,0,0);
    for(i=0;i<SSEL_TITLE_N;++i)sceVif1PkRef(vif,((FontBlocks *)ssel_buff)->fonts_a[DW2_FRAME_PARITY][i],qwc,0,0,0);
    for(i=0;i<SSEL_SUB_N;++i)sceVif1PkRef(vif,((FontBlocks *)ssel_buff)->fonts_b[DW2_FRAME_PARITY][i],qwc,0,0,0);
#endif
    g_draw_mode_moji_vifgt(vif,ssel_buff+SSEL_MODE_OFS+DW2_FRAME_PARITY*(SSEL_MODE_N*144));
    ++*(int *)(ssel_buff+SSEL_TIMER_OFS+16);
}
