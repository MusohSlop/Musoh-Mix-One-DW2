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
int set_situation_data_priority(int id,int attribute,int value,float x,float z)
{
    int i,j;
    if (situation_data.count>=32) return 0;
    for (i=situation_data.count-1;i>=0;i--) {
        situation_data.ids[i+1]=situation_data.ids[i];
        situation_data.attributes[i+1]=situation_data.attributes[i];
        situation_data.values[i+1]=situation_data.values[i];
        for (j=0;j<8;j++) {
            situation_data.positions[i+1][j][0]=situation_data.positions[i][j][0];
            situation_data.positions[i+1][j][1]=situation_data.positions[i][j][1];
        }
    }
    situation_data.attributes[0]=attribute;
    situation_data.count++;
    situation_data.values[0]=value;
    situation_data.positions[0][0][0]=x;
    situation_data.positions[0][0][1]=z;
    situation_data.position_count=1;
    situation_data.ids[0]=id;
    return 0;
}
