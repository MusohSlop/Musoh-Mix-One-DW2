#ifndef DW2_045_MSND_H
#define DW2_045_MSND_H
/* Shared declarations for /home/asuzuki/act3/sc/msnd.c (TU 045). Names are reconstructions;
   offsets are evidenced by the original code. */

typedef unsigned char Byte;
typedef unsigned int U32;
typedef struct __attribute__((aligned(16))) { float x, y, z, w; } SndVector;
typedef struct { Byte volume, pan; } SoundParams;

extern float GsWVMATRIX[4][4];
extern Byte *seVol[9];
extern Byte portDef[9][3];
extern int g_fSeEnable;
extern U32 uSndBatchCnt;
extern U32 uSndBatchBuf[];

extern int msSeIdTable[3];

extern void kesSndHSynChNoteOff(int, int, int, unsigned char);
extern void kesSndHSynAllSoundOff(int, int);
extern void sceVu0ApplyMatrix(SndVector *, float (*)[4], const SndVector *);
extern U32 fptoui(float);
extern int kesSndProcessBatch(int, U32, void *);


static __inline__ void QueueSound(U32 word)
{
    if (uSndBatchCnt >= 127)
        kesSndProcessBatch(1, uSndBatchCnt, uSndBatchBuf);
    uSndBatchBuf[uSndBatchCnt++] = word;
}

#endif
