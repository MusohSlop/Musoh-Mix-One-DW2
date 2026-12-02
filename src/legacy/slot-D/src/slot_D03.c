typedef unsigned char u8;
typedef unsigned short u16;
struct GourVertex { u16 x,y; int z; u8 pad[8]; };
struct GourPacket {u8 pad[16]; struct GourVertex vertex[4];};
struct GourtVertex { u16 u,v; u8 pad[4]; u16 x,y; int z; u8 pad2[8]; };
struct GourtPacket {u8 pad[24]; struct GourtVertex vertex[4];};
void g_set_GourXYZ(struct GourPacket *p, int *v, int z) {
 p->vertex[0].x=v[0];p->vertex[0].y=v[1];p->vertex[0].z=z;
 p->vertex[1].x=v[2];p->vertex[1].y=v[1];p->vertex[1].z=z;
 p->vertex[2].x=v[0];p->vertex[2].y=v[3];p->vertex[2].z=z;
 p->vertex[3].x=v[2];p->vertex[3].y=v[3];p->vertex[3].z=z;
}
void g_set_GourtXYZ(struct GourtPacket *p, int *v, int z) {
 p->vertex[0].x=v[0];p->vertex[0].y=v[1];p->vertex[0].z=z;
 p->vertex[1].x=v[2];p->vertex[1].y=v[1];p->vertex[1].z=z;
 p->vertex[2].x=v[0];p->vertex[2].y=v[3];p->vertex[2].z=z;
 p->vertex[3].x=v[2];p->vertex[3].y=v[3];p->vertex[3].z=z;
}
void g_set_GourtUV(struct GourtPacket *p, int *v) {
 p->vertex[0].u=v[0];p->vertex[0].v=v[1];
 p->vertex[1].u=v[2];p->vertex[1].v=v[1];
 p->vertex[2].u=v[0];p->vertex[2].v=v[3];
 p->vertex[3].u=v[2];p->vertex[3].v=v[3];
}
float g_linePos(float start, float end, float rate) {
 if(rate>1.0f)rate=1.0f;
 if(rate<0.0f)rate=0.0f;
 return start+(end-start)*rate;
}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the VIF quadword in front of a 2D packet (FLUSH, DIRECT count) is not written: the packets' builders record their
   words (port/include/dw2_draw2d.h) and nothing reads it */
void GSPRM_InitVif1Code(unsigned int *p, unsigned int count) {
 (void)p;(void)count;
}
#else
void GSPRM_InitVif1Code(unsigned int *p, unsigned int count) {
 p[3]=count|0x50000000;p[0]=0x11000000;p[2]=0;p[1]=0;
}
#endif
void g_ivector_SetInitData(int *out, short *in, int type) {
 out[0]=in[0];out[2]=in[2];
 if(type<1)type=1;
 if(type==1){out[1]=in[1];out[3]=in[3];}
 else {out[1]=in[1]>>1;out[3]=in[3]>>1;}
}
