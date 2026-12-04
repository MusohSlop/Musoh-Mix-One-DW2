#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct PlayerData {unsigned char unknown0[0x12];short arrows;unsigned char unknown1[12];void *field_20;void *motion;void *field_28;void *disp;} PlayerData;
#else
typedef struct PlayerData {unsigned char unknown0[0x12];short arrows;unsigned char unknown1[12];void *field_20;void *motion;unsigned int field_28;void *disp;} PlayerData;
#endif
extern PlayerData gPlayerData;
extern void *SetDispModel(void *);
void SetDispPlayer(void){gPlayerData.disp=SetDispModel(gPlayerData.field_20);}
int use_player_bow(void){int used;if(gPlayerData.arrows>0){gPlayerData.arrows--;used=1;}else used=0;return used;}
