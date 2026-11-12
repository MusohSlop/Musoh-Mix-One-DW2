typedef struct CharacterProgress {unsigned char pad[0x1cf0];int completed[28];} CharacterProgress;
typedef struct CharacterMain {unsigned char pad[0x3e0c];int flag;} CharacterMain;
extern CharacterProgress gstatus;
extern CharacterMain maindata;
extern unsigned char char_homeland[28];
static __inline__ int cleared(int home){int i,count=0;for(i=0;i<28;i++)if(gstatus.completed[i]&&char_homeland[i]==home)count++;return count;}
int set_can_use_chara_org(int character){int result=0;switch(character){case 19:case 20:case 26:if(cleared(2))result=1;break;case 10:if(cleared(2)>=3)result=1;break;case 14:if(cleared(2)>=7)result=1;break;case 21:case 22:if(cleared(0))result=1;break;case 23:if(cleared(0)>=3)result=1;break;case 11:if(cleared(0)>=6)result=1;break;case 8:case 24:case 25:if(cleared(1))result=1;break;case 15:case 16:if(cleared(1)>=6)result=1;break;case 12:if(maindata.flag)result=1;break;case 9:case 17:case 18:case 27:if(cleared(2)&&cleared(0)&&cleared(1))result=1;break;case 0:case 1:case 2:case 3:case 4:case 5:case 6:case 7:case 13:result=1;break;}return result;}
