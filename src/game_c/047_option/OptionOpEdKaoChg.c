extern struct {char pad[0x38ea8];unsigned int scene,previous_scene,position;int character,previous_character;} *ocp;
typedef struct Status109 {char pad[0x1e34];int edit[24];} Status109;
extern Status109 gstatus;
extern int oe_scsel_max[12],oe_extinpmap[28],oped_char2modelno[28];
static __inline__ int FindCharacter(int model)
{
 int i;
 for(i=0;i<28;i++)if(model==oped_char2modelno[i])break;
 if(i==28)i=0;
 return i;
}
static __inline__ void SwapDuplicate(int model,int start,int end)
{
 int i;int *entry;
 if(end-start>1){i=start;if(i<end){Status109 *status=&gstatus;entry=&status->edit[i];do{if(model==status->edit[i]){*entry=status->edit[ocp->position];break;}i++;entry++;}while(i<end);}}
}
static inline int IsSelectable(int character) { return oe_extinpmap[character]; }
int OptionOpEdKaoChg(void)
{
 int start,end,model,i;
 if(ocp->scene>=10)return 0;
 if(ocp->position==18&&!oe_extinpmap[ocp->character])return 0;
 start=oe_scsel_max[ocp->scene];end=oe_scsel_max[ocp->scene+1];
 model=oped_char2modelno[ocp->character];
 SwapDuplicate(model,start,end);
 gstatus.edit[ocp->position]=model;
 if(ocp->scene==8&&!IsSelectable(FindCharacter(gstatus.edit[18]))) {
  for(i=0;i<28;i++)if(oe_extinpmap[i]==1&&i!=FindCharacter(gstatus.edit[19])&&i!=FindCharacter(gstatus.edit[20])){gstatus.edit[18]=oped_char2modelno[i];break;}
 }
 ocp->position++;
 for(i=0;i<11;i++)if(ocp->position<(unsigned int)oe_scsel_max[i+1])break;
 ocp->scene=i%11;
 if(ocp->scene>=10){ocp->position=24;ocp->character=28;}
 else ocp->character=FindCharacter(gstatus.edit[ocp->position]);
 return 1;
}
