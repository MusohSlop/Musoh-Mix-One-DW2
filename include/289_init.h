#ifndef DW2_289_INIT_H
#define DW2_289_INIT_H
/* Shared declarations for Sony libmpeg init.c (TU 289): sequence-level header parsing. */
#include "288_mpeg.h"

typedef struct {
    int type;
    char *errMessage;
} sceMpegCbDataError;

#define IPU_CMD   ((volatile u_int *)0x10002000)
#define IPU_CTRL  ((volatile u_int *)0x10002010)
#define D3_CHCR   ((volatile u_int *)0x1000b000)
#define D3_QWC    ((volatile u_int *)0x1000b020)
#define D4_CHCR   ((volatile u_int *)0x1000b400)
#define D4_MADR   ((volatile u_int *)0x1000b410)
#define D4_QWC    ((volatile u_int *)0x1000b420)
#define D4_TADR   ((volatile u_int *)0x1000b430)
#define D8_CHCR   ((volatile u_int *)0x1000d400)
#define D8_QWC    ((volatile u_int *)0x1000d420)

#define UNCACHED(p) ((((u_int)(p)) & 0x0fffffff) | 0x20000000)

extern int _isMpeg2, _isTop32dirty, _sp_dcr;
extern int _horizontal_size, _vertical_size, _aspect_ratio_information, _frame_rate_code;
extern int _bit_rate_value, _vbv_buffer_size_value, _constrained_parameters_flag;
extern int _load_intra_quantizer_matrix, _load_non_intra_quantizer_matrix;
extern int _chroma_format, _profile_and_level_indication, _progressive_sequence;
extern int _frame_rate_extension_d, _frame_rate_extension_n, _low_delay;
extern int _video_format, _color_description, _color_primaries, _transfer_characteristics;
extern int _matrix_coefficients, _display_horizontal_size, _display_vertical_size;
extern int _frame_pred_frame_dct, _progressive_frame;
extern int _widthMB, _heightMB, _picWidth, _picHeight, _cWidth, _cHeight;
extern u_long128 defIQM[4], defNIQM[4];
extern u_char *_mbcont[162];

extern void _ipuSetMPEG1(int mpeg1);
extern u_int _nextBit(int n);
extern void _waitIpuIdle(void);
extern void _sendIpuCommand(u_int cmd);
extern void _extensionAndUserData(void);
extern void _dispRefImage(_RefImage *ref, int n);
extern void _dispRefImageField(_RefImage *top, _RefImage *bot, int n);
extern int sceIpuSync(int mode, unsigned short timeout);
extern int printf(const char *fmt, ...);
extern int sprintf(char *buf, const char *fmt, ...);
extern void _alalcFree(_alalc *a);
extern void _initSeq(sceMpeg *mp);
extern void _setDefaultQM(u_int cmd, u_long128 *qm);
extern void _initRefImages(_RefImage *f0, _RefImage *f1, _RefImage *f2, _RefImage *t0, _RefImage *t1,
                           _RefImage *t2, _RefImage *b0, _RefImage *b1, _RefImage *b2,
                           u_char *buf0, u_char *buf1, u_char *buf2);
extern int _RefImageInit(_RefImage *ref, int width, int height);
extern void _ErrMessage(char *msg);

#endif
