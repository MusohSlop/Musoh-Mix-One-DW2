typedef struct {float x,y;} P; extern struct { unsigned char prefix[0xf0]; P position[32][8]; int count; unsigned char rest[0x11c]; } situation_data;
void set_situation_data_pos(int index,float x,float y){situation_data.position[index][situation_data.count].x=x;situation_data.position[index][situation_data.count].y=y;situation_data.count++;}
