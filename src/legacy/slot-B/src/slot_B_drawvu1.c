typedef struct VuPart {unsigned char pad[0xaf6];unsigned short active;} VuPart;
extern int gGameMode;
extern void particle_matrix_send(void*,void*);
extern void send_myself_vu1(void*,void*);
void draw_vu1_part(VuPart*p,void*context){if((gGameMode&2)&&!p->active)return;particle_matrix_send(p,context);send_myself_vu1(p,context);}
