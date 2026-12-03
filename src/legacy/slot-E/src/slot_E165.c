#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[928]; void *dw2_p3a0[20]; char dw2_pad_3f0[12]; void *dw2_p3fc[2]; char dw2_pad_404[4]; void *dw2_p408; char dw2_pad_40c[4]; void *dw2_p410; char dw2_pad_414[52]; void *dw2_p448[2]; char dw2_pad_450[4]; void *dw2_p454; char dw2_pad_458[4]; void *dw2_p45c; char dw2_pad_460[52]; void *dw2_p494[2]; char dw2_pad_49c[4]; void *dw2_p4a0; char dw2_pad_4a4[4]; void *dw2_p4a8; char dw2_pad_4ac[52]; void *dw2_p4e0[2]; char dw2_pad_4e8[4]; void *dw2_p4ec; char dw2_pad_4f0[4]; void *dw2_p4f4; char dw2_pad_4f8[52]; void *dw2_p52c[2]; char dw2_pad_534[4]; void *dw2_p538; char dw2_pad_53c[4]; void *dw2_p540; char dw2_pad_544[52]; void *dw2_p578[2]; char dw2_pad_580[4]; void *dw2_p584; char dw2_pad_588[4]; void *dw2_p58c; char dw2_pad_590[52]; void *dw2_p5c4[2]; char dw2_pad_5cc[4]; void *dw2_p5d0; char dw2_pad_5d4[4]; void *dw2_p5d8; char dw2_pad_5dc[216];unsigned char *cursor;int timer,active;unsigned char character;char pad2[3];int interval;} EventState;
#else
typedef struct {char pad[1716];unsigned char *cursor;int timer,active;unsigned char character;char pad2[3];int interval;} EventState;
#endif
extern EventState _sMotEveData;
extern char *strstr(const char*,const char*);
extern void set_face_anim(unsigned char,int,unsigned char);
void _EventMouthAnim(void) {
 unsigned char *text,character,c;int length,i;
 if(!_sMotEveData.active)return;
 if(_sMotEveData.timer){_sMotEveData.timer--;return;}
 text=_sMotEveData.cursor;
 length=(unsigned char*)strstr((char*)text,"\n")-text-1;
 character=_sMotEveData.character;
 for(i=0;i<length;i++) {
  c=*text++;
  if(c=='a'){set_face_anim(character,1,1);break;}
  else if(c=='i'){set_face_anim(character,1,2);break;}
  else if(c=='u'){set_face_anim(character,1,3);break;}
  else if(c=='e'){set_face_anim(character,1,4);break;}
  else if(c=='o'){set_face_anim(character,1,5);break;}
  else if(c==' ' || c=='x'){set_face_anim(character,1,0);break;}
  else if(c=='-')break;
  else if(c=='@') {
   set_face_anim(character,0,*text++-'0');i++;
   set_face_anim(character,3,*text++-'0');i++;
   set_face_anim(character,2,*text++-'0');i++;
  }
 }
 if(i>=length)_sMotEveData.active=0;
 else {_sMotEveData.cursor=text;_sMotEveData.timer=_sMotEveData.interval-1;}
}
