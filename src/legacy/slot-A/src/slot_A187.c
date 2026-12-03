typedef unsigned char u8;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[8];signed char row,col;char pad2[13];u8 kind;char pad3[4];u8 dead;char pad4[83]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; char dw2_pad4_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_dw2_pad4_8c_90[272];char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float x,y,z;} Unit;
#else
typedef struct {char pad[8];signed char row,col;char pad2[13];u8 kind;char pad3[4];u8 dead;char pad4[387];float x,y,z;} Unit;
#endif
typedef struct {char pad[192];Unit *unit;int visible,timer;float distance;} Buff;
extern struct {char pad[384];Unit*unit;int visible;} player_buff;extern Buff player_buff_child[8],unit_buff[324];extern u8 field_wall_data[33][33];extern void set_u_info(void);
void move_minimap_unit_unit(void){float delta[2];int i;Buff*b;if(!player_buff.unit->dead)player_buff.visible=1;else player_buff.visible=0;b=player_buff_child;for(i=0;i<8;i++,b++){Unit*u=b->unit;if(!u->dead){delta[0]=u->x-player_buff.unit->x;delta[1]=u->z-player_buff.unit->z;b->distance=delta[0]*delta[0]+delta[1]*delta[1];if(!(b->distance>25000000.0f))b->visible=1;else b->visible=0;}else b->visible=0;}set_u_info();b=unit_buff;for(i=0;i<324;i++,b++){Unit*u=b->unit;if(u&&!u->dead&&!(field_wall_data[u->row*2+1][u->col*2+1]&4)){delta[0]=u->x-player_buff.unit->x;delta[1]=u->z-player_buff.unit->z;b->distance=delta[0]*delta[0]+delta[1]*delta[1];if(!(b->distance>25000000.0f)){b->visible=1;if(u->kind<5)b->timer=(b->timer+1)%120;}else b->visible=0;}else b->visible=0;}}
