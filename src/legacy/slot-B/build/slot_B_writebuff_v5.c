extern void write_char(int,int);
void write_buff(char*p,int length,int channel){while(length>0){length--;write_char(*p,channel);p++;}}
