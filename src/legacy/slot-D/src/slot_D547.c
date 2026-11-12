struct CinemaScope {int type,active,current,target;};
struct MotionEvents {char reserved[0x6f4];int active;};
extern struct CinemaScope _sCineMger;
extern struct MotionEvents _sMotEveData;
void g_EventStartCinemaScope(int size,int type){
 _sCineMger.type=type;
 _sCineMger.active=1;
 _sMotEveData.active=1;
 _sCineMger.current=size;
 _sCineMger.target=size;
}
