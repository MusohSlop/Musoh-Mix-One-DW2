typedef struct Sun {unsigned char pad[0x1b8];float angle;unsigned char pad2[0x40];unsigned short age;} Sun;
extern void UnlinkList(void*);
extern void GetViewRot(float*);
extern float normalize_ang(float);
void set_sun(Sun*s){if(s->age>=2)UnlinkList(s);else{float rot[4];s->age++;GetViewRot(rot);s->angle=normalize_ang(rot[0]+rot[0]);}}
