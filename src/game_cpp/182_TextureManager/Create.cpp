typedef unsigned long long Q;
struct THeader {
    short nmip, cluts, psm, cpsm, width, height;
    char pad0c[0x30 - 0x0c];
    union {
        struct { Q miptbp1, pad38, miptbp2; } r;
        struct { short tbp[6]; char pad[4]; short bw[6]; } s;
    } u;
    char pad48[0x50 - 0x48];
    int images[1];
};
struct TTransfer {
    Q tag, ad, bitblt, bitblt_id, trxpos, trxpos_id, trxreg, trxreg_id, trxdir, trxdir_id;
    TTransfer() {
        tag = 0x1000000000008004ULL; ad = 0xe;
        bitblt = 0; bitblt_id = 0x50; trxpos = 0; trxpos_id = 0x51;
        trxreg = 0; trxreg_id = 0x52; trxdir = 0; trxdir_id = 0x53;
    }
};
struct TRegEnv {
    Q tag, ad, flush, flush_id;
    Q r[8];
    TTransfer *transfer, *clut;
    char tail[8];
};
struct TTexture {
    THeader *header;
    char pad[12];
    TRegEnv env[2];
};
extern "C" Q *GetTexInfo__8CTexture(TTexture *);

static inline void set_transfer(TTransfer *t, int w, int h, int psm)
{
    t->trxreg = (Q)w | (Q)h << 32;
    t->bitblt &= ~(0x3fffULL << 32);
    t->bitblt = (t->bitblt & ~(0x3fULL << 48)) | ((Q)((w < 65 ? 2 : w / 64) & 0x3f) << 48);
    t->bitblt = (t->bitblt & ~(0x3fULL << 56)) | ((Q)(psm & 0x3f) << 56);
}

extern "C" int Create__8CTexturePUI80b(TTexture *s, THeader *data, int relocate)
{
    int i, k;

    s->header = data;
    if (relocate) {
        for (i = 0; i < (short)(data->nmip + 1) + data->cluts; i++)
            s->header->images[i] = (int)data + s->header->images[i] * 16;
    }
    for (i = 0; i < 2; i++) {
        TRegEnv *env = &s->env[i];
        Q *info;
        Q tex1;
        TTransfer *t;
        int ok;

        env->tag = 0x1000000000008005ULL;
        env->ad = 0xe;
        env->flush = 1;
        env->flush_id = 0x3f;
        info = GetTexInfo__8CTexture(s);
        env->r[0] = info[0];
        env->r[1] = info[1];
        tex1 = info[2];
        env->r[2] = tex1;
        env->r[3] = info[3];
        env->r[4] = info[4];
        env->r[5] = info[5];
        env->r[6] = info[6];
        env->r[3] = 6;
        env->r[7] = info[7];
        env->r[1] = 0x14;
        if (((tex1 >> 14) & 0x3f) < 2)
            env->r[2] = (tex1 & 0xfff03fff) | 0x8000;
        t = new TTransfer[(unsigned short)s->header->nmip + 1];
        env->transfer = t;
        ok = 0;
        if (t) {
            for (k = 0; k < (short)((unsigned short)s->header->nmip + 1); k++)
                set_transfer(&env->transfer[k], s->header->width, s->header->height, s->header->psm);
            if (s->header->cluts) {
                t = new TTransfer[s->header->cluts];
                env->clut = t;
                if (t) {
                    for (k = 0; k < s->header->cluts; k++) {
                        THeader *h = s->header;
                        TTransfer *c;
                        if (h->psm == 0x13) {
                            c = &env->clut[k];
                            c->trxreg = 16ULL | 16ULL << 32;
                        } else if (h->psm == 0x14) {
                            c = &env->clut[k];
                            c->trxreg = 8ULL | 2ULL << 32;
                        } else {
                            continue;
                        }
                        c->bitblt = (((c->bitblt & ~(0x3fffULL << 32)) & ~(0x3fULL << 48)) | (2ULL << 48)) & ~(0x3fULL << 56) | (Q)(h->cpsm & 0x3f) << 56;
                    }
                    ok = 1;
                }
            } else {
                ok = 1;
            }
        }
        if (!ok)
            return 0;
    }
    {
        THeader *h = s->header;
        Q t1 = h->u.r.miptbp1, t2 = h->u.r.miptbp2;
        h->u.s.tbp[0] = t1 & 0x3fff;
        s->header->u.s.bw[0] = (t1 >> 14) & 0x3f;
        s->header->u.s.tbp[1] = (t1 >> 20) & 0x3fff;
        s->header->u.s.bw[1] = (t1 >> 34) & 0x3f;
        s->header->u.s.tbp[2] = (t1 >> 40) & 0x3fff;
        s->header->u.s.bw[2] = (t1 >> 54) & 0x3f;
        s->header->u.s.tbp[3] = t2 & 0x3fff;
        s->header->u.s.bw[3] = (t2 >> 14) & 0x3f;
        s->header->u.s.tbp[4] = (t2 >> 20) & 0x3fff;
        s->header->u.s.bw[4] = (t2 >> 34) & 0x3f;
        s->header->u.s.tbp[5] = (t2 >> 40) & 0x3fff;
        s->header->u.s.bw[5] = (t2 >> 54) & 0x3f;
    }
    for (k = 0; k < 6; k++)
        if (s->header->u.s.bw[k] == 1)
            s->header->u.s.bw[k] = 2;
    for (i = 0; i < 2; i++)
        for (k = 0; k < s->header->nmip; k++)
            set_transfer(&s->env[i].transfer[k + 1], (short)s->header->width >> (k + 1),
                         (short)s->header->height >> (k + 1), s->header->psm);
    return 1;
}
