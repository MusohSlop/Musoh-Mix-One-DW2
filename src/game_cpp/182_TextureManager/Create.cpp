/* TextureManager.cpp: CTexture::Create(u128 *, bool). Rewritten from the asm (wave 6, big3c). */
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

struct GsBitbltbuf {
    u64 SBP : 14, : 2, SBW : 6, : 2, SPSM : 6, : 2, DBP : 14, : 2, DBW : 6, : 2, DPSM : 6, : 2;
};
struct GsTex0 {
    u64 TBP0 : 14, TBW : 6, PSM : 6, TW : 4, TH : 4, TCC : 1, TFX : 2, CBP : 14, CPSM : 4, CSM : 1, CSA : 5, CLD : 3;
};

/* Image transfer packet: GIF tag + BITBLTBUF/TRXPOS/TRXREG/TRXDIR (80 bytes). */
struct SLoadPacket {
    u64 tag, regs;
    union { u64 d; GsBitbltbuf f; } bitbltbuf;
    u64 addr_bitbltbuf;
    u64 trxpos, addr_trxpos;
    u64 trxreg, addr_trxreg;
    u64 trxdir, addr_trxdir;
    SLoadPacket()
    {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* (PC: no GIF tag: the set-up is read from its BITBLTBUF on, WriteFrameBuffer.cpp dw2_xfer_late) */
#else
        tag = 0x1000000000008004ULL;
        regs = 14;
#endif
        bitbltbuf.d = 0;
        addr_bitbltbuf = 0x50;
        trxpos = 0;
        addr_trxpos = 0x51;
        trxreg = 0;
        addr_trxreg = 0x52;
        trxdir = 0;
        addr_trxdir = 0x53;
    }
};

union MiptbpWord {
    u64 data;
    struct {
        u64 tbp0 : 14, tbw0 : 6, tbp1 : 14, tbw1 : 6, tbp2 : 14, tbw2 : 6, : 4;
    } fields;
};

struct SMipLevels {
    union {
        struct { MiptbpWord mip1; u64 addr_mip1; MiptbpWord mip2; u64 addr_mip2; } packed;
        struct { short tbp[6]; short pad[2]; short tbw[6]; short tail[2]; } fields;
    };
};

/* Shared by the texture header at +0x10 and the register environment at +0x20. */
struct STexInfo {
    u64 tex1, addr_tex1;
    union { u64 d; GsTex0 f; } tex0;
    u64 addr_tex0;
    SMipLevels mip;
};

/* Per-buffer register environment (112 bytes). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
struct SRegEnv {
    char dw2_a0[0] __attribute__((aligned(16)));   /* PC (64-bit): qword-aligned, 128 bytes, as the other views of CTexture (WriteFrameBuffer.cpp) */
#else
struct SRegEnv {
#endif
    u64 tag, regs;
    u64 texflush, addr_texflush;
    STexInfo texture;
    SLoadPacket *mip;
    SLoadPacket *clut;
    char pad[8];
};

/* Each image slot contains a quadword offset until relocation. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): an image word of the header stays 4 bytes and keeps the file's quadword offset from the header
   (Create does not relocate it; the readers add the header) */
union SImageRef {
    int quadword_offset;
};
#else
union SImageRef {
    int quadword_offset;
    u128 *image;
};
#endif

struct THeader {
    short mipnum;              /* 0: mipmap levels - 1 */
    short clutnum;             /* 2 */
    short psm;                 /* 4 */
    short clutpsm;             /* 6 */
    short width;               /* 8 */
    short height;              /* 10 */
    char pad12[4];
    STexInfo texture;          /* 16 */
    SImageRef images[1];       /* 80 */
    short MipNum() { return mipnum + 1; }
};

struct TTexture {
    THeader *header;
    char pad4[12];
    SRegEnv env[2];
};

extern "C" STexInfo *GetTexInfo__8CTexture(TTexture *);

static __inline__ int TrxBufWidth(int w)
{
    return w < 65 ? 2 : w / 64;
}

static inline SLoadPacket *TransferAt(SLoadPacket *packets, unsigned index)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    __UINTPTR_TYPE__ address = index * sizeof(SLoadPacket) + reinterpret_cast<__UINTPTR_TYPE__>(packets);
#else
    unsigned address = index * sizeof(SLoadPacket) + reinterpret_cast<unsigned>(packets);
#endif
    return reinterpret_cast<SLoadPacket *>(address);
}

static __inline__ bool CreateEnv(TTexture *s, SRegEnv *env)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* (PC: no GIF tag: the register block is read from its TEXFLUSH on, legacy slot_F57 RegEnvLate) */
#else
    env->tag = 0x1000000000008005ULL;
    env->regs = 14;
