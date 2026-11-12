extern void StopActuator(unsigned int),SetActuator(unsigned int);
void StopAllActuator(void){unsigned int i;for(i=0;i<2;i++)StopActuator(i);}
extern void ResetOneActuator(unsigned int),scePadPortClose(unsigned int,int),scePadEnd(void);
void ResetActuator(void){unsigned int i;for(i=0;i<2;i++)ResetOneActuator(i);}
void TerminatePad(void){unsigned int i;for(i=0;i<2;i++)scePadPortClose(i,0);scePadEnd();}
