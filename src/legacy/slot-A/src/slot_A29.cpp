#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CTexture {                /* PC: the header pointer, the GIF packets qword-aligned and their transfer pointers */
    void *dw2_header;
    unsigned char prefix[12];
    struct SRegEnv {
        char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
        unsigned char fields[0x60];
        void *dw2_p60[2];
        unsigned char dw2_tail[8];
        ~SRegEnv();
    } environments[2];
public:
    ~CTexture();
};
#else
class CTexture {
    unsigned char prefix[16];
    struct SRegEnv {
        unsigned char fields[112];
        ~SRegEnv();
    } environments[2];
public:
    ~CTexture();
};
#endif
CTexture::~CTexture() {}
