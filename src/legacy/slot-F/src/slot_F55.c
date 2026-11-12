typedef struct {char buffer[256];int port,slot,repeatLimit,unknown,unknown2,previous,repeatCount,valid,buttons;unsigned char analog[4];} Pad;
extern int scePadRead(int,int,void*);
int Read__6CKzPad(Pad*s){unsigned char data[32];int type;
 if(!scePadRead(s->port,s->slot,data)){s->valid=0;return 0;}
 s->valid=1;s->buttons=~((data[2]<<8)|data[3]);
 type=data[1]>>4;s->analog[0]=~data[4];s->analog[1]=~data[5];s->analog[2]=data[6];s->analog[3]=data[7];
 if(s->repeatLimit!=-1){if(s->buttons!=0xffff0000){if(s->buttons&s->previous){if(s->repeatCount<s->repeatLimit)s->repeatCount++;}else{s->previous=s->buttons;s->repeatCount=0;}}else s->previous=0;}
 return type;}
