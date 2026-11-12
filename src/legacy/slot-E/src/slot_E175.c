extern char Stg_tex0_buff[],*Stg_basep,*Stg_objp,*Stg_free_objp,*Stg_tanip,*Stg_vanip,*Stg_texinfp,*Stg_wtrp;
extern void load_stage_texture(int,void*);extern int SetSectorReadList(unsigned,unsigned,void*);
void load_stage_graph_data(int stage){
int base[8][4]={{26150,355,0,0},{18641,318,0,0},{36162,342,0,0},{39835,315,0,0},{32507,320,0,0},{22303,367,0,0},{42899,315,0,0},{29033,353,0,0}};
int objects[8][4]={{26505,853,0,0},{18959,1732,0,0},{36504,1095,0,0},{40150,911,0,0},{32827,390,0,0},{22670,952,0,0},{43214,959,0,0},{29386,1057,0,0}};
int free_objects[8][4]={{27752,458,0,0},{21091,478,0,0},{37915,624,0,0},{41420,570,0,0},{33602,1004,0,0},{24028,913,0,0},{44532,309,0,0},{30824,597,0,0}};
int tani[8][4]={{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{25638,1,0,0},{0,0,0,0},{32118,1,0,0}};
int vani[8][4]={{28874,21,0,0},{22196,17,0,0},{0,0,0,0},{42504,1,0,0},{34981,4,0,0},{25640,2,0,0},{45566,1,0,0},{0,0,0,0}};
int water[8][4]={{28952,81,0,0},{0,0,0,0},{39411,424,0,0},{42566,333,0,0},{35065,1097,0,0},{25713,437,0,0},{45632,201,0,0},{32182,325,0,0}};
load_stage_texture(stage,Stg_tex0_buff);
SetSectorReadList(base[stage][0],base[stage][1],&Stg_basep);
Stg_texinfp=Stg_basep+0x97e18;
Stg_objp=0;SetSectorReadList(objects[stage][0],objects[stage][1],&Stg_objp);
Stg_free_objp=0;SetSectorReadList(free_objects[stage][0],free_objects[stage][1],&Stg_free_objp);
Stg_tanip=0;if(tani[stage][0])SetSectorReadList(tani[stage][0],tani[stage][1],&Stg_tanip);
Stg_vanip=0;if(vani[stage][0])SetSectorReadList(vani[stage][0],vani[stage][1],&Stg_vanip);
Stg_wtrp=0;if(water[stage][0])SetSectorReadList(water[stage][0],water[stage][1],&Stg_wtrp);
}
