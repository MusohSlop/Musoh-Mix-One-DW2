#define BRI_LAYOUT_ONLY
#include "060_briefing.h"
struct Mobj20 {unsigned char pad[64];struct Mobj20 *prev,*next;};
struct Bobj20 {struct Bobj20 *next;};
extern struct Mobj20 *pMobjHead,*pMobjTail;
extern struct Bobj20 *pBobjHead,*pBobjTail;
void LinkMobjList(struct Mobj20 *obj){if(!pMobjHead){obj->next=0;pMobjHead=obj;pMobjTail=obj;obj->prev=0;}else{pMobjTail->next=obj;obj->prev=pMobjTail;pMobjTail=obj;obj->next=0;}}
void LinkBobjList(struct Bobj20 *obj){if(!pBobjHead){obj->next=0;pBobjHead=obj;pBobjTail=obj;}else{pBobjTail->next=obj;pBobjTail=obj;obj->next=0;}}
extern unsigned char *brbuf;
extern void g_set_briefing_stagename(void *),set_menu_moji(void);
void set_menu_item_moji(void){g_set_briefing_stagename(brbuf+0x3ec0-BRI_SHIFT+BRI_BASE);set_menu_moji();}
struct Fog20 {unsigned char pad[16];float a,b;};
extern struct Fog20 Fog_inf;
void init_fog_fab(void){Fog_inf.a=255.0f;Fog_inf.b=0.0f;}
extern void _EventRunArcUnit(void),_EventMoveShipUnit(void),_EventSoundFadeExec(void),_EventLightReflect(void),_EventCatapultExec(void),_EventMouthAnim(void),_EventMeteorAnim(void);
void g_EventExecuteData(void){_EventRunArcUnit();_EventMoveShipUnit();_EventSoundFadeExec();_EventLightReflect();_EventCatapultExec();_EventMouthAnim();_EventMeteorAnim();}
