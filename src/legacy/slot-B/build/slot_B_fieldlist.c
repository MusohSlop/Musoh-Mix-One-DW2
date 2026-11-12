typedef struct Node{struct Node*next;void*data;}Node;
typedef struct Cell{unsigned int pad;Node*head[4];unsigned char tail[12];}Cell;
extern Cell fieldObj[16][16];
extern void*malloc(unsigned int);
int SetCobjListInField(void*data,int x,int y,int kind){Node*n=malloc(sizeof(Node));Node*p;if(!n)return 0;n->data=data;n->next=0;p=fieldObj[y][x].head[kind];if(!p)fieldObj[y][x].head[kind]=n;else{while(p->next)p=p->next;p->next=n;}return 1;}
