#pragma interface
namespace FU{class CFile{char bytes[32];int count;public:virtual ~CFile();void Close();};CFile::~CFile(){Close();}}
