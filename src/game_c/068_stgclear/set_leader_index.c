typedef unsigned long long u64;
struct Gour{u64 q[10];};struct Sprite{u64 q[8];};struct Packet{char vif[16];u64 tag[2];struct Sprite sprites[192];u64 grtag[2];char background[160];struct Gour gour[4];};
struct Clear0{char mode[2][1440],moji[2][864],env[2][144];struct Packet packet[2];char back[2][112],font[400],stage[64],matrix[64],clip[64],v0[16],v1[16],camera[16],rotation[16],matrices[54][64],pos[54][16],rot[54][16],objects[54][64];int map[54],state,field9d4c,field9d50,time;int unknown,counts[2];int leaders[2][12];char pad0[96];int indices[2][12],ranks[2][12],unused[2][12],stars[2][12];char pad1[576];int power[2];char pad2[16];int flags[54],models[54];char tail[244];};

struct ReplayRecord {char pad[600];int group_id,pad1,frames;char tail[44];};
struct MainData {struct ReplayRecord groups[2][12];char pad[184];unsigned char mode;};
struct UnitInfo {char pad[16];unsigned char active;char pad1[2];unsigned char type;};
struct GroupInfo {char pad[76];struct UnitInfo *unit;};
extern struct Clear0 *cl0buf;
extern struct MainData maindata;
extern struct GroupInfo group_info[2][255];
static inline struct GroupInfo *get_group(int side,int index){return (struct GroupInfo*)((char*)group_info+(side*sizeof(group_info[0])+index*sizeof(struct GroupInfo)));}
void set_leader_index(int army,int time) {
 int count=0,i=0,j=0;
 for(;i<cl0buf->counts[army];) {
  struct ReplayRecord *record=&maindata.groups[army][cl0buf->leaders[army][i]];
  cl0buf->indices[army][i]=-1;
  if(army!=1) {
   if(!get_group(army,record->group_id)->unit->active && maindata.mode>=251)goto next;
   if(cl0buf->leaders[army][i]>=11)goto next;
  }
  if(record->frames/1800<=time && get_group(army,record->group_id)->unit->type!=4)
   cl0buf->indices[army][i]=count++;
 next:

  i++;
  if(++j>=12)break;
 }
 cl0buf->counts[army]=j;
}
