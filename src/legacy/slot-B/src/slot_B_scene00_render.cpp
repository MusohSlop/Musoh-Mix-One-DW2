typedef unsigned U;
struct PacketBlock { U words[64]; };
extern PacketBlock g_displayList;
class CScene00 { public: U*RenderScene(U*); };
U*CScene00::RenderScene(U*p){PacketBlock*cursor=(PacketBlock*)p;*cursor++=g_displayList;return (U*)cursor;}
