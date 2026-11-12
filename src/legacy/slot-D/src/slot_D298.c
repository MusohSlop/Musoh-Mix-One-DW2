typedef unsigned int U;
typedef unsigned int Q __attribute__((mode(TI)));
struct Packet297{U *data;int qwc;U pad;unsigned short pad2,texture;};
struct Collision297{char pad0[16];float radius;char pad1[12];float matrix[16];};
struct Cloth297{char pad0[24];U count0,count1,count2;char pad1[8];Q *buf0,*buf1,*buf2,*buf3,*buf4;struct Packet297*packets;struct Collision297*collisions;};
extern void *__aml__7CVectorRC7CMatrix(float*,float*);
extern void sceVu0AddVector(float*,float*,float*);
struct Cloth297*Create__10CClothDataPUI80i(Q*raw,int texture){
 struct Cloth297*d=(struct Cloth297*)raw;U i,j;struct Packet297*p;struct Collision297*c;
 d->buf0=raw+(U)d->buf0;d->buf1=raw+(U)d->buf1;d->buf4=raw+(U)d->buf4;
 d->buf2=raw+(U)d->buf2;d->buf3=raw+(U)d->buf3;
 d->packets=(struct Packet297*)(raw+(U)d->packets);d->collisions=(struct Collision297*)(raw+(U)d->collisions);
 p=d->packets;
 for(i=0;i<d->count0+d->count1;i++,p++){
  int n;p->data=(U*)(raw+(U)p->data);p->texture+=texture;n=p->data[1]&32767;
  if(!n)n=p->data[4]&32767;p->qwc=(n*3+10)/4;
 }
 c=d->collisions;
 for(j=0;j<d->count2;j++,c++){
  float v[4];c->radius*=0.5f;v[0]=c->radius;v[1]=0;v[2]=0;v[3]=0;
  __aml__7CVectorRC7CMatrix(v,c->matrix);sceVu0AddVector(&c->matrix[12],&c->matrix[12],v);
 }
 return d;
}
