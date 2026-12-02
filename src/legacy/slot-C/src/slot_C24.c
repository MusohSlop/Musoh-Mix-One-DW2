extern struct {
    unsigned char prefix[13];
    unsigned char count;
    short ids[32];
    unsigned char attributes[32];
    unsigned char padding[2];
    int values[32];
    float positions[32][8][2];
    int position_count;
    unsigned char rest[0x11c];
} situation_data;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
int set_situation_data(int id,int attribute,int value,float x,float z)   /* PC: in the order its callers pass them (the EE kept ints and floats apart) */
#else
int set_situation_data(float x,float z,int id,int attribute,int value)
#endif
{
    int index;
    if (situation_data.count >= 32) return 0;
    situation_data.ids[situation_data.count]=id;
    situation_data.attributes[situation_data.count]=attribute;
    situation_data.values[situation_data.count]=value;
    situation_data.position_count=1;
    situation_data.positions[situation_data.count][0][0]=x;
    situation_data.positions[situation_data.count][0][1]=z;
    index=situation_data.count;
    situation_data.count++;
    return index;
}
