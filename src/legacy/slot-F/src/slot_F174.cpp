extern "C" {void*memset(void*,int,unsigned);float sqrtf(float);}
struct Array{void*items[4096];int count,pad[2];Array(){memset(items,0,16384);count=0;}};
extern Array _10CBaseScene$m_leaderArray,_10CBaseScene$m_horseArray,_10CBaseScene$m_soldierArray,_10CBaseScene$m_clothDataArray,_10CBaseScene$m_clothArray,_10CBaseScene$m_stageArray;
extern float ALPHA_RSQRT3;
inline void*operator new(unsigned,void*p){return p;}
extern "C" void _GLOBAL_$I$_10CBaseScene$m_leaderArray(){new(&_10CBaseScene$m_leaderArray)Array;new(&_10CBaseScene$m_horseArray)Array;new(&_10CBaseScene$m_soldierArray)Array;new(&_10CBaseScene$m_clothDataArray)Array;new(&_10CBaseScene$m_clothArray)Array;new(&_10CBaseScene$m_stageArray)Array;ALPHA_RSQRT3=255.0f/sqrtf(3.0f);}
