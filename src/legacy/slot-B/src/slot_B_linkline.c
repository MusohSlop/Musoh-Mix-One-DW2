#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Line{struct Line*prev,*next;void *p[2];char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char p2[0x20];void *field_30;}Line;
#else
typedef struct Line{struct Line*prev,*next;unsigned char p[0x28];unsigned int field_30;}Line;
#endif
Line*LinkLine(Line*head,Line*line){if(!head)line->prev=0;else{while(head->next)head=head->next;head->next=line;line->prev=head;}line->next=0;line->field_30=0;return line;}
