/* TextureManager.cpp: CTextureManager::AddChunk */
class CTexture {
public:
    struct SRegEnv { char data[112]; };
    int m_a, m_b, m_c;
    int m_nFlags;                   /* 12: bit 0 = resident, no upload */
    SRegEnv m_env[2];               /* 16 */
    unsigned int *WriteFrameBuffer(unsigned int *pkt, int env, short start, short end, short chunk);
};

class CTextureManager {
public:
    CTexture *m_pTexture[0x2006];
    short m_nCurTexture;            /* 0x8018 */
    short m_nCurChunk;              /* 0x801a */
    short m_nEnv;                   /* 0x801c */
    short m_nBank;                  /* 0x801e */
    short m_aStart[2];              /* 0x8020 */
    short m_aEnd[2];                /* 0x8024 */
    unsigned int *AddChunk(unsigned int *pkt, int no, int chunk);
};

unsigned int *CTextureManager::AddChunk(unsigned int *pkt, int no, int chunk)
{
    if (m_nCurTexture != no || m_nCurChunk != chunk) {
        if (m_pTexture[no]->m_nFlags & 1) goto environment;
        {
            m_nBank ^= 1;
            pkt = m_pTexture[no]->WriteFrameBuffer(pkt, m_nEnv, m_aStart[m_nBank], m_aEnd[m_nBank], chunk);
        }
    environment:
        CTexture::SRegEnv *env = &m_pTexture[no]->m_env[m_nEnv];
        pkt[0] = 0x40000006;
        pkt[1] = (unsigned int)env;
        pkt += 2;
        *pkt++ = 0x13000000;
        *pkt++ = 0x50000006;
        m_nCurTexture = no;
        m_nCurChunk = chunk;
    }
    return pkt;
}
