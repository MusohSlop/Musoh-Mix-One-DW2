typedef struct { unsigned flags; } Motion;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char pad[36]; Motion *motion; char pad2[__SIZEOF_POINTER__ == 8 ? 0x34 : 28]; float direction; } Actor;   /* (64-bit: 021_frame.h Frame, motion pointer at 0x28, angle at 0x64) */
#else
typedef struct { char pad[36]; Motion *motion; char pad2[28]; float direction; } Actor;
#endif
extern float fmodf(float,float);
float revise_motion_dir(Actor *a){float delta;if(a->motion->flags&0x4000)delta=3.1415927410125732f;else if(a->motion->flags&0x8000)delta=-1.5707963705062866f;else if(a->motion->flags&0x10000)delta=1.5707963705062866f;else delta=0.0f;a->direction=fmodf(a->direction+delta,6.2831854820251465f);return delta;}
