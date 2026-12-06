#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the text pointers at 0xcd8 on x86-64 (include/053_ending.h's EndingWork there) */
typedef struct {char prefix[__SIZEOF_POINTER__ == 8 ? 0xcd8 : 0xcb0];char *text,*cursor;char buffer[0x1d8];int character,leader;unsigned kingdom,kills;int stat1,unused1,stat2,stat3,unused2,flag1,flag2,flag3;int extra[2];unsigned choice;int choiceFlag;} Ending146;
#else
typedef struct {char prefix[0xcb0];char *text,*cursor;char buffer[0x1d8];int character,leader;unsigned kingdom,kills;int stat1,unused1,stat2,stat3,unused2,flag1,flag2,flag3;int extra[2];unsigned choice;int choiceFlag;} Ending146;
#endif
extern Ending146 *ecp;
extern char *e_parts_msg[26],*chara_name[256];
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
void EndingPreMsgMake_Shoku(void){
 unsigned lines;
 KPrintf(ecp->buffer,e_parts_msg[0],chara_name[ecp->character],ecp->stat1);
 lines=append_message(ecp->text,ecp->buffer);pad_lines(ecp->text,pline[2][2]-minimum(lines,pline[2][2])+1);
 lines=append_message(ecp->text,e_parts_msg[1]);pad_lines(ecp->text,1);
 if(ecp->flag1)KPrintf(ecp->buffer,e_parts_msg[2],chara_name[ecp->character]);else KPrintf(ecp->buffer,e_parts_msg[3]);
 lines+=append_message(ecp->text,ecp->buffer);pad_lines(ecp->text,pline[2][4]-minimum(lines,pline[2][4])+1);
 switch(ecp->choice){case 1:case 4:KPrintf(ecp->buffer,e_parts_msg[19],chara_name[ecp->character]);break;case 0:case 2:case 3:case 5:default:KPrintf(ecp->buffer,e_parts_msg[18],chara_name[ecp->character]);break;}
 lines=append_message(ecp->text,ecp->buffer);pad_lines(ecp->text,1);
 switch(ecp->choice){case 4:KPrintf(ecp->buffer,e_parts_msg[22],ecp->stat2);break;case 5:KPrintf(ecp->buffer,e_parts_msg[21],ecp->stat2);break;case 0:case 1:case 2:case 3:default:KPrintf(ecp->buffer,e_parts_msg[20],chara_name[ecp->character],ecp->stat2);break;}
 lines+=append_message(ecp->text,ecp->buffer);pad_lines(ecp->text,pline[2][6]-minimum(lines,pline[2][6])+1);
 if(ecp->choiceFlag)KPrintf(ecp->buffer,e_parts_msg[23],chara_name[ecp->character],ecp->stat3);else KPrintf(ecp->buffer,e_parts_msg[24],chara_name[ecp->character],ecp->stat3);
 lines=append_message(ecp->text,ecp->buffer);pad_lines(ecp->text,pline[2][8]-minimum(lines,pline[2][8])+1);
 KPrintf(ecp->buffer,e_parts_msg[25],ecp->unused2);
 lines=append_message(ecp->text,ecp->buffer);pad_lines(ecp->text,pline[2][10]-minimum(lines,pline[2][10])+1);
}
