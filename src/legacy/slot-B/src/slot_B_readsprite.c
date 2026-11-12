extern void* sec_read(int,int);
extern unsigned long long load_tim(void*,int,int,int,int,int);
extern void free(void*);
extern unsigned long long sprt_tex0;
unsigned long long read_mainsprt(void){void* data=sec_read(0xe801,50);sprt_tex0=load_tim(data,0,0,0,80,0);free(data);return sprt_tex0;}
