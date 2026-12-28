/* PC memory card helpers. Keep the on-disc records the original sizes.
   Host pointers, including Mc2Data.work, belong only to the running game. */
#ifndef DW2_CARD_H
#define DW2_CARD_H
#include "050_memcard.h"
#include "dw2_game_status.h"

/* The file sizes include padding. The checksums cover only the payload
   preceding the two checksum words in the in-memory images. */
#define DW2_CARD_ICON_SYS_BYTES 964
#define DW2_CARD_PROFILE_PAYLOAD 0x1f98
#define DW2_CARD_IO_ERROR (-5)
#define DW2_CARD_BAD_IMAGE_MESSAGE 25

extern void Mc2InitWorkBuffer(void);
#if DW2_REGION >= DW2_REGION_US
#define DW2_CARD_PRIMARY_BYTES 8192
#define DW2_CARD_BATTLE_PAYLOAD 0x25820
#define DW2_CARD_PAGE_BYTES 4096
extern unsigned int gstatus2[DW2_BATTLE_BYTES / sizeof(unsigned int)];
extern char *file2name;
extern void Mc2InitWorkBuffer2048(void);
extern int Mc2ExtGameLoadRead2(int step);
#else
#define DW2_CARD_PRIMARY_BYTES 0x6800
#endif

/* _data.c reserves exactly 964 bytes, even if the compiler rounds the
   struct up for alignment. The last byte on disk is the end of tail. */
_Static_assert(__builtin_offsetof(MC_ICONSYS, tail) + sizeof icon_sys.tail == DW2_CARD_ICON_SYS_BYTES,
               "icon.sys disk layout changed");
#if __SIZEOF_POINTER__ == 8
_Static_assert(__builtin_offsetof(MC2DATA, work) == 0xb0, "native work pointer moved");
#endif
#if DW2_REGION >= DW2_REGION_US
_Static_assert(__builtin_offsetof(MC2DATA, us_extra) == 0xa4, "card progress fields moved");
#endif

/* The profile and continue images occupy only part of their files. Both
   the full writer and the battle pickup's 4 KiB writer must zero-fill
   the remainder without reading into an adjacent global. */
static __inline__ void dw2_card_copy(void *dst, unsigned capacity, const void *image,
                                    unsigned bytes, unsigned offset)
{
    unsigned n = offset < bytes ? bytes - offset : 0;
    if (n > capacity) n = capacity;
    if (n) memcpy(dst, (const unsigned char *)image + offset, n);
    if (n < capacity) memset((unsigned char *)dst + n, 0, capacity - n);
}

/* Every operation occupies three states in the surrounding game menu.
   A request can fail to start twice, or be retried twice after sync. */
static __inline__ void dw2_card_begin(void)
{
    Mc2Data.pending = 0;
    Mc2Data.command = 0;
    Mc2Data.result = -10;
}

static __inline__ int dw2_card_submitted(int status)
{
    if (status) {
        Mc2Data.state += 2;
        Mc2Data.result = -11;
    } else {
        Mc2Data.state++;
    }
    return status;
}

static __inline__ int dw2_card_complete(void)
{
    if (SyncMemoryCard() != 1) return 0;
    if (PlainResult() < 0 && Mc2Data.retries < 2) {
        Mc2Data.retries++;
        Mc2Data.state--;
        return 0;
    }
    Mc2Data.retries = 0;
    return 1;
}

/* The battle pickup replaces the old work buffer with a pair of sectors.
   Ordinary saves use a full-sized work buffer and write in one request. */
static __inline__ int dw2_card_open_save(int step, const char *name, const void *image,
                                         unsigned bytes, unsigned capacity)
{
    if (step == 0) {
#if DW2_REGION >= DW2_REGION_US
        if (capacity == DW2_CARD_PAGE_BYTES) {
            Mc2InitWorkBuffer2048();
            Mc2Data.us_extra[0] = 0;
        } else
#endif
        {
            Mc2InitWorkBuffer();
        }
        if (!Mc2Data.work) return dw2_card_submitted(-11);
        dw2_card_copy(Mc2Data.work, capacity, image, bytes, 0);
    }
    return Mc2Open(step, name, 0x202);
}

static __inline__ int dw2_card_start_write(const void *data, unsigned bytes)
{
    int status;
    dw2_card_begin();
    status = sceMcWrite(Mc2Data.handle, data, bytes);
    if (status) status = sceMcWrite(Mc2Data.handle, data, bytes);
    return dw2_card_submitted(status);
}

/* The host reports the number of bytes written. Do not advance the
   progress display or issue another page after a partial or failed write. */
static __inline__ int dw2_card_written(unsigned expected)
{
    int count;
    if (!dw2_card_complete()) return 0;
    count = PlainResult();
    if (count == (int)expected) return 1;
    if (count >= 0) Mc2Data.result = DW2_CARD_IO_ERROR;
    Mc2Data.state++;
    return 0;
}

static __inline__ int dw2_card_write(int step, const void *data, unsigned bytes)
{
    if (step == 0) return dw2_card_start_write(data, bytes);
    if (step == 1 && dw2_card_written(bytes)) {
        Mc2Data.state++;
#if DW2_REGION >= DW2_REGION_US
        /* icon.sys starts the progress counter before any paged writes. */
        if (data == &icon_sys) Mc2Data.us_extra[1] = 2;
#endif
    }
    return 0;
}

