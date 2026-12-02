typedef unsigned char B;
typedef struct SoundEvent {short opcode,id;short unused[2];B pan,pad9,volume,pad11,parameter,pad13;B tail[18];}SoundEvent;
typedef struct EventSound {int active,timer,duration;B id,volume,pan,parameter,start,target,padding[2];}EventSound;
typedef struct EventState {B prefix[1540];EventSound sounds[8];B tail[348];}EventState;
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
