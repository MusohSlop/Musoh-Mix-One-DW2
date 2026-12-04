typedef struct Vec4 {float x,y,z,w;} Vec4;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): 021_frame.h Frame (0x230 bytes): angle 0x60, x 0x70, coord pointers 0xe0, matrices 0x100, heights 0x1b0, from 0x210 */
typedef struct MotionTable {unsigned char pad[__SIZEOF_POINTER__ == 8 ? 0x60 : 0x40];Vec4 rotation,position;unsigned char pad2[0x60];void*matrix0,*matrix1;unsigned char pad3[__SIZEOF_POINTER__ == 8 ? 0x10 : 8];float matrix_data0[16],matrix_data1[16];unsigned char pad4[0x30];float height0,height1,height2;unsigned char pad5[__SIZEOF_POINTER__ == 8 ? 0x54 : 0x44];Vec4 rotation0,rotation1;} __attribute__((aligned(8))) MotionTable;
#else
typedef struct MotionTable {unsigned char pad[0x40];Vec4 rotation,position;unsigned char pad2[0x60];void*matrix0,*matrix1;unsigned char pad3[8];float matrix_data0[16],matrix_data1[16];unsigned char pad4[0x30];float height0,height1,height2;unsigned char pad5[0x44];Vec4 rotation0,rotation1;} __attribute__((aligned(8))) MotionTable;
#endif
extern MotionTable gInitMotTblData;
extern void GsInitCoordinate2(void*,void*);
void InitMotTbl(MotionTable*p){gInitMotTblData.rotation.y=p->rotation.y;gInitMotTblData.position.x=p->position.x;gInitMotTblData.position.y=p->position.y;gInitMotTblData.position.z=p->position.z;gInitMotTblData.position.w=p->position.w;p->height0=p->position.y;p->height1=p->position.y;p->height2=p->position.y;*p=gInitMotTblData;GsInitCoordinate2(0,&p->rotation);p->matrix0=p->matrix_data0;p->matrix1=p->matrix_data1;p->rotation1.x=p->rotation.x;p->rotation1.y=p->rotation.y;p->rotation1.z=p->rotation.z;p->rotation1.w=p->rotation.w;p->rotation0.x=p->rotation.x;p->rotation0.y=p->rotation.y;p->rotation0.z=p->rotation.z;p->rotation0.w=p->rotation.w;}
