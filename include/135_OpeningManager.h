#ifndef DW2_135_OPENINGMANAGER_H
#define DW2_135_OPENINGMANAGER_H
/* OpeningManager.cpp: the opening demo (scenes 00-10), its pad, display lists and VSync handler.
 *
 * File-local names live in an anonymous namespace.  g++ 2.9 names it after the first global
 * object defined in the file, g_pad (0x39d890), giving `_16_GLOBAL_$N$g_pad`; every unit of this
 * file therefore defines g_pad first, as the original file does, before opening the namespace. */

typedef unsigned int u_int;
typedef unsigned long u_long;
typedef int u_long128 __attribute__((mode(TI)));

typedef struct sceDmaChcr {
    u_int DIR : 1;
    u_int p0 : 1;
    u_int MOD : 2;
    u_int ASP : 2;
    u_int TTE : 1;
    u_int TIE : 1;
    u_int STR : 1;
    u_int p1 : 7;
    u_int TAG : 16;
} sceDmaChcr;

typedef struct sceDmaChan {
    sceDmaChcr chcr;
    volatile u_int pad0[3];
    volatile void *madr;
    volatile u_int pad1[3];
    volatile u_int qwc;
} sceDmaChan;

typedef struct sceGsDBuff {
    unsigned char data[0x230];
} sceGsDBuff;

class CKzPad {
public:
    struct SInfo {
        SInfo();
        u_int m_data[3];
    };
    unsigned char m_buffer[0x100];
    int m_n100;
    int m_n104;
    int m_nRepeat;              /* 0x108 */
    int m_n10c;
    int m_n110;
    int m_n114;
    int m_n118;
    SInfo m_info[2];            /* 0x11c */
    u_int m_tail[3];
};

extern "C" {
extern sceDmaChan *sceDmaGetChan(int id);
extern int sceGsSyncV(int mode);
extern int AddIntcHandler(int cause, int (*handler)(int), int next);
extern void *memalign(unsigned int align, unsigned int size);
}

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void g_InitPCRTC(void *db);  /* PC: a plain C name (src/game_cpp/164_effctlow, slot_F222) */
#else
extern void g_InitPCRTC(sceGsDBuff *db);
#endif
extern sceGsDBuff g_gsDBuff;
extern sceDmaChan *g_pDmaVif;

#endif
