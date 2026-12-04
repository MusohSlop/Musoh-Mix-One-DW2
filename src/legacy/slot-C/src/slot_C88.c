typedef struct Record88 {int character,first,second,third;} Record88;
extern struct {char pad[0x140];Record88 records[330];} gstatus;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memmove(void*,const void*,__SIZE_TYPE__);
#else
extern void *memmove(void*,const void*,unsigned int);
#endif
static __inline__ void InsertDescending(Record88 *records,int offset,int character,int first,int second,int third)
{
 Record88 *slot=0,*record=records+offset;
 unsigned int i=0;
 do {
  if(record->first<first)slot=record;
  if(record->first==first) {
   if(record->second<second)slot=record;
   if(record->second==second&&record->third<=third)slot=record;
  }
  if(slot)break;
  i++;record++;
 }while(i<10);
 if(slot) {
  memmove(record+1,record,(9-i)*16);
  slot->character=character;slot->first=first;slot->second=second;slot->third=third;
 }
}
static __inline__ void InsertAscending(Record88 *records,int offset,int character,int first,int second,int third)
{
 Record88 *slot=0,*record=records+offset;
 unsigned int i=0;
 do {
  if(record->first>first)slot=record;
  if(record->first==first) {
   if(record->second>second)slot=record;
   if(record->second==second&&record->third>=third)slot=record;
  }
  if(slot)break;
  i++;record++;
 }while(i<10);
 if(slot) {
  memmove(record+1,record,(9-i)*16);
  slot->character=character;slot->first=first;slot->second=second;slot->third=third;
 }
}
void RecordDataTouroku(int stage,int character,int first,int second,int third,int fourth,int fifth)
{
 InsertDescending(gstatus.records+stage*10,0,character,first,second,0);
 InsertDescending(gstatus.records+stage*10,110,character,second,first,0);
 InsertAscending(gstatus.records+stage*10,220,character,third,fourth,fifth);
}
