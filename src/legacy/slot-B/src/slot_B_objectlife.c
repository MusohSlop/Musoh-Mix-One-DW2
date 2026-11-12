extern void InitGobject(void),InitFobject(void),InitLine(void),InitULine(void),InitCobject(void),InitMobjList(void),InitBobjList(void),InitAreaSe(void);
extern void FreeAllGobject(void),FreeFobject(void),FreeLines(void),FreeULines(void),FreeAllCobject(void),FreeAreaSe(void);
void InitAllObj(void){InitGobject();InitFobject();InitLine();InitULine();InitCobject();InitMobjList();InitBobjList();InitAreaSe();}
void FreeAllObj(void){FreeAllGobject();FreeFobject();FreeLines();FreeULines();FreeAllCobject();FreeAreaSe();}
