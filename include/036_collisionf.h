#ifndef DW2_036_COLLISIONF_H
#define DW2_036_COLLISIONF_H
/* collisionf.c: collision against field objects (fobj), collision objects (cobj) and lines. */
typedef struct __attribute__((aligned(16))) CVector {
    float v[4];
} CVector;

typedef float CVec4[4] __attribute__((aligned(16)));

/* Collision object (cobj). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct CollisionObject {
    unsigned char prefix[0]; void *dw2_p0[2];
    struct CamPolygon *polygon;     /* 0x08 */
    unsigned char gap0c[0]; void *dw2_pc[2];
    unsigned short polygon_count;   /* 0x14 */
    unsigned short flags;           /* 0x16: bit0 active, bit1 unit collision */
    unsigned short unused18;
    unsigned short collision_flags; /* 0x1a */
    unsigned char unused1c;
    unsigned char kind;             /* 0x1d */
    unsigned char gap1e[2]; char dw2_a20[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_gap1e_20[32];
    CVec4 minimum;                  /* 0x40 */
    CVec4 maximum;                  /* 0x50 */
} CollisionObject;
#else
typedef struct CollisionObject {
    unsigned char prefix[8];
    struct CamPolygon *polygon;     /* 0x08 */
    unsigned char gap0c[8];
    unsigned short polygon_count;   /* 0x14 */
    unsigned short flags;           /* 0x16: bit0 active, bit1 unit collision */
    unsigned short unused18;
    unsigned short collision_flags; /* 0x1a */
    unsigned char unused1c;
    unsigned char kind;             /* 0x1d */
    unsigned char gap1e[0x22];
    CVec4 minimum;                  /* 0x40 */
    CVec4 maximum;                  /* 0x50 */
} CollisionObject;
#endif

typedef struct CollisionNode {
    struct CollisionNode *next;
    CollisionObject *object;
} CollisionNode;

/* Field object (fobj) polygon soup, as linked in fieldObj cells. */
typedef struct CPolygon {
    CVector plane;              /* 0x00: normal xyz, offset w */
    unsigned int count;         /* 0x10: 3 or 4 vertices */
    unsigned short vertex[4];   /* 0x14 */
    unsigned int reserved;      /* 0x1c */
} CPolygon;

/* Polygon block (fobcon.c PolyBlock). */
typedef struct FobjPolygon {
    void *previous;
    struct FobjPolygon *next;
    CPolygon *polygons;         /* 0x08 */
    unsigned short id, count;   /* 0x0c, 0x0e */
} FobjPolygon;

typedef struct FobjNode {
    void *previous;
    struct FobjNode *next;
    int id, type;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));   /* (032_fobcon.h FobjHeader) */
    float bounds[8];
    FobjPolygon *polygon;
    int dw2_flags; void *dw2_p38; int dw2_count;
#else
    float bounds[8];
    FobjPolygon *polygon;
    char tail[12];
#endif
} FobjNode;

typedef struct FobjVertex {
    void *previous;
    struct FobjVertex *next;
    void *data;
} FobjVertex;

/* 5000x5000 field cell; list[] holds cobjs per quadrant. */
typedef struct FieldCell {
    FobjNode *object;               /* 0x00 */
    CollisionNode *list[4];         /* 0x04 */
    FobjVertex *vertex;             /* 0x14 */
    void *line, *uline;             /* 0x18 */
} FieldCell;

extern FieldCell fieldObj[16][16];
extern unsigned short collAttr;
extern CVec4 radiusVectorL, radiusVectorS;
extern CVector normalUL;

/* Stage base cell grid: 161 x 161 cells of 500 units (stage.c). */
typedef struct StageCell {
    unsigned char data[22];
    unsigned short flags;       /* 0x16: bits 0-2 walk attribute */
} StageCell;
extern StageCell *Stg_basep;

extern int fptosi(float value);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern unsigned char CheckInBox(CollisionObject *object, const float *minimum, const float *maximum);   /* as defined */
#else
extern int CheckInBox(CollisionObject *object, const float *minimum, const float *maximum);
#endif
extern int CheckInFobj(const float *position);
extern int SearchCobj(float *position, float *normal, CollisionObject *object,
                      const float *from, const float *to, int mode);
extern int SearchCobjCamera(float *position, float *normal, CollisionObject *object,
                            const float *from, const float *to);
extern int SearchPoly2(void *out0, void *out1, FobjPolygon *polygon, void *vertices,
                       const float *start, const float *end);
extern float GetRadius(void *object);
extern int DetectULineBlock(const float *start, const float *end, const float *direction,
                            int x, int z, void *block);

/* Collision-object polygon (CalcPolyCamera). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: 040_cobcon.h Polygon whole (its original vertices and last word), so the stride is that record's on x86-64
   (0x30; 0x20 on 32 bits as before) */
typedef struct CamPolygon {
    CVector plane;              /* 0x00 */
    CVector *vertex;            /* 0x10 */
    int count;                  /* 0x14 */
    void *dw2_original;         /* 0x18 */
    int dw2_reserved;           /* 0x1c */
} CamPolygon;
#else
typedef struct CamPolygon {
    CVector plane;              /* 0x00 */
    CVector *vertex;            /* 0x10 */
    int count;                  /* 0x14 */
} CamPolygon;
#endif

extern int CalcPolyCamera(CVector *result, CVector *normal, const CVector *start, const CVector *end,
                          const CVector *direction, CamPolygon *polygon, unsigned char kind);

/* Line collision (SearchLine / CalcPolyVert); layouts from the SDK-assisted draft. */
typedef struct LineRecord {
    CVec4 vertex[3];
} LineRecord;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: 032_fobcon.h's LineHeader and LineRef (x86-64: the lines at 0x10; the run's header at 0x40 after the four
   pointers and the 16-aligned bounds at 0x20) */
typedef struct LineData {
    void *dw2_p0[2];
    LineRecord *lines;          /* 0x08 */
    unsigned short count;       /* 0x0c */
} LineData;

typedef struct LineSelection {
    unsigned char prefix[__SIZEOF_POINTER__ == 8 ? 0x40 : 0x30];
    LineData *data;             /* 0x30 */
    short first, count;         /* 0x34 */
    unsigned short mode, closed;/* 0x38 */
    short start, end;           /* 0x3c */
} LineSelection;
#else
typedef struct LineData {
    unsigned char prefix[8];
    LineRecord *lines;          /* 0x08 */
    unsigned short count;       /* 0x0c */
} LineData;

typedef struct LineSelection {
    unsigned char prefix[0x30];
    LineData *data;             /* 0x30 */
    short first, count;         /* 0x34 */
    unsigned short mode, closed;/* 0x38 */
    short start, end;           /* 0x3c */
} LineSelection;
#endif

extern int ioEdge;
/* plane: polygon plane (CamPolygon) or line-record plane; vertices/count: its vertex list
   (SearchCobj passes polygon->vertex/count, SearchLine a LineRecord with 2). */
extern int CalcPolyVert(float *position, float *normal, const float *from, const float *to,
                        const float *direction, const void *plane, const void *vertices,
                        int count, int open);

extern void sceVu0ScaleVector(CVector *out, const CVector *in, float scale);
extern int CalcCrossPoint(CVector *result, const CVector *start, const CVector *direction,
                          const CVector *normal, float distance);
extern void sceVu0OuterProduct(CVector *out, const CVector *a, const CVector *b);
extern void sceVu0DivVector(float *out, const float *in, float divisor);
extern void sceVu0Normalize(float *out, const float *in);
#endif
