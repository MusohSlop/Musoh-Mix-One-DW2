inline void* operator new(unsigned,void*p){return p;}
struct MotionHeader{char pad[28];int frames;};
class CMotionData{public:MotionHeader*header;};
struct MotionState{CMotionData*data;int current,end,blend;MotionState(CMotionData*m){data=m;int frames=m->header->frames;blend=0;current=0;end=frames-1;}};
class CHumanObj{char prefix[320];MotionState motion;public:void SetMotion2(CMotionData*);};
void CHumanObj::SetMotion2(CMotionData*m){motion.data=m;if(m)new(&motion)MotionState(m);}
