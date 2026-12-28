#define OC_REGION_ONLY
#include "047_option.h"
typedef struct Message97 {int active,style,packet;int fade[10],move[10];struct Message97 *next;} Message97;
typedef struct Packet97 {char bytes[0x90];} Packet97;
typedef struct Extra97 {char bytes[0x80];} Extra97;
typedef struct List97 {int flags;Message97 *head;} List97;
typedef struct Option97 {char header[2][0xa0];Packet97 packet[2][OC_PACKETS];Extra97 extra[2][24];char gap[0x256c + OC_GROW];List97 list[OC_LISTS];Message97 pool[OC_PACKETS];int visible[24];} Option97;
extern Option97 *ocp;
extern char gVif1Packet[2][32];
extern void sceVif1PkRef(void*,void*,int,int,int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the screen's packets as the renderer's draws (port/include/dw2_draw2d.h; docs/pc_port/native/layouts/menus.md):
   an environment (eight state words), a message (a glyph: OBackMake, OMakeMsgVifgt), a line (Ls5Make: LS5_TAG,
   PRIM then RGBAQ and XYZ2 of five points). */
#include "dw2_setprim_rec.h"
static void opt_line(void *pk, const void *p)
{
 const d2_u64 *w = (const d2_u64 *)p + 4;
 int k;
 d2_open(p, 8);
 d2_tag(0, 0);
 d2_word(0, w[0]);
 for (k = 0; k < 5; k++) {
  d2_word(1, w[1 + k * 2]);
  d2_word(5, w[2 + k * 2]);
 }
 d2_tag_end();
 d2_close(pk);
}
#if DW2_PLATFORM == DW2_PLATFORM_PC
/* a label that names a button, with the symbol of the player's own (port/include/dw2_prompts_draw.h); 0: none is in it */
#include "dw2_prompts_draw.h"
extern int gScreenX, gResV_div;
extern unsigned char mojimember[3][48];
extern unsigned int mojinummax[3], OFontUVSize[3];
extern struct { int u, v; unsigned int columns; } mojitb[3];
extern unsigned long long OTexGet(int id, int font);
static int opt_code(const d2_u64 *w)
{
 int font, u = (int)(w[3] >> 4 & 0x3ff) - 1, v = (int)(w[3] >> 20 & 0x3ff) - 1;
 for (font = 0; font < 3; font++) {
  int step = (int)OFontUVSize[font], x = u - mojitb[font].u, y = v - mojitb[font].v;
  if (w[0] == OTexGet(97, font) && x >= 0 && y >= 0 && x % step == 0 && y % step == 0 &&
      (unsigned)(x / step) < mojitb[font].columns) {
   unsigned int k = (unsigned)(y / step) * mojitb[font].columns + (unsigned)(x / step);
   if (k < mojinummax[font]) return mojimember[font][k];
  }
 }
 return 0;
}
static int opt_prompts(void *pk, const void *env, const Message97 *message, unsigned int style, int frame)
{
 enum { LETTERS = 64 };
 static dw2_prompt_glyph g[LETTERS];
 static unsigned short code[LETTERS];
 dw2_prompt_line line = { pk, d2s_words(env) + 4, 8, gResV_div, 1, 0, gScreenX, 0, 0, 0 };
 int n = 0;
 for (; message; message = message->next) {
  if (message->style != (int)style) continue;
  if (n == LETTERS) return 0;
  g[n].name = &ocp->packet[frame][message->packet];
  g[n].w = d2s_words(g[n].name) + 4;
  code[n] = (unsigned short)opt_code(g[n].w);
  g[n].code = &code[n];
  g[n].n = 1;
  g[n++].x = 0;
 }
 return n && dw2_prompts_text(&line, g, n);
}
#endif
#define OPT_REF_ENV(p) d2s_ref_env(packet, p, 8)
#define OPT_REF_MSG(p) d2s_ref_glyph(packet, p)
#define OPT_REF_LINE(p) opt_line(packet, p)
#endif
void OptionVifTrans(int frame)
{
 void *first=&ocp->header[0],*second=&ocp->header[1];
 void *packet=gVif1Packet[frame];
 unsigned int style,state=65535,j;
 int i;List97 *list;Message97 *message;
#if DW2_PLATFORM == DW2_PLATFORM_PC
 {extern void PcOptionDraw(void);PcOptionDraw();}       /* port/include/pc_option_rows.h */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 for(style=1;style<4;style++) {
  list=ocp->list;
  for(i=0;i<OC_LISTS;i++,list++)if(list->flags==1) {
   if(i<6)if(i>=0) {
    if(state!=0){OPT_REF_ENV(first);state=0;}
    goto draw_messages_pc;
   }
   if(state!=2){OPT_REF_ENV(second);state=2;}
 draw_messages_pc:
#if DW2_PLATFORM == DW2_PLATFORM_PC
   if(dw2_prompts_on()&&opt_prompts(packet,state?second:first,list->head,style,frame))continue;
#endif
   for(message=list->head;message;message=message->next)
    if(message->style==style)OPT_REF_MSG(&ocp->packet[frame][message->packet]);
  }
 }
 for(j=0;j<24;j++)if(ocp->visible[j]==1)OPT_REF_LINE(&ocp->extra[frame][j]);
#else
 for(style=1;style<4;style++) {
  list=ocp->list;
  for(i=0;i<OC_LISTS;i++,list++)if(list->flags==1) {
   if(i<6)if(i>=0) {
    if(state!=0){sceVif1PkRef(packet,first,10,0,0,0);state=0;}
    goto draw_messages;
   }
   if(state!=2){sceVif1PkRef(packet,second,10,0,0,0);state=2;}
 draw_messages:
   for(message=list->head;message;message=message->next)
    if(message->style==style)sceVif1PkRef(packet,&ocp->packet[frame][message->packet],9,0,0,0);
  }
 }
 for(j=0;j<24;j++)if(ocp->visible[j]==1)sceVif1PkRef(packet,&ocp->extra[frame][j],8,0,0,0);
#endif
}
