typedef struct Packet{unsigned int p[8];}Packet;
typedef struct Matrix{float m[4][4];}Matrix;
typedef struct Block{unsigned int p[56];}Block;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a vu1-part-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned
   at 0x20 on x86-64 */
typedef struct Part{unsigned char p[8];void*dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned int initial[44];Block blocks[10];unsigned int colors[28];Matrix matrix0;unsigned int p2[4];unsigned int data0[4];Matrix matrix1;unsigned int data1[4];Matrix matrix2;unsigned char p3[20];unsigned short count;}Part;
#else
typedef struct Part{unsigned char p[0x10];unsigned int initial[44];Block blocks[10];unsigned int colors[28];Matrix matrix0;unsigned int p2[4];unsigned int data0[4];Matrix matrix1;unsigned int data1[4];Matrix matrix2;unsigned char p3[20];unsigned short count;}Part;
#endif
extern Packet gVif1Packet[2];extern Matrix GsWSMATRIX,GsWCMATRIX;
extern void sceVif1PkCnt(Packet*,int),sceVif1PkAlign(Packet*,int,int),sceVif1PkAddDataN(Packet*,void*,int),sceVif1PkTerminate(Packet*),GetViewZd(float*),CreateViewingMatrix(Part*,float*),sceVu0CopyMatrix(Matrix*,Matrix*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the batches and the set-up handed to the natives in place of the quadwords copied into the packet
   (port/src/native_stage.c); (the vector unit is gone: nothing is copied into the packet) */
extern int dw2_native_particle_blocks(void*,const void*,int,int),dw2_native_particle_env(void*,const void*,const void*,const void*,const void*);
extern void dw2_native_particle_direct(void*,const unsigned int*);
void send_myself_vu1(Part*p,int index){Packet*q=&gVif1Packet[index];dw2_native_particle_blocks(q,p->blocks[0].p+4,p->count,sizeof(Block));}
void particle_matrix_send(Part*p,int index){float view[4];Packet*q=&gVif1Packet[index];GetViewZd(view);CreateViewingMatrix(p,view);sceVu0CopyMatrix(&p->matrix1,&GsWSMATRIX);sceVu0CopyMatrix(&p->matrix2,&GsWCMATRIX);dw2_native_particle_direct(q,p->initial);dw2_native_particle_env(q,p->colors,&p->matrix1,(const char*)&p->matrix0+16,&p->matrix2);}
#else
void send_myself_vu1(Part*p,int index){Packet*q=&gVif1Packet[index];int i;sceVif1PkCnt(q,0);i=0;sceVif1PkAlign(q,2,0);for(i=0;i<p->count;i++)sceVif1PkAddDataN(q,&p->blocks[i],56);sceVif1PkTerminate(q);}
void particle_matrix_send(Part*p,int index){float view[4];Packet*q=&gVif1Packet[index];GetViewZd(view);CreateViewingMatrix(p,view);sceVu0CopyMatrix(&p->matrix1,&GsWSMATRIX);sceVu0CopyMatrix(&p->matrix2,&GsWCMATRIX);sceVif1PkCnt(q,0);sceVif1PkAlign(q,2,0);sceVif1PkAddDataN(q,p->initial,44);sceVif1PkAddDataN(q,p->colors,28);sceVif1PkAddDataN(q,p->data0,20);sceVif1PkAddDataN(q,&p->matrix0,20);sceVif1PkAddDataN(q,p->data1,20);sceVif1PkTerminate(q);}
#endif
