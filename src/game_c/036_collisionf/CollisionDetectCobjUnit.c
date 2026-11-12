#include "ee_macros.h"
#include "036_collisionf.h"

static __inline__ int Overlaps(const CVector *minimum,const CVector *maximum,const CollisionObject *object){
 if(maximum->v[0]<object->minimum[0])return 0;
 if(object->maximum[0]<minimum->v[0])return 0;
 if(maximum->v[2]<object->minimum[2])return 0;
 if(object->maximum[2]<minimum->v[2])return 0;
 return 1;
}
int CollisionDetectCobjUnit(const CVector *start,const CVector *end){
 CVector minimum,maximum,center;float x,z;int i,cellX,cellZ,quarter;CollisionNode *link;
 if(start->v[0]==end->v[0] && start->v[2]==end->v[2])return 0;
 z=start->v[2];
 ee_copy16(&minimum,start);ee_copy16(&maximum,end);
 x=start->v[0];
 for(i=0;i<3;++i){if(minimum.v[i]>end->v[i])minimum.v[i]=end->v[i];if(maximum.v[i]<start->v[i])maximum.v[i]=start->v[i];}
 cellX=fptosi(x/5000.0f);cellZ=fptosi(z/5000.0f);
 if(cellX<0 || cellX>=16 || cellZ<0 || cellZ>=16)return 0;
 center.v[0]=((float)cellX+0.5f)*5000.0f;center.v[2]=((float)cellZ+0.5f)*5000.0f;
 if(x<center.v[0]){if(z<center.v[2])quarter=0;else quarter=2;}
 else{if(z<center.v[2])quarter=1;else quarter=3;}
 link=fieldObj[cellZ][cellX].list[quarter];if(!link)return 0;
 ee_vsub_xyzw(&minimum,&minimum,&radiusVectorS);ee_vadd_xyzw(&maximum,&maximum,&radiusVectorS);
 do{CollisionObject *object=link->object;if(object){unsigned int flags=object->flags;if((flags&2)&&(flags&1)){if(Overlaps(&minimum,&maximum,object))return 1;}}link=link->next;}while(link);
 return 0;
}
