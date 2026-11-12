typedef unsigned long long u64;
extern u64 RAMWA_B_TEX,RAMWA_R_TEX,RAMWA_G_TEX,RAMWA_P_TEX,RAMWA_C_TEX,RAMWA_Y_TEX;
extern void init_rambuWA_0(void*,void*,u64),init_rambuWA_1(void*,void*,u64),init_rambuWA_2(void*,void*,u64),init_rambuWA_3(void*,void*,u64);
void init_rambuWA(void*pos,void*rot,int type){u64 texture;switch(type){case 0:texture=RAMWA_B_TEX;break;case 1:texture=RAMWA_R_TEX;break;case 2:texture=RAMWA_G_TEX;break;case 3:texture=RAMWA_P_TEX;break;case 4:texture=RAMWA_C_TEX;break;case 5:default:texture=RAMWA_Y_TEX;break;}init_rambuWA_0(pos,rot,texture);init_rambuWA_1(pos,rot,texture);init_rambuWA_2(pos,rot,texture);init_rambuWA_3(pos,rot,texture);}
