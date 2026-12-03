typedef unsigned char B;
typedef struct SoundEvent {short opcode,id;short unused[2];B pan,pad9,volume,pad11,parameter,pad13;B tail[18];}SoundEvent;
typedef struct EventSound {int active,timer,duration;B id,volume,pan,parameter,start,target,padding[2];}EventSound;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct EventState {B prefix[928]; void *dw2_p3a0[20]; B dw2_prefix_3f0[12]; void *dw2_p3fc[2]; B dw2_prefix_404[4]; void *dw2_p408; B dw2_prefix_40c[4]; void *dw2_p410; B dw2_prefix_414[52]; void *dw2_p448[2]; B dw2_prefix_450[4]; void *dw2_p454; B dw2_prefix_458[4]; void *dw2_p45c; B dw2_prefix_460[52]; void *dw2_p494[2]; B dw2_prefix_49c[4]; void *dw2_p4a0; B dw2_prefix_4a4[4]; void *dw2_p4a8; B dw2_prefix_4ac[52]; void *dw2_p4e0[2]; B dw2_prefix_4e8[4]; void *dw2_p4ec; B dw2_prefix_4f0[4]; void *dw2_p4f4; B dw2_prefix_4f8[52]; void *dw2_p52c[2]; B dw2_prefix_534[4]; void *dw2_p538; B dw2_prefix_53c[4]; void *dw2_p540; B dw2_prefix_544[52]; void *dw2_p578[2]; B dw2_prefix_580[4]; void *dw2_p584; B dw2_prefix_588[4]; void *dw2_p58c; B dw2_prefix_590[52]; void *dw2_p5c4[2]; B dw2_prefix_5cc[4]; void *dw2_p5d0; B dw2_prefix_5d4[4]; void *dw2_p5d8; B dw2_prefix_5dc[40];EventSound sounds[8];B tail[16]; void *dw2_p6b4; B dw2_tail_6b8[64]; void *dw2_p6f8[54]; void *dw2_p7d0; B dw2_tail_7d4[44];}EventState;
#else
typedef struct EventState {B prefix[1540];EventSound sounds[8];B tail[348];}EventState;
#endif
extern EventState _sMotEveData;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void msSeModifyIdEvent(unsigned int,B,B,B,unsigned int);   /* as defined */
#define msSeModifyIdEvent(a,b,c,d,e) (msSeModifyIdEvent)((short)(a),b,c,d,(B)(e))   /* as the caller passed them */
#else
extern void msSeModifyIdEvent(short,B,B,int,B);
#endif
static __inline__ void InitializeSound(EventSound*sound,SoundEvent*event){
 B volume;
 sound->active=1;sound->id=(B)event->id;volume=event->volume;sound->volume=volume;sound->pan=event->pan;sound->parameter=event->parameter;sound->start=volume;sound->timer=0;sound->target=volume;sound->duration=0;
}
void g_EventSoundSeData(SoundEvent*event){
 EventSound*sound;int i;
 msSeModifyIdEvent(event->id,event->volume,event->pan,60,event->parameter);
 sound=_sMotEveData.sounds;
 i=0;do{if(!sound->active){InitializeSound(sound,event);break;}++sound;}while(++i<8);
}
