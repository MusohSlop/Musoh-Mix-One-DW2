#include "ee_macros.h"
#include "036_collisionf.h"

/* The list link and SearchLine selection share one record. */
typedef union LinkedLine {
 LineSelection selection;
 struct {
  void *previous;
  union LinkedLine *next;
 } links;
} LinkedLine;

extern unsigned char CheckInLineBox(float*,float*,float*);
extern unsigned char CheckInLineBoxs(const void*,const float*,const float*,int,float);
extern int SearchLine(float*,float*,LineSelection*,const float*,float*,int);
extern int CollisionDetectCobj(float*,float*,const float*,const float*,CollisionNode*,int);
static __inline__ unsigned short Kind(LinkedLine *l){return l->selection.closed;}
int CollisionDetectLine(float *out,float *normal,const float *start,const float *end,short flags) {
 CVec4 rayStart,rayEnd,savedPoint,minimum,maximum,center;
 float endX,endZ,radius;
 int x,z,quadrant,i;
 LinkedLine *line;
 CollisionNode *cobjs;
 if(start[0]==end[0]&&start[1]==end[1]&&start[2]==end[2])return 0;
 endZ=end[2];endX=end[0];
 x=fptosi(endX/5000.0f);z=fptosi(endZ/5000.0f);
 if((unsigned)x>=16||z<0||z>=16)return 0;
 line=(fieldObj[0]+x+z*16)->line;
 sdk_copy16(rayStart,start);sdk_copy16(rayEnd,end);
 center[2]=(z+0.5f)*5000.0f;
 rayEnd[1]=rayStart[1]=start[1]-5.0f;
 center[0]=(x+0.5f)*5000.0f;
 if(endX<center[0])quadrant=endZ<center[2]?0:2;
 else quadrant=endZ<center[2]?1:3;
 collAttr=flags;
 cobjs=fieldObj[z][x].list[quadrant];
 radius=(flags&4)?100.0f:50.0f;
 if(!line){
  if(cobjs&&CollisionDetectCobj(out,normal,rayStart,rayEnd,cobjs,1))
   return 1;
  return 0;
 }
 sdk_copy16(minimum,start);sdk_copy16(maximum,end);
 for(i=0;i<3;i++){
  if(minimum[i]>end[i])minimum[i]=end[i];
  if(maximum[i]<start[i])maximum[i]=start[i];
 }
 if(flags&4){EE_VSUB_XYZW(minimum,minimum,radiusVectorL);EE_VADD_XYZW(maximum,maximum,radiusVectorL);}
 else{EE_VSUB_XYZW(minimum,minimum,radiusVectorS);EE_VADD_XYZW(maximum,maximum,radiusVectorS);}
 for(;line;line=line->links.next){
  if(!(flags&2)&&Kind(line)==1)continue;if(!(short)(flags&4)&&Kind(line)==2)continue;
  if(!CheckInLineBox((float *)line,minimum,maximum))continue;
  if(line->selection.mode==1){
int mode;
if(!SearchLine(out,normal,&line->selection,rayStart,rayEnd,0))continue;
sdk_copy16(rayEnd,out);sdk_copy16(savedPoint,out);
/* FAKEMATCH: closed is an unsigned short, so closed >> 16 is 0; it keeps the compare's 1 a local li
      (loop.c would share the hoisted 1). */
   {unsigned one=1+((line->selection.closed>>16)&1);mode=(unsigned short)(line->selection.closed-1)>one;}
if(cobjs&&CollisionDetectCobj(out,normal,rayStart,rayEnd,cobjs,mode)){if(line->selection.closed==1&&ioEdge)return 1;
   return 1u<<line->selection.closed;
}sdk_copy16(out,savedPoint);
if(line->selection.closed==1&&ioEdge)return 1;
   return 1u<<line->selection.closed;
  }else{
   for(i=0;i<line->selection.mode;i++){
int mode;
if(!CheckInLineBoxs(line,minimum,maximum,i,radius))continue;
if(!SearchLine(out,normal,&line->selection,rayStart,rayEnd,i))continue;
sdk_copy16(rayEnd,out);sdk_copy16(savedPoint,out);
mode=1;if((unsigned short)(line->selection.closed-1)<=1)mode=0;
if(cobjs&&CollisionDetectCobj(out,normal,rayStart,rayEnd,cobjs,mode))return 1u<<line->selection.closed;
sdk_copy16(out,savedPoint);return 1u<<line->selection.closed;
   }
  }
 }
 if(cobjs&&CollisionDetectCobj(out,normal,rayStart,rayEnd,cobjs,1)){
 sdk_copy16(rayEnd,out);sdk_copy16(savedPoint,out);
 sdk_copy16(minimum,rayStart);sdk_copy16(maximum,rayEnd);
 {
  const float *a = start;
  float *hi = maximum;
  const float *b = end;
  float *lo = minimum;
  for(i=2;i>=0;a++,hi++,b++,i--,lo++){
   if(*lo>*b)*lo=*b;
   if(*hi<*a)*hi=*a;
  }
 }
 if(flags&4){EE_VSUB_XYZW(minimum,minimum,radiusVectorL);EE_VADD_XYZW(maximum,maximum,radiusVectorL);}
 else{EE_VSUB_XYZW(minimum,minimum,radiusVectorS);EE_VADD_XYZW(maximum,maximum,radiusVectorS);}
 line=(fieldObj[0]+x+z*16)->line;
 for(;line;line=line->links.next){
  if(!(flags&2)&&Kind(line)==1)continue;if(!(short)(flags&4)&&Kind(line)==2)continue;
  if(!CheckInLineBox((float *)line,minimum,maximum))continue;
  if(line->selection.mode==1){
   if(!SearchLine(out,normal,&line->selection,rayStart,rayEnd,0))continue;
   if(line->selection.closed==1&&ioEdge)return 1;
   return 1u<<line->selection.closed;
  }else{
   for(i=0;i<line->selection.mode;i++){
    if(!CheckInLineBoxs(line,minimum,maximum,i,radius))continue;
    if(SearchLine(out,normal,&line->selection,rayStart,rayEnd,i))return 1u<<line->selection.closed;
   }
  }
 }
 sdk_copy16(out,savedPoint);
 return 128;
 }
 return 0;
}
