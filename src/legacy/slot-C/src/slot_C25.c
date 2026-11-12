typedef struct { unsigned char prefix[10], units[2], tail[4]; } MapInfo;
extern MapInfo map_info[256];
extern void set_and_change_unit_cnt(int,int);
extern void dead_check(void*,int);
void scenario_kill_group_one(unsigned char *group)
{
    if (group[0x35]==0x91) {
        set_and_change_unit_cnt(group[0x30],group[0x26]);
        map_info[group[0x1e]*16+group[0x1f]].units[group[0x30]]-=group[0x26];
        group[0x26]=0;
        *(short *)(group+0x2a)=0;
        *(short *)(group+0x2e)=0;
        *(short *)(group+0x2c)=0;
        dead_check(group,0);
    } else group[0x31]=4;
}
