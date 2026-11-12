typedef struct Horse {unsigned char unknown[0x1f0];unsigned char *rider;int active;} Horse;
extern void GetOffHorse(void *);
void KillHorse(Horse *horse){if(horse){if(horse->rider)GetOffHorse(horse->rider+0x50);horse->active=0;}}
