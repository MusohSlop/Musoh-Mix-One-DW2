#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the horse's frame (021_frame.h Frame: its motion at 0x58) */
typedef struct Motion{unsigned char pad[__SIZEOF_POINTER__ == 8 ? 0x58 : 0x3c];unsigned short kind;}Motion;
#else
typedef struct Motion{unsigned char pad[0x3c];unsigned short kind;}Motion;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char pad[112]; void *dw2_p70;unsigned int*flags;unsigned char pad2[0]; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84;Motion*motion;unsigned short type;unsigned char pad3[2]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_90[128]; void *dw2_p110[3]; unsigned char dw2_dw2_pad3_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_pad3_90_120[128];char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float target[4];unsigned char pad4[0x34];unsigned int state;}Unit;
#else
typedef struct Unit{unsigned char pad[0x74];unsigned int*flags;unsigned char pad2[16];Motion*motion;unsigned short type;unsigned char pad3[0x112];float target[4];unsigned char pad4[0x34];unsigned int state;}Unit;
#endif
int reach_pos_unit(Unit*u,float*p){float d[2],dist,limit;int result=0,near=0;d[0]=u->target[0]-p[0];d[1]=u->target[2]-p[2];dist=d[0]*d[0]+d[1]*d[1];if(*u->flags&0x08000000){int active=0;if(u->type>=1&&u->type<=5)active=1;else if(u->motion){active=u->motion->kind>=7&&u->motion->kind<=13;}if(active){limit=4900.0f;near=1;}else limit=90000.0f;}else{limit=48400.0f;if(u->type>=1&&u->type<=5)limit=4900.0f;}if(dist<limit)result=1;else if(near&&dist<1000000.0f)u->state|=0x4010;return result;}
