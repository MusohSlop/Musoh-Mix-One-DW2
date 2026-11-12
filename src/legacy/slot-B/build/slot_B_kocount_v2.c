typedef struct MainKoCount {unsigned char unknown[0x3d80];int history[19];int total,count;unsigned char unknown1[0x28];int modulo_ten;unsigned char unknown_tail[0xa0];} MainKoCount;
typedef struct UnitKo {unsigned char unknown[0x25];unsigned char id;} UnitKo;
extern MainKoCount maindata;
void pc_ko_inclease(void *unused,UnitKo *unit){if(unit->id<124){MainKoCount *p=&maindata;p->history[p->count]=unit->id;p->count++;}maindata.total++;maindata.modulo_ten++;if(maindata.modulo_ten>=10)maindata.modulo_ten-=10;}
