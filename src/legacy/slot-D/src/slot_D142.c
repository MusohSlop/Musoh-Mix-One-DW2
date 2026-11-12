extern void write_char(int,int);
void write_buff_double(char*p,int length,int arg,int flags,int precision){
 if(flags&256){length--;p++;}
 do{write_char(*p,arg);p++;length--;}while(*p!='.'&&*p);
 if(precision>0){
  write_char(*p,arg);length--;p++;
  do{if(length>0)write_char(*p,arg);else write_char('0',arg);length--;precision--;p++;}while(precision>0);
 }
}
