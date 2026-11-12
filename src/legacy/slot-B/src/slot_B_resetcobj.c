typedef struct CobjNode {struct CobjNode*next;} CobjNode;
typedef struct FieldCell {void*fobj;CobjNode*cobj[4];void*other[3];} FieldCell;
extern FieldCell fieldObj[16][16];
extern void free(void*);
void ResetCobjList(void){int row,column,list;for(row=0;row<16;row++)for(column=0;column<16;column++)for(list=0;list<4;list++){CobjNode*p=fieldObj[row][column].cobj[list];while(p){CobjNode*next=p->next;free(p);p=next;}}}
