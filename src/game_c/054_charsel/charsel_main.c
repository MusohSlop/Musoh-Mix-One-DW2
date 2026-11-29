#include "platform.h"
#include "054_charsel.h"
typedef unsigned char u8;
typedef struct {u8 pad[16016];u8 leader,stage,pad2[2];int game_mode,side;u8 tail[4];} MainData;
extern MainData maindata;
extern u8 *csel_buff;
extern u8 g_csel_char_table[28][2];
extern int gGameMode;
extern void change_gulbufdata(int),KPutsStandard(void),init_stagesel(void),init_charsel(void);
extern void kSndWrapBGMplay(int,int),kSndWrapBGMvolume(int),kSndWrapBGMstop(void),kSndWrapFlush(int);
extern int NowBgmVolumGet(void),stagesel_main_loop(void),charsel_main_loop(void);
extern void g_kPutsLoopClear(void),clearList(void),g_exit_font_moji(void *,int),FreeSelectCharaModels(void),free(void *);
int charsel_main(void) {
    int result;
    change_gulbufdata(0);KPutsStandard();
    if(maindata.game_mode==CSEL_STAGE_FREE)init_stagesel();
    init_charsel();kSndWrapBGMplay(12,-1);kSndWrapBGMvolume(NowBgmVolumGet());
    do {
        result=0;
        if(maindata.game_mode==CSEL_STAGE_FREE)result=stagesel_main_loop();
#if DW2_PLATFORM == DW2_PLATFORM_PC
        /* (PC) cancelled (pad_stagesel, pad_charsel): out as START and SELECT leave, to the mode menu */
        {extern int dw2_pc_ssel_cancel;if(dw2_pc_ssel_cancel){dw2_pc_ssel_cancel=0;result=2;}}
        if(!result){result=charsel_main_loop();if(result==1&&maindata.game_mode!=CSEL_STAGE_FREE)result=2;}
#else
        if(!result)result=charsel_main_loop();
#endif
        if(maindata.game_mode==CSEL_STAGE_FREE && !result)maindata.side=*(int *)(csel_buff+CSEL_VEC_OFS+0x40);
    } while(result && result!=2);
    g_kPutsLoopClear();kSndWrapBGMstop();kSndWrapFlush(1);clearList();
    g_exit_font_moji(csel_buff+CSEL_PKT_OFS+0x1ac0,1);FreeSelectCharaModels();
    if(result!=2)maindata.leader=g_csel_char_table[*(int *)(csel_buff+CSEL_VEC_OFS+0x24)][0];
    free(csel_buff);csel_buff=0;gGameMode=0;
    if(maindata.game_mode==CSEL_STAGE_FREE) {
        g_exit_font_moji((u8 *)ssel_buff+SSEL_CURRENT_OFS-408,1);
        maindata.stage=((u8 *)ssel_buff)[SSEL_CURRENT_OFS];
        free(ssel_buff);ssel_buff=0;
    }
    change_gulbufdata(1);
    return result!=2;
}
