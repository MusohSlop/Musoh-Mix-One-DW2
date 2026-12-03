/* dw2_effect3d.h: CEffect3D's pointer members for the views that pad over them (native plan Step 9, 64-bit;
   docs/pc_port/native/lanes/native-m64-types.md). Included in PC branches only.

   CEffect3D is 0xd150 bytes on the PS2 (new CEffect3D in CBaseScene::Create) and 0xd4c0 on x86-64:

       PS2      x86-64
       0x0000   0x0000   CBaseObj (its vtable pointer at 0x5c / 0x60; 16-aligned as a whole, 0x70 on x86-64)
       0x0060   0x0070   particle records (16-aligned vectors), the smoke flag at 0x25fc, 400 smoke particles
       0x7100   0x7110   40 smoke objects: a model pointer, a type, four positions (16-aligned)  0x50 / 0x60 each
       0x7d90   0x8020   particle records
       0xc890   0xcb20   the next plane's index, 20 plane owners {type, CBaseModelObj *}            8 / 16 each
       0xc940   0xcc80   20 planes (16-aligned)
       0xcd00   0xd040   the sun, the lens flare's ten objects (pointers) at 0xcd38 / 0xd078, their flags
       0xcd90   0xd100   20 indelible marks (16-aligned)

   The views that know only part of it (AddPlanePacket, plane.h's CheckLenzFlareDisp family, slot_A261, slot_G02)
   name these pointers and alignments under the PC guard, so every view gives every member the same 64-bit
   offset; the 32-bit layout is the PS2's (the pointers are 4 bytes where the padding was, the markers 1-aligned). */
#ifndef DW2_EFFECT3D_H
#define DW2_EFFECT3D_H

#define DW2_E3D_A16(n) char dw2_a##n[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)))

/* 0x0000-0x7100: the base object (vtable pointer at 0x5c) and the particle and smoke records */
struct dw2_E3DHead { char pad[0x5c]; void *vptr; DW2_E3D_A16(60); char rest[0x7100 - 0x60]; };
/* 0x7100: a smoke object (slot_G02's SmokeObj) */
struct dw2_E3DSmokeObj { void *model; unsigned char type; char pad[11]; DW2_E3D_A16(10); float pos[4][4]; };
/* 0xc894: a plane's owner (AddPlanePacket's PlaneInfo) */
struct dw2_E3DPlaneInfo { unsigned char type; char pad[3]; void *owner; };
/* 0x0000-0xc890: everything before the planes */
struct dw2_E3DToPlanes {
    struct dw2_E3DHead head;
    struct dw2_E3DSmokeObj smokeObj[40];
    char rest[0xc890 - 0x7d80];
};
/* 0x0000-0xcd00: everything before the sun */
struct dw2_E3DToSun {
    struct dw2_E3DToPlanes toPlanes;
    int nextPlane;
    struct dw2_E3DPlaneInfo planeInfo[20];
    char pad[12];
    DW2_E3D_A16(c940);
    char planes[20][0x30];
};

#endif
