extern char g_fileMain[40];
extern int IsExecuting__Q22FU5CFile(void*),OnHandleVSync__Fi(int),AddIntcHandler(int,int(*)(int),int);
extern void DisableIntc(int),RemoveIntcHandler(int,int),EnableIntc(int);
void ForceBreak__Fv(void){if(IsExecuting__Q22FU5CFile(g_fileMain)){int handler=AddIntcHandler(2,OnHandleVSync__Fi,0);while(IsExecuting__Q22FU5CFile(g_fileMain)){}DisableIntc(2);RemoveIntcHandler(2,handler);EnableIntc(2);}}
