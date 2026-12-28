#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): 021_frame.h Frame: display at 0x48, active at 0x1c0 */
typedef struct UnitOwner {unsigned char unknown[0x20];void *dw2_p20[5];void *owner;unsigned char unknown1[__SIZEOF_POINTER__ == 8 ? 0x170 : 0x158];unsigned char flag;} UnitOwner;
#else
typedef struct UnitOwner {unsigned char unknown[0x34];void *owner;unsigned char unknown1[0x158];unsigned char flag;} UnitOwner;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct ModelCoordinate { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char unknown[128]; void *dw2_p80[2];void *parent;} ModelCoordinate;
#else
typedef struct ModelCoordinate {unsigned char unknown[0x88];void *parent;} ModelCoordinate;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_display_layout.h"
typedef struct DispModel {
    unsigned char unknown[8];
    void *field8;
    ModelCoordinate *coord;
    void *packet[2];
    UnitOwner *unit;
    void *model;
    unsigned char pad20[4];
    short field24;
    signed char flag;
    unsigned char pad27[5];
    short counter;
    unsigned char pad2e[2];
    Dw2DisplayTail tail;
} DispModel;
DW2_DISPLAY_STRIDE(DispModel, DispModel);
DW2_DISPLAY_CHECK(DispModelFlag, DW2_DISPLAY_AT(DispModel, flag, 0x26, 0x3e));
#else
typedef struct DispModel {unsigned char unknown[8];void *field8;ModelCoordinate *coord;unsigned char unknown1[8];UnitOwner *unit;unsigned char unknown2[8];short field24;signed char flag;unsigned char unknown3[5];short counter;unsigned char unknown_tail[0x21b2];} DispModel;
#endif
extern void revise_motion_pos(DispModel *);
static inline void clear_model(DispModel *p){if(p){if(p->counter>0)revise_motion_pos(p);p->coord->parent=0;p->flag=0;p->field8=0;p->field24=0;p->counter=0;if(p->unit){p->unit->flag=0;p->unit->owner=0;p->unit=0;}}}
extern DispModel *gDData;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "disp_slots.h"     /* PC: the battle's own number of slots (EVERY UNIT DRAWN) */
void ClearDispUnitAll(void){int i=DISP_SLOTS-1;DispModel *p=&gDData[i];for(;i>=0;i--,p--)if(p->flag)clear_model(p);}
#else
void ClearDispUnitAll(void){int i=55;DispModel *p=&gDData[i];for(;i>=0;i--,p--)if(p->flag)clear_model(p);}
#endif
