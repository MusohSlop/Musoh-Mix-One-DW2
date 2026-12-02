#include "frame_parity.h"
#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
/* Text buffers: France 1440/1008, Germany 1728/1728, 1440/864 elsewhere (as in stgclear0_init);
   the moji buffers are the 144-byte font packets, and every member after them moves 288 / 2304 B. */
#if DW2_REGION == DW2_REGION_FR
#define STG0_MODE_N 1440
#define STG0_MOJI_N 1008
#elif DW2_REGION == DW2_REGION_DE
#define STG0_MODE_N 1728
#define STG0_MOJI_N 1728
#else
#define STG0_MODE_N 1440
#define STG0_MOJI_N 864
#endif
#define STG0_FONTS (STG0_MOJI_N / 144)
#define CL0_AT(o) ((o) + 2 * (STG0_MODE_N - 1440) + 2 * (STG0_MOJI_N - 864))
typedef struct {char prefix[2*STG0_MODE_N];char fonts[2][STG0_FONTS][144];char rest[36860];int flags[54],models[54];} StageClear;
extern StageClear *cl0buf;
extern char gVif1Packet[2][32];
extern void set_stage_draw_env(void*,int),g_draw_briefing_back(void*,void*),draw_briefing_stage(void*,void*,void*),set_draw_ministage_env(void*,int),draw_briefing_object(void*,int,void*,void*,float),g_draw_mode_moji_vifgt(void*,void*);
extern void sceVif1PkRef(void*,void*,int,int,int,int);
void stgclear0_draw(void) {
 int i,qwc;
 char *packet=gVif1Packet[DW2_FRAME_PARITY];
 set_stage_draw_env(packet,0);
 g_draw_briefing_back(packet,(char*)cl0buf+CL0_AT(30528)+DW2_FRAME_PARITY*112);
 draw_briefing_stage((char*)cl0buf+CL0_AT(31152),(char*)cl0buf+CL0_AT(31216),(char*)cl0buf+CL0_AT(31280));
 set_draw_ministage_env(packet,1);
 for(i=0;i<54;i++) {
  switch(cl0buf->flags[i]) {
   case 1:draw_briefing_object((char*)cl0buf+CL0_AT(31408)+i*64,cl0buf->models[i],(char*)cl0buf+CL0_AT(36592)+i*64,(char*)cl0buf+CL0_AT(31280),128.0f);break;
   case 2:draw_briefing_object((char*)cl0buf+CL0_AT(31408)+i*64,cl0buf->models[i],(char*)cl0buf+CL0_AT(36592)+i*64,(char*)cl0buf+CL0_AT(31280),64.0f);break;
  }
 }
 qwc=9;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 d2s_ref_env(packet,(char*)cl0buf+CL0_AT(4608)+DW2_FRAME_PARITY*144,7);
 d2s_ref_page(packet,(char*)cl0buf+CL0_AT(4896)+DW2_FRAME_PARITY*12816,801,1,192,6);
 g_draw_mode_moji_vifgt(packet,(char*)cl0buf+DW2_FRAME_PARITY*STG0_MODE_N);
 for(i=0;i<STG0_FONTS;i++)d2s_ref_glyph(packet,cl0buf->fonts[DW2_FRAME_PARITY][i]);
#else
 sceVif1PkRef(packet,(char*)cl0buf+CL0_AT(4608)+DW2_FRAME_PARITY*144,9,0,0,0);
 sceVif1PkRef(packet,(char*)cl0buf+CL0_AT(4896)+DW2_FRAME_PARITY*12816,801,0,0,0);
 g_draw_mode_moji_vifgt(packet,(char*)cl0buf+DW2_FRAME_PARITY*STG0_MODE_N);
 for(i=0;i<STG0_FONTS;i++)sceVif1PkRef(packet,cl0buf->fonts[DW2_FRAME_PARITY][i],qwc,0,0,0);
#endif
}
