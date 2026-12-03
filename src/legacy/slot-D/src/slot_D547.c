struct CinemaScope {int type,active,current,target;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct MotionEvents {char reserved[928]; void *dw2_p3a0[20]; char dw2_reserved_3f0[12]; void *dw2_p3fc[2]; char dw2_reserved_404[4]; void *dw2_p408; char dw2_reserved_40c[4]; void *dw2_p410; char dw2_reserved_414[52]; void *dw2_p448[2]; char dw2_reserved_450[4]; void *dw2_p454; char dw2_reserved_458[4]; void *dw2_p45c; char dw2_reserved_460[52]; void *dw2_p494[2]; char dw2_reserved_49c[4]; void *dw2_p4a0; char dw2_reserved_4a4[4]; void *dw2_p4a8; char dw2_reserved_4ac[52]; void *dw2_p4e0[2]; char dw2_reserved_4e8[4]; void *dw2_p4ec; char dw2_reserved_4f0[4]; void *dw2_p4f4; char dw2_reserved_4f8[52]; void *dw2_p52c[2]; char dw2_reserved_534[4]; void *dw2_p538; char dw2_reserved_53c[4]; void *dw2_p540; char dw2_reserved_544[52]; void *dw2_p578[2]; char dw2_reserved_580[4]; void *dw2_p584; char dw2_reserved_588[4]; void *dw2_p58c; char dw2_reserved_590[52]; void *dw2_p5c4[2]; char dw2_reserved_5cc[4]; void *dw2_p5d0; char dw2_reserved_5d4[4]; void *dw2_p5d8; char dw2_reserved_5dc[216]; void *dw2_p6b4; char dw2_reserved_6b8[60];int active;};
#else
struct MotionEvents {char reserved[0x6f4];int active;};
#endif
extern struct CinemaScope _sCineMger;
extern struct MotionEvents _sMotEveData;
void g_EventStartCinemaScope(int size,int type){
 _sCineMger.type=type;
 _sCineMger.active=1;
 _sMotEveData.active=1;
 _sCineMger.current=size;
 _sCineMger.target=size;
}
