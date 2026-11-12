typedef struct FobjHeader {struct FobjHeader *prev,*next;int id;} FobjHeader;
typedef struct FieldObjects {FobjHeader *fobj;void *unknown[7];} FieldObjects;
extern FieldObjects fieldObj[16][16];
void ResetFobjId(void){int id=0,row,column;for(row=0;row<16;row++)for(column=0;column<16;column++){FobjHeader*p=fieldObj[row][column].fobj;while(p){p->id=id;p=p->next;id++;}}}
