/* Full-width Japanese character formatter. The L modifier consumes an eight-byte
 * argument and retains its signed low word, matching the EE implementation. */
#include "newlib.h"
#include "region.h"
#include "platform.h"
#if DW2_PLATFORM == DW2_PLATFORM_PC
/* PC: the variable arguments are the host compiler's (4 bytes each on the stack, 8 for a 64-bit one), not the
   EE's 8-byte slots that newlib.h's va_start and va_arg walk. */
#undef va_start
#undef va_arg
#undef va_end
#define va_list __builtin_va_list
#define va_start(ap,last) __builtin_va_start(ap,last)
#define va_arg(ap,T) __builtin_va_arg(ap,T)
#define va_end(ap) __builtin_va_end(ap)
#endif
extern int KPutsStrLen(const unsigned char *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern unsigned char ToUpper(unsigned char);   /* as defined */
#else
extern int ToUpper(unsigned char);
#endif
extern int _luspr(unsigned char **,long long);
extern int _xuspr(unsigned char **,unsigned long long);
#if DW2_REGION >= DW2_REGION_US
/* US: half-width ASCII digits, one byte each. */
static inline int Decimal(unsigned char **out,long long value){
 int n;unsigned int character;
 if(value<10){character=(int)value+'0';*(*out)++=character;return 1;}
 n=_luspr(out,value/10);_luspr(out,value%10);return n+1;
}
static inline int Hex(unsigned char **out, unsigned long long value)
{
    int n;
    unsigned int character;

    if (value < 16) {
        if (value < 10) {
            character = (int)value + 0x20;
            *(*out)++ = character;
        } else {
            character = (int)value + 0x41;
            *(*out)++ = character;
        }
        return 1;
    }
    n = _xuspr(out, value >> 4);
    _xuspr(out, value & 15);
    return n + 1;
}
#else
static inline int Decimal(unsigned char **out,long long value){
 int n;unsigned int character;
 if(value<10){
  character=(int)value+0x824f;
  *(*out)++=character>>8;*(*out)++=character;
  return 2;
 }
 n=_luspr(out,value/10);_luspr(out,value%10);return n+2;
}
static inline int Hex(unsigned char **out, unsigned long long value)
{
    int n;
    unsigned int character;

    if (value < 16) {
        if (value < 10) {
            character = (int)value + 0x824f;
            *(*out)++ = character >> 8;
            *(*out)++ = character;
        } else {
            character = (int)value + 0x8260;
            *(*out)++ = character >> 8;
            *(*out)++ = character;
        }
        return 2;
    }
    n = _xuspr(out, value >> 4);
    _xuspr(out, value & 15);
    return n + 2;
}

#endif
static inline int Number(const signed char **text){
 int result=0;unsigned int digit;
 while((digit=**text-'0')<10){result=result*10+digit;(*text)++;}
 return result;
}
#if DW2_REGION >= DW2_REGION_US
/* US: ASCII formatter (one byte per character, no Shift-JIS lead bytes). */
void KPrintf(unsigned char *out,const signed char *format,...){
 unsigned char buffer[512];
 signed char padding[3];
 unsigned char *text;
 va_list args;
 signed char ch,code;
 int width,precision,left,limited,longarg,value;
 va_start(args,format);
 padding[0]=' ';padding[1]=0;
 while((ch=*format++)){
  if(ch=='%'){
   text=buffer;precision=6;left=0;limited=0;longarg=0;
   ch=*format;
   if(ch=='-'){left=1;format++;ch=*format;}
   if(ch=='0')padding[0]=ch;
   else padding[0]=0x40;
   if((unsigned)(ch-'0')<10)width=Number(&format);
   else width=0;
   ch=*format++;
   if(ch=='.'){precision=Number(&format);limited=1;ch=*format++;}
   code=ToUpper(ch);
   if(code=='L'){const signed char *p=format;unsigned char next=*p;longarg=1;ch=*p++;format=p;code=ToUpper(next);}
   switch(code){
    case 0:return;
    case 'D':
     if(longarg){
      value=va_arg(args,long long);
      if(value<0){value=-value;*text++='-';width--;}
      width-=Decimal(&text,value);
     }else{
      value=va_arg(args,int);
      if(value<0){value=-value;*text++='-';width--;}
      width-=Decimal(&text,value);
     }
     goto number_done;
    case 'U':
     if(longarg){value=va_arg(args,long long);width-=Decimal(&text,value);}
     else width-=Decimal(&text,va_arg(args,int));
     goto number_done;
    case 'X':
     if(longarg){value=va_arg(args,long long);width-=Hex(&text,value);}
     else width-=Hex(&text,va_arg(args,int));
     goto number_done;
    case 'S':text=va_arg(args,unsigned char *);width-=KPutsStrLen(text);goto text_done;
    case 'C':*text++=va_arg(args,int);width--;
number_done:
     *text=0;text=buffer;limited=0;
text_done:
   if(!left){while(width-->0)*out++=padding[0];}
   while(*(signed char *)text){if(!limited||precision>0){precision--;*out++=*text;}text++;}
   if(left){while(width-->0){*out++=' ';width--;}}
   break;
   default:*out++=ch;break;
   }
  }else
   *out++=ch;
 }
 *out=0;va_end(args);
}
#else
void KPrintf(unsigned char *out,const signed char *format,...){
 unsigned char buffer[512];
 signed char padding[3];
 unsigned char *text;
 va_list args;
 signed char ch,code;
 int width,precision,left,limited,longarg,value;
 va_start(args,format);
 padding[0]=-127;padding[1]=0x40;padding[2]=0;
 while((ch=*format++)){
  if(ch=='%'){
   text=buffer;precision=6;left=0;limited=0;longarg=0;
   ch=*format;
   if(ch=='-'){left=1;format++;ch=*format;}
   if(ch=='0'){padding[0]=-126;padding[1]=0x4f;}
   else{padding[0]=-127;padding[1]=0x40;}
   if((unsigned)(ch-'0')<10)width=Number(&format)*2;
   else width=0;
   ch=*format++;
   if(ch=='.'){precision=Number(&format)*2;limited=1;ch=*format++;}
   code=ToUpper(ch);
   if(code=='L'){const signed char *p=format;unsigned char next=*p;longarg=1;ch=*p++;format=p;code=ToUpper(next);}
   switch(code){
    case 0:return;
    case 'D':
     if(longarg){
      value=va_arg(args,long long);
      if(value<0){value=-value;*(signed char *)text++=-127;*text++=0x7c;width-=2;}
      width-=Decimal(&text,value);
     }else{
      value=va_arg(args,int);
      if(value<0){value=-value;*(signed char *)text++=-127;*text++=0x7c;width-=2;}
      width-=Decimal(&text,value);
     }
     goto number_done;
    case 'U':
     if(longarg){value=va_arg(args,long long);width-=Decimal(&text,value);}
     else width-=Decimal(&text,va_arg(args,int));
     goto number_done;
    case 'X':
     if(longarg){value=va_arg(args,long long);width-=Hex(&text,value);}
     else width-=Hex(&text,va_arg(args,int));
     goto number_done;
    case 'S':text=va_arg(args,unsigned char *);width-=KPutsStrLen(text)*2;goto text_done;
    case 'C':*text++=va_arg(args,int);width--;
number_done:
     *text=0;text=buffer;limited=0;
text_done:
   if(!left){while(width-->0){*out++=padding[0];*out++=padding[1];width--;}}
   while(*(signed char *)text){if(!limited||precision>0){precision--;*out++=*text;}text++;}
   if(left){while(width-->0){*(signed char *)out++=-127;*out++=0x40;width--;}}
   break;
   default:*out++=ch;break;
   }
  }else{
   *out++=ch;
   if((ch<0&&(unsigned char)ch<0xa0)||(unsigned char)(ch+0x20)<0x1d)*out++=*format++;
  }
 }
 *out=0;va_end(args);
}
#endif
