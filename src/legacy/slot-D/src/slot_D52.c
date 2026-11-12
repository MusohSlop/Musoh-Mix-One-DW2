struct Snow52 {unsigned char pad0[0x1f6];unsigned short alpha;unsigned char pad1[0x5c];float nearRange,farRange;};
extern void set_sight_stage_range(float,float);
void _UpDateSnowEnv(struct Snow52 *p,float intensity){p->alpha=(unsigned char)(unsigned int)(intensity*48.0f);set_sight_stage_range(p->nearRange-(p->nearRange-1500.0f)*intensity,p->farRange-(p->farRange-3000.0f)*intensity);}
