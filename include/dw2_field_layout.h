#ifndef DW2_FIELD_LAYOUT_H
#define DW2_FIELD_LAYOUT_H
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1

/* One unit_group slot holds a leader, eight followers and the group's state.
   The native views below follow 026_unitalgo.h (Unit) and 021_frame.h (Frame
   at member + 0x50). Keep the pointers even in views that only use the first
   few bytes of the leader. Their width determines the stride of every slot.
   Offsets in comments are for the 32-bit layout. */
enum { DW2_FIELD_MEMBERS = 9 };

/* Motion links at +0x70. The two shorts finish the 32-bit block. The wider
   pointer alignment also supplies the four bytes before the 64-bit transform. */
typedef struct Dw2FieldMotion {
    void *motions, *entry;
    void *animations, *animation, *motion_set;
    void *ride, *rider;
    short motion, next_motion;
} Dw2FieldMotion;

/* A local vector record avoids inheriting GCC 2.9's file-wide alignment
   rule for float[4] when a unit has already declared an aligned vector. */
typedef struct Dw2FieldVector { float x, y, z, w; } Dw2FieldVector;

typedef struct Dw2FieldMatrices {
    void *links[3];                 /* +0x110 */
    unsigned char pad11c[4];
    Dw2FieldVector local[2][4] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 4)));
} Dw2FieldMatrices;

typedef struct Dw2FieldTransform {
    unsigned char pad90[4];
    float heading;                  /* +0x94 */
    unsigned char pad98[0x110 - 0x98];
    Dw2FieldMatrices matrices;
} Dw2FieldTransform;

/* From the end of the position vector to the start of the next member. */
typedef struct Dw2FieldMemberTail {
    unsigned char pad1b0[0x1fc - 0x1b0];
    void *extra;                    /* ground collision object */
    unsigned char pad200[0x21c - 0x200];
    void *partner;
    unsigned char pad220[0x250 - 0x220];
} Dw2FieldMemberTail;

/* Some callers read the leader's statistics before the first motion link.
   They supply their own prefix and reuse the rest of the member here. */
typedef struct Dw2FieldMemberBody {
    Dw2FieldMotion links;
    Dw2FieldTransform transform;
    Dw2FieldVector position;       /* +0x1a0 */
    Dw2FieldMemberTail tail;
} Dw2FieldMemberBody;

typedef struct Dw2FieldMember {
    unsigned char prefix[0x70];
    Dw2FieldMemberBody body;
} Dw2FieldMember;

typedef struct Dw2FieldGroup {
    Dw2FieldMember members[DW2_FIELD_MEMBERS];
    unsigned char side, leader;
    short index;                   /* group_info[side][index] */
    short inactive;
    unsigned char pad14d6[6];
    void *data;
} Dw2FieldGroup;

/* Views with a typed data pointer or a separate leader use this same state. */
typedef struct Dw2FieldGroupState {
    unsigned char side, leader;
    short index, inactive;
    unsigned char pad14d6[6];
} Dw2FieldGroupState;

typedef struct Dw2FieldGroupRest {
    Dw2FieldMember followers[DW2_FIELD_MEMBERS - 1];
    Dw2FieldGroupState state;
    void *data;
} Dw2FieldGroupRest;

/* Native sources include GNU C89 and C++98 units. Check both layouts using
   constant expressions without pulling in system headers. */
#define DW2_FIELD_CHECK(name, condition) typedef char Dw2FieldCheck_##name[(condition) ? 1 : -1]
#define DW2_FIELD_OFFSET(type, member, off32, off64) \
    (__builtin_offsetof(type, member) == (__SIZEOF_POINTER__ == 8 ? (off64) : (off32)))
#define DW2_FIELD_GROUP_VIEW(type) \
    DW2_FIELD_CHECK(type##Stride, sizeof(type) == sizeof(Dw2FieldGroup))

DW2_FIELD_CHECK(MemberStride, sizeof(Dw2FieldMember) == (__SIZEOF_POINTER__ == 8 ? 0x290 : 0x250));
DW2_FIELD_CHECK(MemberAlignment, __alignof__(Dw2FieldMember) == (__SIZEOF_POINTER__ == 8 ? 16 : 4));
DW2_FIELD_CHECK(MotionEntry, DW2_FIELD_OFFSET(Dw2FieldMember, body.links.entry, 0x74, 0x78));
DW2_FIELD_CHECK(Heading, DW2_FIELD_OFFSET(Dw2FieldMember, body.transform.heading, 0x94, 0xb4));
DW2_FIELD_CHECK(Matrices, DW2_FIELD_OFFSET(Dw2FieldMember, body.transform.matrices.local, 0x120, 0x150));
DW2_FIELD_CHECK(Position, DW2_FIELD_OFFSET(Dw2FieldMember, body.position, 0x1a0, 0x1d0));
DW2_FIELD_CHECK(MemberTail, DW2_FIELD_OFFSET(Dw2FieldMember, body.tail, 0x1b0, 0x1e0));
DW2_FIELD_CHECK(Extra, DW2_FIELD_OFFSET(Dw2FieldMember, body.tail.extra, 0x1fc, 0x230));
DW2_FIELD_CHECK(Partner, DW2_FIELD_OFFSET(Dw2FieldMember, body.tail.partner, 0x21c, 0x258));

DW2_FIELD_CHECK(GroupStride, sizeof(Dw2FieldGroup) == (__SIZEOF_POINTER__ == 8 ? 0x1730 : 0x14e0));
DW2_FIELD_CHECK(Side, DW2_FIELD_OFFSET(Dw2FieldGroup, side, 0x14d0, 0x1710));
DW2_FIELD_CHECK(Leader, DW2_FIELD_OFFSET(Dw2FieldGroup, leader, 0x14d1, 0x1711));
DW2_FIELD_CHECK(Index, DW2_FIELD_OFFSET(Dw2FieldGroup, index, 0x14d2, 0x1712));
DW2_FIELD_CHECK(Inactive, DW2_FIELD_OFFSET(Dw2FieldGroup, inactive, 0x14d4, 0x1714));
DW2_FIELD_CHECK(GroupData, DW2_FIELD_OFFSET(Dw2FieldGroup, data, 0x14dc, 0x1720));
DW2_FIELD_CHECK(GroupRest, sizeof(Dw2FieldMember) + sizeof(Dw2FieldGroupRest) == sizeof(Dw2FieldGroup));

#endif
#endif
