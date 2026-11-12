struct Cell175{unsigned char pad[22];unsigned short flags;};
extern struct Cell175*Stg_basep;
extern void sceVu0ScaleVector(float*,float*,float),sceVu0FTOI0Vector(int*,float*);
unsigned short get_stage_cell_flag(float*position){
 float scaled[4];int cell[4];
 sceVu0ScaleVector(scaled,position,0.002f);
 sceVu0FTOI0Vector(cell,scaled);
 {int index=cell[0]+cell[2]*161;struct Cell175 *result=Stg_basep+index;return result->flags;}
}
