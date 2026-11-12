typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;

extern void *movie_abortfunc;
extern void *movie_appfunc;
extern void *pMovingMobj;
extern void *pBobjHead;
extern void *pBobjTail;
extern u8 fragBoxTable;
extern u8 fragPotTable;
extern u8 fragRockTable;
extern u64 eventTable;

int SetBrokenMobj(void) { return 1; }
int MobjNoAct(void) { return 0; }
void *GetMovingMobjAddr(void) { return pMovingMobj; }
void set_movie_abortfunc(void *callback) { movie_abortfunc = callback; }
void set_movie_appfunc(void *callback) { movie_appfunc = callback; }
void InitBobjList(void) { pBobjHead = 0; pBobjTail = 0; }
int CheckFragBoxTable(int index) { return (fragBoxTable >> (index & 15)) & 1; }
int CheckFragPotTable(int index) { return (fragPotTable >> (index & 15)) & 1; }
int CheckFragRockTable(int index) { return (fragRockTable >> (index & 15)) & 1; }
void SetFragBoxTable(int index) { fragBoxTable |= 1 << (index & 15); }
void SetFragPotTable(int index) { fragPotTable |= 1 << (index & 15); }
void SetFragRockTable(int index) { fragRockTable |= 1 << (index & 15); }
struct DisappearingModel { u8 reserved[0x16]; u16 flags; };
struct DisappearingObject { u8 reserved[0x48]; struct DisappearingModel *model; };
int SetDisappearance(struct DisappearingObject *object) {
    object->model->flags &= 0xfffe;
    return 0;
}
void SetBobjBroken(u8 *object) {
    if (object && object[10] == 1) object[10] = 2;
}
void SetMobjEventFlag(int index) { eventTable |= 1 << (index & 31); }
int CheckMobjEventFlag(int index) { return (eventTable >> (index & 31)) & 1; }
void ResetMobjEventFlag(int index) { eventTable &= ~(1 << (index & 31)); }
