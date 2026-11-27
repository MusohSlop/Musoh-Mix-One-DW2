#define OC_REGION_ONLY
#include "047_option.h"
extern struct {char pad[OC_OFS(0x38ea4 + OC_GROW)];int enabled,scene,previous_scene,position,character,previous_character,scene_text,character_text;} *ocp;
extern const char *oped_msg[11],*oped_charname[28];
extern void KPutsStandard(void),KWindowSize(int,int),KWindowSetCentering(int),KWindowMojiSize(OC_MOJI_PARAMS),KPutsPlconClear(int),KWindowPos(int,int);
extern int KPuts(const char *);
#if DW2_REGION >= DW2_REGION_EU
#define KP_Y(y) ((y) + 20)   /* PAL screen */
#else
#define KP_Y(y) (y)
#endif
static __inline__ void ClearOpeningText(void)
{  if(ocp->scene_text!=OC_NO_TEXT)KPutsPlconClear(ocp->scene_text);
  if(ocp->character_text!=OC_NO_TEXT)KPutsPlconClear(ocp->character_text);
  ocp->scene_text=OC_NO_TEXT;ocp->character_text=OC_NO_TEXT;
  ocp->previous_scene=ocp->scene;
  ocp->previous_character=ocp->character;

}
void OptionOpEdKPuts(int visible)
{
 if(visible) {
  if(ocp->scene==10) {ClearOpeningText();return;}
  if(ocp->scene==ocp->previous_scene&&ocp->character==ocp->previous_character&&ocp->scene_text!=OC_NO_TEXT&&ocp->character_text!=OC_NO_TEXT)return;
  KPutsStandard();KWindowSize(288,20);KWindowSetCentering(1);OC_MOJI_SIZE(11, 20);
  if(ocp->scene!=ocp->previous_scene) {
   if(ocp->scene_text!=OC_NO_TEXT)KPutsPlconClear(ocp->scene_text);
   KWindowPos(32,KP_Y(106));
   ocp->scene_text=KPuts(oped_msg[ocp->scene]);
   ocp->previous_scene=ocp->scene;
  }
  if(ocp->enabled) {
   if(ocp->character!=ocp->previous_character) {
    if(ocp->character_text!=OC_NO_TEXT)KPutsPlconClear(ocp->character_text);
    KWindowPos(32,KP_Y(162));
    ocp->character_text=KPuts(oped_charname[ocp->character]);
    ocp->previous_character=ocp->character;
   }
  } else {
   if(ocp->character_text!=OC_NO_TEXT)KPutsPlconClear(ocp->character_text);
   ocp->character_text=OC_NO_TEXT;
   ocp->previous_character=ocp->character;
  }
 } else ClearOpeningText();
}
