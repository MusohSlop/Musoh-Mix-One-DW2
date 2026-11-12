extern void set_fog_param(float,float);
extern float Far_plus;
void set_sight_stage_range(float near_value,float far_value){set_fog_param(near_value,far_value);Far_plus=far_value-5000.0f;}
