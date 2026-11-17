struct Record172{int character,value1,value2,value3;};
extern struct {char header[0x80];int record[3];char p[0x140-0x8c];struct Record172 entries[3][11][10];}gstatus;
extern struct {char p[0x38dcc];int text[10];}*ocp;
extern char *chara_name[256];extern const char *numalp[10];
extern char msg172[];
extern char name172[8];
/* Original Shift-JIS color controls and fixed-width rank formats. */
static const char *fmt172[6] = {
 "\033FB%s\201@\033FA%-3s\201@\033FF%6d\201@%5d",
 "\033FB%s\201@\033FC%-3s\201@\033FF%6d\201@%5d",
 "\033FB%s\201@\033FA%-3s\201@\033FF%5d\201@%6d",
 "\033FB%s\201@\033FC%-3s\201@\033FF%5d\201@%6d",
 "\033FB%s\201@\033FA%-3s\201@\033FF%3d\201f%02d\201h%02d",
 "\033FB%s\201@\033FC%-3s\201@\033FF%3d\201f%02d\201h%02d"
};
extern unsigned strlen(const char*);extern char*strcpy(char*,const char*);
extern int KPrintf(char*,const char*,...),KPuts(const char*);
extern void KPutsPlMozaikuOnOff(int,int);
static __inline__ struct Record172 *record172(unsigned kind,int category,int index)
{
 return &gstatus.entries[kind][gstatus.record[category]][index];
}
#define Display172(category,format_index,extra) do { \
 const char *s=chara_name[record172(kind,category,index)->character]; \
 const char **format=&fmt172[format_index]; \
 const char **number=&numalp[index]; char *output=msg172,*name=name172; \
 if(strlen(s)<5){name172[0]=s[0];name172[1]=s[1];name[3]=0x40;name[2]=0x81;name172[4]=s[2];name172[5]=s[3];name172[6]=0;}else strcpy(name,s); \
 Print172(extra,output,*format,*number,name,category); \
 ocp->text[index]=KPuts(msg172);KPutsPlMozaikuOnOff(ocp->text[index],1); \
 }while(0)
#define Print172(extra,out,format,number,name,cat) Print172_##extra(out,format,number,name,cat)
#define Print172_0(out,format,number,name,cat) KPrintf(out,format,number,name,record172(kind,cat,index)->value1,record172(kind,cat,index)->value2)
#define Print172_1(out,format,number,name,cat) KPrintf(out,format,number,name,record172(kind,cat,index)->value1,record172(kind,cat,index)->value2,record172(kind,cat,index)->value3)
void ORecordKPuts(unsigned kind,int index){
 switch(kind){
 case 0:Display172(0,kind*2+(index&1),0);return;
 case 1:Display172(1,2+(index&1),0);return;
 case 2:Display172(2,4+(index&1),1);return;
 }
}
