/* Data of data-only var.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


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
extern u_int _forwFrame[1];
extern u_int _backFrame[1];
extern u_int _zFrame[1];
extern u_int _forwTop[1];
extern u_int _backTop[1];
extern u_int _zTop[1];
extern u_int _forwBot[1];
extern u_int _backBot[1];
extern u_int _zBot[1];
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

/* 0x3a2680 .data 64 B */
u_int defIQM[16] = {
    0x13101008, 0x16161310, 0x16161616, 0x1b1a181a,
    0x1a1a1b1b, 0x1b1b1a1a, 0x1d1d1d1b, 0x1d222222,
    0x1b1b1d1d, 0x20201d1d, 0x26252222, 0x22232325,
    0x28262623, 0x30302828, 0x38382e2e, 0x5345453a
};
/* 0x3a26c0 .data 64 B */
u_int defNIQM[16] = {
    0x10101010, 0x10101010, 0x10101010, 0x10101010,
    0x10101010, 0x10101010, 0x10101010, 0x10101010,
    0x10101010, 0x10101010, 0x10101010, 0x10101010,
    0x10101010, 0x10101010, 0x10101010, 0x10101010
};
/* 0x3a2700 .data 16 B */
u_int _f_code[4] = {
    0
};
/* 0x3a2710 .data 12 B */
u_int _frame_center_horizontal_offset[3] = {
    0
};
/* 0x3a2720 .data 12 B */
u_int _frame_center_vertical_offset[3] = {
    0
};
/* 0x3a2730 .data 104 B */
u_int _refFrame0[26] = {
    0
};
/* 0x3a2798 .data 104 B */
u_int _refFrame1[26] = {
    0
};
/* 0x3a2800 .data 104 B */
u_int _refFrame2[26] = {
    0
};
/* 0x3a2868 .data 104 B */
u_int _refTop0[26] = {
    0
};
/* 0x3a28d0 .data 104 B */
u_int _refTop1[26] = {
    0
};
/* 0x3a2938 .data 104 B */
u_int _refTop2[26] = {
    0
};
/* 0x3a29a0 .data 104 B */
u_int _refBot0[26] = {
    0
};
/* 0x3a2a08 .data 104 B */
u_int _refBot1[26] = {
    0
};
/* 0x3a2a70 .data 104 B */
u_int _refBot2[26] = {
    0
};
/* 0x3a2ad8 .data 648 B */
u_int _mbcont[162] = {
    0
};
/* 0x3bcb48 .sdata 4 B */
u_int _forwFrame[1] = {
    (u_int)_refFrame0
};
/* 0x3bcb4c .sdata 4 B */
u_int _backFrame[1] = {
    (u_int)_refFrame1
};
/* 0x3bcb50 .sdata 4 B */
u_int _zFrame[1] = {
    (u_int)_refFrame2
};
/* 0x3bcb54 .sdata 4 B */
u_int _forwTop[1] = {
    (u_int)_refTop0
};
/* 0x3bcb58 .sdata 4 B */
u_int _backTop[1] = {
    (u_int)_refTop1
};
/* 0x3bcb5c .sdata 4 B */
u_int _zTop[1] = {
    (u_int)_refTop2
};
/* 0x3bcb60 .sdata 4 B */
u_int _forwBot[1] = {
    (u_int)_refBot0
};
/* 0x3bcb64 .sdata 4 B */
u_int _backBot[1] = {
    (u_int)_refBot1
};
/* 0x3bcb68 .sdata 4 B */
u_int _zBot[1] = {
    (u_int)_refBot2
};
/* 0x3bcb6c .sdata 4 B */
u_int _isTop32dirty[1] = {
    0x00000001
};
/* 0x3bcb70 .sdata 4 B */
u_int _tmp_flag[1] = {
    0
};
/* 0x3bcb74 .sdata 4 B */
u_int _ipucmd[1] = {
    0x10002000
};
/* 0x3bcb78 .sdata 4 B */
u_int _ipuctrl[1] = {
    0x10002010
};
/* 0x3bcb7c .sdata 4 B */
u_int _ipubp[1] = {
    0x10002020
};
/* 0x3bcb80 .sdata 4 B */
u_int _iputop[1] = {
    0x10002030
};
/* 0x3bcb84 .sdata 4 B */
u_int _d4tadr[1] = {
    0x1000b430
};
/* 0x3bcb88 .sdata 4 B */
u_int _d4madr[1] = {
    0x1000b410
};
/* 0x3bcb8c .sdata 4 B */
u_int _d4chcr[1] = {
    0x1000b400
};
/* 0x3bcb90 .sdata 4 B */
u_int _d4qwc[1] = {
    0x1000b420
};
/* 0x3bcb94 .sdata 4 B */
u_int _d3madr[1] = {
    0x1000b010
};
/* 0x3bcb98 .sdata 4 B */
u_int _d3chcr[1] = {
    0x1000b000
};
/* 0x3bcb9c .sdata 4 B */
u_int _d3qwc[1] = {
    0x1000b020
};
/* 0x3bcba0 .sdata 4 B */
u_int _bsDataSize[1] = {
    0
};
/* 0x3bcba4 .sdata 4 B */
u_int _totalFrames[1] = {
    0
};
/* 0x3bcba8 .sdata 4 B */
u_int _isError[1] = {
    0
};
/* 0x3bcbac .sdata 4 B */
u_int _picWidth[1] = {
    0
};
/* 0x3bcbb0 .sdata 4 B */
u_int _picHeight[1] = {
    0
};
/* 0x3bcbb4 .sdata 4 B */
u_int _cWidth[1] = {
    0
};
/* 0x3bcbb8 .sdata 4 B */
u_int _cHeight[1] = {
    0
};
/* 0x3bcbbc .sdata 4 B */
u_int _isSecondField[1] = {
    0
};
/* 0x3bcbc0 .sdata 4 B */
u_int _horizontal_size[1] = {
    0
};
/* 0x3bcbc4 .sdata 4 B */
u_int _vertical_size[1] = {
    0
};
/* 0x3bcbc8 .sdata 4 B */
u_int _widthMB[1] = {
    0
};
/* 0x3bcbcc .sdata 4 B */
u_int _heightMB[1] = {
    0
};
/* 0x3bcbd0 .sdata 4 B */
u_int _aspect_ratio_information[1] = {
    0
};
/* 0x3bcbd4 .sdata 4 B */
u_int _frame_rate_code[1] = {
    0
};
/* 0x3bcbd8 .sdata 4 B */
u_int _bit_rate_value[1] = {
    0
};
/* 0x3bcbdc .sdata 4 B */
u_int _vbv_buffer_size_value[1] = {
    0
};
/* 0x3bcbe0 .sdata 4 B */
u_int _constrained_parameters_flag[1] = {
    0
};
/* 0x3bcbe4 .sdata 4 B */
u_int _profile_and_level_indication[1] = {
    0
};
/* 0x3bcbe8 .sdata 4 B */
u_int _progressive_sequence[1] = {
    0
};
/* 0x3bcbec .sdata 4 B */
u_int _chroma_format[1] = {
    0
};
/* 0x3bcbf0 .sdata 4 B */
u_int _low_delay[1] = {
    0
};
/* 0x3bcbf4 .sdata 4 B */
u_int _frame_rate_extension_n[1] = {
    0
};
/* 0x3bcbf8 .sdata 4 B */
u_int _frame_rate_extension_d[1] = {
    0
};
/* 0x3bcbfc .sdata 4 B */
u_int _video_format[1] = {
    0
};
/* 0x3bcc00 .sdata 4 B */
u_int _color_description[1] = {
    0
};
/* 0x3bcc04 .sdata 4 B */
u_int _color_primaries[1] = {
    0
};
/* 0x3bcc08 .sdata 4 B */
u_int _transfer_characteristics[1] = {
    0
};
/* 0x3bcc0c .sdata 4 B */
u_int _matrix_coefficients[1] = {
    0
};
/* 0x3bcc10 .sdata 4 B */
u_int _display_horizontal_size[1] = {
    0
};
/* 0x3bcc14 .sdata 4 B */
u_int _display_vertical_size[1] = {
    0
};
/* 0x3bcc18 .sdata 4 B */
u_int _temporal_reference[1] = {
    0
};
/* 0x3bcc1c .sdata 4 B */
u_int _picture_coding_type[1] = {
    0
};
/* 0x3bcc20 .sdata 4 B */
u_int _vbv_delay[1] = {
    0
};
/* 0x3bcc24 .sdata 4 B */
u_int _full_pel_forward_vector[1] = {
    0
};
/* 0x3bcc28 .sdata 4 B */
u_int _forward_f_code[1] = {
    0
};
/* 0x3bcc2c .sdata 4 B */
u_int _full_pel_backward_vector[1] = {
    0
};
/* 0x3bcc30 .sdata 4 B */
u_int _backward_f_code[1] = {
    0
};
/* 0x3bcc34 .sdata 4 B */
u_int _intra_dc_precision[1] = {
    0
};
/* 0x3bcc38 .sdata 4 B */
u_int _picture_structure[1] = {
    0
};
/* 0x3bcc3c .sdata 4 B */
u_int _top_field_first[1] = {
    0
};
/* 0x3bcc40 .sdata 4 B */
u_int _frame_pred_frame_dct[1] = {
    0
};
/* 0x3bcc44 .sdata 4 B */
u_int _concealment_motion_vectors[1] = {
    0
};
/* 0x3bcc48 .sdata 4 B */
u_int _intra_vlc_format[1] = {
    0
};
/* 0x3bcc4c .sdata 4 B */
u_int _repeat_first_field[1] = {
    0
};
/* 0x3bcc50 .sdata 4 B */
u_int _chroma_420_type[1] = {
    0
};
/* 0x3bcc54 .sdata 4 B */
u_int _progressive_frame[1] = {
    0
};
/* 0x3bcc58 .sdata 4 B */
u_int _composite_display_flag[1] = {
    0
};
/* 0x3bcc5c .sdata 4 B */
u_int _v_axis[1] = {
    0
};
/* 0x3bcc60 .sdata 4 B */
u_int _field_sequence[1] = {
    0
};
/* 0x3bcc64 .sdata 4 B */
u_int _sub_carrier[1] = {
    0
};
/* 0x3bcc68 .sdata 4 B */
u_int _burst_amplitude[1] = {
    0
};
/* 0x3bcc6c .sdata 4 B */
u_int _sub_carrier_phase[1] = {
    0
};
/* 0x3bcc70 .sdata 4 B */
u_int _copyright_flag[1] = {
    0
};
/* 0x3bcc74 .sdata 4 B */
u_int _copyright_identifier[1] = {
    0
};
/* 0x3bcc78 .sdata 4 B */
u_int _original_or_copy[1] = {
    0
};
/* 0x3bcc7c .sdata 4 B */
u_int _copyright_number_1[1] = {
    0
};
/* 0x3bcc80 .sdata 4 B */
u_int _copyright_number_2[1] = {
    0
};
/* 0x3bcc84 .sdata 4 B */
u_int _copyright_number_3[1] = {
    0
};
/* 0x3bcc88 .sdata 4 B */
u_int _drop_frame_flag[1] = {
    0
};
/* 0x3bcc8c .sdata 4 B */
u_int _time_code_hours[1] = {
    0
};
/* 0x3bcc90 .sdata 4 B */
u_int _time_code_minutes[1] = {
    0
};
/* 0x3bcc94 .sdata 4 B */
u_int _time_code_seconds[1] = {
    0
};
/* 0x3bcc98 .sdata 4 B */
u_int _time_code_pictures[1] = {
    0
};
/* 0x3bcc9c .sdata 4 B */
u_int _closed_gop[1] = {
    0
};
/* 0x3bcca0 .sdata 4 B */
u_int _broken_link[1] = {
    0
};
/* 0x3bcca4 .sdata 4 B */
u_int _trFrameNumber[1] = {
    0
};
/* 0x3bcca8 .sdata 4 B */
u_int _sp_dcr[1] = {
    0
};
/* 0x3bccac .sdata 4 B */
u_int _qscqsc[1] = {
    0
};
/* 0x3bccb0 .sdata 4 B */
u_int _curFrame[1] = {
    0
};
/* 0x3bccb4 .sdata 4 B */
u_int _curTop[1] = {
    0
};
/* 0x3bccb8 .sdata 4 B */
u_int _curBot[1] = {
    0
};
/* 0x3bccbc .sdata 4 B */
u_int _isOutputPicture[1] = {
    0
};
/* 0x3bccc0 .sdata 8 B */
u_int _headerPts[2] = {
    0
};
/* 0x3bccc8 .sdata 8 B */
u_int _headerDts[2] = {
    0
};
/* 0x3bccd0 .sdata 4 B */
u_int _top32[1] = {
    0
};
/* 0x3bccd4 .sdata 4 B */
u_int _top32len[1] = {
    0
};
/* 0x3bccd8 .sdata 4 B */
u_int _load_intra_quantizer_matrix[1] = {
    0
};
/* 0x3bccdc .sdata 4 B */
u_int _load_non_intra_quantizer_matrix[1] = {
    0
};
/* 0x3bcce0 .sdata 4 B */
u_int _load_chroma_intra_quantizer_matrix[1] = {
    0
};
/* 0x3bcce4 .sdata 4 B */
u_int _load_chroma_non_intra_quantizer_matrix[1] = {
    0
};
/* 0x3bcce8 .sdata 4 B */
u_int _isMpeg2[1] = {
    0
};
/* 0x3bccec .sdata 4 B */
u_int _q_scale_type[1] = {
    0
};
/* 0x3bccf0 .sdata 4 B */
u_int _alternate_scan[1] = {
    0
};
/* 0x3bccf4 .sdata 4 B */
u_int _priority_breakpoint[1] = {
    0
};
/* 0x3bccf8 .sdata 4 B */
u_int _intra_slice[1] = {
    0
};
