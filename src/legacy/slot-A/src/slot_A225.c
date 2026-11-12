extern int *Stg_tanip;
extern void *anim_move_texture_main(void*);
void anim_move_texture(void){
 int *data=Stg_tanip;int count,i;void *cursor;
 if(data){count=*data;cursor=data+1;for(i=0;i<count;i++)cursor=anim_move_texture_main(cursor);}
}
