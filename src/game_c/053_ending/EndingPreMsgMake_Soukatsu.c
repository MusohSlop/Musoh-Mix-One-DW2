#include "region.h"
#if DW2_REGION >= DW2_REGION_US
/* US: a third message set for Lu Bu (character 13) when he is not the leader, the one-officer
   messages take a trailing " ", English word wrap, and the summary pads to 8 lines. */
/* FAKEMATCH: unused inline using " " first, so " " precedes pad_lines' newline string in .sdata as in the original TU */
extern int KPrintf(char*,const char*,...);
static __inline__ void soukatsu_space(char *d){KPrintf(d," ");}
#include "053_ending.h"
extern char *e_soukatsu_msg[3][6],*e_kuni_name[3],*chara_name[256];
extern int KPrintf(char*,const char*,...);
#if DW2_REGION == DW2_REGION_FR
#define SOUK_FIRST2 chara_name[ecp->character],e_kuni_name[ecp->kingdom] /* SLES_500.58: French word order */
#else
#define SOUK_FIRST2 e_kuni_name[ecp->kingdom],chara_name[ecp->character]
#endif
void EndingPreMsgMake_Soukatsu(void)
{
 unsigned which,lines;int same=ecp->character==ecp->leader;EndingWork *e;
 if(!same){e=ecp;if(e->character==13)same=2;}else e=ecp;
 if(e->kills>2500)which=0;else{which=4;if(e->kills>1500)which=2;}
 if(ecp->score<=10000)which++;
 if(!same||same==2){switch(which){case 0:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],SOUK_FIRST2,e_kuni_name[ecp->kingdom],chara_name[ecp->leader],chara_name[ecp->character]);break;case 1:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],SOUK_FIRST2,e_kuni_name[ecp->kingdom],chara_name[ecp->leader],chara_name[ecp->character]);break;case 2:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],SOUK_FIRST2,e_kuni_name[ecp->kingdom],chara_name[ecp->leader],chara_name[ecp->character]);break;case 3:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],SOUK_FIRST2,e_kuni_name[ecp->kingdom],chara_name[ecp->leader],chara_name[ecp->character]);break;case 4:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],SOUK_FIRST2,e_kuni_name[ecp->kingdom],chara_name[ecp->leader],chara_name[ecp->character]);break;case 5:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],SOUK_FIRST2,e_kuni_name[ecp->kingdom],chara_name[ecp->leader],chara_name[ecp->character]);break;}}
 else{switch(which){case 0:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],SOUK_FIRST2,e_kuni_name[ecp->kingdom],chara_name[ecp->character]," ");break;case 1:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],SOUK_FIRST2,e_kuni_name[ecp->kingdom],chara_name[ecp->character]," ");break;case 2:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],SOUK_FIRST2,e_kuni_name[ecp->kingdom],chara_name[ecp->character]," ");break;case 3:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],SOUK_FIRST2,e_kuni_name[ecp->kingdom],chara_name[ecp->character]," ");break;case 4:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],SOUK_FIRST2,e_kuni_name[ecp->kingdom],chara_name[ecp->character]," ");break;case 5:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],SOUK_FIRST2,e_kuni_name[ecp->kingdom],chara_name[ecp->character]," ");break;}}
 lines=append_message_us(ecp->text,ecp->buffer);pad_lines(ecp->text,8-ending_clamp(lines,8)+1);
}
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the text pointers at 0xcd8 on x86-64 (include/053_ending.h's EndingWork there) */
typedef struct {char prefix[__SIZEOF_POINTER__ == 8 ? 0xcd8 : 0xcb0];char *text,*cursor;char buffer[0x1d8];int character,leader;unsigned kingdom,kills;char gap[0x30];int score;} Ending125;
#else
typedef struct {char prefix[0xcb0];char *text,*cursor;char buffer[0x1d8];int character,leader;unsigned kingdom,kills;char gap[0x30];int score;} Ending125;
#endif
extern Ending125 *ecp;
extern char *e_soukatsu_msg[2][6],*e_kuni_name[3],*chara_name[256];
extern unsigned pline[3][16];
extern int KPrintf(char*,const char*,...);
extern char *strcat(char*,const char*);
static __inline__ unsigned append_message(char *dest,const char *source) {
 unsigned col,lines,i;
 while(*dest)dest++;col=0;lines=0;
 for(i=0;i<462;i++) {
  if(col>=20) {
   *dest='\n';col=0;dest++;if(*source=='\n')source++;
  }else {
   if(col==0)lines++;
   if(!*source)break;
   if(*source=='\n') { col=0;*dest=*source++; }
   else {*dest++=*source++;*dest=*source++;col++;}
   dest++;
  }
 }
 *dest=0;return lines;
}
#define minimum(a,b) ((a)<(b)?(a):(b))
static __inline__ void pad_lines(char *dest,unsigned count) {
 unsigned i;
 for(i=0;i<count;i++)strcat(dest,"\n");
}
void EndingPreMsgMake_Soukatsu(void)
{
 unsigned which=0,lines;int same=ecp->character==ecp->leader;
 if(ecp->kills<=2500){which=4;if(ecp->kills>1500)which=2;}
 if(ecp->score<=10000)which++;
 if(!same){switch(which){case 0:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],e_kuni_name[ecp->kingdom],chara_name[ecp->character],e_kuni_name[ecp->kingdom],chara_name[ecp->leader],chara_name[ecp->character]);break;case 1:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],e_kuni_name[ecp->kingdom],chara_name[ecp->character],e_kuni_name[ecp->kingdom],chara_name[ecp->leader],chara_name[ecp->character]);break;case 2:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],e_kuni_name[ecp->kingdom],chara_name[ecp->character],e_kuni_name[ecp->kingdom],chara_name[ecp->leader],chara_name[ecp->character]);break;case 3:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],e_kuni_name[ecp->kingdom],chara_name[ecp->character],e_kuni_name[ecp->kingdom],chara_name[ecp->leader],chara_name[ecp->character]);break;case 4:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],e_kuni_name[ecp->kingdom],chara_name[ecp->character],e_kuni_name[ecp->kingdom],chara_name[ecp->leader],chara_name[ecp->character]);break;case 5:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],e_kuni_name[ecp->kingdom],chara_name[ecp->character],e_kuni_name[ecp->kingdom],chara_name[ecp->leader],chara_name[ecp->character]);break;}}
 else{switch(which){case 0:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],e_kuni_name[ecp->kingdom],chara_name[ecp->character],e_kuni_name[ecp->kingdom],chara_name[ecp->character]);break;case 1:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],e_kuni_name[ecp->kingdom],chara_name[ecp->character],e_kuni_name[ecp->kingdom],chara_name[ecp->character]);break;case 2:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],e_kuni_name[ecp->kingdom],chara_name[ecp->character],e_kuni_name[ecp->kingdom],chara_name[ecp->character]);break;case 3:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],e_kuni_name[ecp->kingdom],chara_name[ecp->character],e_kuni_name[ecp->kingdom],chara_name[ecp->character]);break;case 4:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],e_kuni_name[ecp->kingdom],chara_name[ecp->character],e_kuni_name[ecp->kingdom],chara_name[ecp->character]);break;case 5:KPrintf(ecp->buffer,e_soukatsu_msg[same][which],e_kuni_name[ecp->kingdom],chara_name[ecp->character],e_kuni_name[ecp->kingdom],chara_name[ecp->character]);break;}}
 lines=append_message(ecp->text,ecp->buffer);pad_lines(ecp->text,pline[ecp->kingdom][12]-minimum(lines,pline[ecp->kingdom][12])+1);
}
#endif
