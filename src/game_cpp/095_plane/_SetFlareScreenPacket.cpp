typedef unsigned long long U64;
extern float vFlareStq[8][4][4];
extern unsigned uiFlareSize[16][2];
extern "C" unsigned fptoui(float);
unsigned *_SetFlareScreenPacket(unsigned *p,int id,int x,int y,int alpha){
 unsigned *v;float*uv=&vFlareStq[id][0][0];
 *p++=0x10000006;*p++=0;*p++=0x13000000;*p++=0x50000006;
 ((U64*)p)[0]=0x50ab400000008001ULL;((U64*)p)[1]=0x43431;v=p+4;
 v[1]=255;v[2]=128;v[3]=alpha;v[0]=128;
 v[4]=fptoui(uv[0]*256.0f)<<4;
 v[5]=fptoui(uv[1]*128.0f)<<4;v[6]=0;v[7]=0;
 v[8]=(x-uiFlareSize[id][0]/2)<<4;v[9]=(y-uiFlareSize[id][1]/2)<<4;v[10]=0;v[11]=0;
 v[12]=fptoui(uv[12]*256.0f)<<4;
 v[13]=fptoui(uv[13]*128.0f)<<4;v[14]=0;v[15]=0;
 v[16]=(x+uiFlareSize[id][0]/2)<<4;v[17]=(y+uiFlareSize[id][1]/2)<<4;v[18]=0;v[19]=0;
 return v+20;
}
