typedef struct {float v[11][4];int mode;char pad[12];} View;
extern View GameView;
#define V(i,a,b,c,d) GameView.v[i][0]=a;GameView.v[i][1]=b;GameView.v[i][2]=c;GameView.v[i][3]=d
void setup_View(void){V(0,0,1,0,0);V(1,0,0,1,0);V(2,0,0,0,0);V(3,0,-200,-1000,1);V(4,0,-200,0,1);V(5,0,0,0,1);V(6,0,0,0,1);V(7,0,0,0,1);V(8,0,0,0,1);V(9,0,41.53900146484375f,0,0);V(10,0,0,0,0);GameView.mode=0;}
