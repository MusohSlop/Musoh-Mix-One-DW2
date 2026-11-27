#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define MM_Y0 1920.0f
#else
#define MM_Y0 1940.0f
#endif
#include "017_minimap.h"
void set_minimap_unit(void)
{
 float origin[2];
 MiniVector rotation,vector;
 MiniMatrix matrix;
 float *data=mini_map_data[mm_data.size];
 origin[0]=data[2]+1728.0f+data[0]*0.5f;
 origin[1]=data[3]+MM_Y0+data[1]*0.5f;
 GetViewRotStability(&rotation);
 rotation.v[1]=-rotation.v[1];
 ee_unit_matrix(&matrix);
 vector.v[0]=1.0f;vector.v[1]=2.0f;vector.v[2]=1.0f;vector.v[3]=1.0f;
 ScaleMatrix(&matrix,&vector);
 ee_vu0_rot_matrix_z(&matrix,&matrix,rotation.v[1]);
 vector.v[0]=1.0f;vector.v[1]=0.5f;vector.v[2]=1.0f;vector.v[3]=1.0f;
 ScaleMatrix(&matrix,&vector);
 vector.v[0]=origin[0];vector.v[1]=origin[1];vector.v[2]=0.0f;vector.v[3]=0.0f;
 sceVu0TransMatrix(&matrix,&matrix,&vector);
 set_minimap_unit_map(origin,rotation.v[1]);
 set_minimap_unit_unit(origin,&matrix);
 set_minimap_unit_compass(rotation.v[1]);
}
