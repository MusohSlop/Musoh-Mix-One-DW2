static __inline__ long calc(int format,unsigned short width,unsigned short height){long size=0;switch(format){case 0:case 1:case 48:case 49:size=width*height;break;case 2:case 10:case 50:case 58:size=width*height/2;break;case 19:size=width*height/4;break;case 20:size=width*height/8;break;}return size;}
extern void get_buff_w(int,unsigned short*,unsigned short*);
long get_clut_buf_adr_size(int format,int kind){unsigned short width,height;int size;if(kind==0)width=2;else if(kind==1)width=16;get_buff_w(format,&width,&height);return calc(format,width,height);}
