typedef struct Node{struct Node*prev,*next;unsigned unused;unsigned short key;}Node;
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
