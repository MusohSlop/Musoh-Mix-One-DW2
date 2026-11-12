extern struct {char pad[0x38ea4];int enabled,scene,previous_scene,position,character,previous_character,scene_text,character_text;} *ocp;
extern const char *oped_msg[11],*oped_charname[28];
extern void KPutsStandard(void),KWindowSize(int,int),KWindowSetCentering(int),KWindowMojiSize(int),KPutsPlconClear(int),KWindowPos(int,int);
extern int KPuts(const char *);
static __inline__ void ClearOpeningText(void)
{  if(ocp->scene_text!=256)KPutsPlconClear(ocp->scene_text);
  if(ocp->character_text!=256)KPutsPlconClear(ocp->character_text);
  ocp->scene_text=256;ocp->character_text=256;
  ocp->previous_scene=ocp->scene;
  ocp->previous_character=ocp->character;

}
void OptionOpEdKPuts(int visible)
{
 if(visible) {
  if(ocp->scene==10) {ClearOpeningText();return;}
  if(ocp->scene==ocp->previous_scene&&ocp->character==ocp->previous_character&&ocp->scene_text!=256&&ocp->character_text!=256)return;
  KPutsStandard();KWindowSize(288,20);KWindowSetCentering(1);KWindowMojiSize(20);
  if(ocp->scene!=ocp->previous_scene) {
   if(ocp->scene_text!=256)KPutsPlconClear(ocp->scene_text);
   KWindowPos(32,106);
   ocp->scene_text=KPuts(oped_msg[ocp->scene]);
   ocp->previous_scene=ocp->scene;
  }
  if(ocp->enabled) {
   if(ocp->character!=ocp->previous_character) {
    if(ocp->character_text!=256)KPutsPlconClear(ocp->character_text);
    KWindowPos(32,162);
    ocp->character_text=KPuts(oped_charname[ocp->character]);
    ocp->previous_character=ocp->character;
   }
  } else {
   if(ocp->character_text!=256)KPutsPlconClear(ocp->character_text);
   ocp->character_text=256;
   ocp->previous_character=ocp->character;
  }
 } else ClearOpeningText();
}
