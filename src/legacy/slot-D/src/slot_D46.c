struct Sound45 {int active,timer,total;unsigned char id,pad0[2],type,pad1,alpha,pad2[2];};
struct Event45 {unsigned char pad[0x604];struct Sound45 sounds[8];unsigned char tail[0x15c];};
struct Cmd45 {unsigned char pad0[2],id,pad1,type,pad2,alpha,pad3;short timer;};
extern struct Event45 _sMotEveData;
extern void msSeOffIdEvent(int,int);
void g_EventSoundStopID(struct Cmd45*cmd){int i=0;struct Sound45 *p=_sMotEveData.sounds;do{if(p->active&&p->id==cmd->id&&p->type==cmd->type){msSeOffIdEvent(p->id,p->type);p->active=0;break;}p++;}while(++i<8);}
void g_EventSoundFadeSet(struct Cmd45*cmd){int i;struct Sound45 *p=_sMotEveData.sounds;for(i=0;i<8;i++,p++){if(p->active&&p->id==cmd->id&&p->type==cmd->type){p->alpha=cmd->alpha;p->total=cmd->timer;p->timer=cmd->timer;if(!p->timer){p->total=1;p->timer=1;}break;}}}
