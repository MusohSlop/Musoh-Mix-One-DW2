typedef struct GameFragmentObject {struct GameFragmentObject *prev,*next;unsigned char unknown[8];unsigned char id;unsigned char unknown1[7];unsigned char type,subtype;} GameFragmentObject;
typedef struct FragmentData {GameFragmentObject *object;unsigned char id,subtype,field6,field7;unsigned short field8,field_a,field_c;unsigned char unknown[50];} FragmentData;
extern GameFragmentObject *pGobjHead;
extern void *malloc(unsigned int);
FragmentData *SetfragmentData(unsigned int count,unsigned char subtype){FragmentData *result=(FragmentData *)malloc(count*64),*out;GameFragmentObject *object=pGobjHead;if(!result)return 0;out=result;for(;object;object=object->next){if(object->type==4&&object->subtype==subtype){out->object=object;out->id=object->id;out->subtype=subtype;out->field7=0;out->field6=0;out->field_c=0;out->field_a=0;out++;}}return result;}
