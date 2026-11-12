typedef unsigned long long u64;
typedef struct Clut93 {u64 data;char pad[24];} Clut93;
extern Clut93 *gulClutData;
extern u64 sprt_tex0,bg1_tex0,bg4_tex0;
extern int oped_char_msid[28],oped_char2modelno[28],OFontCOfs[3];
extern struct {char pad[0x1e34];int edit[24];} gstatus;
static __inline__ void SetClut(u64 *texture,u64 address) {*texture=(*texture&0xfff8001fffffffffULL)|((address>>6)<<37);}
u64 OTexGet(int id,int font)
{
 u64 texture;
 switch(id) {
 case 0:texture=bg1_tex0;break;
 case 1:case 2:texture=bg4_tex0;break;
 case 6:case 7:case 8:case 10:case 11:case 12:texture=sprt_tex0;SetClut(&texture,gulClutData[105].data);break;
 case 9:case 13:texture=sprt_tex0;SetClut(&texture,gulClutData[107].data);break;
 case 39:case 40:case 41:case 42:case 43:texture=sprt_tex0;SetClut(&texture,gulClutData[119].data);break;
 case 44 ... 71:texture=sprt_tex0;SetClut(&texture,gulClutData[137+oped_char_msid[id-44]].data);break;
 case 72 ... 95: {
  int model=gstatus.edit[id-72],i;
  for(i=0;i<28;i++)if(model==oped_char2modelno[i])break;
  if(i==28)i=0;
  texture=sprt_tex0;SetClut(&texture,gulClutData[137+oped_char_msid[i]].data);break;
 }
 default:texture=sprt_tex0;SetClut(&texture,gulClutData[80+OFontCOfs[font]].data);break;
 }
 return texture;
}
