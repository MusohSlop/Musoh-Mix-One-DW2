extern void set_fog_param(float,float);
extern float Far_plus;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC, DRAW DISTANCE (0x2543ac): while it is in force the fog range an effect or event asks for is not set
   (port/src/mods.c keeps it, for when the modification is switched off) */
extern int dw2_mod_far;extern float dw2_mod_fog[2];
void set_sight_stage_range(float near_value,float far_value){if(dw2_mod_far){dw2_mod_fog[0]=near_value;dw2_mod_fog[1]=far_value;}else set_fog_param(near_value,far_value);Far_plus=far_value-5000.0f;}
#else
void set_sight_stage_range(float near_value,float far_value){set_fog_param(near_value,far_value);Far_plus=far_value-5000.0f;}
#endif
