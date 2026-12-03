#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the game object's list and pobj pointers (general_object_clip2's Gobject) */
typedef struct GObj {struct GObj *prev;struct GObj *next;void *dw2_pobj;char pad[15];unsigned char group;} GObj;
#else
typedef struct GObj {int unknown;struct GObj *next;char pad[19];unsigned char group;} GObj;
#endif
typedef struct {char pad[512];unsigned short stage;} Falls;
extern Falls *g_pFalls;
extern GObj *pGobjHead,*g_pFireGObjTable[192];
extern char g_achFireEffectType[192];
extern int GetFireTypeKanto(GObj*),GetFireTypeSekiheki(GObj*),GetFireTypeIryou(GObj*);
void start_fire_gobject(int group) {
 int (*get_type)(GObj*);
 GObj *object;
 if(!g_pFalls)return;
 switch(g_pFalls->stage) {
 case 2:get_type=GetFireTypeKanto;break;
 case 4:get_type=GetFireTypeSekiheki;break;
 case 6:get_type=GetFireTypeIryou;break;
 default:return;
 }
 if(!get_type)return;
 for(object=pGobjHead;object;object=object->next) {
  if(object->group==group) {
   int type=get_type(object);
   if(type>=0) {
    GObj **empty=0,**entry=g_pFireGObjTable;
    int index=0,i;
    for(i=192;i>0;i--,entry++) {
     if(*entry==object)goto next;
     if(!empty && !*entry) {empty=entry;index=192-i;}
    }
    if(empty) {*empty=object;g_achFireEffectType[index]=type;}
   }
  }
 next:;
 }
}
