typedef unsigned long long u64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[__SIZEOF_POINTER__ == 8 ? 0x68 : 84];unsigned char index,unused,stopped,direction,pad2,moving;short timer,angle;} MovingObject;   /* PC (64-bit): a Mobj, index at 0x68 */
#else
typedef struct {char pad[84];unsigned char index,unused,stopped,direction,pad2,moving;short timer,angle;} MovingObject;
#endif
extern unsigned int gGameMode;
extern float shipSpeed;
extern u64 eventTable;
extern int SetMobjPos(MovingObject*,int,int,float);
int SetMoving(MovingObject *object) {
    shipSpeed=object->direction==0 ? 5.0f : -5.0f;
    if(!(gGameMode&3)) {
        if(!object->moving) {
            object->moving++;
            if(object->direction==1)eventTable|=8;
        }
        if(SetMobjPos(object,0,1000,shipSpeed))return 1;
        {
            if(object->direction==0)eventTable|=8;
            object->stopped=1;
            object->direction^=1;
            object->moving=0;
            shipSpeed=0;
            object->timer=0;object->angle=0;
            eventTable&=~(1<<(object->index&31));
        }
    }
    return 1;
}
