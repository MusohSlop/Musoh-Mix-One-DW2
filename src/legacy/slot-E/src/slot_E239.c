void g_strncpy2(char *dst,const char *src,int count) {for(;count>0;count--)if(!(*dst++=*src++))return;}
int g_strncmp2(const char *a,const char *b,int count) {if(count>0)do{if(*a!=*b++)return 1;if(!*a++)break;}while(--count>0);return 0;}
int g_strlen2(const char *text) {int length=0;while(*text){text++;length++;}return length;}
