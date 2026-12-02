#include "frame_parity.h"
#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
/* US-only (SLUS_200.79 0x20e098): the Japanese build has no GameLoopSave. Called at the top of each GameLoop frame;
   while the continue (save) prompt runs it keeps the stage drawn and the pad/sound/mode bookkeeping going. */
#include "region.h"

#if DW2_REGION >= DW2_REGION_US
typedef unsigned int Quad __attribute__((mode(TI)));
extern unsigned int gGameMode, gGameModeSet, gGameModeClear;
extern int wait_vsync(void), now_continue_process(void), control_cont_proc(void);
extern void algo_disp_check(void), CheckDispUnit(void), calc_unit_matrix(void), GetViewPos(Quad *), draw_stage(Quad *),
    draw_farscene(void), DrawItem(void), disp_shadows(void), disp_unit(void), DrawArrow(void),
    draw_stage_transparent(void), draw_List_control(int), draw_minimap(void), DMES_MoveDrawFont(void),
    MKNJ_DrawName(void), EINF_DrawBan(void), IMES_DrawInfo(void), draw_mainsprt(void), KPutsVifTrans(void),
    msSePointEnv(void), kSndWrapFlush(int);

void GameLoopSave(void)
{
    Quad view;

    if (gGameMode & 8)
        return;
#if DW2_REGION < DW2_REGION_EU
    if (gGameMode & 0xf2)   /* Europe has no such check */
        return;
#endif
    if (!(gGameMode & 1))
        return;
    if (!now_continue_process())
        return;
    while (now_continue_process()) {
        algo_disp_check();
        CheckDispUnit();
        calc_unit_matrix();
        GetViewPos(&view);
        draw_stage(&view);
        draw_farscene();
        DrawItem();
        disp_shadows();
        disp_unit();
        DrawArrow();
        draw_stage_transparent();
        draw_List_control(DW2_FRAME_PARITY);
        if (!MOD_ON(NO_HUD))    /* NO HUD (GameLoop) */
            draw_minimap();
        DMES_MoveDrawFont();
        if (control_cont_proc())
            gGameMode &= ~1;
        MKNJ_DrawName();
        EINF_DrawBan();
        IMES_DrawInfo();
        if (!MOD_ON(NO_HUD))
            draw_mainsprt();
        KPutsVifTrans();
        msSePointEnv();
        kSndWrapFlush(0);
        gGameMode = (gGameMode | gGameModeSet) & ~gGameModeClear;
        gGameModeSet = 0;
        gGameModeClear = 0;
        wait_vsync();
    }
}
#endif
