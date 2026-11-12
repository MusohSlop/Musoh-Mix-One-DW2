struct Cell227{unsigned char departures[2],arrivals[2],pad[4],groups[2],units[2];unsigned mask;};
struct Def227{unsigned char pad[18],active;};
struct Group227{unsigned char pad0[30],from[2],pad1[2],dest[2],pad2[2],units,bit,pad3[14],flags,pad4[2],dead,pad5[18];struct Def227*definition;};
extern struct Cell227 map_info[256];
extern struct Group227 group_info[2][255];
static __inline__ void set_flag229(struct Cell227*c,unsigned bit){c->mask|=1<<bit;}
void set_map_info(void){
 int i,j,k;struct Cell227*cell=map_info;struct Group227*g;
 for(i=0;i<16;i++)for(j=0;j<16;j++,cell++){
  for(k=0;k<2;k++){cell->groups[k]=0;cell->units[k]=0;cell->departures[k]=0;cell->arrivals[k]=0;}
  cell->mask=0;
 }
 g=&group_info[0][0];
 for(i=0;i<2;i++)for(j=0;j<255;j++,g++){
  if(!g->dead&&g->definition->active){
   int depart=g->flags&1,arrive=g->flags&2;
   map_info[g->from[0]*16+g->from[1]].groups[i]++;
   map_info[g->from[0]*16+g->from[1]].units[i]+=g->units;
   if(depart)map_info[g->dest[0]*16+g->dest[1]].departures[i]++;
   else if(arrive)map_info[g->dest[0]*16+g->dest[1]].arrivals[i]++;
   set_flag229(&map_info[g->dest[0]*16+g->dest[1]],g->bit);
  }
 }
}
