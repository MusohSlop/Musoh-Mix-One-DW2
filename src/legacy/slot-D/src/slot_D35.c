struct Shadow35 {unsigned char pad[0x380];};
extern struct Shadow35 Object_shadow[32];
extern void InitShadow(void*,float);
extern void *Stg_free_objp;
extern unsigned long long Stg_tex0_buff[90];
struct Main35 {unsigned char pad[0x3e91];unsigned char stage;unsigned char tail[14];};
extern struct Main35 maindata;
extern void init_all_free_object_data(void*,void*),init_texture_anim(void),init_vertex_anim(void*),init_water_object(int,void*),init_sight_stage_range(void),init_stage_transparent_gobp(void),link_van_with_gob(void);
void init_stage_graph_data(void){int i;struct Shadow35*p;init_all_free_object_data(Stg_free_objp,Stg_tex0_buff);init_texture_anim();init_vertex_anim(Stg_tex0_buff);init_water_object(maindata.stage,Stg_tex0_buff);init_sight_stage_range();init_stage_transparent_gobp();link_van_with_gob();p=Object_shadow;for(i=31;i>=0;i--,p++)InitShadow(p->pad+16,100.0f);}
