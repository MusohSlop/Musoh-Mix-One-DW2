#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" {void*memset(void*,int,__SIZE_TYPE__);float sqrtf(float);}
#else
extern "C" {void*memset(void*,int,unsigned);float sqrtf(float);}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the array's 4096 pointers are 32768 bytes; all of them cleared, as on the PS2 */
struct Array{void*items[4096];int count;void*pad[2];Array(){memset(items,0,sizeof items);count=0;}};
#else
struct Array{void*items[4096];int count;void*pad[2];Array(){memset(items,0,16384);count=0;}};
#endif
#else
struct Array{void*items[4096];int count,pad[2];Array(){memset(items,0,16384);count=0;}};
#endif
extern Array _10CBaseScene$m_leaderArray,_10CBaseScene$m_horseArray,_10CBaseScene$m_soldierArray,_10CBaseScene$m_clothDataArray,_10CBaseScene$m_clothArray,_10CBaseScene$m_stageArray;
extern float ALPHA_RSQRT3;
inline void*operator new(unsigned,void*p){return p;}
extern "C" void _GLOBAL_$I$_10CBaseScene$m_leaderArray(){new(&_10CBaseScene$m_leaderArray)Array;new(&_10CBaseScene$m_horseArray)Array;new(&_10CBaseScene$m_soldierArray)Array;new(&_10CBaseScene$m_clothDataArray)Array;new(&_10CBaseScene$m_clothArray)Array;new(&_10CBaseScene$m_stageArray)Array;ALPHA_RSQRT3=255.0f/sqrtf(3.0f);}
