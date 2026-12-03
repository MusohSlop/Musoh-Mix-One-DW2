#ifndef DW2_178_MODELOBJ_H
#define DW2_178_MODELOBJ_H
/* ModelObj.h (TU 178): CBaseObj -> CBaseModelObj -> CLightModelObj -> CModelObj.
   The constructors are inline: HumanObj.h (CHumanObj ctor) inlines them, and this TU emits
   the out-of-line copies (0x2f7020, 0x2f6a40, 0x2f6668). Layout from the instructions;
   old g++ places the vtable pointer after the members of the first polymorphic class (0x5c).
   Field names are descriptive. */
#pragma interface

extern "C" void exit(int);
extern float g_fPI;

class CMatrix {
public:
    float m[4][4];
    CMatrix() { Unit(); }
    void Unit();
    void RotateX(float angle);
};

class CVector {
public:
    float x, y, z, w;
    CVector() { Unit(); }
    CVector(float vx, float vy, float vz, float vw) { x = vx; y = vy; z = vz; w = vw; }
    void Unit();
};

struct SModelHeader {
    char pad0[0x10];
    int node_count;                     /* 0x10 */
};

struct SModelInfo {
    char pad0[0xe];
    unsigned short texture;             /* 0x0e: base texture ID */
};

typedef unsigned int UI80 __attribute__((mode(TI)));

/* 0x30 bytes (new CModelData in Scene00 SetupObjects). */
class CModelData {
public:
    SModelHeader *header;               /* 0x00 */
    SModelInfo *info;                   /* 0x04 */
    void *field08;
    void *field0c;
    void *field10;
    void *field14;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    int field18, field1c, field20;      /* PC: counts (CModelData::Create), not pointers */
#else
    void *field18;
    void *field1c;
    void *field20;
#endif
    char pad24[0xc];
    int GetNodeNum() { return header->node_count; }
    CModelData()
    {
        header = 0;
        field08 = 0;
        field10 = 0;
        field18 = 0;
        field20 = 0;
        field0c = 0;
        field14 = 0;
    }
    void Create(UI80 *data, int textureBase);
};

class CMotionData;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    CMatrix root;                       /* 0x00 */
    CVector position;                   /* 0x40 */
    float scale;                        /* 0x50 */
    short texture;                      /* 0x54 */
    unsigned char visible;              /* 0x56 */
    unsigned char active;               /* 0x57 */
    unsigned char flags;                /* 0x58 */
    char padding[3];
                                        /* vtable 0x5c */
    virtual ~CBaseObj();
    CBaseObj(int material) : position(0, 0, 0, 1)
    {
        scale = 1;
        texture = material;
        visible = 1;
        active = 1;
        flags = 0;
    }
    CMatrix &GetMatrix() { return root; }
    void SetVisible(bool b) { visible = b; }
    void RotateX(float angle);
    void RotateY(float angle);
    void RotateZ(float angle);
};
#else
class CBaseObj {
public:
    CMatrix root;                       /* 0x00 */
    CVector position;                   /* 0x40 */
    float scale;                        /* 0x50 */
    short texture;                      /* 0x54 */
    unsigned char visible;              /* 0x56 */
    unsigned char active;               /* 0x57 */
    unsigned char flags;                /* 0x58 */
    char padding[3];
                                        /* vtable 0x5c */
    virtual ~CBaseObj();
    CBaseObj(int material) : position(0, 0, 0, 1)
    {
        scale = 1;
        texture = material;
        visible = 1;
        active = 1;
        flags = 0;
    }
    CMatrix &GetMatrix() { return root; }
    void SetVisible(bool b) { visible = b; }
    void RotateX(float angle);
    void RotateY(float angle);
    void RotateZ(float angle);
};
#endif

struct SMatrixSet {                     /* 0xc0 bytes per node */
    CMatrix local, related, world;
};

struct SBaseMatrix {                    /* 0x50 bytes per node */
    CMatrix matrix;
    CVector vector;
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseModelObj : public CBaseObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    struct SMotionInfo {
        CMotionData *data;
        int first, last, current;
        SMotionInfo();
    };
    CMatrix currentWorld[2];            /* 0x060 */
    CBaseModelObj *parent;              /* 0x0e0 */
    int parentIndex;                    /* 0x0e4 */
    SMotionInfo motion;                 /* 0x0e8 */
    SMotionInfo previousMotion;         /* 0x0f8 */
    SMatrixSet *matrices[2];            /* 0x108 */
    SBaseMatrix *base;                  /* 0x110 */
    CModelData *model;                  /* 0x114 */
    int current;                        /* 0x118 */
    int activeFlag;                     /* 0x11c */
    int dw2_fog;                        /* 0x120: PC, named so the derived part starts where every view has it */

