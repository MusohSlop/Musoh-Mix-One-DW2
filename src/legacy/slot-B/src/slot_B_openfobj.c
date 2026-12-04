typedef struct File{int id,size,pad[2];}File;
typedef struct Header{int pad[2],bytes,count;}Header;
extern File fobjFile[];
extern void*pFobjHeapHead,*pFobjHeap;
extern void*sec_read(int,int),*malloc(unsigned int),*SetFobject(void*);
extern void free(void*),ResetFobjId(void),OpenFobjectData(int,int),OpenLineFile(int),OpenULineFile(int),OpenAreaSeFile(int),OpenWeatherFile(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void OpenFobjectFile(int stage){Header*file=sec_read(fobjFile[stage].id,1);int bytes=file->bytes;free(file);pFobjHeapHead=malloc(bytes*(__SIZEOF_POINTER__ == 8 ? 2 : 1));if(pFobjHeapHead){int i,count;void*p;pFobjHeap=pFobjHeapHead;file=sec_read(fobjFile[stage].id,fobjFile[stage].size);count=file->count;p=file+1;for(i=0;i<count;i++)p=SetFobject(p);free(file);ResetFobjId();OpenFobjectData(stage,count);OpenLineFile(stage);OpenULineFile(stage);OpenAreaSeFile(stage);OpenWeatherFile(stage);}}
#else
void OpenFobjectFile(int stage){Header*file=sec_read(fobjFile[stage].id,1);int bytes=file->bytes;free(file);pFobjHeapHead=malloc(bytes);if(pFobjHeapHead){int i,count;void*p;pFobjHeap=pFobjHeapHead;file=sec_read(fobjFile[stage].id,fobjFile[stage].size);count=file->count;p=file+1;for(i=0;i<count;i++)p=SetFobject(p);free(file);ResetFobjId();OpenFobjectData(stage,count);OpenLineFile(stage);OpenULineFile(stage);OpenAreaSeFile(stage);OpenWeatherFile(stage);}}
#endif
