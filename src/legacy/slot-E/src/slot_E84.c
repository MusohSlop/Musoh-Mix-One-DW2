typedef struct { unsigned short code;short value; } Event;
extern void g_InitStgEfctWind(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void start_fire_gobject(int);   /* as defined */
#define start_fire_gobject(a) (start_fire_gobject)((short)(a))   /* the caller passes a halfword */
#else
extern void start_fire_gobject(short);
#endif
extern void g_InitStgEfctFire(void);
extern void g_StopStgEfctWind(void);
void _SetCancelEventSpecial(Event *event) {
    short code=event->code-4;
    switch(code) {
    case 0:g_InitStgEfctWind();break;
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23: break;
    case 24:case 25:case 26:start_fire_gobject(event->value);g_InitStgEfctFire();break;
    case 27:g_StopStgEfctWind();break;
    }
}
