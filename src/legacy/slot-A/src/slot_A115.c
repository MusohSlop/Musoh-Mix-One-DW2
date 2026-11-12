typedef unsigned long long u64;
extern volatile u64 pad_tr;
extern u64 opad[14];
extern void check_pad_data(void),msSeOnMenu(int,int),kSndWrapFlush(int);
int movie_mainkeyfunc(void){unsigned int i;check_pad_data();for(i=0;i<14;i++){switch(pad_tr&opad[i]){case 1:case 16:case 32:case 64:case 128:case 256:case 512:case 1024:case 2048:case 4096:case 8192:case 16384:case 32768:return 0;case 8:msSeOnMenu(2,112);kSndWrapFlush(1);return 1;}}return 0;}
