typedef struct Cell{unsigned char data[24];}Cell;
extern int Draw_cell[4];extern Cell*Stg_basep;extern void mark_field2(Cell*,float,float);
void base_cell_clip(void){float fz,fx;int z=Draw_cell[2];Cell*p=Stg_basep;p+=Draw_cell[0]+z*161;fz=z*500.0f;fx=Draw_cell[0]*500.0f;for(;z<=Draw_cell[3];z++,p+=161,fz+=500.0f)mark_field2(p,fx,fz);}
