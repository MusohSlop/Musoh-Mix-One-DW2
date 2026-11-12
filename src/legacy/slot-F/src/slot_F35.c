extern char*strcpy(char*,const char*),*strcat(char*,const char*);
extern int sceOpen(const char*,int),sceWrite(int,const void*,int),sceClose(int);
extern void Trace__FPCce(const char*,...);
int Open__2FUPCci(const char*name,int flags){char path[96];strcpy(path,"host0:");strcat(path,name);return sceOpen(path,flags);}
int Write__2FUPCcPCvi(const char*name,const void*buffer,int size){char path[96];int fd,n;strcpy(path,"host0:");strcat(path,name);fd=sceOpen(path,0x602);if(fd<0)return 0;Trace__FPCce("(File::Write) Open file %s.\n",name);n=sceWrite(fd,buffer,size);Trace__FPCce("(File::Write) write %d bytes.\n",n);sceClose(fd);return 1;}
