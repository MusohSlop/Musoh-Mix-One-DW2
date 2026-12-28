/* Real memory-card state machines, in-memory I/O. No disc or save directory. */
#include <assert.h>
#include <string.h>
#include "dw2_card.h"

MC2DATA Mc2Data;
MC_ICONSYS icon_sys;
static MUSOU_SAVE profile;
MUSOU_SAVE *musou_loadp = &profile;
char *filename = "profile", *file2name = "battle";
char *sysname = "icon.sys", *iconname_cr = "test.ico";
#if DW2_REGION >= DW2_REGION_US
unsigned int gstatus2[0x25830 / 4];
#endif

int Mc2ExtSysMakeOpen(int), MMcLoadGame2(int), MMcLoad2Game2(int);
int Mc2ExtSysMakeWrite(int), Mc2ExtGameMakeOpen(int), Mc2ExtGameMakeWrite(int);
int Mc2ExtGameMakeOpen2(int), Mc2ExtGameMakeWrite2(int);
int Mc2ExtGameMakeOpen2048(int), Mc2ExtGameMakeWrite2048(int);
int Mc2ExtGameMakeOpen2_2048(int), Mc2ExtGameMakeWrite2_2048(int);

static unsigned char output[MC2_WORK_BYTES];
static unsigned written, read_calls, write_calls;
static int syncing, readable, busy_polls, rejected_writes, failed_writes, short_write;
static int messages, last_message;

void MusouMCardKPuts(void)
{
    ++messages;
    last_message = Mc2Data.message2;
}

int sceMcOpen(int port, int slot, const char *name, int mode)
{
    assert(port == 0 && slot == 0 && mode == 0x202);
    assert(name == filename || name == file2name || name == sysname);
    written = 0;
    memset(output, 0xba, sizeof output);
    syncing = 7;
    return 0;
}
int sceMcSeek(int fd, int offset, int mode)
{
    assert(fd == 7 && mode == 0 && (unsigned)offset == written);
    syncing = offset;
    return 0;
}
int sceMcRead(int fd, void *buf, int size)
{
    ++read_calls;
    assert(fd == 7 && buf == Mc2Data.work && size > 0 && readable <= size);
    if (readable > 0) memcpy(buf, output, readable);
    syncing = readable;
    return 0;
}
int sceMcWrite(int fd, const void *buf, int size)
{
    ++write_calls;
    assert(fd == 7 && size > 0 && (unsigned)size <= sizeof output - written);
    assert(buf == (const void *)&icon_sys || buf == Mc2Data.work);
    if (rejected_writes) {
        --rejected_writes;
        return -1;
    }
    if (failed_writes) {
        --failed_writes;
        syncing = -5;
        return 0;
    }
    if (short_write) {
        short_write = 0;
        --size;
    }
    memcpy(output + written, buf, size);
    written += size;
    syncing = size;
    return 0;
}
int sceMcSync(int mode, int *cmd, int *result)
{
    if (mode == 1 && busy_polls) {
        --busy_polls;
        return 0;
    }
    *cmd = 0;
    *result = syncing;
    return 1;
}

static void run(int (*step)(int), int max_writes)
{
    Mc2Data.state = 0;
    for (int i = 0; i < max_writes && Mc2Data.state != 2; ++i) {
        assert(Mc2Data.state == 0 && step(0) == 0);
        assert(Mc2Data.state == 1 && step(1) == 0);
    }
    assert(Mc2Data.state == 2);
}

static void check_write(int (*open_step)(int), int (*write_step)(int), const void *image,
                        unsigned bytes, unsigned file_size, int blocks)
{
    run(open_step, 1);
    void *work = Mc2Data.work;
    run(write_step, blocks);
    assert(work && work == Mc2Data.work && written == file_size);
    assert(memcmp(image, output, bytes) == 0);
    for (unsigned i = bytes; i < written; ++i) assert(output[i] == 0);
}

static void check_icon(void)
{
    void *work = Mc2Data.work;
    memset(&icon_sys, 0xcd, sizeof icon_sys);
    run(Mc2ExtSysMakeOpen, 1);
    assert(Mc2Data.handle == 7);
    assert(memcmp(icon_sys.head, "PS2D", 4) == 0 && icon_sys.reserved == 0);
    assert(icon_sys.reserve == 0 && icon_sys.transparent == 0x70);
    assert(strcmp(icon_sys.view, iconname_cr) == 0);
    assert(strcmp(icon_sys.copy, iconname_cr) == 0);
    assert(strcmp(icon_sys.remove, iconname_cr) == 0);
    for (unsigned i = 0; i < sizeof icon_sys.tail; ++i) assert(icon_sys.tail[i] == 0);
    for (unsigned i = 964; i < sizeof icon_sys; ++i)
        assert(((unsigned char *)&icon_sys)[i] == 0xcd);
    run(Mc2ExtSysMakeWrite, 1);
    /* The very next operation on pickup frees this pointer. */
    assert(work == Mc2Data.work && written == 964);
    assert(memcmp(output, &icon_sys, 964) == 0 && output[964] == 0xba);
#if DW2_REGION >= DW2_REGION_US
    assert(Mc2Data.us_extra[1] == 2);
#endif
}

