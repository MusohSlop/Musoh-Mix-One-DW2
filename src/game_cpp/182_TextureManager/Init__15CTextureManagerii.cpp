/* TextureManager.cpp: CTextureManager::Init (VRAM allocation ranges, in 256-byte blocks) */
class CTextureManager {
public:
    char m_pad0[0x801c];
    short m_nTexNum;                /* 0x801c */
    short m_nChunkNum;              /* 0x801e */
    short m_nTexStart;              /* 0x8020 */
    short m_nChunkStart;            /* 0x8022 */
    short m_nTexEnd;                /* 0x8024 */
    short m_nChunkEnd;              /* 0x8026 */
    virtual ~CTextureManager();
    virtual void Release();
    virtual void Clear();
    int Init(int start, int end);
};

int CTextureManager::Init(int start, int end)
{
    Clear();
    m_nTexNum = 1;
    m_nChunkNum = 1;
    m_nTexStart = start;
    m_nChunkStart = start + (end - (start + 8)) / 2;
    m_nTexEnd = end - 8;
    m_nChunkEnd = end - 4;
    return 1;
}
