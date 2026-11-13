#ifndef DW2_371_FILESTUB_H
#define DW2_371_FILESTUB_H
/* filestub.c (Sony EE libkernel, sce file I/O stubs over SIF RPC).
   Profile: cc 2.9-ee-990721, as 2.9-ee-991111a, -G0. _iob is the file's static iob table
   (local symbol at 0x474090), referenced through a symbol binding. */
typedef struct { int i_fd; int i_flag; int i_pad[2]; } _sceFsIob;   /* 16 bytes */
#define _NFILE 16
#define _SCE_FS_IOB_ALLOC 0x10000000
extern _sceFsIob _iob[_NFILE];

#endif
