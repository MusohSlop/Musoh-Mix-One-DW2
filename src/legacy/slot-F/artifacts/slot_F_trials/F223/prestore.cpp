inline void* operator new(unsigned,void*p){return p;}
struct MotionHeader{char pad[28];int frames;};
class CMotionData{public:MotionHeader*header;};
struct MotionState{CMotionData*data;int current,end,blend;MotionState(CMotionData*m){data=m;int frames=m->header->frames;blend=0;current=0;end=frames-1;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CHumanObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char prefix[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_60[128]; void *dw2_pe0; char dw2_prefix_e4[4]; void *dw2_pe8; char dw2_prefix_ec[12]; void *dw2_pf8; char dw2_prefix_fc[12]; void *dw2_p108[4]; char dw2_prefix_118[12]; char dw2_a124[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_124[12]; void *dw2_p130[2]; char dw2_prefix_138[8]; char dw2_a140[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));MotionState motion;public:void SetMotion2(CMotionData*);};
#else
class CHumanObj{char prefix[320];MotionState motion;public:void SetMotion2(CMotionData*);};
#endif
void CHumanObj::SetMotion2(CMotionData*m){motion.data=m;if(m)new(&motion)MotionState(m);}
