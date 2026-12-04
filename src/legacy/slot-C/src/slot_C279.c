typedef struct StageFile {int sector,size;int pad[2];} StageFile;
typedef struct ULineFile {int size,count,field_count,block_count;unsigned char records[1];} ULineFile;
extern StageFile unitLineFile[8];
extern void*pUlHeapHead,*pUlHeap;
extern int fieldHeaderNum,blockHeaderNum;
extern void*sec_read(int,int);
extern void*malloc(unsigned int);
extern void free(void*);
extern void*SetULine(void*);
extern void FreeULines(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void OpenULineFile(int stage){int*file=sec_read(unitLineFile[stage].sector,1);int size=file[0];free(file);pUlHeapHead=malloc(size*(__SIZEOF_POINTER__ == 8 ? 2 : 1));if(pUlHeapHead){int*record;int i,count;pUlHeap=pUlHeapHead;file=sec_read(unitLineFile[stage].sector,unitLineFile[stage].size);record=file+1;count=*record++;fieldHeaderNum=*record++;blockHeaderNum=*record++;for(i=0;i<count;i++){record=SetULine(record);if(!record)goto failed;}free(file);return;failed:free(file);FreeULines();}}
#else
void OpenULineFile(int stage){int*file=sec_read(unitLineFile[stage].sector,1);int size=file[0];free(file);pUlHeapHead=malloc(size);if(pUlHeapHead){int*record;int i,count;pUlHeap=pUlHeapHead;file=sec_read(unitLineFile[stage].sector,unitLineFile[stage].size);record=file+1;count=*record++;fieldHeaderNum=*record++;blockHeaderNum=*record++;for(i=0;i<count;i++){record=SetULine(record);if(!record)goto failed;}free(file);return;failed:free(file);FreeULines();}}
#endif
