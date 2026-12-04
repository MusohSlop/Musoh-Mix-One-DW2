#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Actuator462 {int active,phase,time,unknown;__INTPTR_TYPE__ remaining;};   /* (remaining: the data pointer less one, 8 bytes on x86-64) */
#else
struct Actuator462 {int active,phase,time,unknown,remaining;};
#endif
struct Pad462 {int unknown0,enabled,unknown8,unknown12;unsigned int count;char unknown20[16];struct Actuator462 actuators[2];};
extern struct Pad462 g_aPadInfo[2];
extern int g_ui32PadVTimer;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): every caller passes a pointer here (the actuator data), which the PS2 took as the duration */
void SetActuator(unsigned int port,unsigned int actuator,__INTPTR_TYPE__ duration)
#else
void SetActuator(unsigned int port,unsigned int actuator,int duration)
#endif
{
 if(port<2){struct Pad462*p=&g_aPadInfo[port];if(p->enabled&&actuator<p->count){struct Actuator462*a=&p->actuators[actuator];a->active=1;a->remaining=duration-1;a->time=g_ui32PadVTimer;a->phase=0;}}
}