    virtual ~CBaseModelObj();
    void SetMotion(CMotionData *motionData);
    void SetActive(bool b) { activeFlag = b; }
    CModelData *GetModelData() { return model; }
    CBaseModelObj(CModelData *data, CMotionData *motionData, int material) : CBaseObj(material)
    {
        model = data;
        root.RotateX(g_fPI);
        current = 0;
        activeFlag = 1;
        parent = 0;
        for (int i = 0; i < 2; i++) {
            matrices[i] = new SMatrixSet[GetModelData()->GetNodeNum()];
            if (!matrices[i])
                exit(0);
        }
        base = new SBaseMatrix[model->GetNodeNum()];
        if (motionData)
            SetMotion(motionData);
    }
};
#else
class CBaseModelObj : public CBaseObj {
public:
    struct SMotionInfo {
        CMotionData *data;
        int first, last, current;
        SMotionInfo();
    };
    CMatrix currentWorld[2];            /* 0x060 */
    CBaseModelObj *parent;              /* 0x0e0 */
    int parentIndex;                    /* 0x0e4 */
    SMotionInfo motion;                 /* 0x0e8 */
    SMotionInfo previousMotion;         /* 0x0f8 */
    SMatrixSet *matrices[2];            /* 0x108 */
    SBaseMatrix *base;                  /* 0x110 */
    CModelData *model;                  /* 0x114 */
    int current;                        /* 0x118 */
    int activeFlag;                     /* 0x11c */

    virtual ~CBaseModelObj();
    void SetMotion(CMotionData *motionData);
    void SetActive(bool b) { activeFlag = b; }
    CModelData *GetModelData() { return model; }
    CBaseModelObj(CModelData *data, CMotionData *motionData, int material) : CBaseObj(material)
    {
        model = data;
        root.RotateX(g_fPI);
        current = 0;
        activeFlag = 1;
        parent = 0;
        for (int i = 0; i < 2; i++) {
            matrices[i] = new SMatrixSet[GetModelData()->GetNodeNum()];
            if (!matrices[i])
                exit(0);
        }
        base = new SBaseMatrix[model->GetNodeNum()];
        if (motionData)
            SetMotion(motionData);
    }
};
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CLightModelObj : public CBaseModelObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    class CEnvelopePrim {               /* 0x18 bytes */
    public:
        void *dw2_p0[2]; char pad8[8]; void *dw2_p10[2];   /* PC: the prim, vertex and packet pointers */
        ~CEnvelopePrim();
    };
    char pad124[12];                    /* PC: 0x120 is the base's fog word (CModelData::Create's view) */
    CEnvelopePrim *envPrimTable;        /* 0x130 */
    void *envelope;                     /* 0x134 */
    char pad138[8];

    virtual ~CLightModelObj();
    bool InitEnvelope();
    CLightModelObj(CModelData *data, CMotionData *motionData, int material)
        : CBaseModelObj(data, motionData, material)
    {
        envPrimTable = 0;
        envelope = 0;
        InitEnvelope();
    }
};
#else
class CLightModelObj : public CBaseModelObj {
public:
    class CEnvelopePrim {               /* 0x18 bytes */
    public:
        char pad0[0x18];
        ~CEnvelopePrim();
    };
    char pad120[0x10];
    CEnvelopePrim *envPrimTable;        /* 0x130 */
    void *envelope;                     /* 0x134 */
    char pad138[8];

    virtual ~CLightModelObj();
    bool InitEnvelope();
    CLightModelObj(CModelData *data, CMotionData *motionData, int material)
        : CBaseModelObj(data, motionData, material)
    {
        envPrimTable = 0;
        envelope = 0;
        InitEnvelope();
    }
};
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CModelObj : public CLightModelObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    virtual ~CModelObj();
    CModelObj(CModelData *data, CMotionData *motionData) : CLightModelObj(data, motionData, -1) {}
};
#else
class CModelObj : public CLightModelObj {
public:
    virtual ~CModelObj();
    CModelObj(CModelData *data, CMotionData *motionData) : CLightModelObj(data, motionData, -1) {}
};
#endif

#endif
