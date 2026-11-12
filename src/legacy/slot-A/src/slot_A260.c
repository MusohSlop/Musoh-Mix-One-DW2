extern int SetMobjRot(void*,int,unsigned short,float),SetMobjPos(void*,int,unsigned short,float);
int SetRevolvingDoorCW(void *obj){return SetMobjRot(obj,1,180,0.008726646192371845f);}
int SetRevolvingDoorCC(void *obj){return SetMobjRot(obj,1,180,-0.008726646192371845f);}
int SetSlidingDoorH(void *obj){return SetMobjPos(obj,0,60,4.0f);}
