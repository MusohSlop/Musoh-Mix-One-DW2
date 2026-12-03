#ifndef DW2_055_WEAPON_H
#define DW2_055_WEAPON_H
/* Shared declarations for /home/asuzuki/act3/sc/weapon.c (TU 055). */

typedef unsigned long long u64;

#define WEAPON_MODEL_MAX 25

/* One weapon model slot (0x20 bytes). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the model's parts and face words are pointers (024_ddinit.h's Model: 0x30 bytes on x86-64) */
typedef struct WeaponModel {
    u64 tex0;           /* 0x00 */
    unsigned char *data;/* 0x08 */
    int unk0c;
    void *unk10;
    void *unk14;        /* 0x14 */
    int unk18, unk1c;
} WeaponModel;
#else
typedef struct WeaponModel {
    u64 tex0;           /* 0x00 */
    unsigned char *data;/* 0x08 */
    int unk0c;
    int unk10;
    int unk14;          /* 0x14 */
    int unk18, unk1c;
} WeaponModel;
#endif

/* Disc location of a resource: start sector and sector count. */
typedef struct SectorInfo {
    int sector;
    int count;
    int pad[2];
} SectorInfo;

typedef struct TimInfo {
    int sector;
    int count;
    int pad[2];
} TimInfo;

extern WeaponModel gModelWeapon[WEAPON_MODEL_MAX];
extern SectorInfo weapon_mdl_sec[WEAPON_MODEL_MAX];
extern TimInfo weapon_tim;
extern TimInfo locus_tim;
extern u64 gWeaponTex0;
extern u64 gLocusTex0;

extern u64 init_model_texture(TimInfo *, int, int);
extern u64 load_color(void *, int, u64);
extern void *sec_read(int, int);
extern void sec_read_buf(int, int, void *);
extern void *pMemAlign(int, int);
extern void init_model_data2(WeaponModel *);
extern void free(void *);
extern void InitWeaponTexture(void);

#endif
