#include "007_gmain.h"

static int gBGM_Num[8][2] = {
    { 0, 0 }, { 1, 1 }, { 2, 2 }, { 3, 3 }, { 5, 4 }, { 6, 6 }, { 7, 8 }, { 10, 9 },
};

int GameMain(void)
{
    int ret;

    NowLoadingStartStage();
    if (gGameMode & 8) {
        ReadMainGameData();
        StartSectorReadList();
        if (!BlockSectorReadList()) {
            NowLoadingEnd();
            return 0;
        }
    }
    InitSound(maindata.stage, maindata.chara, maindata.stage + 2);
    LoadBankSet(maindata.stage + 2);
    init_stage_data();
    setup_sheet();
    init_effect_data(maindata.stage);
    InitArrow();
    init_horse();
    InitDispData(maindata.chara, maindata.stage, maindata.side);
    InitItem();
#if DW2_REGION >= DW2_REGION_US
    if (maindata.continued)
        load_comalgo();
    else
#endif
    init_comalgo();
    init_minimap();
    init_maindata();
    init_player(maindata.chara);
#if DW2_REGION >= DW2_REGION_US
    if (maindata.continued) {
        gPlayerData.w12 = maindata.w3e00;
        scenario_load_stage_status();
    }
#endif
    setup_View();
    {
        VuMatrix m;
        VuVector pos = { 0.0f, -200.0f, -1000.0f, 1.0f };
        PlayerUnit *unit;

        ee_unit_matrix(m);
        unit = gPlayerData.unit;
        ee_vu0_rot_matrix_y(m, m, unit->angle);
        sceVu0TransMatrix(m, m, unit->pos);
        sceVu0ApplyMatrix(pos, m, pos);
        SetCameraInt(gPlayerData.unit->pos);
        SetCameraPos(pos);
    }
    load_win_camdata();
    init_situation();
    g_ReadEventStageData(maindata.stage);
    NowLoadingEnd();
    SMES_InitMess();
    MKNJ_InitTex();
    MKNJ_InitName();
    EINF_InitBan();
    IMES_InitInfo();
    init_mainsprt();
    DMES_InitFont();
    kSndWrapBGMplay(gBGM_Num[maindata.stage][maindata.side], -1);
    SetPadCheckON();
    ret = GameLoop();
    kSndWrapBGMstop();
    msSeAllOff();
    StopAllActuator();
    end_mainsprt();
    MKNJ_EndTex();
    g_CloseEventStageData();
    end_situation();
    end_maindata();
    end_minimap();
    end_comalgo();
    end_effect_data();
    clear_win_camdata();
    release_chara_data();
    release_arrow();
    release_stage();
    release_stage_light();
    FreeAllObj();
    ReleaseItem();
    kSndWrapFlush(1);
    InitSound(0, 0, 0);
    LoadBankSet(0);
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
    FlushCache(0);
#endif
    return ret;
}
