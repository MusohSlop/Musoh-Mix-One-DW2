typedef signed int s32;
typedef unsigned char u8;
typedef struct {float v[4];} Vec4;
u8 CheckInLineBoxs(const void *self,const float *min,const float *max,s32 index,float margin) {
 struct Bounds {void *unknown[2];Vec4 *low,*high;};const struct Bounds *p=(const struct Bounds *)self;
 if(max[0]<p->low[index].v[0]-margin || p->high[index].v[0]+margin<min[0] || max[2]<p->low[index].v[2]-margin || p->high[index].v[2]+margin<min[2])return 0;
 return 1;
}
u8 CheckInBox(const void *self,const float *min,const float *max) {
 if(*(const float *)((const u8 *)self+0x40)>max[0] || min[0]>*(const float *)((const u8 *)self+0x50) || *(const float *)((const u8 *)self+0x48)>max[2] || min[2]>*(const float *)((const u8 *)self+0x58) || max[1]<*(const float *)((const u8 *)self+0x44) || min[1]>*(const float *)((const u8 *)self+0x54))return 0;
 return 1;
}
