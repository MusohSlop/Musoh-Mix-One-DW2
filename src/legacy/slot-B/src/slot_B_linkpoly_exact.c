typedef struct PolyBlock{struct PolyBlock*prev,*next;unsigned char data[8];}PolyBlock;
PolyBlock*LinkPolyBlock(PolyBlock*head,PolyBlock*item){if(!head)item->prev=0;else{while(head->next)head=head->next;head->next=item;item->prev=head;}item->next=0;return item;}
typedef struct ULine{struct ULine*next;unsigned char data[12];}ULine;
ULine*LinkULineBlock(ULine*head,ULine*item){if(!head)item->next=0;else{while(head->next)head=head->next;head->next=item;item->next=0;}return item;}
