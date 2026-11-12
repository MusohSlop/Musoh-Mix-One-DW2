struct CVector {float x,y,z,w;void Unit();CVector(){Unit();}};
extern CVector vOldLegPosition[2];
inline void*operator new[](unsigned int,void*p){return p;}
extern "C" void _GLOBAL_$I$S04_SOLDIER_NUM(){new(vOldLegPosition) CVector[2];}
