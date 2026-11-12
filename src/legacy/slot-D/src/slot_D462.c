struct Actuator462 {int active,phase,time,unknown,remaining;};
struct Pad462 {int unknown0,enabled,unknown8,unknown12;unsigned int count;char unknown20[16];struct Actuator462 actuators[2];};
extern struct Pad462 g_aPadInfo[2];
extern int g_ui32PadVTimer;
void SetActuator(unsigned int port,unsigned int actuator,int duration)
{
 if(port<2){struct Pad462*p=&g_aPadInfo[port];if(p->enabled&&actuator<p->count){struct Actuator462*a=&p->actuators[actuator];a->active=1;a->remaining=duration-1;a->time=g_ui32PadVTimer;a->phase=0;}}
}
