struct Status45 { unsigned char pad[0xe8]; unsigned int sequence; unsigned char gap[0x1d34]; int all_openings; };
extern struct Status45 gstatus;
extern void MakeRandomOpeningInfo(int *);
extern void MakeFixOpeningInfo(int *,int);
extern void MakeEditOpeningInfo(int *);
extern void MakeDefaultOpeningInfo(int *);
extern int check_clear_homeland(int);
extern unsigned int rand(void);
void MakeOpeningInfo(int *dest,int mode,int input) {
 unsigned int available[7]; unsigned int count; int choice;
 MakeRandomOpeningInfo(dest);
 if(input>=7) choice=gstatus.sequence%7;
 else choice=input;
 if(choice==4) {
  for(count=0;count<7;count++) available[count]=0;
  available[0]=0;count=1;
  if(check_clear_homeland(0)||gstatus.all_openings) available[count++]=1;
  if(check_clear_homeland(1)||gstatus.all_openings) available[count++]=2;
  if(check_clear_homeland(2)||gstatus.all_openings) {
   available[count++]=3;
   if(gstatus.all_openings) available[count++]=6;
  }
  choice=available[rand()%count];
 }
 switch(choice) {
 case 0: case 1: case 2: case 3: MakeFixOpeningInfo(dest,choice);break;
 case 4: case 5: MakeRandomOpeningInfo(dest);break;
 case 6: MakeEditOpeningInfo(dest);break;
 default: MakeDefaultOpeningInfo(dest);break;
 }
 dest[53]=mode;
}
