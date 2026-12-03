#include "region.h"
#include "region.h"
#if DW2_REGION >= DW2_REGION_EU /* PAL screen positions */
#define GD_PL_Y0 428
#define GD_PL_Y1 28
#else
#define GD_PL_Y0 378
#define GD_PL_Y1 22
#endif
typedef unsigned long long u64;
typedef struct {int x,y,u,v,width,height,palette,other;} TextureInfo;
typedef struct {char pad[32];u64 clamp;char pad2[8];u64 alpha;char pad3[88];u64 tex0;char pad4[8];u64 color;unsigned short u0,v0;char pad5[12];unsigned short u1,v1;char pad6[20];} Sprite;
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION == DW2_REGION_DE /* Germany: longer name text, packet +0x700 */
#define GD_PL_NAME_US 0x1500
#define GD_PL_QWC 573
#elif DW2_REGION == DW2_REGION_FR /* France: longer name text, packet +0x600 */
#define GD_PL_NAME_US 0x1400
#define GD_PL_QWC 557
#else
#define GD_PL_NAME_US 0xe00
#define GD_PL_QWC 461
#endif
typedef struct {char header[16];Sprite sprites[17];char name[256];char name_us[GD_PL_NAME_US];} Packet; /* US: 0xee0 -> 0x1ce0 */
#define GDPL_VIF_QWC GD_PL_QWC
#define GDPL_NAME_ARGS 0,70,GD_PL_Y0,65535,14,GD_PL_Y1
#define GDPL_MKNJ_PARAMS void*,int,int,int,int,int,int,int /* US: extra pitch argument */
#else
typedef struct {char header[16];Sprite sprites[17];char name[256];} Packet;
#define GDPL_VIF_QWC 237
#define GDPL_NAME_ARGS 0,60,380,65535,24
#define GDPL_MKNJ_PARAMS void*,int,int,int,int,int,int
#endif
typedef struct {char pad[37];unsigned char name,model;} Unit;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
typedef struct {char pad[15920];int dw2_player_off;} MainData;    /* the player's unit: DW2_MAIN_UNIT */
#else
typedef struct {char pad[15920];Unit *player;} MainData;
#endif
typedef struct {int x,y,z,w;} Coord;
extern MainData maindata;
extern Packet GdPlPkt[2];
extern TextureInfo GdPlTexInfo[17];
extern unsigned char char_homeland[28];
extern u64 (*gulClutData)[4],sprt_tex0;
extern int GdPlMaxLenNow,GdPlLifeLenNow,GdPlLifeLenTimer,GdPlMusoLenNow,GdPlMusoTimer,GdPlYumiCount,GdPlMusoRGB[4],GdPlTimeLen[3];
extern void GSPRM_InitVif1Code(void*,int),GSPRM_InitSprtPacket(void*,u64,void*,int),MKNJ_SetCharaName(GDPL_MKNJ_PARAMS);
static inline void set_uv(Sprite *sprite,Coord *uv) {
 sprite->u0=(unsigned short)uv[0].x<<4;sprite->v0=(unsigned short)uv[0].y<<4;sprite->u1=(unsigned short)uv[1].x<<4;sprite->v1=(unsigned short)uv[1].y<<4;
}
static inline u64 texture_word(int palette){return (sprt_tex0&0xfff8001fffffffffULL)|((gulClutData[palette+80][0]>>6)<<37);}
void GDISP_InitPlayer(void) {
 Coord uv[2];
 int name,i,j;unsigned model;
 Unit *unit;
 GdPlMaxLenNow=0;GdPlLifeLenNow=0;GdPlLifeLenTimer=0;GdPlMusoLenNow=0;GdPlMusoTimer=0;
 GdPlMusoRGB[0]=GdPlMusoRGB[1]=GdPlMusoRGB[2]=GdPlMusoRGB[3]=128;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 unit=DW2_MAIN_UNIT(Unit,maindata.dw2_player_off);
#else
 unit=maindata.player;
#endif
 GdPlYumiCount=0;
 for(i=2;i>=0;i--)GdPlTimeLen[i]=0;
 model=unit->model;name=unit->name;
 for(i=0;i<2;i++) {
  Packet *packet=&GdPlPkt[i];
  GSPRM_InitVif1Code(packet,GDPL_VIF_QWC);
  for(j=0;j<17;j++) {
   TextureInfo *info=&GdPlTexInfo[j];Sprite *sprite=&packet->sprites[j];
   GSPRM_InitSprtPacket(sprite,texture_word(info->palette),info,65535);
   if(j==0)sprite->tex0=texture_word(char_homeland[model]+info->palette);
   else if(j==6) {
    u64 texture,clamp;
    uv[0].x=info->u+(model%8)*info->width;uv[0].y=info->v+(model/8)*info->height;
    uv[1].x=uv[0].x+info->width;uv[1].y=uv[0].y+info->height;
    texture=texture_word(model+info->palette);
    clamp=10|((u64)uv[0].x<<4)|((u64)(uv[1].x-1)<<14)|((u64)uv[0].y<<24)|((u64)(uv[1].y-1)<<34);
    sprite->tex0=texture;
    set_uv(sprite,uv);
    sprite->clamp=clamp;
   }else if(j==3){sprite->alpha=0x8000000044ULL;sprite->color=0x140808080ULL;}
   else if(j>=11&&j<=13){sprite->alpha=0x8000000044ULL;sprite->color=0x160808080ULL;}
  }
  MKNJ_SetCharaName(packet->name,name,GDPL_NAME_ARGS);
 }
}
