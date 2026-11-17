/* Draft imported from legacy /tmp/claude-0/-home-user-HWDE-decomp/c508ecbf-d377-5b40-9ebe-3b4f4d7fde18/scratchpad/cl.c (wave 2, n5c). */
#include "ee_macros.h"
typedef float LineVector[4] __attribute__((aligned(16)));
struct Line {void *previous;struct Line *next;unsigned char unknown[48];unsigned short count,type;};
struct CollisionNode {struct CollisionNode *next;void *object;};
struct LineCell {void *fobj;struct CollisionNode *cobj[4];void *vertex;struct Line *line;void *uline;};
extern struct LineCell fieldObj[16][16];
extern unsigned short collAttr;
extern int ioEdge;
extern LineVector radiusVectorS,radiusVectorL;
extern int fptosi(float);
extern unsigned char CheckInLineBox(float*,float*,float*);
extern unsigned char CheckInLineBoxs(const void*,const float*,const float*,int,float);
extern int SearchLine(float*,float*,struct Line*,const float*,const float*,int);
extern int CollisionDetectCobj(float*,float*,const float*,const float*,struct CollisionNode*,int);
int CollisionDetectLine(float *out,float *normal,const float *start,const float *end,short flags) {
 LineVector rayStart,rayEnd,savedPoint,minimum,maximum,center;
 float endX,endZ,radius;
 int x,z,quadrant,large,i;
 struct Line *line;
 struct CollisionNode *cobjs;
 if(start[0]==end[0]&&start[1]==end[1]&&start[2]==end[2])return 0;
 endZ=end[2];endX=end[0];
 x=fptosi(endX/5000.0f);z=fptosi(endZ/5000.0f);
 if((unsigned)x>=16||z<0||z>=16)return 0;
 line=fieldObj[z][x].line;
 sdk_copy16(rayStart,start);sdk_copy16(rayEnd,end);
 center[2]=(z+0.5f)*5000.0f;
 rayEnd[1]=rayStart[1]=start[1]-5.0f;
 center[0]=(x+0.5f)*5000.0f;
 if(endX<center[0])quadrant=endZ<center[2]?0:2;
 else quadrant=endZ<center[2]?1:3;
 radius=50.0f;
 collAttr=flags;large=flags&4;
 cobjs=fieldObj[z][x].cobj[quadrant];
 if(large)radius=100.0f;
 if(!line){
  if(!cobjs)return 0;
  if(CollisionDetectCobj(out,normal,rayStart,rayEnd,cobjs,1))return 1;
  return 0;
 }
 sdk_copy16(minimum,start);sdk_copy16(maximum,end);
 {
  float *lo=minimum,*hi=maximum;
  const float *a=start,*b=end;
  for(i=2;i>=0;i--,lo++,b++,hi++,a++){
   if(*lo>*b)*lo=*b;
   if(*hi<*a)*hi=*a;
  }
 }
 if(large){EE_VSUB_XYZW(minimum,minimum,radiusVectorL);EE_VADD_XYZW(maximum,maximum,radiusVectorL);}
 else{EE_VSUB_XYZW(minimum,minimum,radiusVectorS);EE_VADD_XYZW(maximum,maximum,radiusVectorS);}
 for(;line;line=line->next){
  if(!(flags&2)&&line->type==1)continue;
  if(!(short)large&&line->type==2)continue;
  if(!CheckInLineBox((float *)line,minimum,maximum))continue;
  if(line->count==1){
   int mode;
   if(!SearchLine(out,normal,line,rayStart,rayEnd,0))continue;
   sdk_copy16(rayEnd,out);sdk_copy16(savedPoint,out);
   mode=(unsigned short)(line->type-1)>1;
   if(!cobjs||!CollisionDetectCobj(out,normal,rayStart,rayEnd,cobjs,mode))sdk_copy16(out,savedPoint);
   if(line->type==1&&ioEdge)return 1;
   return 1u<<line->type;
  }else{
   for(i=0;i<line->count;i++){
    int mode;
    if(!CheckInLineBoxs(line,minimum,maximum,i,radius))continue;
    if(!SearchLine(out,normal,line,rayStart,rayEnd,i))continue;
    sdk_copy16(rayEnd,out);sdk_copy16(savedPoint,out);
    mode=0;
    if((unsigned short)(line->type-1)>1)mode=1;
    if(cobjs&&CollisionDetectCobj(out,normal,rayStart,rayEnd,cobjs,mode))return 1u<<line->type;
    sdk_copy16(out,savedPoint);
    return 1u<<line->type;
   }
  }
 }
 if(!cobjs)return 0;
 if(!CollisionDetectCobj(out,normal,rayStart,rayEnd,cobjs,1))return 0;
 sdk_copy16(rayEnd,out);sdk_copy16(savedPoint,out);
 sdk_copy16(minimum,rayStart);sdk_copy16(maximum,rayEnd);
 {
  float *lo=minimum,*hi=maximum;
  const float *a=start,*b=end;
  for(i=2;i>=0;i--,lo++,b++,hi++,a++){
   if(*lo>*b)*lo=*b;
   if(*hi<*a)*hi=*a;
  }
 }
 if(large){EE_VSUB_XYZW(minimum,minimum,radiusVectorL);EE_VADD_XYZW(maximum,maximum,radiusVectorL);}
 else{EE_VSUB_XYZW(minimum,minimum,radiusVectorS);EE_VADD_XYZW(maximum,maximum,radiusVectorS);}
 line=fieldObj[z][x].line;
 for(;line;line=line->next){
  if(!(flags&2)&&line->type==1)continue;
  if(!(short)large&&line->type==2)continue;
  if(!CheckInLineBox((float *)line,minimum,maximum))continue;
  if(line->count==1){
   if(!SearchLine(out,normal,line,rayStart,rayEnd,0))continue;
   if(line->type==1&&ioEdge)return 1;
   return 1u<<line->type;
  }else{
   for(i=0;i<line->count;i++){
    if(!CheckInLineBoxs(line,minimum,maximum,i,radius))continue;
    if(SearchLine(out,normal,line,rayStart,rayEnd,i))return 1u<<line->type;
   }
  }
 }
 sdk_copy16(out,savedPoint);
 return 128;
}
