#include "072_mainknj.h"
struct TexUnit{unsigned char pad[10],unit1,unit2,pad12[2],active;};
struct TexGroup{unsigned char pad[76];struct TexUnit*data;};
extern struct TexGroup group_info[2][255];
extern unsigned char unit_data_table[256][7];
extern char *chara_name[256];
extern unsigned int strlen(const char*);
extern void KPutsReStart(int);
extern void KanjiLoadUV(char*,int,int);
void MKNJ_InitTex(void){
 int i,side,cursor;MknjTex *tex;char **name;
 tex=MKNJ_Tex;i=255;
 do{tex->flag=0;i--;tex++;}while(i>=0);
 for(side=0;side<2;side++){
  struct TexGroup *group=group_info[side];int n=254;
  do{
   if(group->data->active){
    MKNJ_Tex[unit_data_table[group->data->unit1][0]].flag=1;
    MKNJ_Tex[unit_data_table[group->data->unit2][0]].flag=1;
   }
   n--;group++;
  }while(n>=0);
 }
 tex=MKNJ_Tex;name=chara_name;cursor=0;i=255;
 do{
  tex->width=strlen(*name)>>1;
  if(tex->flag){
   int width=tex->width;
   if(cursor/42!=(cursor+width)/42)cursor=(cursor/42)*42+42;
   tex->code=cursor;cursor+=width;
  }else tex->code=0;
  name++;i--;tex++;
 }while(i>=0);
 tex=MKNJ_Tex;KPutsReStart(cursor);i=255;name=chara_name;
 do{
  if(tex->flag){unsigned int code=tex->code;KanjiLoadUV(*name,(code%42)*24,(code/42)*24);}
  name++;i--;tex++;
 }while(i>=0);
}
