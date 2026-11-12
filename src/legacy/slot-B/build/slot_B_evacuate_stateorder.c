typedef struct Meta{unsigned char p[6],cell;}Meta;
typedef struct Group{unsigned char p[0x10];float target[2],angle;unsigned char dir,p1,x,z;unsigned char p2[6],active,p3[7];unsigned short flags;unsigned char p4[3],mode,p5[2],speed,p6[0x15];Meta*meta;}Group;
extern int check_base_pos(Group*),get_move_target(Group*,float*,int);extern void move_base(Group*,unsigned char*,int),move_to_target(Group*,int);
static __inline__ float normalize(float x){if(x>3.1415927410125732f)x-=6.2831854820251465f;else if(x<=-3.1415927410125732f)x+=6.2831854820251465f;return x;}
void evacuate_algo(Group*g){unsigned char out[2];if(check_base_pos(g)){if((g->meta->cell>>4)==g->x&&(g->meta->cell&15)==g->z){g->flags=0;g->mode=255;g->active=0;}else{g->angle=normalize(g->dir*45.0f*3.1415927410125732f/180.0f);move_base(g,out,0);}}else if(!get_move_target(g,g->target,0))move_base(g,&g->x,0);else move_to_target(g,g->speed);}
