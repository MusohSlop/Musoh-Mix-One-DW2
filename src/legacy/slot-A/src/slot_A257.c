struct EventData13 {
 unsigned char reserved0[0x6c8]; int field06c8;
 unsigned char reserved1[0x10]; int field06dc;
 unsigned char reserved2[0x14]; int field06f4;
 unsigned char reserved3[0xec]; int field07e4;
 unsigned char reserved4[8]; unsigned char field07f0[16];
};
extern struct EventData13 _sMotEveData;
struct FadeType { short id,flag; unsigned char reserved[28]; };


void g_EventSearchTypeFade(int id,struct FadeType *table){for(;;){if(id==table->id){_sMotEveData.field06dc=table->flag!=0;return;}++table;}}