#if DW2_REGION >= DW2_REGION_US
static __inline__ int dw2_card_write_page(int step, const void *image, unsigned bytes,
                                          unsigned file_bytes)
{
    unsigned offset = (unsigned)Mc2Data.us_extra[0] * DW2_CARD_PAGE_BYTES;
    unsigned remaining = offset < file_bytes ? file_bytes - offset : 0;
    unsigned page_bytes = remaining < DW2_CARD_PAGE_BYTES ? remaining : DW2_CARD_PAGE_BYTES;
    int status;
    if (step == 0) {
        dw2_card_begin();
        status = sceMcSeek(Mc2Data.handle, offset, 0);
        if (status) status = sceMcSeek(Mc2Data.handle, offset, 0);
        if (status) return dw2_card_submitted(status);
        sceMcSync(0, &Mc2Data.command, &Mc2Data.result);
        if (PlainResult() < 0) {
            Mc2Data.state += 2;
            return 1;
        }
        return dw2_card_start_write(Mc2Data.work, page_bytes);
    }
    if (step == 1 && dw2_card_written(page_bytes)) {
        Mc2Data.us_extra[0]++;
        Mc2Data.us_extra[1] += 2;
        offset += DW2_CARD_PAGE_BYTES;
        if (offset < file_bytes) {
            dw2_card_copy(Mc2Data.work, DW2_CARD_PAGE_BYTES, image, bytes, offset);
            Mc2Data.state--;
        } else {
            Mc2Data.state++;
        }
    }
    return 0;
}
#endif

static __inline__ int dw2_card_valid_checksum(const unsigned short *image, unsigned payload_bytes)
{
    unsigned words = payload_bytes / sizeof *image;
    unsigned short sum = 0, inverse;
    unsigned i;
    for (i = 0; i < words; ++i) sum += image[i];
    inverse = (unsigned short)~sum;
    return image[words] == sum && image[words + 1] == inverse;
}

/* Validate the incoming bytes, never a previous save still in the live
   destination. A short read can leave a perfectly valid old checksum in
   the work buffer, so the byte count has to agree as well. */
static __inline__ int dw2_card_read(int step, void *image, unsigned bytes, unsigned payload_bytes)
{
    int status;
    switch (step) {
    case 0:
        dw2_card_begin();
        status = sceMcRead(Mc2Data.handle, Mc2Data.work, bytes);
        if (status) status = sceMcRead(Mc2Data.handle, Mc2Data.work, bytes);
        return dw2_card_submitted(status);
    case 1:
        if (dw2_card_complete()) Mc2Data.state++;
        break;
    case 2:
        status = PlainResult();
        if (status < 0) break;
        if ((unsigned)status != bytes || !dw2_card_valid_checksum(Mc2Data.work, payload_bytes)) {
            Mc2Data.result = DW2_CARD_IO_ERROR;
            return DW2_CARD_IO_ERROR;
        }
        memcpy(image, Mc2Data.work, bytes);
        break;
    }
    return 0;
}

/* Startup loads silently. The interactive menu distinguishes corrupt
   records (message 25) from I/O failures handled by MMcOpenSub. */
static __inline__ int dw2_card_load(int mode, int (*read_step)(int))
{
    int step = Mc2Data.state % 3;
    int status = read_step(step);
    if (step != 2) return 0;
    if (mode == 0) {
        Mc2Data.state++;
    } else if (mode == 1) {
        if (status != DW2_CARD_IO_ERROR) return MMcOpenSub(2);
        Mc2Data.state++;
        Mc2Data.message2 = DW2_CARD_BAD_IMAGE_MESSAGE;
        MusouMCardKPuts();
    } else {
        return 0;
    }
    return PlainResult();
}

static __inline__ void dw2_card_defaults(void)
{
    int i;
    Mc2Data.state = 0;
    Mc2Data.add_directory = 0;
    for (i = 0; i < MC2_FILES; i++) {
        Mc2Data.first[i] = 0;
        Mc2Data.second[i] = 0;
    }
    Mc2Data.free_true = 0;
    Mc2Data.language = 0;
    Mc2Data.moji_size = MC2_MOJI_SIZE;
#if DW2_REGION >= DW2_REGION_US
    Mc2Data.moji_pitch = MC2_MOJI_PITCH;
#endif
    Mc2Data.win_x = MC2_WIN_X;
    Mc2Data.win_y = MC2_WIN_Y;
    Mc2Data.win_w = MC2_WIN_W;
    Mc2Data.win_h = MC2_WIN_H;
    Mc2Data.inputx = 196;
    Mc2Data.inputy = MC2_INPUT_Y;
}

static __inline__ void dw2_card_clear_text(void)
{
    if ((unsigned)Mc2Data.msg_text < MC2_TEXT_NONE) {
        KPutsFade(Mc2Data.msg_text, 1, 16);
        KPutsPlAnimeSet(Mc2Data.msg_text, 3, 16);
        Mc2Data.msg_prev = 26;
        Mc2Data.message = 0;
        Mc2Data.msg_text = MC2_TEXT_NONE;
    }
    if ((unsigned)Mc2Data.msg_text2 < MC2_TEXT_NONE) {
        KPutsFade(Mc2Data.msg_text2, 1, 16);
        KPutsPlAnimeSet(Mc2Data.msg_text2, 3, 16);
        Mc2Data.msg_prev2 = 26;
        Mc2Data.message2 = 26;
        Mc2Data.msg_text2 = MC2_TEXT_NONE;
    }
}
#endif
