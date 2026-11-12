typedef struct MainPlayerStats {unsigned char unknown[0x3dd4];int attack,defense;unsigned char unknown1[0x5c];unsigned char character;unsigned char unknown_tail[0x67];} MainPlayerStats;
typedef struct GroupDefinition {unsigned char unknown[12];unsigned char attack,defense;unsigned char unknown_tail[18];} GroupDefinition;
typedef struct PlayerStats {unsigned char unknown[30];unsigned char attack,defense;unsigned char unknown_tail[0x14c0];} PlayerStats;
extern MainPlayerStats maindata;
extern GroupDefinition group_def_data[];
extern PlayerStats *unit_group;
void change_player_attack(int amount){maindata.attack+=amount;if(maindata.attack>255)maindata.attack=255;{GroupDefinition *base=group_def_data;GroupDefinition *group=base+maindata.character;PlayerStats *player=&unit_group[144];group->attack=player->attack=maindata.attack;}}
void change_player_deffend(int amount){maindata.defense+=amount;if(maindata.defense>255)maindata.defense=255;{GroupDefinition *base=group_def_data;GroupDefinition *group=base+maindata.character;PlayerStats *player=&unit_group[144];group->defense=player->defense=maindata.defense;}}
