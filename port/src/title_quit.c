/* title_quit.c: QUIT on the title menu (PC build only).

   On the title's crystal menu (CAMPAIGN, FREE MODE, OPTIONS: src/game_c/081_title/TITLE_ModeManage.c) the back
   button, which does nothing there in the PS2 game, or SELECT asks whether to quit, in the game's own yes/no box
   (unit 051_inpyn, as the memory card's questions have it), NO chosen at first. YES darkens the screen and has the
   host end the program as when its window is closed (dw2_host.h DW2_OPT_QUIT); NO, the back button or SELECT goes
   on with the menu. The title is drawn as TITLE_VSync draws it, with the box over it.

   Without a host that can end the program (a run without a window) the button does nothing, as on the PS2; nor in a
   run that a pad script drives (DW2_PAD: there is no player to ask, and the scripts press the back button on this
   menu), unless DW2_TITLEQUIT=1 asks for it (the question's own tests). */
#include "region.h"
#include "frame_parity.h"
#include "dw2_host.h"

extern char *getenv(const char *);
extern int wait_vsync(void);
extern void kSndWrapFlush(int), msSeOnMenu(int, int);
extern void TITLE_BgDraw(void), TITLE_CrystalDraw(void), TITLE_StartDraw(void), TITLE_LoadDraw(void),
            TITLE_FadeDraw(void);
extern int TitleFadeColor, TitleFadeAlpha, TitleWorldTimer;
extern volatile unsigned long long pad_tr;
extern void KPutsClear(void), KPutsStandard(void), KPutsVifTrans(void);
extern void InpYnReset(void), InpYNVifTrans(int), InpYNClose(void);
extern int InpYN2Wait(const char *, int, int, int), InpYNRet(void);

/* the question, in each release's language and its font's characters (tools/pc_port/option_text.py says how each
   release writes text; the Japanese characters are all in the game's own texts), by include/region.h's numbers */
static const char *const quit_text[5] = {
    "\217\111\227\271\202\265\202\334\202\267\202\251\201\110",   /* "shuuryou shimasu ka?": quit? (one line of the box) */
    "Quit the game?",
    "Quit the game?",
    "Voulez-vous quitter le jeu ?",
    "M}chten Sie das Spiel beenden?",                           /* } is o-umlaut */
};

enum { QUIT_X = 196, QUIT_Y = 200, QUIT_YES = 1, QUIT_NO = 2, QUIT_FADE = 18 /* the box's fade, as
       MusouMCardGameStartKakunin waits for it */, QUIT_DARKEN = 17 };

/* the release that runs: the shared Windows game compiles the port once and learns it from the disc (cdvd.c) */
static int quit_region(void)
{
#ifdef DW2_UNIFIED
    extern int dw2_image_region;
    return dw2_image_region >= 0 && dw2_image_region < 5 ? dw2_image_region : DW2_REGION_US;
#else
    return DW2_REGION;
#endif
}

/* the buttons that open the question also answer NO (the box itself decides YES or NO with the decide button and
   lets the back button be, when it offers both): SELECT and the back button, Cross in Japan's release and Circle
   in the others (include/081_title.h TITLE_PAD_DECIDE) */
static unsigned int quit_back(void)
{
    return quit_region() == DW2_REGION_JP ? 0x4000 | 0x1 : 0x2000 | 0x1;
}

/* one frame of the title (TITLE_VSync without its secret-code check) with the box and its texts over it */
static void frame(void)
{
    int f = DW2_FRAME_PARITY;
    TITLE_BgDraw();
    TITLE_CrystalDraw();
    TITLE_StartDraw();
    TITLE_LoadDraw();
    InpYNVifTrans(f);
    KPutsVifTrans();
    TITLE_FadeDraw();
    kSndWrapFlush(0);
    wait_vsync();
    TitleWorldTimer = 0;            /* no attract show while the question is up */
}

int dw2_title_quit(void)
{
    int i, answer = 0;
    if (!dw2_host || dw2_host->version < 19 || !dw2_host->setting || !dw2_host->set_setting ||
        !dw2_host->setting(DW2_OPT_QUIT) || (getenv("DW2_PAD") && !getenv("DW2_TITLEQUIT")))
        return 0;
    msSeOnMenu(2, 112);
    KPutsClear();
    KPutsStandard();
    InpYnReset();
    InpYN2Wait(quit_text[quit_region()], QUIT_X, QUIT_Y, QUIT_NO);
    while (!answer) {
        frame();
        answer = InpYNRet();
        if (!answer && (pad_tr & quit_back())) {
            msSeOnMenu(4, 112);         /* (the box's own sound for NO) */
            answer = QUIT_NO;
        }
    }
    InpYNClose();                       /* (the box fades out) */
    if (answer == QUIT_YES) {
        for (i = 1; i <= QUIT_DARKEN; i++) {
            TitleFadeColor = 0;
            TitleFadeAlpha = i * 128 / QUIT_DARKEN;
            frame();
        }
        dw2_host->set_setting(DW2_OPT_QUIT, 1);
        for (;;)                    /* (the host ends the program from its own thread) */
            frame();
    }
    for (i = 0; i < QUIT_FADE; i++)
        frame();
    InpYnReset();
    KPutsClear();
    return 1;
}
