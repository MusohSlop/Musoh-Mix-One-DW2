typedef unsigned long long u64;
extern u64 PART_BLU,PART_YEL;
extern int check_conv_id(int);
extern void set_conv_goal(int,void*),init_converge_vu1_part(void*,int,u64,int,float,float,float);
void effect_charge_converge_slow(int id,void*pos){if(id<0)return;if(check_conv_id(id))set_conv_goal(id,pos);else init_converge_vu1_part(pos,id,PART_BLU,8,0.4f,2.0f,3.0f);}
void effect_charge_converge_bow(int id,void*pos){if(id<0)return;if(check_conv_id(id))set_conv_goal(id,pos);else init_converge_vu1_part(pos,id,PART_YEL,8,0.18f,1.8f,5.5f);}
