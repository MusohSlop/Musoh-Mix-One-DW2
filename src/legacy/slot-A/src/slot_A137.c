typedef struct { unsigned flags; } Motion;
typedef struct { char pad[36]; Motion *motion; char pad2[28]; float direction; } Actor;
extern float fmodf(float,float);
float revise_motion_dir(Actor *a){float delta;if(a->motion->flags&0x4000)delta=3.1415927410125732f;else if(a->motion->flags&0x8000)delta=-1.5707963705062866f;else if(a->motion->flags&0x10000)delta=1.5707963705062866f;else delta=0.0f;a->direction=fmodf(a->direction+delta,6.2831854820251465f);return delta;}
