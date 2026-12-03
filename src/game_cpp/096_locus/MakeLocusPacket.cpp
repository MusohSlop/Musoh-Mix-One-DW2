#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
/* CLocus spline expansion and native GIF packet construction. */
typedef unsigned long long U64;
extern "C" {
void sceVu0ApplyMatrix(float*,const float(*)[4],const float*);
void sceVu0CopyVector(float*,const float*);
void sceVu0DivVector(float*,const float*,float);
void sceVu0FTOI4Vector(int*,const float*);
}
int g_CheckClip(float*);
struct CMatrix {typedef float Rows[4][4];Rows rows;operator Rows&(){return rows;}CMatrix(const CMatrix&);};
struct tagLocasData {
 float matrices[10][4][4]; float endpoints[2][4];
 char pad[20]; int blend; char pad2[4]; unsigned char colors[2][4];
};
class CLocus {
public:
 void GetParamPosition(float*,float,float*,float*,float*,float*);
 unsigned* MakeLocusPacket(unsigned*,tagLocasData*,CMatrix,CMatrix,int);
};
unsigned* CLocus::MakeLocusPacket(unsigned*out,tagLocasData*data,CMatrix first,CMatrix second,int unused){
 float transformed[4]; int fixed[4]; float raw[10][2][4]; float expanded[27][2][4]; float texture[4];
 float t;
 unsigned clipping;
 int i,j,k,count;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 for(i=0;i<10;i++)for(j=0;j<2;j++)sceVu0ApplyMatrix(raw[i][j],(const float (*)[4])((i<<6)+(__UINTPTR_TYPE__)data),data->endpoints[j]);
#else
 for(i=0;i<10;i++)for(j=0;j<2;j++)sceVu0ApplyMatrix(raw[i][j],(const float (*)[4])((i<<6)+(unsigned)data),data->endpoints[j]);
#endif
 count=0;
 for(i=0;i<10;i++){
  for(j=0;j<2;j++)sceVu0CopyVector(expanded[count][j],raw[i][j]);
  count++;
  t=0;
  if(i!=0&&i<8){
   for(j=0;j<2;j++){
    t+=1.0f/3.0f;
    for(k=0;k<2;k++)GetParamPosition(expanded[count][k],t,raw[i-1][k],raw[i][k],raw[i+1][k],raw[i+2][k]);
    count++;
   }
  }
 }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* PC: the trail recorded into the opening's list (port/include/dw2_draw2d.h): a Gouraud, blended triangle strip
    (textured when blended), per vertex ST (with Q), RGBAQ, XYZF2; the same arithmetic as below */
 d2_list_begin();
 d2_direct();
 d2_tag(1, data->blend ? 0x05c : 0x04c);
 clipping=0;
 for(i=0;i<count;i++)for(j=0;j<2;j++){
  sceVu0ApplyMatrix(transformed,first,expanded[i][j]);
  clipping |= g_CheckClip(transformed)?1ULL:0ULL;
  unsigned clipBit=(clipping&7)?0x8000:0;
  sceVu0ApplyMatrix(transformed,second,transformed);
  clipping<<=1;
  texture[2]=transformed[3];
  sceVu0DivVector(transformed,transformed,texture[2]);
  sceVu0FTOI4Vector(fixed,transformed);
  texture[0]=(float)i/(float)count*texture[2];
  texture[1]=(float)j*.5f*texture[2];texture[3]=0;
  d2_st(texture[0],texture[1],texture[2],1);
  unsigned alpha=(unsigned)((float)data->colors[j][3]*(float)(count-i)/(float)(count-1));
  d2_p_rgba(data->colors[j][0],data->colors[j][1],data->colors[j][2],alpha<129?alpha:128);
  d2_p_xyzf(fixed[0],fixed[1],fixed[2],fixed[3]|clipBit);
 }
 d2_tag_end();
 d2_list_end(out);
 return out;
#else
 *out++=0x10000000|(6*count+1);*out++=0;*out++=0x11000000;*out++=0x51000000|(6*count+1);
 U64 *tag=(U64*)out;
 if(data->blend) *tag++=((U64)0xc0b9<<46)|((count*2)|0x8000);
 else *tag++=((U64)0xc099<<46)|((count*2)|0x8000);
 *tag++=0x412;out=(unsigned*)tag;
 clipping=0;
 for(i=0;i<count;i++)for(j=0;j<2;j++){
  sceVu0ApplyMatrix(transformed,first,expanded[i][j]);
  clipping |= g_CheckClip(transformed)?1ULL:0ULL;
  unsigned clipBit=(clipping&7)?0x8000:0;
  sceVu0ApplyMatrix(transformed,second,transformed);
  clipping<<=1;
  texture[2]=transformed[3];
  sceVu0DivVector(transformed,transformed,texture[2]);
  sceVu0FTOI4Vector(fixed,transformed);
  texture[0]=(float)i/(float)count*texture[2];
  texture[1]=(float)j*.5f*texture[2];texture[3]=0;
  typedef float Vector[4];Vector*cursor=(Vector*)out;sceVu0CopyVector(*cursor++,texture);out=(unsigned*)cursor;
  *out++=data->colors[j][0];*out++=data->colors[j][1];*out++=data->colors[j][2];
  unsigned alpha=(unsigned)((float)data->colors[j][3]*(float)(count-i)/(float)(count-1));
  *out++=alpha<129?alpha:128;
  *out++=fixed[0];*out++=fixed[1];*out++=fixed[2];*out++=fixed[3]|clipBit;
 }
 return out;
#endif
}
