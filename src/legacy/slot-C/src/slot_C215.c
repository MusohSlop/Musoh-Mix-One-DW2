#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Node{struct Node*prev,*next;void *unused;unsigned short key;}Node;   /* PC (64-bit): VertexHeader, its vertices pointer at 0x10, id at 0x18 */
#else
typedef struct Node{struct Node*prev,*next;unsigned unused;unsigned short key;}Node;
#endif
Node*LinkVertex(Node*head,Node*node,int key){
 Node*p=head;node->key=key;
 if(!head){node->prev=0;node->next=0;return node;}
 while(p->next&&p->key<key)p=p->next;
 if(p==head){
  if(!head->next&&head->key<key){head->next=node;node->prev=head;node->next=0;return head;}
  head->prev=node;node->next=head;node->prev=0;return node;
 }
 if(!p->next){
  if(p->key<key){p->next=node;node->prev=p;node->next=0;}
  else{Node*prev=p->prev;prev->next=node;p->prev=node;node->prev=prev;node->next=p;}
  return head;
 }
 node->next=p;node->prev=p->prev;p->prev->next=node;p->prev=node;
 return head;
}
