typedef struct {char pad[1716];unsigned char *cursor;int timer,active;unsigned char character;char pad2[3];int interval;} EventState;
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
