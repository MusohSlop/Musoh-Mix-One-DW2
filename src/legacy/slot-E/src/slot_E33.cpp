typedef unsigned long long u64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CTexture {                /* PC: fields[0] is the header pointer; the GIF packets qword-aligned in 64-bit */
public:
    void *header;
    unsigned int field4, field8, flags;
    struct SRegEnv {
        char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
        u64 words[12];
        void *dw2_p60[2];       /* the transfer and palette transfer pointers */
        u64 dw2_tail;
        SRegEnv();
    } environments[2];
    CTexture() { header=0;field8=0;field4=0;flags=0; }
};
#else
class CTexture {
public:
    unsigned int fields[4];
    struct SRegEnv {
        u64 words[14];
        SRegEnv();
    } environments[2];
    CTexture() { fields[0]=0;fields[2]=0;fields[1]=0;fields[3]=0; }
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CM2TexManager {
    CTexture *textures[4096];
    int count;
    unsigned char padding[0]; void *dw2_p4004[4098]; unsigned char dw2_padding_800c[4]; void *dw2_p8010[2]; unsigned char dw2_padding_8018[16]; void *dw2_p8028;
    int reference;
public:
    int MakeRefTexture();
};
#else
class CM2TexManager {
    CTexture *textures[4096];
    int count;
    unsigned char padding[0x802c-0x4004];
    int reference;
public:
    int MakeRefTexture();
};
#endif
int CM2TexManager::MakeRefTexture() {
    CTexture *texture=new CTexture;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    texture->flags=1;
#else
    texture->fields[3]=1;
#endif
    int id;
    for(int i=0;i<2;++i) {
        CTexture::SRegEnv *env=&texture->environments[i];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* (PC: no GIF tag: the register block is read from its TEXFLUSH on, legacy slot_F57 RegEnvLate) */
#else
        env->words[0]=0x1000000000008005ULL;
        env->words[1]=14;
#endif
        env->words[2]=1;
        env->words[3]=63;
        env->words[7]=6;
        env->words[5]=20;
        env->words[6]=0x0000000228029a40ULL;
        env->words[4]=1;
        env->words[8]=0;
        env->words[9]=52;
        env->words[10]=0;
        env->words[11]=54;
    }
    id=count;
    textures[id]=texture;
    count=id+1;
    reference=id;
    return id;
}
