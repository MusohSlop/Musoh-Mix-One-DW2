typedef unsigned char u8;
struct MainData {u8 prefix[0x3e90];u8 model,stage;u8 padding[6];int motion;};
extern struct MainData maindata;
extern int gGameMode;
extern void load_briefing_stage(int),read_stage_model(int,int);
extern void read_stage_motion(int,int,int),load_stage_graph_data(int);
void ReadMainGameData(void)
{
    if(!(gGameMode&8))
        load_briefing_stage(maindata.stage);
    read_stage_model(maindata.model,maindata.stage);
    read_stage_motion(maindata.model,maindata.stage,maindata.motion);
    load_stage_graph_data(maindata.stage);
}
