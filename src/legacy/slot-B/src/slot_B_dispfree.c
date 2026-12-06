extern void free(void *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the drawing state (set_draw_model.c's Draw) starts with two words that are not pointers; its coordinates and
   two buffers follow the pointer after them. With unknown[3] the 64-bit view put `data` on the first buffer and the
   textures on the second and on the motion, which it freed (OptionEnd's motion is not even on the heap: the heap
   took the program's own memory as its top, and the next large read found no room, 2026-12-06). */
typedef struct DispData {char pad0[8];void *unknown8;void *data;void *texture[2];} DispData;
#else
typedef struct DispData {void *unknown[3];void *data;void *texture[2];} DispData;
#endif
void FreeDispData(DispData *p){int i;void **texture;if(p->data)free(p->data);texture=p->texture;for(i=1;i>=0;i--,texture++)if(*texture)free(*texture);}
