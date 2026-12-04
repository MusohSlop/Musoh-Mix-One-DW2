#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Horse {unsigned char unknown[__SIZEOF_POINTER__ == 8 ? 0x230 : 0x1f0];unsigned char *rider;int active;} Horse;   /* PC (64-bit): 034_horse.h HorseInfo */
#else
typedef struct Horse {unsigned char unknown[0x1f0];unsigned char *rider;int active;} Horse;
#endif
extern void GetOffHorse(void *);
void KillHorse(Horse *horse){if(horse){if(horse->rider)GetOffHorse(horse->rider+0x50);horse->active=0;}}
