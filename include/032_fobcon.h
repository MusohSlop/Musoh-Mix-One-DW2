#ifndef DW2_032_FOBCON_H
#define DW2_032_FOBCON_H
/* fobcon.c: field object / line / unit-line file loading. */
typedef unsigned int U32;
typedef unsigned short U16;
typedef unsigned int U128 __attribute__((mode(TI)));

typedef union FVector {
    float f[4];
    U128 quad;
} FVector;

/* ---- field objects (SetFobject) ---- */
typedef struct VertexHeader {
    struct VertexHeader *previous, *next;
    FVector *vertices;
    U16 id, count;
} VertexHeader;

typedef struct Polygon {
    float plane[4];
    U32 attributes;
    U16 vertex[4];
    U32 reserved;
} Polygon;

typedef struct PolyBlock {
    struct PolyBlock *previous, *next;
    Polygon *polygons;
    U16 id, count;
} PolyBlock;

typedef struct FobjHeader {
    struct FobjHeader *previous, *next;
    int id, block_count;
    FVector minimum, maximum;
    PolyBlock *blocks;
    int flags, reserved[2];
} FobjHeader;

extern unsigned char *pFobjHeap;
extern VertexHeader *NewVertexHeader(int column, int row, int id);
extern FobjHeader *NewFobjHeader(int column, int row, int id);
extern PolyBlock *NewPolyBlock(PolyBlock *previous);
extern void SetMinMax(float *point, float *minimum, float *maximum);

/* ---- lines (SetLine) ---- */
typedef struct LineSeg {
    FVector start;      /* 0x00 */
    FVector end;        /* 0x10 */
    FVector normal;     /* 0x20; normal.f[3] = plane offset */
} LineSeg;

typedef struct LineHeader {
    struct LineHeader *previous, *next;
    LineSeg *lines;
    short count;        /* 0x0c */
} LineHeader;

typedef struct LineInfo {
    int next;           /* point index of the next header record */
    int count;          /* number of points */
} LineInfo;

/* Per-cell reference to a run of line segments (NewLineHeader). */
typedef struct LineRef {
    struct LineRef *previous, *next;
    FVector *link_a;        /* 0x08 */
    FVector *link_b;        /* 0x0c */
    unsigned char pad10[32];
    LineHeader *header;     /* 0x30 */
    unsigned short start;   /* 0x34 */
    unsigned short count;   /* 0x36 */
    unsigned short kind;    /* 0x38 */
    unsigned short id;      /* 0x3a */
    short first;            /* 0x3c */
    short last;             /* 0x3e */
} LineRef;

/* Line file record (12 bytes). */
typedef struct LineRecord {
    unsigned short column, row, count, id, first, last;
} LineRecord;

extern unsigned char *pLineHeap;
extern LineRef *NewLineHeader(LineRef *head);
extern LineHeader *LinkLineList(LineSeg *lines);
extern struct LineRecord *SetLineHeader(struct LineRecord *data, LineHeader *header, int index, int *next);

/* ---- unit lines (SetULine) ---- */
typedef struct ULineBlock {
    struct ULineBlock *next;
    LineHeader *header;     /* 0x04 */
    short start;            /* 0x08: first segment index */
    char count;             /* 0x0a */
    char kind;              /* 0x0b */
    int reserved;
} ULineBlock;

typedef struct FobCell {
    unsigned char head[0x18];
    struct LineRef *lines;  /* 0x18 */
    ULineBlock **ublocks;   /* 0x1c: 5x5 sub-cells */
} FobCell;

extern FobCell fieldObj[16][16];
extern unsigned char *pUlHeap;
extern LineHeader *LinkULineList(LineSeg *lines);
extern ULineBlock *NewULineBlock(ULineBlock *head);

/* ---- VU0 library ---- */
extern void sceVu0FTOI0Vector(int *out, const float *in);
extern void sceVu0ITOF0Vector(float *out, const int *in);
extern void sceVu0OuterProduct(float *out, const float *a, const float *b);
extern void sceVu0Normalize(float *out, const float *in);
#endif
