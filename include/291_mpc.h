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
/* motion-compensation kernel argument (the _rix_* / _ri0_* MMI routines), 28 bytes */
typedef struct {
    u_long128 *dst;     /* 0x00 */
    int shift;          /* 0x04 byte alignment for qfsrv */
    int count;          /* 0x08 */
    int flags;          /* 0x0c */
    int stride;         /* 0x10 */
    u_char *src0;       /* 0x14 */
    u_char *src1;       /* 0x18 */
} _MCArg;
typedef void (*_MCFunc)(_MCArg *a);

/* macroblock work area: two 320-byte entries (double-buffered) and the current index */
typedef struct {
    u_char *buf;        /* 0x000 */
    u_long128 *dct;     /* 0x004 IPU DMA source */
    int pad08[8];
    _MCFunc mc0[4];     /* 0x028 */
    _MCFunc mc1[4];     /* 0x038 */
    _MCArg arg0[4];     /* 0x048 */
    _MCArg arg1[4];     /* 0x0b8 */
    u_long128 *dst;     /* 0x128 */
    int nmc;            /* 0x12c */
    int intra;          /* 0x130 */
    int pad134;
    int hasMC;          /* 0x138 */
    int isSkipped;      /* 0x13c */
} _MbContEntry;         /* 0x140 */
typedef struct {
    _MbContEntry e[2];  /* 0x000 */
    int cur;            /* 0x280 */
    int last;           /* 0x284 */
} _MbCont;
extern _MbCont _mbcont;

extern int _vbv_delay, _full_pel_forward_vector, _forward_f_code, _full_pel_backward_vector, _backward_f_code;
extern int _f_code[2][2];
extern int _intra_dc_precision, _top_field_first, _frame_pred_frame_dct, _concealment_motion_vectors;
extern int _q_scale_type, _intra_vlc_format, _alternate_scan, _repeat_first_field, _chroma_420_type;
extern int _progressive_frame, _composite_display_flag, _v_axis, _field_sequence, _sub_carrier;
extern int _burst_amplitude, _sub_carrier_phase;
extern int _isMpeg2, _sp_dcr, _progressive_sequence, _isError;
extern int _widthMB, _heightMB;
extern int _display_horizontal_size, _display_vertical_size;
extern void _nextStartCode(void);
extern void _copyAddRefImage(u_long128 *dst, u_long128 *src, u_long128 *add);
extern void _copyRefImage(u_long128 *dst, u_long128 *src);
extern u_long128 *_refBlockp;
extern int _slice0(int frame, int nmb);
extern int _sliceA0(int MBAmax, int *MBA, int *MBAinc, int PMV[2][2][2]);
extern int _mbAddressIncrement(void);
extern int _decMB0(int *macroblock_type, int *motion_type, int *dct_type, int PMV[2][2][2],
                   int motion_vertical_field_select[2][2], int dmvector[2]);
extern int _skipMB0(int PMV[2][2][2], int *motion_type, int motion_vertical_field_select[2],
                    int *macroblock_type);
extern int _motionComp0(int MBA, int MBAinc, int macroblock_type, int motion_type, int PMV[2][2][2],
                        int motion_vertical_field_select[2][2], int dmvector[2]);
extern int _waitBdecOut(void);
extern void _doMC(int n);
#define D8_CHCR ((volatile u_int *)0x1000d400)
#define D3_CHCR ((volatile u_int *)0x1000b000)
#define D3_MADR ((volatile u_int *)0x1000b010)
#define D3_QWC  ((volatile u_int *)0x1000b020)
#define D4_CHCR ((volatile u_int *)0x1000b400)
#define D4_QWC  ((volatile u_int *)0x1000b420)
/* scratchpad DMA: from-SPR (0x1000d000) and to-SPR (0x1000d400) channels */
#define SPRFR_CHCR ((volatile u_int *)0x1000d000)
#define SPRFR_MADR ((volatile u_int *)0x1000d010)
#define SPRFR_QWC  ((volatile u_int *)0x1000d020)
#define SPRFR_SADR ((volatile u_int *)0x1000d080)
#define SPRTO_CHCR ((volatile u_int *)0x1000d400)
#define SPRTO_MADR ((volatile u_int *)0x1000d410)
#define SPRTO_QWC  ((volatile u_int *)0x1000d420)
#define SPRTO_SADR ((volatile u_int *)0x1000d480)
extern int _dmVector(void);
extern void decode_motion_vector(int *pred, int r_size, int motion_code, int motion_residual, int full_pel_vector);
extern void _motionVector(int *PMV, int *dmvector, int h_r_size, int v_r_size, int dmv, int mvscale,
                          int full_pel_vector);
extern void _csc_storeRefImage(_RefImage *ref);
extern void _cpr8(_RefImage *ref);
extern void _markOutput(void);
extern void _getPtsDtsFlags(_RefImage *ref, long *pts, long *dts, u_long *flags);
extern int _isOutSizeOK(_RefImage *ref);
extern u_int _showCount[16];
extern void _updateTempTackData(void);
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
extern long _waitIpuIdle64(void);
extern int _dispatchMpegCbNodata(sceMpeg *mp);

extern u_int _top32;
extern int _top32len;

/* mpc.c inlines its own small IPU helpers (_waitIpuIdle, _sendIpuCommand) into the bit reader;
   these are the same bodies as the out-of-line copies at 0x313850/0x313838. */
static __inline__ void _waitIpuIdle_inl(void)
{
    int i = 0;

    while ((*IPU_CTRL & 0x80004000) == 0x80000000) {
        if (i++ > 5000) {
            _dispatchMpegCbNodata(_theSceMpeg);
            i = 0;
        }
    }
}

static __inline__ void _sendIpuCommand_inl(u_int cmd)
{
    *IPU_CMD = cmd;
    _isTop32dirty = _isDirty[cmd >> 28];
}

#endif
