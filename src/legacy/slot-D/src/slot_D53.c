extern unsigned char weather[256];
int g_IsWeatherType(float *position,int type){int x=(int)(position[0]*0.0002f);int z;if((unsigned)x>=16)return 0;z=(int)(position[2]*0.0002f);if((unsigned)z>=16)return 0;return weather[x+z*16]==type;}
