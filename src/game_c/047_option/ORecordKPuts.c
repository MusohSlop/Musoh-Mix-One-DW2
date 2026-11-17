typedef struct OptionRecord {
    int character, value1, value2, value3;
} OptionRecord;

typedef struct OptionRecordStatus {
    unsigned char prefix[0x80];
    unsigned int record[3];
    unsigned char gap[0x140 - 0x8c];
    OptionRecord entries[3][11][10];
    unsigned char rest[0x1fa0 - 0x15e0];
} OptionRecordStatus;

typedef struct OptionRecordText {
    unsigned char prefix[0x38dcc];
    int text[11];
} OptionRecordText;

extern OptionRecordStatus gstatus;
extern OptionRecordText *ocp;
extern const char *chara_name[256];
extern const char *numalp[10];
extern char msg172[];
extern char name172[8];
/* Original Shift-JIS color controls and fixed-width rank formats. */
static const char *fmt172[6] = {
 "\033FB%s\201@\033FA%-3s\201@\033FF%6d\201@%5d",
 "\033FB%s\201@\033FC%-3s\201@\033FF%6d\201@%5d",
 "\033FB%s\201@\033FA%-3s\201@\033FF%5d\201@%6d",
 "\033FB%s\201@\033FC%-3s\201@\033FF%5d\201@%6d",
 "\033FB%s\201@\033FA%-3s\201@\033FF%3d\201f%02d\201h%02d",
 "\033FB%s\201@\033FC%-3s\201@\033FF%3d\201f%02d\201h%02d"
};
extern unsigned int strlen(const char *text);
extern char *strcpy(char *destination, const char *source);
extern void KPrintf(unsigned char *output, const signed char *format, ...);
extern int KPuts(char *text);
extern void KPutsPlMozaikuOnOff(unsigned int index, int enabled);

static __inline__ const OptionRecord *GetRecord(unsigned int kind, int category, int index)
{
    return &gstatus.entries[kind][gstatus.record[category]][index];
}

#define PrintRecord(has_time, output, format, rank, name, entry) \
    PrintRecord_##has_time(output, format, rank, name, entry)
#define PrintRecord_0(output, format, rank, name, entry) \
    KPrintf((unsigned char *)(output), (const signed char *)(format), \
            (unsigned char *)(rank), (unsigned char *)(name), (entry)->value1, (entry)->value2)
#define PrintRecord_1(output, format, rank, name, entry) \
    KPrintf((unsigned char *)(output), (const signed char *)(format), \
            (unsigned char *)(rank), (unsigned char *)(name), (entry)->value1, \
            (entry)->value2, (entry)->value3)

#define DisplayRecord(category, name_kind, format_index, has_time) do { \
    const char *source = chara_name[GetRecord(name_kind, category, index)->character]; \
    const char **format = &fmt172[format_index]; \
    const char **rank = &numalp[index]; \
    char *output = msg172, *name = name172; \
    const OptionRecord *entry; \
    int handle; \
    if (strlen(source) < 5) { \
        name172[0] = source[0]; \
        name172[1] = source[1]; \
        name[3] = 0x40; \
        name[2] = 0x81; \
        name172[4] = source[2]; \
        name172[5] = source[3]; \
        name172[6] = 0; \
    } else { \
        strcpy(name, source); \
    } \
    entry = GetRecord(kind, category, index); \
    PrintRecord(has_time, output, *format, *rank, name, entry); \
    handle = KPuts(msg172); \
    ocp->text[index] = handle; \
    KPutsPlMozaikuOnOff(handle, 1); \
} while (0)

void ORecordKPuts(unsigned int kind, int index)
{
    switch (kind) {
    case 0:
        DisplayRecord(0, kind, kind * 2 + (index & 1), 0);
        return;
    case 1:
        DisplayRecord(1, 1, 2 + (index & 1), 0);
        return;
    case 2:
        DisplayRecord(2, 2, 4 + (index & 1), 1);
        return;
    }
}
