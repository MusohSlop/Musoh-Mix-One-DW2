namespace FU{class CFile{char bytes[32];int count;public:virtual ~CFile();};}
extern FU::CFile g_fileLoading,g_fileMain;
extern "C" void _GLOBAL_$D$g_sprite(){g_fileMain.FU::CFile::~CFile();g_fileLoading.FU::CFile::~CFile();}
