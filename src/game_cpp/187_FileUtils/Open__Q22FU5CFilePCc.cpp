extern "C" {
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
typedef struct sceCdlFILE { unsigned int lsn, size; char name[16]; unsigned char date[8]; } sceCdlFILE;
int sceCdSearchFile(sceCdlFILE *file, const char *name);
}

namespace FU {
class CFile {
public:
    int Open(const char *name);
    sceCdlFILE m_file;
    int m_opened;
};
}

int FU::CFile::Open(const char *name)
{
    char path[96];

    if (m_opened)
        return 1;
    strcpy(path, "\\");
    strcat(path, name);
    strcat(path, ";1");
    for (;;) {
        if (sceCdSearchFile(&m_file, path)) {
            m_opened = 1;
            break;
        }
    }
    return 1;
}
