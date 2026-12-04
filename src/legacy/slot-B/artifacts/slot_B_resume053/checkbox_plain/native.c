#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): Cobject, flags at 0x2a, the box at 0x60 */
typedef struct BoundsObject {void *dw2_p0[5];unsigned char unknown[2];unsigned short flags;unsigned char unknown1[0x28];char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));float min[4],max[4];} BoundsObject;
#else
typedef struct BoundsObject {unsigned char unknown[0x16];unsigned short flags;unsigned char unknown1[0x28];float min[4],max[4];} BoundsObject;
#endif
int CheckPosInBox(const BoundsObject *box,const float *pos){if(pos[0]<box->min[0]||box->max[0]<pos[0]||box->min[2]>pos[2]||box->max[2]<pos[2])return 0;if(!(box->flags&16)&&box->max[1]+100.0f<pos[1])return 0;return 1;}
