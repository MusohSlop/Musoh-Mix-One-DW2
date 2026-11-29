#define OC_REGION_ONLY
#include "047_option.h"
struct Command92{int active,type,data[8];};
struct Node92{int a,b,index;struct Command92 command[2];struct Node92*next;};
struct Entry92{int active;struct Node92*head;};
struct Packet93{unsigned char header[32];unsigned long long words[14];};
struct Option93{unsigned char pad0[320];struct Packet93 packets[2][OC_PACKETS];unsigned char pad1[0x3d6c + OC_GROW];struct Entry92 entries[OC_LISTS];};
extern struct Option93 *ocp;
extern void OptionAnimeCommandMsgFade(int,struct Command92*,void*),OptionAnimeCommandTSMove(int,struct Command92*,void*),OptionAnimeCommandMove(int,struct Command92*,void*);
void OptionAnimeCommandMsg(int frame){int i;for(i=0;i<OC_LISTS;i++){struct Entry92*entry=&ocp->entries[i];if(entry->active==1){struct Node92 *node;for(node=entry->head;node;node=node->next){unsigned j;void *packet=ocp->packets[frame][node->index].words;for(j=0;j<2;j++){struct Command92*cmd=&node->command[j];if(cmd->active){switch(cmd->type){case 1:case 2:OptionAnimeCommandMsgFade(frame,cmd,packet);break;case 3:case 4:OptionAnimeCommandTSMove(frame,cmd,packet);break;case 5:OptionAnimeCommandMove(frame,cmd,packet);break;}}}}}}}
