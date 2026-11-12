typedef unsigned char u8;
static inline unsigned subtract(unsigned a,unsigned b){return a>b?a-b:0;}
static inline void NormalizeStick(unsigned x,unsigned y,u8 *out,u8 *raw,unsigned offset){
 int dy=y-127,dx=x-127;
 if(dx*dx+dy*dy<4096){x=127;y=127;}
 if(raw){raw[0]=x;raw[1]=y;}
 {unsigned lo=x<127?127-x:0; unsigned hi=subtract(x,128);out[offset+3]=lo;out[offset+1]=hi;}
 {unsigned lo=y<127?127-y:0; unsigned hi=subtract(y,128);out[offset+0]=lo;out[offset+2]=hi;}
}
void GetAnalogValue(u8 *in,u8 *out,u8 *raw){
 unsigned int x=in[6],y=in[7];int dx=x-127,dy=y-127;
 if(dx*dx+dy*dy<4096){x=127;y=127;}
 if(raw){raw[2]=x;raw[3]=y;}
 {unsigned lo=x<127?127-x:0; unsigned hi=subtract(x,128);out[3]=lo;out[1]=hi;}
 {unsigned lo=y<127?127-y:0; unsigned hi=subtract(y,128);out[0]=lo;out[2]=hi;}
 NormalizeStick(in[4],in[5],out,raw,4);
}
