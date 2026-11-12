#include "ee_macros.h"
typedef struct MiniVector {float v[4];} MiniVector __attribute__((aligned(16)));
typedef struct MiniMatrix {float m[4][4];} MiniMatrix __attribute__((aligned(16)));
typedef struct MiniMapData {int toggle,enabled,size,force;} MiniMapData;
extern MiniMapData mm_data;
extern float mini_map_data[][4];
extern void GetViewRotStability(MiniVector*);
extern void ScaleMatrix(MiniMatrix*,MiniVector*);
extern void sceVu0TransMatrix(MiniMatrix*,MiniMatrix*,MiniVector*);
extern void set_minimap_unit_map(float*,float);
extern void set_minimap_unit_unit(float*,MiniMatrix*);
extern void set_minimap_unit_compass(float);
void set_minimap_unit(void)
{
 float origin[2];
 MiniVector rotation,vector;
 MiniMatrix matrix;
 float *data=mini_map_data[mm_data.size];
 origin[0]=data[2]+1728.0f+data[0]*0.5f;
 origin[1]=data[3]+1940.0f+data[1]*0.5f;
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
