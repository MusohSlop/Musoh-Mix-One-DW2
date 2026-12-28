#ifndef DW2_DISPLAY_LAYOUT_H
#define DW2_DISPLAY_LAYOUT_H
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1

/* init_draw_model reserves a hierarchy larger than the visible skeleton.
   The skinning packet can also hold custom models. Its limit applies to
   the animated bones, never to the number of parent coordinates. */
enum {
    DW2_SLOT_COORDINATES = 66,
    DW2_SLOT_BONES = 43,
    DW2_SKIN_MAX_BONES = 64
};

/* Native gDData slots. The first six pointers belong to the caller's view.
   The common part begins at the screen vector (+0x30, or +0x50 on x86-64).
   Comments use the 32-bit offsets. A wider pointer changes both hand records
   and all four face motions, even for callers that only read the final flags. */
#define DW2_DISPLAY_ALIGN __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 4)))

/* Each hand has a trail, a range and a model. See 008_mdlview.h. */
typedef struct DW2_DISPLAY_ALIGN Dw2DisplaySide {
    unsigned char locus[0xeb0];
    void *range;
    void *model;
    int pad;
    int event;
} Dw2DisplaySide;

typedef struct Dw2DisplayGeometry {
    unsigned char screen_and_shadow[0x3b0 - 0x30];
    Dw2DisplaySide side[2];         /* +0x3b0 and +0x1270 */
} Dw2DisplayGeometry;

/* RunFaceMotion.c reads four tracks and a count. Natural pointer alignment
   supplies the extra space after count on x86-64. */
typedef struct Dw2DisplayFaceMotion {
    float frame, rate;
    int *data;
    int interpolated;
    int first, last;
    int pad18[2];
} Dw2DisplayFaceMotion;

typedef struct Dw2DisplayFaces {
    Dw2DisplayFaceMotion face[4];   /* +0x2140 */
    int count;                      /* +0x21c0 */
} Dw2DisplayFaces;

/* Views that read the fields after the face motions stop at this boundary. */
typedef struct Dw2DisplayMotionBlock {
    unsigned char pad2130[0x10];
    Dw2DisplayFaces faces;
} Dw2DisplayMotionBlock;

/* The remaining fields are named by set_disp_model.c. */
typedef struct Dw2DisplayState {
    Dw2DisplayMotionBlock motion;
    unsigned char pad21c4[0x0c];
    float root_height;
    short palette;
    unsigned short motion_flags;
    int custom;
    unsigned int flags;
} Dw2DisplayState;

typedef struct Dw2DisplayTail {
    Dw2DisplayGeometry geometry;
    Dw2DisplayState state;
} Dw2DisplayTail;

/* Compile-time layout checks for GNU C89 and C++98. The same storage is
   indexed by all the full-slot views, including the horse model array. */
#define DW2_DISPLAY_CHECK(name, condition) typedef char Dw2DisplayCheck_##name[(condition) ? 1 : -1]
#define DW2_DISPLAY_AT(type, field, off32, off64) \
    (__builtin_offsetof(type, field) == (__SIZEOF_POINTER__ == 8 ? (off64) : (off32)))
#define DW2_DISPLAY_STRIDE(name, type) \
    DW2_DISPLAY_CHECK(name##Stride, sizeof(type) == (__SIZEOF_POINTER__ == 8 ? 0x2250 : 0x21e0))

DW2_DISPLAY_CHECK(SideSize, sizeof(Dw2DisplaySide) == (__SIZEOF_POINTER__ == 8 ? 0xed0 : 0xec0));
DW2_DISPLAY_CHECK(SideRange, DW2_DISPLAY_AT(Dw2DisplaySide, range, 0xeb0, 0xeb0));
DW2_DISPLAY_CHECK(SideModel, DW2_DISPLAY_AT(Dw2DisplaySide, model, 0xeb4, 0xeb8));
DW2_DISPLAY_CHECK(FaceSize, sizeof(Dw2DisplayFaceMotion) == (__SIZEOF_POINTER__ == 8 ? 0x28 : 0x20));
DW2_DISPLAY_CHECK(FacePointer, DW2_DISPLAY_AT(Dw2DisplayFaceMotion, data, 8, 8));
DW2_DISPLAY_CHECK(FaceCount, DW2_DISPLAY_AT(Dw2DisplayFaces, count, 0x80, 0xa0));
DW2_DISPLAY_CHECK(FaceBoundary, sizeof(Dw2DisplayMotionBlock) == (__SIZEOF_POINTER__ == 8 ? 0xb8 : 0x94));
DW2_DISPLAY_CHECK(FirstSide, DW2_DISPLAY_AT(Dw2DisplayTail, geometry.side, 0x380, 0x380));
DW2_DISPLAY_CHECK(State, DW2_DISPLAY_AT(Dw2DisplayTail, state, 0x2100, 0x2120));
DW2_DISPLAY_CHECK(RootHeight, DW2_DISPLAY_AT(Dw2DisplayState, root_height, 0xa0, 0xc4));
DW2_DISPLAY_CHECK(Flags, DW2_DISPLAY_AT(Dw2DisplayState, flags, 0xac, 0xd0));
DW2_DISPLAY_CHECK(TailSize, sizeof(Dw2DisplayTail) == (__SIZEOF_POINTER__ == 8 ? 0x2200 : 0x21b0));

#endif
#endif
