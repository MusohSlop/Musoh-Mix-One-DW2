typedef struct File{int id,size,pad[2];}File;
typedef struct Header{int pad[2],bytes,count;}Header;
extern File lineFile[];
extern void *pLineHeapHead,*pLineHeap;
extern void*sec_read(int,int),*malloc(unsigned int),*SetLine(void*);
extern void free(void*),SetLineBoundingBox(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void OpenLineFile(int id){Header*file=sec_read(lineFile[id].id,1);int bytes=file->bytes;free(file);pLineHeapHead=malloc(bytes*(__SIZEOF_POINTER__ == 8 ? 2 : 1));if(pLineHeapHead){int i,count;void*p;pLineHeap=pLineHeapHead;file=sec_read(lineFile[id].id,lineFile[id].size);count=file->count;p=file+1;for(i=0;i<count;i++){p=SetLine(p);if(!p)goto failed;}free(file);SetLineBoundingBox();return;failed:free(file);}}
#else
void OpenLineFile(int id){Header*file=sec_read(lineFile[id].id,1);int bytes=file->bytes;free(file);pLineHeapHead=malloc(bytes);if(pLineHeapHead){int i,count;void*p;pLineHeap=pLineHeapHead;file=sec_read(lineFile[id].id,lineFile[id].size);count=file->count;p=file+1;for(i=0;i<count;i++){p=SetLine(p);if(!p)goto failed;}free(file);SetLineBoundingBox();return;failed:free(file);}}
#endif
