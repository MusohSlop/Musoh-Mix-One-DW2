#ifndef DW2_079_CRYSTAL_H
#define DW2_079_CRYSTAL_H
/* Shared declarations for /home/asuzuki/act3/sc/crystal.c (TU 079). Names are reconstructions;
   sizes and offsets are evidenced by the original code. */

typedef unsigned long long CrystalTexture;
typedef struct { float v[4]; } __attribute__((aligned(16))) CrystalVector;
typedef struct { int active; char data[60]; } CrystalManager;            /* 0x40 */
typedef struct { char prefix[48]; CrystalTexture primitive; char tail[152]; } CrystalSprite; /* 0xd0 */
typedef struct { char vif[16]; CrystalSprite sprites[2]; } CrystalPacket; /* 0x1b0 */

extern void *CrystalWorkBufferAddr;
extern CrystalVector CrystalEyeDir, CrystalReflectDir;
extern CrystalManager CrystalManage[3];
extern CrystalPacket CrystalCubePkt[2][3][6], CrystalPlatePkt[2][3];
extern CrystalTexture TitleModeTex0, TitleBaseTex0;

extern void CRYSTAL_CalcNormals(void);
extern void setup_View(void);
extern void SetCameraPos(CrystalVector *);
extern void SetCameraInt(CrystalVector *);
extern void SetCameraVsAng(float);
extern void SetView(void);
extern void sceVu0Normalize(CrystalVector *, const CrystalVector *);
extern void GSPRM_InitVif1Code(CrystalPacket *, int);
extern void GSPRM_InitSprtPacket(CrystalSprite *, CrystalTexture, int, int);

#endif
