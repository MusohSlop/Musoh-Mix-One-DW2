extern struct {
    unsigned char active, pad[3];
    int field4, text;
    unsigned char flagc, flagd, rest[0x8e6];
    int bottom;
    unsigned char flag8f8, pad8f9[0x17];
    unsigned char flag910, end[0xff];
} situation_data;
typedef struct {
    unsigned char active, pad[255];
    float x,y,z,w;
} SituSave;
extern SituSave situ_save_data[4];
extern struct { unsigned char prefix[0x3e8c]; int field3e8c; unsigned char tail[16]; } maindata;
void init_situation(void)
{
    SituSave *save;
    int i;
    situation_data.active=0;
    situation_data.flagc=1;
    situation_data.text=256;
    situation_data.bottom=236;
    situation_data.field4=0;
    situation_data.flagd=0;
    situation_data.flag910=0;
    situation_data.flag8f8=0;
    for(i=0;i<4;i++) {
        save=&situ_save_data[i];
        save->active=0;
        save->x=save->y=save->z=save->w=0.0f;
    }
    maindata.field3e8c=0;
}
