typedef unsigned char u8;
struct Reference {unsigned address,flags;};
struct Animation {unsigned type,flags,count;unsigned other[2];float phase,time;struct Reference references[0];};
struct AnimationList {int count;struct Animation first;};
extern struct AnimationList *Stg_tanip;
extern u8 *Stg_free_objp;
void init_texture_anim(void)
{
    struct AnimationList *list=Stg_tanip;
    if(list) {
        int count=list->count,index;
        struct Animation *animation=&list->first;
        for(index=0;index<count;++index) {
            struct Reference *reference=animation->references;
            unsigned n;
            float zero=0.0f;
            animation->time=zero;
            animation->phase=zero;
            for(n=0;n<animation->count;++n,++reference)
                reference->address+=(unsigned)Stg_free_objp;
            animation=(struct Animation *)reference;
        }
    }
}
