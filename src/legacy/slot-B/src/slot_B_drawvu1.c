#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a vu1-part-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned
   at 0x20 on x86-64 */
typedef struct VuPart {unsigned char pad[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_pad10[0xae6];unsigned short active;} VuPart;
#else
typedef struct VuPart {unsigned char pad[0xaf6];unsigned short active;} VuPart;
#endif
extern int gGameMode;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the context is the frame parity, an int (draw_List_control; src/game_c/035_particle/draw_vu1_part.c) */
extern void particle_matrix_send(void*,int);
extern void send_myself_vu1(void*,int);
void draw_vu1_part(VuPart*p,int context){if((gGameMode&2)&&!p->active)return;particle_matrix_send(p,context);send_myself_vu1(p,context);}
#else
extern void particle_matrix_send(void*,void*);
extern void send_myself_vu1(void*,void*);
void draw_vu1_part(VuPart*p,void*context){if((gGameMode&2)&&!p->active)return;particle_matrix_send(p,context);send_myself_vu1(p,context);}
#endif
