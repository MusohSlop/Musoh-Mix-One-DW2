#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Sheet {char pad[8]; void *dw2_p8[2]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad_10[336];float position[4];char pad1[112];float width,height;char pad2[14];unsigned short alpha;char pad3[4];unsigned short timer,duration;char pad4[4];unsigned short texture,start,end,delay,frame;char pad5[18];float spawn[4];} Sheet;
#else
typedef struct Sheet {char pad[352];float position[4];char pad1[112];float width,height;char pad2[14];unsigned short alpha;char pad3[4];unsigned short timer,duration;char pad4[4];unsigned short texture,start,end,delay,frame;char pad5[18];float spawn[4];} Sheet;
#endif
extern int g_bEventNow;
extern int rand(void);
extern void UnlinkList(Sheet*),Setsheet_objST(Sheet*),_AddEffectSyokuFireSmoke(float*);
void _ControlEffectSyokuFireSmoke(Sheet *sheet) {
 if(!g_bEventNow){UnlinkList(sheet);return;}
 if(!sheet->alpha){UnlinkList(sheet);return;}
 Setsheet_objST(sheet);
 sheet->position[1]-=rand()%3+3.0f;
 sheet->position[2]-=rand()%5;
 sheet->height+=0.005f;sheet->width+=0.005f;
 if(sheet->frame<sheet->delay)sheet->frame++;
 else {sheet->frame=0;sheet->texture++;if(sheet->texture>=sheet->end)sheet->texture=sheet->start;}
 if(sheet->timer==0)sheet->alpha=sheet->alpha>4?sheet->alpha-4:0;
 else {
  if(sheet->timer==sheet->duration)_AddEffectSyokuFireSmoke(sheet->spawn);
  sheet->timer--;
 }
}
