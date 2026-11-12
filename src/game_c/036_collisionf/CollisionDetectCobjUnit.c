#include "ee_macros.h"
typedef struct __attribute__((aligned(16))) {float component[4];} Vector;
typedef struct {unsigned char prefix[0x16];unsigned short flags;unsigned char gap[0x28];Vector minimum,maximum;} CollisionObject;
typedef struct Link {struct Link *next;CollisionObject *object;} Link;
typedef struct {unsigned int field0;Link *heads[4];unsigned char tail[12];} Cell;
extern Cell fieldObj[16][16];extern Vector radiusVectorS;
extern int fptosi(float);
static inline int Overlaps(const Vector *minimum,const Vector *maximum,const CollisionObject *object){
 if(maximum->component[0]<object->minimum.component[0])return 0;
 if(object->maximum.component[0]<minimum->component[0])return 0;
 if(maximum->component[2]<object->minimum.component[2])return 0;
 if(object->maximum.component[2]<minimum->component[2])return 0;
 return 1;
}
int CollisionDetectCobjUnit(const Vector *start,const Vector *end){
 Vector minimum,maximum,center;float x,z;int i,cellX,cellZ,quarter;Link *link;
 if(start->component[0]==end->component[0] && start->component[2]==end->component[2])return 0;
 z=start->component[2];
 sdk_copy16(&minimum,start);sdk_copy16(&maximum,end);
 x=start->component[0];
 for(i=0;i<3;++i){if(minimum.component[i]>end->component[i])minimum.component[i]=end->component[i];if(maximum.component[i]<start->component[i])maximum.component[i]=start->component[i];}
 cellX=fptosi(x/5000.0f);cellZ=fptosi(z/5000.0f);
 if(cellX<0 || cellX>=16 || cellZ<0 || cellZ>=16)return 0;
 center.component[0]=((float)cellX+0.5f)*5000.0f;center.component[2]=((float)cellZ+0.5f)*5000.0f;
 if(x<center.component[0]){if(z<center.component[2])quarter=0;else quarter=2;}
 else{if(z<center.component[2])quarter=1;else quarter=3;}
 link=fieldObj[cellZ][cellX].heads[quarter];if(!link)return 0;
 sdk_sub_vector(&minimum,&minimum,&radiusVectorS);sdk_add_vector(&maximum,&maximum,&radiusVectorS);
 do{CollisionObject *object=link->object;if(object){unsigned int flags=object->flags;if((flags&2)&&(flags&1)){if(Overlaps(&minimum,&maximum,object))return 1;}}link=link->next;}while(link);
 return 0;
}
