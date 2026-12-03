typedef struct GameFragmentObject {struct GameFragmentObject *prev,*next;unsigned char unknown[8];unsigned char id;unsigned char unknown1[7];unsigned char type,subtype;} GameFragmentObject;
typedef struct FragmentData {GameFragmentObject *object;unsigned char id,subtype,field6,field7;unsigned short field8,field_a,field_c;unsigned char unknown[50];} FragmentData;
extern GameFragmentObject *pGobjHead;
extern void *malloc(unsigned int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a fragment record is 72 bytes on x86-64 (its object pointer 8 bytes) */
FragmentData *SetfragmentData(unsigned int count,unsigned char subtype){FragmentData *result=(FragmentData *)malloc(count*(unsigned int)sizeof(FragmentData)),*out;GameFragmentObject *object=pGobjHead;if(!result)return 0;out=result;for(;object;object=object->next){if(object->type==4&&object->subtype==subtype){out->object=object;out->id=object->id;out->subtype=subtype;out->field7=0;out->field6=0;out->field_c=0;out->field_a=0;out++;}}return result;}
#else
FragmentData *SetfragmentData(unsigned int count,unsigned char subtype){FragmentData *result=(FragmentData *)malloc(count*64),*out;GameFragmentObject *object=pGobjHead;if(!result)return 0;out=result;for(;object;object=object->next){if(object->type==4&&object->subtype==subtype){out->object=object;out->id=object->id;out->subtype=subtype;out->field7=0;out->field6=0;out->field_c=0;out->field_a=0;out++;}}return result;}
#endif
