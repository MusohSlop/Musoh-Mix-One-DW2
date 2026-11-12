extern void write_char(int,int);
void write_pre_space(int width,int length,int arg,int flags){
 int count=0;
 if(length<width)count=width-length;
 if(flags&256)count--;
 while(count>0){write_char(32,arg);count--;}
 if(flags&256)write_char(45,arg);
}
