typedef struct {int active,unused,x,y,target_x,target_y,dx,dy,duration,tick;} StillAnime;
typedef struct {unsigned char pad[2928];StillAnime anime[8];} Ending;
extern Ending *ecp;
extern int still_wxy[8][2];
void still_anime_set(unsigned int index) {
    StillAnime *a;
    if(index>=8)return;
    a=&ecp->anime[index];
    a->active=1;
    a->x=640-still_wxy[index][0];
    a->y=(index&1)?448-still_wxy[index][1]:0;
    a->target_x=160;
    a->target_y=224-still_wxy[index][1]/2;
    a->duration=240;
    a->dx=0;
    a->dy=0;
    a->tick=0;
}
