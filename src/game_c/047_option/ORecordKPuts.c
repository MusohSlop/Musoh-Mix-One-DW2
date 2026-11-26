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
    unsigned char prefix[0x38dcc];
    int text[OC_TEXT_COUNT];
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
