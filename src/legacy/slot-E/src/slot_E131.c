extern int fptosi(float);
extern unsigned char weather[16][16];
int g_GetWeatherType(const float *position) {
    int x=fptosi(position[0]*0.0002f),z;
    if((unsigned int)x>=16)return 0;
    z=fptosi(position[2]*0.0002f);
    if((unsigned int)z>=16)return 0;
    return weather[z][x];
}
