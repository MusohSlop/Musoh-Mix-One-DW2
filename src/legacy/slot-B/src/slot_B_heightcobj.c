#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Obj{void *dw2_p0[5];unsigned char p[2];unsigned short flags;unsigned char p1[2];unsigned short flags1;}Obj;   /* PC (64-bit): Cobject, flags at 0x2a */
#else
typedef struct Obj{unsigned char p[0x16];unsigned short flags;unsigned char p1[2];unsigned short flags1;}Obj;
#endif
typedef struct List{struct List*next;Obj*obj;}List;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Cell{void*p;List*lists[4];void *pad[3];}Cell;
#else
typedef struct Cell{void*p;List*lists[4];unsigned char pad[12];}Cell;
#endif
extern Cell fieldObj[16][16];extern int CheckPosInBox(Obj*,float*),CalcHeightCobj(void*,void*,Obj*,float*);
Obj*GetHeightCobj(int x,int z,void*a,void*b,float*pos){int i,quadrant,exists=0;float center[4];List*p;Obj*obj;for(i=0;i<4;i++){if(fieldObj[z][x].lists[i]){exists=1;break;}}if(!exists)return 0;center[0]=(x+0.5f)*5000.0f;center[2]=(z+0.5f)*5000.0f;if(pos[0]<center[0]){if(pos[2]<center[2])quadrant=0;else quadrant=2;}else{if(pos[2]<center[2])quadrant=1;else quadrant=3;}p=fieldObj[z][x].lists[quadrant];while(p){obj=p->obj;if(!obj)return 0;if((obj->flags&1)&&!(obj->flags1&1)&&CheckPosInBox(obj,pos)&&CalcHeightCobj(a,b,obj,pos))return obj;p=p->next;}return 0;}
