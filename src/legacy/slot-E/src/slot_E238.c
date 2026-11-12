extern void *g_pEvSplashShipObj;
extern signed char g_cShipIdx[20];
extern void InitSplashShip(int,void*),InitFireShip(int);
void set_splash_ship(unsigned index,int enable) {
 void *effect=g_pEvSplashShipObj;
 if(index>=20 || !effect)return;
 if(!enable)g_cShipIdx[index]=-1;
 else if(g_cShipIdx[index]<0)InitSplashShip(index,effect);
}
void set_fire_ship(unsigned index,int enable) {
 void *effect=g_pEvSplashShipObj;
 if(index>=20 || !effect)return;
 if(!enable)g_cShipIdx[index]=-1;
 else if(g_cShipIdx[index]<0)InitFireShip(index);
}
