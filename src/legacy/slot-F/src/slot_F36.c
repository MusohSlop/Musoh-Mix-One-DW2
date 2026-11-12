extern void free(void*),MEMFREE(void*);
typedef struct{unsigned size;int width,height;unsigned short planes,bits;unsigned compression,imageSize;int xppm,yppm;unsigned colors,important;char palette[1024];void*pixels;}Dib;
void Create24__7CWinDibiiPUc(Dib*s,int width,int height,unsigned char*pixels){if(s->pixels){free(s->pixels);s->pixels=0;}s->pixels=pixels;s->width=width;s->height=height;s->size=40;s->planes=1;s->bits=24;s->imageSize=0;s->xppm=0;s->yppm=0;s->colors=0;s->important=0;s->compression=0;}
