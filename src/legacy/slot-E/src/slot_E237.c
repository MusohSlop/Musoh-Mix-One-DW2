void g_strcpy2(char *dst,const char *src) {while((*dst++=*src++)!=0);}
void g_strcat2(char *dst,const char *src) {while(*dst)dst++;while((*dst++=*src++)!=0);}
int g_strcmp2(const char *a,const char *b) {while(1){if(*a!=*b++)return 1;if(!*a++)break;}return 0;}
