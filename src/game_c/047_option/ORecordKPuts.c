#define OC_REGION_ONLY
#include "047_option.h"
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
    unsigned char prefix[OC_OFS(0x38dcc)];
    int text[OC_TEXT_COUNT];
} OptionRecordText;

extern OptionRecordStatus gstatus;
extern OptionRecordText *ocp;
extern const char *chara_name[256];
extern const char *numalp[10];
extern char msg172[];
extern char name172[8];
#if DW2_REGION >= DW2_REGION_US
/* US: the records page is 10 rows x 4 columns (rank, name, two scores; the time records use three).
   Each call prints one cell into msg172 with its own column format and turns the format's spaces
   into '@'; the name column keeps its spaces. The handle goes to text[row * 4 + column]. */
static const char *fmt172[6][4] = {
 {"\033FB%s", "\033FA%-15s", "\033FF%6d", "%5d"},
 {"\033FB%s", "\033FC%-15s", "\033FF%6d", "%5d"},
 {"\033FB%s", "\033FA%-15s", "\033FF%5d", "%6d"},
 {"\033FB%s", "\033FC%-15s", "\033FF%5d", "%6d"},
 {"\033FB%s", "\033FA%-15s", "\033FF%3d'%02d\"%02d", ""},
 {"\033FB%s", "\033FC%-15s", "\033FF%3d'%02d\"%02d", ""}
};
#else
/* Original Shift-JIS color controls and fixed-width rank formats. */
static const char *fmt172[6] = {
 "\033FB%s\201@\033FA%-3s\201@\033FF%6d\201@%5d",
 "\033FB%s\201@\033FC%-3s\201@\033FF%6d\201@%5d",
 "\033FB%s\201@\033FA%-3s\201@\033FF%5d\201@%6d",
 "\033FB%s\201@\033FC%-3s\201@\033FF%5d\201@%6d",
 "\033FB%s\201@\033FA%-3s\201@\033FF%3d\201f%02d\201h%02d",
 "\033FB%s\201@\033FC%-3s\201@\033FF%3d\201f%02d\201h%02d"
};
#endif
extern unsigned int strlen(const char *text);
extern char *strcpy(char *destination, const char *source);
extern void KPrintf(unsigned char *output, const signed char *format, ...);
extern int KPuts(char *text);
extern void KPutsPlMozaikuOnOff(unsigned int index, int enabled);

#if DW2_REGION >= DW2_REGION_US
#define RecordFormat(column) ((const signed char *)fmt172[kind * 2 + (index & 1)][column])
#define RecordEntry(category) gstatus.entries[kind][gstatus.record[category]][index]
#define RecordSpaces() for (p = msg172; *p; p++) if (*p == ' ') *p = '@'
#define RecordPut() { \
    handle = KPuts(msg172); \
    ocp->text[index * 4 + column] = handle; \
    KPutsPlMozaikuOnOff(handle, 1); \
}

#define DisplayRecord(category) { \
    switch (column) { \
    case 0: \
        KPrintf((unsigned char *)msg172, RecordFormat(column), numalp[index]); \
        RecordSpaces(); \
        break; \
    case 1: \
        KPrintf((unsigned char *)msg172, RecordFormat(column), \
                chara_name[RecordEntry(category).character]); \
        break; \
    case 2: \
        KPrintf((unsigned char *)msg172, RecordFormat(column), RecordEntry(category).value1); \
        RecordSpaces(); \
        break; \
    case 3: \
        KPrintf((unsigned char *)msg172, RecordFormat(column), RecordEntry(category).value2); \
        RecordSpaces(); \
        break; \
    } \
    RecordPut(); \
}

#define DisplayTime(category) { \
    switch (column) { \
    case 0: \
        KPrintf((unsigned char *)msg172, RecordFormat(column), numalp[index]); \
        RecordSpaces(); \
        break; \
    case 1: \
        KPrintf((unsigned char *)msg172, RecordFormat(column), \
                chara_name[RecordEntry(category).character]); \
        break; \
    case 2: \
        KPrintf((unsigned char *)msg172, RecordFormat(column), RecordEntry(category).value1, \
                RecordEntry(category).value2, RecordEntry(category).value3); \
        RecordSpaces(); \
        break; \
    } \
    RecordPut(); \
}

void ORecordKPuts(unsigned int kind, int index, unsigned int column)
{
    char *p;
    int handle;

    switch (kind) {
    case 0:
        DisplayRecord(0);
        break;
    case 1:
        DisplayRecord(1);
        break;
    case 2:
        if (column < 3)
            DisplayTime(2);
        break;
    }
}
#else
#define RecordMetric(field, offset) \
    (*(const int *)(((const unsigned char *)&gstatus.entries + \
                    (unsigned int)&((OptionRecord *)0)->field) + (offset)))

#define PrintRecord_0(output, format, rank, name, offset) \
    KPrintf((unsigned char *)(output), (const signed char *)(format), \
            (unsigned char *)(rank), (unsigned char *)(name), RecordMetric(value1, offset), \
            RecordMetric(value2, offset))
#define PrintRecord_1(output, format, rank, name, offset) \
    KPrintf((unsigned char *)(output), (const signed char *)(format), \
            (unsigned char *)(rank), (unsigned char *)(name), RecordMetric(value1, offset), \
            RecordMetric(value2, offset), RecordMetric(value3, offset))

#define DisplayRecord(category, has_time) { \
    char *output = msg172, *name = name172; \
    const char *source = chara_name[gstatus.entries[kind][gstatus.record[category]][index].character]; \
    const char **format = &fmt172[kind * 2 + (index & 1)]; \
    const char **rank = &numalp[index]; \
    unsigned int record_offset; \
    int handle; \
    if (strlen(source) < 5) { \
        name172[0] = source[0]; \
        name172[1] = source[1]; \
        name[2] = 0x81; \
        name[3] = 0x40; \
        name172[4] = source[2]; \
        name172[5] = source[3]; \
        name172[6] = 0; \
    } else { \
        strcpy(name, source); \
    } \
    record_offset = index * sizeof(OptionRecord) + \
        gstatus.record[category] * sizeof(gstatus.entries[0][0]) + \
        kind * sizeof(gstatus.entries[0]); \
    PrintRecord_##has_time(output, *format, *rank, name172, record_offset); \
    handle = KPuts(msg172); \
    ocp->text[index] = handle; \
    KPutsPlMozaikuOnOff(handle, 1); \
}

void ORecordKPuts(unsigned int kind, int index)
{
    switch (kind) {
    case 0:
        DisplayRecord(0, 0);
        break;
    case 1:
        DisplayRecord(1, 0);
        break;
    case 2:
        DisplayRecord(2, 1);
        break;
    }
}
#endif
