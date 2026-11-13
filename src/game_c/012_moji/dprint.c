typedef char *va_list;
#define va_start(ap,last) ((ap)=(char*)__builtin_next_arg(last)-(__builtin_args_info(2)>=8?0:(8-__builtin_args_info(2))*8))
#define va_arg(ap,T) (*(T*)((ap+=8)-8))
extern unsigned char _ctype_[];
extern void write_char(int,int),write_pre_space(int,int,int,int);
extern int sprintf(char*,const char*,...);
static __inline__ int upper(int c){return ((_ctype_+1)[c]&2)?c-32:c;}
static __inline__ int make_buff_from_num(char*buf,int used,unsigned long long number,unsigned long long radix){
 int count=0;
 do{
  int digit=number%radix;
  number/=radix;
  if(digit>=10)digit+=55;else digit+=48;
  *buf--=digit;used++;count++;
 }while(used<128&&number);
 return count;
}

static __inline__ int float_flags(double value,int flags){if(value<0)flags|=0x100;return flags;}
extern void write_char(int,int);
static __inline__ void write_buff_double(char*p,int length,int arg,int flags,int precision){
 if(flags&256){length--;p++;}
 do{write_char(*p,arg);p++;length--;}while(*p!='.'&&*p);
 if(precision>0){
  write_char(*p,arg);length--;p++;
  do{if(length>0)write_char(*p,arg);else write_char('0',arg);length--;precision--;p++;}while(precision>0);
 }
}

void dprint(const char*format,...){char buffer[128];int width=0,precision=-1,flags=0,channel=2;int state=0,length=0,c;va_list args;va_start(args,format);buffer[127]=0;while((c=*format++)){if(state==1){int code=upper(c);if((_ctype_+1)[code]&4){if(precision!=-1)precision=precision*10+c-'0';else width=width*10+c-'0';continue;}if(code=='.'){precision=0;continue;}if(code=='L'){flags|=16;continue;}if(code=='D'||code=='X'){long value;int base;if(flags&16)value=va_arg(args,long);else value=va_arg(args,int);base=10;if(code=='X'){base=16;flags|=0x1000;}if(value<0){value*=-1;flags|=0x100;}length=make_buff_from_num(buffer+126,1,value,base);}else if(code=='F'){double value=va_arg(args,double);buffer[0]=0;length=sprintf(buffer,"%f\n",value);flags=value<0?flags|0x100:flags;flags|=0x400;}else if(code=='S'){char*p=va_arg(args,char*);while(*p)write_char(*p++,channel);}else if(code=='Z'){channel=width>2?channel:width;}else if(code=='%')write_char('%',channel);if(length){write_pre_space(width,length,channel,flags);if(flags&0x400){int decimals=6;if(precision>-1)decimals=precision;write_buff_double(buffer,length,channel,flags,decimals);}else{int n=length;char*p=&buffer[127];p-=length;while(n>0){write_char(*p++,channel);n--;}}}state=0;precision=-1;}else if(state==0){if(c=='%'){length=0;flags=0;state=1;width=0;precision=-1;}else write_char(c,channel);}}}
