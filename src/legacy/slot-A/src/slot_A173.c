typedef unsigned long long u64;
typedef unsigned int u32;
typedef struct {u32 word[4];} Block;
typedef struct {int sector,count;u32 bytes,pad;} File;
typedef struct {u64 texture;Block*data;u32 count;Block*parts;char rest[12];} Model;
extern Model gModelData[39];
extern int gModelTable[40],gReadClutType[8];
extern File tim_file_sec[39];
extern u64*gulTexData,gFreeTexBuff;
extern u64 init_model_texture2(File*,int,int*,int);
extern void*pMemAlign(int,unsigned);
extern void InitWeaponTexture(void),InitHorseTexture(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void init_stage_model(int unused,unsigned style){int tex=360,base=3,i;Model*m;int*entry;gFreeTexBuff=gulTexData[96];for(m=gModelData,entry=gModelTable,i=0;*entry!=-1;i++,m++,entry++){int id=*entry,flags;switch(id){case 28:case 29:case 31:case 32:flags=gReadClutType[style];if(style<=1)flags|=128;break;case 33:case 36:case 37:case 38:flags=gReadClutType[style];break;default:flags=0;break;}m->texture=init_model_texture2(&tim_file_sec[id],base+i,&tex,flags);if(m->data){/* PC (64-bit): the header's two words keep their offsets from the header (set_draw_model, include/dw2_fileptr.h); an item (the model's own memory) keeps its part's address as a pointer */typedef struct {u32 a,b;void*data;u32 pad;} Item;Block*data=m->data,*p;Item*out;unsigned j;p=(Block*)((char*)data+(int)data->word[2]);m->count=p->word[0];p++;m->parts=pMemAlign(16,m->count*sizeof(Item));out=(Item*)m->parts;for(j=0;j<m->count;j++,out++){out->a=p->word[0];out->data=p+1;out->b=p->word[1];p+=p->word[2];}}}InitWeaponTexture();InitHorseTexture();}
#else
void init_stage_model(int unused,unsigned style){int tex=360,base=3,i;Model*m;int*entry;gFreeTexBuff=gulTexData[96];for(m=gModelData,entry=gModelTable,i=0;*entry!=-1;i++,m++,entry++){int id=*entry,flags;switch(id){case 28:case 29:case 31:case 32:flags=gReadClutType[style];if(style<=1)flags|=128;break;case 33:case 36:case 37:case 38:flags=gReadClutType[style];break;default:flags=0;break;}m->texture=init_model_texture2(&tim_file_sec[id],base+i,&tex,flags);if(m->data){Block*data=m->data,*p,*out;unsigned j;data->word[1]+=(u32)data;data->word[2]+=(u32)data;p=(Block*)data->word[2];m->count=p->word[0];p++;m->parts=pMemAlign(16,m->count*16);out=m->parts;for(j=0;j<m->count;j++,out++){out->word[0]=p->word[0];out->word[2]=(u32)(p+1);out->word[1]=p->word[1];p+=p->word[2];}}}InitWeaponTexture();InitHorseTexture();}
#endif
