#include "ee_macros.h"
typedef struct Coord {float angles[4],translation[4];char pad20[32];float matrix[4][4];char pad80[8];struct Coord *parent;unsigned char dirty;char tail[3];} Coord;
typedef struct ModelData {char pad0[4];unsigned int *coordinates;} ModelData;
typedef struct Model {char pad0[8];ModelData *data;} Model;
typedef struct Motion {char pad0[0x24];unsigned int *flags;char pad28[0x18];Coord coordinate;char padd0[0x80];float position[4];char pad160[16];float target[4];} Motion;
typedef struct Draw {char pad0[12];Coord *coordinates;char pad10[8];Motion *motion;Model *model;unsigned short count,extra;char pad24[0x21b0];short mode;} Draw;
extern int gGameMode;
extern void GsInitCoordinate2(Coord *,Coord *);
extern float get_height2(float *,float *,void *,int);
void set_draw_model(Draw *draw,Model *model,Motion *motion,int mode) {
 unsigned int i;unsigned int *data;unsigned int packed,count;Coord *coordinate,*base;float *input;float temporary[4];
 draw->mode=mode;
 draw->model=model;
 data=model->data->coordinates;
 draw->motion=motion;
 packed=*data++;
 base=draw->coordinates;
 count=packed&65535;
 draw->count=count;draw->extra=packed>>16;
 if(count) {coordinate=base;i=count;do {
  unsigned int *next_data = data + 1;
  if(*data==0xffffffff)GsInitCoordinate2(&motion->coordinate,coordinate);
  else GsInitCoordinate2(base+*data,coordinate);
 coordinate++;data=next_data;
 }while(--i);}

 base=draw->coordinates;
 input=(float *)(data+count);
 if(count) {i=count;do {
  base->angles[0]=*input++;base->angles[1]=*input++;
  base->angles[2]=*input;input+=4;
  base->translation[0]=*input++;base->translation[1]=*input++;
  base->translation[2]=*input++;
  ee_vu0_rotzyx_trans(base->matrix,base->angles,base->translation);
  base->dirty=0;base++;
 }while(--i);}
 if(!(gGameMode&4) && !(*motion->flags&32))motion->coordinate.translation[1]=get_height2(motion->position,motion->target,temporary,0);
}
