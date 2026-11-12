typedef unsigned int u32;
typedef struct {char header[32];unsigned long long body[14];} Packet;
typedef struct {int active,type;int values[8];} Anim;
typedef struct {char prefix[0x140];Packet packets[2][14];u32 state;char gap[0x11c];u32 time;int x,y;Anim animation[14][2];int visible[14];} Dialog;
extern Dialog *iyncp;
extern void IYNMake(int,u32,int,int,int),InpYNPutFadeIn(int),InpYNPutFadeOut(int);
extern void InpYNPutAnimeShinpuku(int,u32,Anim*,unsigned long long*),InpYNPutAnimeBrink(int,u32,Anim*,unsigned long long*);
void InpYNPut(int frame){
 u32 i,j;
 if(iyncp->state>=1&&iyncp->state<=3)for(i=0;i<14;i++)IYNMake(frame,i,iyncp->x,iyncp->y,iyncp->visible[i]);
 switch(iyncp->state){
 case 1:InpYNPutFadeIn(frame);break;
 case 2:{u32 index;for(index=0;index<14;index++){unsigned long long *packet=iyncp->packets[frame][index].body;for(j=0;j<2;j++){Anim *a=&iyncp->animation[index][j];if(a->active)switch(a->type){case 0:InpYNPutAnimeShinpuku(frame,index,a,packet);break;case 1:InpYNPutAnimeBrink(frame,index,a,packet);break;}}}break;}
 case 3:InpYNPutFadeOut(frame);break;
 }
 iyncp->time++;
}
