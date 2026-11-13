struct GifTag { unsigned int nloop; unsigned pad:15, prim:10, rest:7; };
struct PrimData { unsigned int *packet; unsigned int pad[3]; };
struct ModelHeader { char pad[40]; int primCount; };
class CModelData {
public:
    void SetUseFog(bool useFog);
    int GetPrimCount() const { return m_header->primCount; }
    ModelHeader *m_header;
    PrimData *m_prims;
    char m_pad[32];
    int m_useFog;
};

void CModelData::SetUseFog(bool useFog)
{
    m_useFog = useFog;
    if (useFog) {
        PrimData *prim = m_prims;
        for (int i = 0; i < GetPrimCount(); i++, prim++) {
            GifTag *tag = (GifTag *)(prim->packet + 1);
            tag->prim |= 0x20;
        }
    } else {
        PrimData *prim = m_prims;
        for (int i = 0; i < GetPrimCount(); i++, prim++) {
            GifTag *tag = (GifTag *)(prim->packet + 1);
            tag->prim &= ~0x20;
        }
    }
}
