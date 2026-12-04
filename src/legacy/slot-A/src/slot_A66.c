struct Entry {float position[4];char pad[16];float size;float rotation;unsigned char flag;char tail[7];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
struct Effect {char pad[53464];int count;unsigned char flags[20];char gap[16];struct Entry entries[20];};
#else
struct Effect {char pad[0xcd70];int count;unsigned char flags[20];char gap[8];struct Entry entries[20];};
#endif
extern void sceVu0CopyVector(void*,const void*);
void SetIndelible__9CEffect3DPfi(struct Effect *s,float *position,int mode){if(s->count<20){struct Entry *e=&s->entries[s->count];sceVu0CopyVector(e->position,position);if(!mode){e->flag=0;e->size=4.0f;e->rotation=0.0f;s->flags[s->count]=0;}s->count++;}}
