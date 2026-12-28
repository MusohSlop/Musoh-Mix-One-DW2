extern void set_fog_param(float,float);
extern float Far_plus;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void dw2_mod_fog_game(void);
void set_sight_stage_range(float near_value,float far_value)
{
    set_fog_param(near_value,far_value);
    Far_plus=far_value-5000.0f;
    dw2_mod_fog_game();
}
#else
void set_sight_stage_range(float near_value,float far_value){set_fog_param(near_value,far_value);Far_plus=far_value-5000.0f;}
#endif
