struct Def146{unsigned char pad[18],kind;};
struct Unit146{
 unsigned char pad0[30],fromx,fromy,pad1[2],tox,toy,pad2[2],dead,bit,pad3[4];
 unsigned short hp0,hp1;
 unsigned char team,pad4[2],moraleType,pad5[2],flags,pad6[2],deadSet,pad7[18];
 struct Def146*definition;
};
struct Cell146{unsigned char departure[2],arrival[2],pad0[4],count[2],pad1[2];unsigned mask;};
extern struct Cell146 map_info[256];
extern void set_situation_morale_dead(struct Unit146*,int),close_io_field(struct Unit146*);
static __inline__ void clear_flag230(struct Cell146*c,unsigned bit){c->mask&=(1U<<bit)^0x1ffffff;}
void dead_check(struct Unit146*p,int skip){
 if(p->dead)return;
 if(!skip){set_situation_morale_dead(p,p->moraleType);if(p->definition->kind==5)close_io_field(p);}
 p->hp0=p->hp1=0;p->deadSet=1;
 map_info[p->fromx*16+p->fromy].count[p->team]--;
 if(p->flags&1)map_info[p->tox*16+p->toy].departure[p->team]--;
 else if(p->flags&2)map_info[p->tox*16+p->toy].arrival[p->team]--;
 clear_flag230(&map_info[p->tox*16+p->toy],p->bit);
}
