typedef struct BoundsObject {unsigned char unknown[0x16];unsigned short flags;unsigned char unknown1[0x28];float min[4],max[4];} BoundsObject;
int CheckPosInBox(const BoundsObject *box,const float *pos){if(pos[0]<box->min[0]||box->max[0]<pos[0]||box->min[2]>pos[2]||box->max[2]<pos[2])return 0;if(!(box->flags&16)&&box->max[1]+100.0f<pos[1])return 0;return 1;}