#endif
    env->texflush = 1;
    env->addr_texflush = 0x3f;
    env->texture = *GetTexInfo__8CTexture(s);
    env->texture.addr_tex0 = 6;
    env->texture.addr_tex1 = 20;
    if (env->texture.tex0.f.TBW < 2)
        env->texture.tex0.f.TBW = 2;
    env->mip = new SLoadPacket[s->header->MipNum()];
    if (!env->mip)
        return false;
    for (int i = 0; i < s->header->MipNum(); i++) {
        SLoadPacket *p = TransferAt(env->mip, i);
        THeader *h = s->header;
        int w = h->width, ht = h->height, psm = h->psm;
        GsBitbltbuf *bb = &p->bitbltbuf.f;
        p->trxreg = (u64)w | ((u64)ht << 32);
        bb->DBP = 0;
        bb->DBW = TrxBufWidth(w);
        bb->DPSM = psm;
    }
    if (s->header->clutnum) {
        env->clut = new SLoadPacket[s->header->clutnum];
        if (!env->clut)
            return false;
        for (int i = 0; i < s->header->clutnum; i++) {
            /* FAKEMATCH: the empty loop's end note stops cse_around_loop before the header load, keeping the loop-top reload */
            do {} while (0);
            {
                THeader *h = s->header;
                if (h->psm == 19) {
                    SLoadPacket *p = TransferAt(env->clut, i);
                    int psm = h->clutpsm;
                    GsBitbltbuf *bb = &p->bitbltbuf.f;
                    p->trxreg = (u64)16 | ((u64)16 << 32);
                    bb->DBP = 0;
                    bb->DBW = TrxBufWidth(16);
                    bb->DPSM = psm;
                } else if (h->psm == 20) {
                    SLoadPacket *p = TransferAt(env->clut, i);
                    int psm = h->clutpsm;
                    GsBitbltbuf *bb = &p->bitbltbuf.f;
                    p->trxreg = (u64)8 | ((u64)2 << 32);
                    bb->DBP = 0;
                    bb->DBW = TrxBufWidth(8);
                    bb->DPSM = psm;
                }
            }
        }
    }
    return true;
}

extern "C" bool Create__8CTexturePUI80b(TTexture *s, u128 *data, bool relocate)
{
    int i, j;

    s->header = (THeader *)data;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    (void)relocate;
#else
    if (relocate) {
        for (int r = 0; r < s->header->MipNum() + s->header->clutnum; r++)
            s->header->images[r].image = data + s->header->images[r].quadword_offset;
    }
#endif
    for (j = 0; j < 2; j++) {
        if (!CreateEnv(s, &s->env[j]))
            return false;
    }
    {
        MiptbpWord m1 = s->header->texture.mip.packed.mip1;
        MiptbpWord m2 = s->header->texture.mip.packed.mip2;

        s->header->texture.mip.fields.tbp[0] = m1.fields.tbp0;
        s->header->texture.mip.fields.tbw[0] = m1.fields.tbw0;
        s->header->texture.mip.fields.tbp[1] = m1.fields.tbp1;
        s->header->texture.mip.fields.tbw[1] = m1.fields.tbw1;
        s->header->texture.mip.fields.tbp[2] = m1.fields.tbp2;
        s->header->texture.mip.fields.tbw[2] = m1.fields.tbw2;
        s->header->texture.mip.fields.tbp[3] = m2.fields.tbp0;
        s->header->texture.mip.fields.tbw[3] = m2.fields.tbw0;
        s->header->texture.mip.fields.tbp[4] = m2.fields.tbp1;
        s->header->texture.mip.fields.tbw[4] = m2.fields.tbw1;
        s->header->texture.mip.fields.tbp[5] = m2.fields.tbp2;
        s->header->texture.mip.fields.tbw[5] = m2.fields.tbw2;
    }
    for (i = 0; i < 6; i++) {
        if (s->header->texture.mip.fields.tbw[i] == 1)
            s->header->texture.mip.fields.tbw[i] = 2;
    }
    for (int k = 0; k < 2; k++) {
        int m = 0;
        if (s->header->mipnum > 0) {
            do {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                __UINTPTR_TYPE__ q = m * sizeof(SLoadPacket) + reinterpret_cast<__UINTPTR_TYPE__>(s->env[k].mip);
#else
                unsigned q = m * sizeof(SLoadPacket) + reinterpret_cast<unsigned>(s->env[k].mip);
#endif
                q += sizeof(SLoadPacket);
                SLoadPacket *p = reinterpret_cast<SLoadPacket *>(q);
                THeader *h = s->header;
                int w = h->width >> (m + 1), ht = h->height >> (m + 1), psm = h->psm;
                GsBitbltbuf *bb = &p->bitbltbuf.f;
                p->trxreg = (u64)w | ((u64)ht << 32);
                bb->DBP = 0;
                bb->DBW = TrxBufWidth(w);
                bb->DPSM = psm;
            } while (++m < s->header->mipnum);
        }
    }
    return true;
}
