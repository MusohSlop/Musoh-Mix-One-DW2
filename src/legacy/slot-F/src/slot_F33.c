extern int g_bInitialized;
extern int scePadInit(int),scePadPortOpen(int,int,void*);
extern void Trace__FPCce(const char*,...);
typedef struct{char buffer[256];int port,slot;}Pad;
int Init__6CKzPadii(Pad*s,int port,int slot){if(!g_bInitialized){scePadInit(0);g_bInitialized=1;}s->port=port;s->slot=slot;if(!scePadPortOpen(port,slot,s)){Trace__FPCce("(CKzPad::Init) Error: scePadPortOpen\n");return 0;}return 1;}
