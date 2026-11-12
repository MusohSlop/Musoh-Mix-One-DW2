class CTexture {
    unsigned char prefix[16];
    struct SRegEnv {
        unsigned char fields[112];
        ~SRegEnv();
    } environments[2];
public:
    ~CTexture();
};
CTexture::~CTexture() {}
