#pragma interface

/* Texture header fields through the two signed image sizes. */
struct TextureHeader {
    short additionalMipCount, paletteCount, psm, palettePsm;
    short width, height;
    signed int imageQwords : 16, paletteQwords : 16;
};

class CTexture {
public:
    TextureHeader *header;
    char pad[8];
    unsigned flags;
    void WriteFrameBufferImmediate(short, short, short);
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CTextureManager {         /* PC: the two pointer arrays with their counts and begin/end pointers */
public:
    CTexture *textures[0x1000];
    int dw2_textureCount; void *dw2_p4004[2];
    void *dw2_files[0x1000];
    int dw2_fileCount; void *dw2_p8010[2];
    short currentTexture, currentChunk;
    short environment, bank;
    short start[2], end[2];
    virtual ~CTextureManager();
    virtual int Init(int, int);
    virtual void Clear();
    void FixTexture(int);
};
#else
class CTextureManager {
public:
    CTexture *textures[0x2006];
    short currentTexture, currentChunk;
    short environment, bank;
    short start[2], end[2];
    virtual ~CTextureManager();
    virtual int Init(int, int);
    virtual void Clear();
    void FixTexture(int);
};
#endif

void CTextureManager::FixTexture(int index)
{
    CTexture *texture = textures[index];
    if (texture->flags & 1) return;
    texture->WriteFrameBufferImmediate(start[0], end[1], 0);

    // Convert the image size from 16-byte quadwords to 256-byte GS blocks.
    start[0] += (texture->header->imageQwords * 16) >> 8;
    if (texture->header->paletteCount) {
        end[0] -= texture->header->paletteQwords >> 4;
        end[1] -= texture->header->paletteQwords >> 4;
    }
    start[1] = start[0] + (end[0] - start[0]) / 2;
}
