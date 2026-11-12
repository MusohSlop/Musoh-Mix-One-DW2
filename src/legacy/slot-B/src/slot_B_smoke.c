typedef struct Smoke {unsigned char pad[0x1b8];float angle;unsigned char pad2[0x48];unsigned short frame,first,end;} Smoke;
extern void Setsheet_objST(void*),UnlinkList(void*);
void set_smoke(Smoke*p){Setsheet_objST(p);p->angle+=3.1415927f/64.0f;if(p->angle>3.1415927f)p->angle-=6.2831855f;else if(p->angle < -3.1415927f)p->angle+=6.2831855f;p->frame++;if(p->frame>=p->end)UnlinkList(p);}
