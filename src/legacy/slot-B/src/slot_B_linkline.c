typedef struct Line{struct Line*prev,*next;unsigned char p[0x28];unsigned int field_30;}Line;
Line*LinkLine(Line*head,Line*line){if(!head)line->prev=0;else{while(head->next)head=head->next;head->next=line;line->prev=head;}line->next=0;line->field_30=0;return line;}
