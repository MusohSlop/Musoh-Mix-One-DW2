typedef unsigned long long u64;
extern volatile u64 gClearColor;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the game object's list and pobj pointers (general_object_clip2's Gobject): flags at 0x28 on x86-64 */
typedef struct EventObject { void *dw2_prev,*dw2_next,*dw2_pobj;char unknown[0x1c-0xc];unsigned int flags; } EventObject;
#else
typedef struct EventObject { char unknown[0x1c];unsigned int flags; } EventObject;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* PC (64-bit): the vertex animation's word at 0x0c is the game object's (DW2_VAN_GOBJ, include/dw2_fileptr.h) */
typedef struct EventFlags { char unknown[0xc]; unsigned int object; } EventFlags;
extern EventFlags *pEvent_flags;
void event_flag_off(void) {if(pEvent_flags){EventObject *p=DW2_VAN_GOBJ(EventObject,pEvent_flags->object);pEvent_flags=0;p->flags|=0x20000;}}
#else
typedef struct EventFlags { char unknown[0xc]; EventObject *object; } EventFlags;
extern EventFlags *pEvent_flags;
void event_flag_off(void) {if(pEvent_flags){EventObject *p=pEvent_flags->object;pEvent_flags=0;p->flags|=0x20000;}}
#endif
extern void *pGobjHead,*pGobjTail,*pPobjHead,*pPobjTail,*pSobjHead,*pSobjTail,*pFragBoxHead,*pFragPotHead,*pFragRockHead,*pGobjHeapHead,*pGobjHeap;
extern int fragBoxNum,fragPotNum,fragRockNum;
void InitGobject(void) {pGobjHead=0;pGobjTail=0;pPobjHead=0;pPobjTail=0;pSobjHead=0;pSobjTail=0;pFragBoxHead=0;pFragPotHead=0;pFragRockHead=0;fragBoxNum=0;fragPotNum=0;fragRockNum=0;pGobjHeapHead=0;pGobjHeap=0;}
extern void *pWinCamData,*pLoseCamData;
extern void free(void *);
void clear_win_camdata(void){if(pWinCamData){free(pWinCamData);pWinCamData=0;}if(pLoseCamData){free(pLoseCamData);pLoseCamData=0;}}
