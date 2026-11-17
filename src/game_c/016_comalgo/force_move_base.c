struct Unit233{float x,z,prevx,prevz,targetx,targetz;unsigned char pad0[6],from[2],pad1[2],dest[2],pad2[3],bit,pad3[8],team,mask,pad4[4],flags;};
struct Cell233{unsigned char departure[2],arrival[2],pad[8];unsigned mask;};
extern struct Cell233 map_info[256];
extern unsigned char field_wall_data[33][33];
extern int fptosi(float) __attribute__((const));
extern void can_put_base_block(signed char*,unsigned char);
void force_move_base(struct Unit233*p){
 struct Cell233*here,*old;signed char point[2];
 if((field_wall_data[p->from[0]*2+1][p->from[1]*2+1]&4)&&p->mask!=4)return;
 {
  unsigned int from=(p->from[0]*16+p->from[1])*sizeof *map_info;
  unsigned int to=(p->dest[0]*16+p->dest[1])*sizeof *map_info;
  old=(struct Cell233*)((char*)map_info+to);
  here=(struct Cell233*)((char*)map_info+from);
 }
 point[0]=fptosi(p->x)/1000;point[1]=fptosi(p->z)/1000;
 can_put_base_block(point,p->flags);
 p->dest[0]=p->from[0];p->dest[1]=p->from[1];
 if(p->flags&1)old->departure[p->team]--;else if(p->flags&2)old->arrival[p->team]--;
 old->mask&=(1U<<p->bit)^0x1ffffff;
 if(p->flags&1)here->departure[p->team]++;else if(p->flags&2)here->arrival[p->team]++;
 p->bit=point[0]%5*5+point[1]%5;
 p->targetx=p->dest[0]*5000.0f+(p->bit/5)*1000.0f+500.0f;
 p->targetz=p->dest[1]*5000.0f+(p->bit%5)*1000.0f+500.0f;
 here->mask|=1U<<p->bit;
}
