extern void GDISP_InitMorale(void),GDISP_InitPlayer(void),GDISP_InitEnemy(void),KCNT_InitCount(void),KCNT_InitCombo(void),TDSP_InitNum(void);
extern void GDISP_MoveMorale(void),GDISP_MovePlayer(void),GDISP_MoveEnemy(void),KCNT_MoveCount(void),KCNT_MoveCombo(void),TDSP_MoveNum(void);
extern void GDISP_DrawMorale(void),GDISP_DrawPlayer(void),GDISP_DrawEnemy(void),KCNT_DrawCount(void),KCNT_DrawCombo(void),TDSP_DrawNum(void);
void init_mainsprt(void){GDISP_InitMorale();GDISP_InitPlayer();GDISP_InitEnemy();KCNT_InitCount();KCNT_InitCombo();TDSP_InitNum();}
void set_mainsprt(void){GDISP_MoveMorale();GDISP_MovePlayer();GDISP_MoveEnemy();KCNT_MoveCount();KCNT_MoveCombo();TDSP_MoveNum();}
void draw_mainsprt(void){GDISP_DrawMorale();GDISP_DrawPlayer();GDISP_DrawEnemy();KCNT_DrawCount();KCNT_DrawCombo();TDSP_DrawNum();}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): b is the flare's number, an int (slot_C201 passes 0-4; init_hex_poli takes it so) */
extern void init_hex_poli(void *,int,int);
void init_LensFlare_Hex(void *a,int b){init_hex_poli(a,b,0);init_hex_poli(a,b,1);}
#else
extern void init_hex_poli(void *,void *,int);
void init_LensFlare_Hex(void *a,void *b){init_hex_poli(a,b,0);init_hex_poli(a,b,1);}
#endif
