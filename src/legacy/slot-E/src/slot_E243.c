extern char gVif1Packet[2][32],gAimingTarget[2][96];
extern void sceVif1PkRef(void*,void*,int,int,int,int);
void SetAimingTarget(void) {
 int selector=*(int*)0x70003ffc;
 sceVif1PkRef(gVif1Packet[selector],gAimingTarget[selector],6,0,0,0);
}
