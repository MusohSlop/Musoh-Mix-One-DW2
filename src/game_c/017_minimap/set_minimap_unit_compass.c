#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define MM_COMPASS_Y 2021.0f
#else
#define MM_COMPASS_Y 2041.0f
#endif
#include "017_minimap.h"
void set_minimap_unit_compass(float angle)
{
 MiniVector corner,rotated;
 MiniFixed fixed;
 MiniMatrix matrix;
 CompassPacket *packet=&compass[MM_BUFFER];
 CompassGif *gif=&packet->gif;
 ee_unit_matrix(&matrix);
 ee_vu0_rot_matrix_z(&matrix,&matrix,angle);
 corner.v[0]=-16.0f;corner.v[1]=-16.0f;corner.v[2]=0.0f;corner.v[3]=1.0f;
 sceVu0ApplyMatrix(&rotated,&matrix,&corner);
 corner.v[0]=rotated.v[0]+2344.0f;corner.v[1]=rotated.v[1]*0.5f+MM_COMPASS_Y;
 sceVu0FTOI4Vector(&fixed,&corner);
 gif->vertex[0].x=fixed.v[0];gif->vertex[0].y=fixed.v[1];gif->vertex[0].z=0xffff;
 corner.v[0]=16.0f;corner.v[1]=-16.0f;corner.v[2]=0.0f;corner.v[3]=1.0f;
 sceVu0ApplyMatrix(&rotated,&matrix,&corner);
 corner.v[0]=rotated.v[0]+2344.0f;corner.v[1]=rotated.v[1]*0.5f+MM_COMPASS_Y;
 sceVu0FTOI4Vector(&fixed,&corner);
 gif->vertex[1].x=fixed.v[0];gif->vertex[1].y=fixed.v[1];gif->vertex[1].z=0xffff;
 corner.v[0]=-16.0f;corner.v[1]=16.0f;corner.v[2]=0.0f;corner.v[3]=1.0f;
 sceVu0ApplyMatrix(&rotated,&matrix,&corner);
 corner.v[0]=rotated.v[0]+2344.0f;corner.v[1]=rotated.v[1]*0.5f+MM_COMPASS_Y;
 sceVu0FTOI4Vector(&fixed,&corner);
 gif->vertex[2].x=fixed.v[0];gif->vertex[2].y=fixed.v[1];gif->vertex[2].z=0xffff;
 corner.v[0]=16.0f;corner.v[1]=16.0f;corner.v[2]=0.0f;corner.v[3]=1.0f;
 sceVu0ApplyMatrix(&rotated,&matrix,&corner);
 corner.v[0]=rotated.v[0]+2344.0f;corner.v[1]=rotated.v[1]*0.5f+MM_COMPASS_Y;
 sceVu0FTOI4Vector(&fixed,&corner);
 gif->vertex[3].x=fixed.v[0];gif->vertex[3].y=fixed.v[1];gif->vertex[3].z=0xffff;
 gif->vertex[0].rgbaq=(gif->vertex[0].rgbaq&0xffffffff00ffffffULL)|((u64)(mm_data.alpha*128/30)<<24);
 gif->vertex[1].rgbaq=(gif->vertex[1].rgbaq&0xffffffff00ffffffULL)|((u64)(mm_data.alpha*128/30)<<24);
 gif->vertex[2].rgbaq=(gif->vertex[2].rgbaq&0xffffffff00ffffffULL)|((u64)(mm_data.alpha*128/30)<<24);
 gif->vertex[3].rgbaq=(gif->vertex[3].rgbaq&0xffffffff00ffffffULL)|((u64)(mm_data.alpha*128/30)<<24);
}
