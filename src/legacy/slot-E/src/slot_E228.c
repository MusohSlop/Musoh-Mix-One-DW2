typedef struct {char pad[28];unsigned flags;} Object;
typedef struct {char pad[1744];int stage;} Manager;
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
