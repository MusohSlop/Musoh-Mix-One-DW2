struct Status47 {unsigned char pad[0x1e34];int edit[24];unsigned char tail[0x10c];};
extern struct Status47 gstatus;
extern int od_man[7][24],oe_scsel_max[12];
void od_edit_chk(void) {
 int i,j,k,start,end,value;
 for(i=0;i<24;i++) {
  if(gstatus.edit[i]>=28) { __builtin_memcpy(gstatus.edit,od_man[2],96);break; }
 }
 for(i=0;i<10;i++) {
  start=oe_scsel_max[i];end=oe_scsel_max[i+1];
  if(end-start>1) {
   for(j=start;j<end-1;j++) {
    value=gstatus.edit[j];
    for(k=j+1;k<end;k++) {
     if(value==gstatus.edit[k]) { __builtin_memcpy(gstatus.edit,od_man[2],96);break; }
    }
   }
  }
 }
}
