typedef unsigned U;typedef unsigned long long U64;
extern U uiUV[4],uiBordPos[4];extern int _nHalfOffset;extern unsigned char vcRgba[4];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
extern U*SetFrameBuffTexReg__9CEffect2DPUiUi(void*,U*,U);
static __inline__ U*Put64(U*p,U64 value){U64*cursor=(U64*)p;*cursor++=value;return (U*)cursor;}
U*SetFrameBuffSpr__9CEffect2DPUiUiiiiiUiUi(void*self,U*p,U buffer,int x0,int y0,int x1,int y1,U z,U alpha){
 p=SetFrameBuffTexReg__9CEffect2DPUiUi(self,p,buffer);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* PC: the sprite recorded into the opening's list (port/include/dw2_draw2d.h): SPRITE, textured, blended unless opaque,
    by texels; RGBAQ, then UV and XYZF2 of two corners */
 d2_list_begin();d2_direct();d2_tag(1,alpha==128?0x116:0x156);d2_p_rgba(vcRgba[0],vcRgba[1],vcRgba[2],alpha);
 d2_p_uv(uiUV[0]<<4,uiUV[1]<<4);d2_p_xyzf((uiBordPos[0]+x0)<<4,((uiBordPos[1]+y0)<<4)-_nHalfOffset,z<<4,0);
 d2_p_uv(uiUV[2]<<4,uiUV[3]<<4);d2_p_xyzf((uiBordPos[2]+x1)<<4,((uiBordPos[3]+y1)<<4)-_nHalfOffset,z<<4,0);
 d2_tag_end();d2_list_end(p);return p;
#else
 *p++=0x10000006;*p++=0;*p++=0x13000000;*p++=0x50000006;
 {U64*q=(U64*)p;if(alpha==128)*q++=0x508b400000008001ULL;else *q++=0x50ab400000008001ULL;*q++=0x43431ULL;p=(U*)q;}
 *p++=vcRgba[0];*p++=vcRgba[1];*p++=vcRgba[2];*p++=alpha;
 *p++=uiUV[0]<<4;*p++=uiUV[1]<<4;*p++=0;*p++=0;
 *p++=(uiBordPos[0]+x0)<<4;*p++=((uiBordPos[1]+y0)<<4)-_nHalfOffset;*p++=z<<4;*p++=0;
 *p++=uiUV[2]<<4;*p++=uiUV[3]<<4;*p++=0;*p++=0;
 *p++=(uiBordPos[2]+x1)<<4;*p++=((uiBordPos[3]+y1)<<4)-_nHalfOffset;*p++=z<<4;*p++=0;
 return p;
#endif
}
