#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {void *dw2_p0[3];char pad[16];unsigned flags;} Object;   /* (a game object, general_object_clip2's Gobject: its three pointers first, flags at 0x28 on x86-64) */
#else
typedef struct {char pad[28];unsigned flags;} Object;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[__SIZEOF_POINTER__ == 8 ? 0x7e8 : 1744];int stage;} Manager;   /* (059_evefunc.h MotEveData's kind: 0x7e8 on x86-64) */
#else
typedef struct {char pad[1744];int stage;} Manager;
#endif
extern int g_bEventNow,g_IsStgEfctEvent(void);
extern Manager *g_EventGetManagerPtr(void);
extern Object *g_pFireGObjTable[192];extern signed char g_achFireEffectType[192];
extern void InitFireGObject(Object*,int);
static inline int active_object(Object *object) {return (object->flags&3)!=0 && (object->flags&0x20000)==0;}
void DispFireGObject(void) {
 Object **cursor,*object;signed char *type;int i;
 if(g_bEventNow && !g_IsStgEfctEvent()) {
  Manager *manager=g_EventGetManagerPtr();
  if(!manager || manager->stage!=5)return;
 }
 for(cursor=g_pFireGObjTable,type=g_achFireEffectType,i=192;i>0;type++,i--) {
  object=*cursor++;
  if(object) {
   if(active_object(object)) {if(!(object->flags&0x800000))InitFireGObject(object,*type);}
   else object->flags&=~0x800000;
  }
 }
}
