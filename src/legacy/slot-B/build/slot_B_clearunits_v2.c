typedef struct UnitOwner {unsigned char unknown[0x34];void *owner;unsigned char unknown1[0x158];unsigned char flag;} UnitOwner;
typedef struct ModelCoordinate {unsigned char unknown[0x88];void *parent;} ModelCoordinate;
typedef struct DispModel {unsigned char unknown[8];void *field8;ModelCoordinate *coord;unsigned char unknown1[8];UnitOwner *unit;unsigned char unknown2[8];short field24;signed char flag;unsigned char unknown3[5];short counter;unsigned char unknown_tail[0x21b2];} DispModel;
extern void revise_motion_pos(DispModel *);
static inline void clear_model(DispModel *p){if(p){if(p->counter>0)revise_motion_pos(p);p->coord->parent=0;p->flag=0;p->field8=0;p->field24=0;p->counter=0;if(p->unit){p->unit->flag=0;p->unit->owner=0;p->unit=0;}}}
extern DispModel *gDData;
void ClearDispUnitAll(void){int i=55;DispModel *p=&gDData[i];for(;i>=0;i--,p--)if(p->flag)clear_model(p);}
