struct Main689{unsigned char pad[0x3e91],stage;};
extern struct Main689 maindata;
extern float cof_buff[8][12],Light_cof[4][4];
void init_light_cof(int flags){int i;int st=maindata.stage;for(i=0;i<3;i++){if(flags&1)Light_cof[0][i]=cof_buff[st][i];if(flags&2)Light_cof[1][i]=cof_buff[st][i+3];if(flags&4)Light_cof[2][i]=cof_buff[st][i+6];if(flags&8)Light_cof[3][i]=cof_buff[st][i+9];}}
