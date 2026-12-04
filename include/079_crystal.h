#include "frame_parity.h"
#ifndef DW2_079_CRYSTAL_H
#define DW2_079_CRYSTAL_H
/* Shared declarations for /home/asuzuki/act3/sc/crystal.c (TU 079). Names are reconstructions;
   sizes and offsets are evidenced by the original code. */

typedef unsigned long long CrystalTexture;
typedef struct { float v[4]; } __attribute__((aligned(16))) CrystalVector;
typedef struct { CrystalVector m[4]; } CrystalMatrix;
typedef struct {
    int active;                 /* 0x00 */
    int pad[3];
    CrystalVector position;     /* 0x10 */
    CrystalVector rotation;     /* 0x20 */
    char tail[16];
} CrystalManager;               /* 0x40 */
typedef struct { char prefix[48]; CrystalTexture primitive; char tail[152]; } CrystalSprite; /* 0xd0 */
typedef struct { char vif[16]; CrystalSprite sprites[2]; } CrystalPacket; /* 0x1b0 */

extern void *CrystalWorkBufferAddr;
extern CrystalVector CrystalEyeDir, CrystalReflectDir;
extern CrystalManager CrystalManage[3];
extern CrystalPacket CrystalCubePkt[2][3][6], CrystalPlatePkt[2][3];
extern CrystalTexture TitleModeTex0, TitleBaseTex0;
extern CrystalMatrix CrystalLocalRotMatrix, CrystalLocalScrMatrixNoRot, CrystalLocalScrMatrixReal;
extern CrystalMatrix GsWSMATRIX;
extern int CrystalSortTable[3][6];
extern int CrystalSortPlate[3];
extern int giDispFrame;
extern unsigned char gVif1Packet[];

/* scratchpad word holding the current double-buffer index */
#define CRYSTAL_ACTIVE_BUFFER (DW2_FRAME_PARITY)

extern void CRYSTAL_CalcNormals(void);
extern void setup_View(void);
extern void SetCameraPos(CrystalVector *);
extern void SetCameraInt(CrystalVector *);
extern void SetCameraVsAng(float);
extern void SetView(void);
extern void sceVu0Normalize(CrystalVector *, const CrystalVector *);
extern void GSPRM_InitVif1Code(CrystalPacket *, int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void GSPRM_InitSprtPacket(CrystalSprite *, CrystalTexture, void *, int);   /* PC (64-bit): the texture info, a pointer */
#else
extern void GSPRM_InitSprtPacket(CrystalSprite *, CrystalTexture, int, int);
#endif
extern void sceVu0TransMatrix(CrystalMatrix *, const CrystalMatrix *, const CrystalVector *);
extern void sceVu0MulMatrix(CrystalMatrix *, const CrystalMatrix *, const CrystalMatrix *);
extern void sceVif1PkRef(void *, void *, int, int, int, int);
void CRYSTAL_MakeCubePacket(int frame, int index);
void CRYSTAL_SetPlatePacket(int index);
void CRYSTAL_ZSort(int index);

#endif
