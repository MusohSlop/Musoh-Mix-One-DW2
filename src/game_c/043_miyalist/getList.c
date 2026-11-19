typedef struct ListObj {unsigned short active,index,type,pad6;struct ListObj *next,*prev;} ListObj;
typedef struct Obj624 {ListObj head;unsigned char body[624-16];} Obj624;
typedef struct Obj2912 {ListObj head;unsigned char body[2912-16];} Obj2912;
typedef struct Obj112 {ListObj head;unsigned char body[112-16];} Obj112;
typedef struct Obj656 {ListObj head;unsigned char body[656-16];} Obj656;
extern Obj624 *SheetObjStack,*EffectObjStack,*EffLightObjStack;
extern Obj2912 *Vu1PartObjStack;
extern Obj112 *ContObjStack,*EvContObjStack;
extern Obj656 *EvrobObjStack;
extern ListObj *TopOfSheetObj,*EndOfSheetObj,*TopOfEffectObj,*EndOfEffectObj,*TopOfVu1PartObj,*EndOfVu1PartObj;
extern ListObj *TopOfContObj,*EndOfContObj,*TopOfEvrobObj,*EndOfEvrobObj,*TopOfEvContObj,*EndOfEvContObj;
extern ListObj *TopOfEffLightObj,*EndOfEffLightObj;

#define SCAN_POOL(pool, limit, index) \
    do { \
        while ((index) < (limit) && (pool)[(index)].head.active) \
            ++(index); \
    } while (0)

ListObj *getList(unsigned short type)
{
 static int i;
 ListObj *p,*top,*end;
 i=0;
 switch(type){
 case 0: {
  SCAN_POOL(SheetObjStack, 30, i);
  if (i >= 30) return 0;
  p = &SheetObjStack[i].head;
  top = TopOfSheetObj;
  end = EndOfSheetObj;
  break;
 }
 case 2: {
  SCAN_POOL(EffectObjStack, 800, i);
  if (i >= 800) return 0;
  p = &EffectObjStack[i].head;
  top = TopOfEffectObj;
  end = EndOfEffectObj;
  break;
 }
 case 3: {
  SCAN_POOL(Vu1PartObjStack, 30, i);
  if (i >= 30) return 0;
  p = &Vu1PartObjStack[i].head;
  top = TopOfVu1PartObj;
  end = EndOfVu1PartObj;
  break;
 }
 case 4: {
  SCAN_POOL(ContObjStack, 20, i);
  if (i >= 20) return 0;
  p = &ContObjStack[i].head;
  top = TopOfContObj;
  end = EndOfContObj;
  break;
 }
 case 5: {
  SCAN_POOL(EvrobObjStack, 50, i);
  if (i >= 50) return 0;
  p = &EvrobObjStack[i].head;
  top = TopOfEvrobObj;
  end = EndOfEvrobObj;
  break;
 }
 case 6: {
  SCAN_POOL(EvContObjStack, 10, i);
  if (i >= 10) return 0;
  p = &EvContObjStack[i].head;
  top = TopOfEvContObj;
  end = EndOfEvContObj;
  break;
 }
 case 7: {
  SCAN_POOL(EffLightObjStack, 200, i);
  if (i >= 200) return 0;
  p = &EffLightObjStack[i].head;
  top = TopOfEffLightObj;
  end = EndOfEffLightObj;
  break;
 }
 default:
  return 0;
 }
 if(p==0)return 0;
 p->active=2;p->index=i;p->type=type;p->next=0;
 if(top==0){top=p;p->prev=0;}
 else{p->prev=end;end->next=p;}
 end=p;
 switch(p->type){
 case 0:TopOfSheetObj=top;EndOfSheetObj=end;break;
 case 2:TopOfEffectObj=top;EndOfEffectObj=end;break;
 case 3:TopOfVu1PartObj=top;EndOfVu1PartObj=end;break;
 case 4:TopOfContObj=top;EndOfContObj=end;break;
 case 5:TopOfEvrobObj=top;EndOfEvrobObj=end;break;
 case 6:TopOfEvContObj=top;EndOfEvContObj=end;break;
 case 7:TopOfEffLightObj=top;EndOfEffLightObj=end;break;
 }
 return p;
}

#undef SCAN_POOL