static void check_retries(int (*open_step)(int), int (*write_step)(int))
{
    run(open_step, 1);
    Mc2Data.state = 15;
    rejected_writes = 1;
    write_calls = 0;
    assert(write_step(0) == 0 && write_calls == 2 && Mc2Data.state == 16);
    busy_polls = 1;
    assert(write_step(1) == 0 && Mc2Data.state == 16 && Mc2Data.pending == 0);
    assert(write_step(1) == 0 && Mc2Data.pending == 1 && Mc2Data.retries == 0);

    run(open_step, 1);
    Mc2Data.state = 15;
    rejected_writes = 2;
    write_calls = 0;
    assert(write_step(0) == -1 && write_calls == 2 && Mc2Data.state == 17);
    assert(Mc2Data.result == -11 && written == 0);

    run(open_step, 1);
    Mc2Data.state = 15;
    failed_writes = 3;
    for (int i = 0; i < 3; ++i) {
        assert(Mc2Data.retries == i && Mc2Data.state == 15);
        assert(write_step(0) == 0 && Mc2Data.state == 16);
        assert(write_step(1) == 0);
    }
    assert(Mc2Data.state == 17 && Mc2Data.retries == 0 && Mc2Data.result == -5);
    assert(written == 0);

    run(open_step, 1);
    Mc2Data.state = 15;
    short_write = 1;
    assert(write_step(0) == 0 && Mc2Data.state == 16 && written > 0);
    assert(write_step(1) == 0 && Mc2Data.state == 17 && Mc2Data.result == -5);
}

/* Constant data makes the expected checksum independent of the game loop. */
static void make_image(void *image, unsigned bytes, unsigned payload, unsigned char fill)
{
    unsigned short sum = (unsigned short)(fill * 257u * (payload / 2));
    unsigned short inverse = (unsigned short)~sum;
    memset(image, fill, bytes);
    memcpy((unsigned char *)image + payload, &sum, sizeof sum);
    memcpy((unsigned char *)image + payload + 2, &inverse, sizeof inverse);
}

static int load(int (*dispatch)(int), int mode, int available)
{
    Mc2Data.state = 12;
    readable = available;
    messages = 0;
    read_calls = 0;
    for (int i = 0; i < 6 && Mc2Data.state != 14; ++i) assert(dispatch(mode) == 0);
    assert(Mc2Data.state == 14 && Mc2Data.retries == 0);
    int result = dispatch(mode);
    assert(read_calls == (available < 0 ? 3 : 1));
    assert(Mc2Data.state == (available < 0 && mode == 1 ? 14 : 15));
    return result;
}

static void check_load(int (*dispatch)(int), void *destination, unsigned bytes, unsigned payload)
{
    static unsigned char previous[MC2_WORK_BYTES];
    for (int mode = 0; mode <= 1; ++mode) {
        make_image(previous, bytes, payload, 0x23);
        memcpy(destination, previous, bytes);
        make_image(output, bytes, payload, 0x42);
        /* Even a short read into an otherwise valid work buffer must fail. */
        memcpy(Mc2Data.work, output, bytes);
        assert(load(dispatch, mode, bytes - 1) == -5);
        assert(messages == mode && (!mode || last_message == 25));
        assert(memcmp(destination, previous, bytes) == 0);
        assert(load(dispatch, mode, 0) == -5 && memcmp(destination, previous, bytes) == 0);
        output[0] ^= 1;
        assert(load(dispatch, mode, bytes) == -5 && memcmp(destination, previous, bytes) == 0);
        assert(messages == mode && (!mode || last_message == 25));
        output[0] ^= 1;
        output[payload + 2] ^= 1;
        assert(load(dispatch, mode, bytes) == -5 && memcmp(destination, previous, bytes) == 0);
        output[payload + 2] ^= 1;
        assert(load(dispatch, mode, -5) == -5 && memcmp(destination, previous, bytes) == 0);
        assert(messages == mode && (!mode || last_message == 10));
        assert(load(dispatch, mode, bytes) == (int)bytes && messages == 0);
        assert(memcmp(destination, output, bytes) == 0);
    }
}

int main(void)
{
    Mc2Data.type = 2;
    Mc2InitWorkBuffer();
    assert(Mc2Data.work);
    memset(Mc2Data.work, 0xcd, MC2_WORK_BYTES);
    check_icon();
    check_load(MMcLoadGame2, &profile, sizeof profile, 0x1f98);
    memset(&profile, 0xab, sizeof profile);
    check_write(Mc2ExtGameMakeOpen, Mc2ExtGameMakeWrite, &profile, sizeof profile, DW2_CARD_PRIMARY_BYTES, 1);
    check_retries(Mc2ExtGameMakeOpen, Mc2ExtGameMakeWrite);
#if DW2_REGION >= DW2_REGION_US
    check_load(MMcLoad2Game2, gstatus2, sizeof gstatus2, 0x25820);
    memset(&gstatus2, 0x6d, sizeof gstatus2);
    check_write(Mc2ExtGameMakeOpen2, Mc2ExtGameMakeWrite2, gstatus2, sizeof gstatus2, MC2_WORK_BYTES, 1);
    check_write(Mc2ExtGameMakeOpen2048, Mc2ExtGameMakeWrite2048, &profile, sizeof profile, 8192, 2);
    check_write(Mc2ExtGameMakeOpen2_2048, Mc2ExtGameMakeWrite2_2048, gstatus2, sizeof gstatus2, MC2_WORK_BYTES, 45);
    assert(Mc2Data.us_extra[0] == 45 && Mc2Data.us_extra[1] == 2 + 2 * (2 + 45));
    check_retries(Mc2ExtGameMakeOpen2048, Mc2ExtGameMakeWrite2048);
    assert(Mc2Data.us_extra[0] == 0);
#endif
    free(Mc2Data.work);
    return 0;
}
