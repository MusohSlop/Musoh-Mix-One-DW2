typedef struct FobjHeader {struct FobjHeader *prev,*next;int id;} FobjHeader;
typedef struct FieldObjects {FobjHeader *fobj;void *unknown[7];} FieldObjects;
extern FieldObjects fieldObj[16][16];
FobjHeader *GetFobjHeader(int id){int row,column;for(row=0;row<16;row++)for(column=0;column<16;column++){FobjHeader *p=fieldObj[row][column].fobj;while(p){if(p->id==id)return p;p=p->next;}}return 0;}
