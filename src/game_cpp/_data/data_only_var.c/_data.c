/* Data of data-only var.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
#endif


extern u_int defIQM[16];
extern u_int defNIQM[16];
extern u_int _f_code[4];
extern u_int _frame_center_horizontal_offset[3];
extern u_int _frame_center_vertical_offset[3];
extern u_int _refFrame0[26];
extern u_int _refFrame1[26];
extern u_int _refFrame2[26];
extern u_int _refTop0[26];
extern u_int _refTop1[26];
extern u_int _refTop2[26];
extern u_int _refBot0[26];
extern u_int _refBot1[26];
extern u_int _refBot2[26];
extern u_int _mbcont[162];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *_forwFrame[1];
#else
extern u_int _forwFrame[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *_backFrame[1];
#else
extern u_int _backFrame[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *_zFrame[1];
#else
extern u_int _zFrame[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *_forwTop[1];
#else
extern u_int _forwTop[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *_backTop[1];
#else
extern u_int _backTop[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *_zTop[1];
#else
extern u_int _zTop[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *_forwBot[1];
#else
extern u_int _forwBot[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *_backBot[1];
#else
extern u_int _backBot[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *_zBot[1];
#else
extern u_int _zBot[1];
#endif
extern u_int _isTop32dirty[1];
extern u_int _tmp_flag[1];
extern u_int _ipucmd[1];
extern u_int _ipuctrl[1];
extern u_int _ipubp[1];
extern u_int _iputop[1];
extern u_int _d4tadr[1];
extern u_int _d4madr[1];
extern u_int _d4chcr[1];
extern u_int _d4qwc[1];
extern u_int _d3madr[1];
extern u_int _d3chcr[1];
extern u_int _d3qwc[1];
extern u_int _bsDataSize[1];
extern u_int _totalFrames[1];
extern u_int _isError[1];
extern u_int _picWidth[1];
extern u_int _picHeight[1];
extern u_int _cWidth[1];
extern u_int _cHeight[1];
extern u_int _isSecondField[1];
extern u_int _horizontal_size[1];
extern u_int _vertical_size[1];
extern u_int _widthMB[1];
extern u_int _heightMB[1];
extern u_int _aspect_ratio_information[1];
extern u_int _frame_rate_code[1];
extern u_int _bit_rate_value[1];
extern u_int _vbv_buffer_size_value[1];
extern u_int _constrained_parameters_flag[1];
extern u_int _profile_and_level_indication[1];
extern u_int _progressive_sequence[1];
extern u_int _chroma_format[1];
extern u_int _low_delay[1];
extern u_int _frame_rate_extension_n[1];
extern u_int _frame_rate_extension_d[1];
extern u_int _video_format[1];
extern u_int _color_description[1];
extern u_int _color_primaries[1];
extern u_int _transfer_characteristics[1];
extern u_int _matrix_coefficients[1];
extern u_int _display_horizontal_size[1];
extern u_int _display_vertical_size[1];
extern u_int _temporal_reference[1];
extern u_int _picture_coding_type[1];
extern u_int _vbv_delay[1];
extern u_int _full_pel_forward_vector[1];
extern u_int _forward_f_code[1];
extern u_int _full_pel_backward_vector[1];
extern u_int _backward_f_code[1];
extern u_int _intra_dc_precision[1];
extern u_int _picture_structure[1];
extern u_int _top_field_first[1];
extern u_int _frame_pred_frame_dct[1];
extern u_int _concealment_motion_vectors[1];
extern u_int _intra_vlc_format[1];
extern u_int _repeat_first_field[1];
extern u_int _chroma_420_type[1];
extern u_int _progressive_frame[1];
extern u_int _composite_display_flag[1];
extern u_int _v_axis[1];
extern u_int _field_sequence[1];
extern u_int _sub_carrier[1];
extern u_int _burst_amplitude[1];
extern u_int _sub_carrier_phase[1];
extern u_int _copyright_flag[1];
extern u_int _copyright_identifier[1];
extern u_int _original_or_copy[1];
extern u_int _copyright_number_1[1];
extern u_int _copyright_number_2[1];
extern u_int _copyright_number_3[1];
extern u_int _drop_frame_flag[1];
extern u_int _time_code_hours[1];
extern u_int _time_code_minutes[1];
extern u_int _time_code_seconds[1];
extern u_int _time_code_pictures[1];
extern u_int _closed_gop[1];
extern u_int _broken_link[1];
extern u_int _trFrameNumber[1];
extern u_int _sp_dcr[1];
extern u_int _qscqsc[1];
extern u_int _curFrame[1];
extern u_int _curTop[1];
extern u_int _curBot[1];
extern u_int _isOutputPicture[1];
extern u_int _headerPts[2];
extern u_int _headerDts[2];
extern u_int _top32[1];
extern u_int _top32len[1];
extern u_int _load_intra_quantizer_matrix[1];
extern u_int _load_non_intra_quantizer_matrix[1];
extern u_int _load_chroma_intra_quantizer_matrix[1];
extern u_int _load_chroma_non_intra_quantizer_matrix[1];
extern u_int _isMpeg2[1];
extern u_int _q_scale_type[1];
extern u_int _alternate_scan[1];
extern u_int _priority_breakpoint[1];
extern u_int _intra_slice[1];

/* .data 64 B */
u_int defIQM[16] = {
    0x13101008, 0x16161310, 0x16161616, 0x1b1a181a,
    0x1a1a1b1b, 0x1b1b1a1a, 0x1d1d1d1b, 0x1d222222,
    0x1b1b1d1d, 0x20201d1d, 0x26252222, 0x22232325,
    0x28262623, 0x30302828, 0x38382e2e, 0x5345453a
};
/* .data 64 B */
u_int defNIQM[16] = {
    0x10101010, 0x10101010, 0x10101010, 0x10101010,
    0x10101010, 0x10101010, 0x10101010, 0x10101010,
    0x10101010, 0x10101010, 0x10101010, 0x10101010,
    0x10101010, 0x10101010, 0x10101010, 0x10101010
};
/* .data 16 B */
u_int _f_code[4] = {
    0
};
/* .data 12 B */
u_int _frame_center_horizontal_offset[3] = {
    0
};
/* .data 12 B */
u_int _frame_center_vertical_offset[3] = {
    0
};
/* .data 104 B */
u_int _refFrame0[26] = {
    0
};
/* .data 104 B */
u_int _refFrame1[26] = {
    0
};
/* .data 104 B */
u_int _refFrame2[26] = {
    0
};
/* .data 104 B */
u_int _refTop0[26] = {
    0
};
/* .data 104 B */
u_int _refTop1[26] = {
    0
};
/* .data 104 B */
u_int _refTop2[26] = {
    0
};
/* .data 104 B */
u_int _refBot0[26] = {
    0
};
/* .data 104 B */
u_int _refBot1[26] = {
    0
};
/* .data 104 B */
u_int _refBot2[26] = {
    0
};
/* .data 648 B */
u_int _mbcont[162] = {
    0
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
void *_forwFrame[1] = {
    _refFrame0
};
#else
/* .sdata 4 B */
u_int _forwFrame[1] = {
    (u_int)_refFrame0
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
void *_backFrame[1] = {
    _refFrame1
};
#else
/* .sdata 4 B */
u_int _backFrame[1] = {
    (u_int)_refFrame1
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
void *_zFrame[1] = {
    _refFrame2
};
#else
/* .sdata 4 B */
u_int _zFrame[1] = {
    (u_int)_refFrame2
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
void *_forwTop[1] = {
    _refTop0
};
#else
/* .sdata 4 B */
u_int _forwTop[1] = {
    (u_int)_refTop0
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
void *_backTop[1] = {
    _refTop1
};
#else
/* .sdata 4 B */
u_int _backTop[1] = {
    (u_int)_refTop1
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
void *_zTop[1] = {
    _refTop2
};
#else
/* .sdata 4 B */
u_int _zTop[1] = {
    (u_int)_refTop2
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
void *_forwBot[1] = {
    _refBot0
};
#else
/* .sdata 4 B */
u_int _forwBot[1] = {
    (u_int)_refBot0
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
void *_backBot[1] = {
    _refBot1
};
#else
/* .sdata 4 B */
u_int _backBot[1] = {
    (u_int)_refBot1
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
void *_zBot[1] = {
    _refBot2
};
#else
/* .sdata 4 B */
u_int _zBot[1] = {
    (u_int)_refBot2
};
#endif
/* .sdata 4 B */
u_int _isTop32dirty[1] = {
    0x00000001
};
/* .sdata 4 B */
u_int _tmp_flag[1] = {
    0
};
/* .sdata 4 B */
u_int _ipucmd[1] = {
    0x10002000
};
/* .sdata 4 B */
u_int _ipuctrl[1] = {
    0x10002010
};
/* .sdata 4 B */
u_int _ipubp[1] = {
    0x10002020
};
/* .sdata 4 B */
u_int _iputop[1] = {
    0x10002030
};
/* .sdata 4 B */
u_int _d4tadr[1] = {
    0x1000b430
};
/* .sdata 4 B */
u_int _d4madr[1] = {
    0x1000b410
};
/* .sdata 4 B */
u_int _d4chcr[1] = {
    0x1000b400
};
/* .sdata 4 B */
u_int _d4qwc[1] = {
    0x1000b420
};
/* .sdata 4 B */
u_int _d3madr[1] = {
    0x1000b010
};
/* .sdata 4 B */
u_int _d3chcr[1] = {
    0x1000b000
};
/* .sdata 4 B */
u_int _d3qwc[1] = {
    0x1000b020
};
/* .sdata 4 B */
u_int _bsDataSize[1] = {
    0
};
/* .sdata 4 B */
u_int _totalFrames[1] = {
    0
};
/* .sdata 4 B */
u_int _isError[1] = {
    0
};
/* .sdata 4 B */
u_int _picWidth[1] = {
    0
};
/* .sdata 4 B */
u_int _picHeight[1] = {
    0
};
/* .sdata 4 B */
u_int _cWidth[1] = {
    0
};
/* .sdata 4 B */
u_int _cHeight[1] = {
    0
};
/* .sdata 4 B */
u_int _isSecondField[1] = {
    0
};
/* .sdata 4 B */
u_int _horizontal_size[1] = {
    0
};
/* .sdata 4 B */
u_int _vertical_size[1] = {
    0
};
/* .sdata 4 B */
u_int _widthMB[1] = {
    0
};
/* .sdata 4 B */
u_int _heightMB[1] = {
    0
};
/* .sdata 4 B */
u_int _aspect_ratio_information[1] = {
    0
};
/* .sdata 4 B */
u_int _frame_rate_code[1] = {
    0
};
/* .sdata 4 B */
u_int _bit_rate_value[1] = {
    0
};
/* .sdata 4 B */
u_int _vbv_buffer_size_value[1] = {
    0
};
/* .sdata 4 B */
u_int _constrained_parameters_flag[1] = {
    0
};
/* .sdata 4 B */
u_int _profile_and_level_indication[1] = {
    0
};
/* .sdata 4 B */
u_int _progressive_sequence[1] = {
    0
};
/* .sdata 4 B */
u_int _chroma_format[1] = {
    0
};
/* .sdata 4 B */
u_int _low_delay[1] = {
    0
};
/* .sdata 4 B */
u_int _frame_rate_extension_n[1] = {
    0
};
/* .sdata 4 B */
u_int _frame_rate_extension_d[1] = {
    0
};
/* .sdata 4 B */
u_int _video_format[1] = {
    0
};
/* .sdata 4 B */
u_int _color_description[1] = {
    0
};
/* .sdata 4 B */
u_int _color_primaries[1] = {
    0
};
/* .sdata 4 B */
u_int _transfer_characteristics[1] = {
    0
};
/* .sdata 4 B */
u_int _matrix_coefficients[1] = {
    0
};
/* .sdata 4 B */
u_int _display_horizontal_size[1] = {
    0
};
/* .sdata 4 B */
u_int _display_vertical_size[1] = {
    0
};
/* .sdata 4 B */
u_int _temporal_reference[1] = {
    0
};
/* .sdata 4 B */
u_int _picture_coding_type[1] = {
    0
};
/* .sdata 4 B */
u_int _vbv_delay[1] = {
    0
};
/* .sdata 4 B */
u_int _full_pel_forward_vector[1] = {
    0
};
/* .sdata 4 B */
u_int _forward_f_code[1] = {
    0
};
/* .sdata 4 B */
u_int _full_pel_backward_vector[1] = {
    0
};
/* .sdata 4 B */
u_int _backward_f_code[1] = {
    0
};
/* .sdata 4 B */
u_int _intra_dc_precision[1] = {
    0
};
/* .sdata 4 B */
u_int _picture_structure[1] = {
    0
};
/* .sdata 4 B */
u_int _top_field_first[1] = {
    0
};
/* .sdata 4 B */
u_int _frame_pred_frame_dct[1] = {
    0
};
/* .sdata 4 B */
u_int _concealment_motion_vectors[1] = {
    0
};
/* .sdata 4 B */
u_int _intra_vlc_format[1] = {
    0
};
/* .sdata 4 B */
u_int _repeat_first_field[1] = {
    0
};
/* .sdata 4 B */
u_int _chroma_420_type[1] = {
    0
};
/* .sdata 4 B */
u_int _progressive_frame[1] = {
    0
};
/* .sdata 4 B */
u_int _composite_display_flag[1] = {
    0
};
/* .sdata 4 B */
u_int _v_axis[1] = {
    0
};
/* .sdata 4 B */
u_int _field_sequence[1] = {
    0
};
/* .sdata 4 B */
u_int _sub_carrier[1] = {
    0
};
/* .sdata 4 B */
u_int _burst_amplitude[1] = {
    0
};
/* .sdata 4 B */
u_int _sub_carrier_phase[1] = {
    0
};
/* .sdata 4 B */
u_int _copyright_flag[1] = {
    0
};
/* .sdata 4 B */
u_int _copyright_identifier[1] = {
    0
};
/* .sdata 4 B */
u_int _original_or_copy[1] = {
    0
};
/* .sdata 4 B */
u_int _copyright_number_1[1] = {
    0
};
/* .sdata 4 B */
u_int _copyright_number_2[1] = {
    0
};
/* .sdata 4 B */
u_int _copyright_number_3[1] = {
    0
};
/* .sdata 4 B */
u_int _drop_frame_flag[1] = {
    0
};
/* .sdata 4 B */
u_int _time_code_hours[1] = {
    0
};
/* .sdata 4 B */
u_int _time_code_minutes[1] = {
    0
};
/* .sdata 4 B */
u_int _time_code_seconds[1] = {
    0
};
/* .sdata 4 B */
u_int _time_code_pictures[1] = {
    0
};
/* .sdata 4 B */
u_int _closed_gop[1] = {
    0
};
/* .sdata 4 B */
u_int _broken_link[1] = {
    0
};
/* .sdata 4 B */
u_int _trFrameNumber[1] = {
    0
};
/* .sdata 4 B */
u_int _sp_dcr[1] = {
    0
};
/* .sdata 4 B */
u_int _qscqsc[1] = {
    0
};
/* .sdata 4 B */
u_int _curFrame[1] = {
    0
};
/* .sdata 4 B */
u_int _curTop[1] = {
    0
};
/* .sdata 4 B */
u_int _curBot[1] = {
    0
};
/* .sdata 4 B */
u_int _isOutputPicture[1] = {
    0
};
/* .sdata 8 B */
u_int _headerPts[2] = {
    0
};
/* .sdata 8 B */
u_int _headerDts[2] = {
    0
};
/* .sdata 4 B */
u_int _top32[1] = {
    0
};
/* .sdata 4 B */
u_int _top32len[1] = {
    0
};
/* .sdata 4 B */
u_int _load_intra_quantizer_matrix[1] = {
    0
};
/* .sdata 4 B */
u_int _load_non_intra_quantizer_matrix[1] = {
    0
};
/* .sdata 4 B */
u_int _load_chroma_intra_quantizer_matrix[1] = {
    0
};
/* .sdata 4 B */
u_int _load_chroma_non_intra_quantizer_matrix[1] = {
    0
};
/* .sdata 4 B */
u_int _isMpeg2[1] = {
    0
};
/* .sdata 4 B */
u_int _q_scale_type[1] = {
    0
};
/* .sdata 4 B */
u_int _alternate_scan[1] = {
    0
};
/* .sdata 4 B */
u_int _priority_breakpoint[1] = {
    0
};
/* .sdata 4 B */
u_int _intra_slice[1] = {
    0
};
