typedef struct {int sector,count;unsigned int bytes;int pad;} File;
extern File motion_file_sec[25],mov_file_sec[25],atk_file_sec[25];
typedef struct {short count,flag;char*data,*moves,*attacks;} Motion;
extern void*pMemAlign(int,unsigned int);
extern void sec_read_buf(int,int,void*),init_motion_data2(Motion*,int);
int init_motion_data(Motion*m,int i,int mode){int n=motion_file_sec[i].count+atk_file_sec[i].count+mov_file_sec[i].count;m->data=pMemAlign(64,n<<11);sec_read_buf(motion_file_sec[i].sector,n,m->data);m->moves=m->data+(motion_file_sec[i].count<<11);m->attacks=m->moves+(mov_file_sec[i].count<<11);m->count=mov_file_sec[i].bytes>>4;m->flag=1;init_motion_data2(m,mode);return 1;}
