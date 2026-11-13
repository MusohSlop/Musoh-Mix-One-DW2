#ifndef DW2_291_MPC_H
#define DW2_291_MPC_H
/* Shared declarations for Sony libmpeg mpc.c (TU 291): macroblock/picture layer decoding. */
#include "288_mpeg.h"

#define IPU_CMD   ((volatile u_int *)0x10002000)
#define IPU_CMD64 ((volatile long *)0x10002000)
#define IPU_CTRL  ((volatile u_int *)0x10002010)
#define IPU_BP    ((volatile u_int *)0x10002020)

extern int _isTop32dirty;
extern int _isDirty[10];
extern int _qscqsc, _intra_slice;
extern int _trFrameNumberA, _trFrameNumber, _tmpRefBase, _tmpRefGOPreset;
extern int _drop_frame_flag, _time_code_hours, _time_code_minutes, _time_code_seconds, _time_code_pictures;
extern int _closed_gop, _broken_link;
extern int _copyright_flag, _copyright_identifier, _original_or_copy;
extern int _copyright_number_1, _copyright_number_2, _copyright_number_3;
extern int _load_intra_quantizer_matrix, _load_non_intra_quantizer_matrix;
extern int _picture_coding_type, _temporal_reference;
extern _RefImage *_curFrame, *_curTop, *_curBot;
extern void _extensionAndUserData(void);
extern void _sendIpuCommand(u_int cmd);
extern void _dispRefImage(_RefImage *ref, int n);
extern void _dispRefImageField(_RefImage *top, _RefImage *bot, int n);
extern int _pictureData0(int frame);

extern u_int _nextBit(int n);
extern u_int _peepBit(int n);
extern void _flushBuf(int n);
extern int _ipuVdec(int type);
extern int _extrainfo(void);
extern void _waitIpuIdle(void);

#endif
