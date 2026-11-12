typedef struct { char pad[5330]; short a; short b; char pad2[10]; } Group;
extern Group *unit_group;
void init_unit_group(void){int i;for(i=0;i<145;i++){unit_group[i].a=255;unit_group[i].b=1;}}
