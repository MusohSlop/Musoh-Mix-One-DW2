#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the event robot is its list node and the battle unit at 0x10 (0x20 on x86-64), the unit's 0x88 a
   pointer to a unit's frame (its horse's): their pointers named, the unit's 0x90 16-aligned (unit_algo_one.c's Unit) */
struct Actor{char pre[0x20];void*dw2_p20[7];char dw2_pre3c[4];char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_pre40[4];float angle;};struct Sub{char pre[0x70];void*dw2_p70[6];struct Actor*actor;char gap[4];char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_gap90[4];float angle;};struct Entry{char pre[8];void*dw2_next,*dw2_prev;struct Sub object;};extern struct Entry*EvrobLiveID[];
#else
struct Actor{char pre[68];float angle;};struct Sub{char pre[136];struct Actor*actor;char gap[8];float angle;};struct Entry{char pre[16];struct Sub object;};extern struct Entry*EvrobLiveID[];
#endif
#define WRAP(x) ((x)>3.14159265f?(x)-6.2831853f:((x)<=-3.14159265f?(x)+6.2831853f:(x)))
static inline void wrap(float*p){if(*p>3.14159265f)*p-=6.2831853f;else if(*p<=-3.14159265f)*p+=6.2831853f;}
void g_EventRotateUnit(unsigned id,float angle){struct Entry*e=EvrobLiveID[id&65535];void*object=&e->object;struct Actor*a=e->object.actor;if(a){object=a;{float value=((struct Actor*)object)->angle;value+=angle;angle=value;((struct Actor*)object)->angle=angle;}wrap(&angle);((struct Actor*)object)->angle=angle;}else{angle=((struct Sub*)object)->angle+angle;((struct Sub*)object)->angle=angle;wrap(&angle);((struct Sub*)object)->angle=angle;}}
