typedef struct Main{unsigned char pad[0x3d80];unsigned char data[80];unsigned char pad2[16];int score;unsigned char pad3[0x50];unsigned char flags[4];unsigned char pad4[0x2c];int time;unsigned char pad5[0x28];unsigned char side;}Main;
typedef struct Save{unsigned char side,next_stage,mode,pad;unsigned char flags[4];int score[5],time[5];unsigned char data[5][80];}Save;
extern Main maindata;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void*memcpy(void*,const void*,__SIZE_TYPE__);
#else
extern void*memcpy(void*,const void*,unsigned int);
#endif
void set_engi_save_data(Save*p,int stage,int mode){p->side=maindata.side;p->next_stage=stage+1;p->mode=mode;memcpy(p->flags,maindata.flags,4);p->score[stage]=maindata.score;p->time[stage]=maindata.time;memcpy(p->data[stage],maindata.data,80);}
void set_engi_save_data_ending(Save*p,int stage,int mode){p->side=maindata.side;p->mode=mode;memcpy(p->flags,maindata.flags,4);p->score[stage]=maindata.score;p->time[stage]=maindata.time;memcpy(p->data[stage],maindata.data,80);}
