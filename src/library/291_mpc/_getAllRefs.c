#include "291_mpc.h"

extern _RefImage *_forwFrame, *_forwTop, *_forwBot;
extern _RefImage *_backFrame, *_backTop, *_backBot;
extern int _isSecondField;
extern void _getRef0(_RefImage *ref, int bx, int row, int by, int h, int mvy, int bxy, int mvx, int mvxx, int fld,
                     int sel);
extern void _dualPrimeVector(int DMV[][2], int *dmvector, int mvx, int mvy);

void _getAllRefs(int x, int y, int macroblock_type, int motion_type, int PMV[2][2][2],
                 int motion_vertical_field_select[2][2], int dmvector[2])
{
    int DMV[2][2];
    _RefImage *ref[2][2];
    int fld = 1;
    int avg = 0;
    int bot;
    int sel;

    _mbcont.e[_mbcont.cur].nmc = 0;
    if ((macroblock_type & 8) || _picture_coding_type == 2) {
        if (_picture_structure == 3) {
            if (motion_type == 2 || !(macroblock_type & 8)) {
                _getRef0(_forwFrame, 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], 0, 0);
            } else if (motion_type == 1) {
                _getRef0(_forwFrame, motion_vertical_field_select[0][0], 0, 0, 8, x, y,
                         PMV[0][0][0], PMV[0][0][1] >> 1, fld, 0);
                _getRef0(_forwFrame, motion_vertical_field_select[1][0], 1, 0, 8, x, y,
                         PMV[1][0][0], PMV[1][0][1] >> 1, fld, 0);
            } else if (motion_type == 3) {
                _dualPrimeVector(DMV, dmvector, PMV[0][0][0], PMV[0][0][1] >> 1);
                _getRef0(_forwFrame, 0, 0, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1] >> 1, fld, 0);
                _getRef0(_forwFrame, 1, 0, 0, 8, x, y, DMV[0][0], DMV[0][1], fld, 1);
                _getRef0(_forwFrame, 1, 1, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1] >> 1, fld, 0);
                _getRef0(_forwFrame, 0, 1, 0, 8, x, y, DMV[1][0], DMV[1][1], fld, 1);
            } else {
                _Error1("(a) invalid motion_type(%d)-0", motion_type);
            }
        } else {
            bot = _picture_structure == 2;
            fld = 0;
            ref[0][0] = _forwTop;
            ref[0][1] = _forwBot;
            ref[1][0] = _backTop;
            ref[1][1] = _backBot;
            {
                int predictive_picture = 2;
                int coding_type;
                coding_type = _picture_coding_type;
                sel = 0;
                if (coding_type == predictive_picture && _isSecondField)
                    sel = bot != motion_vertical_field_select[0][0];
            }
            if (motion_type == 1 || !(macroblock_type & 8)) {
                _getRef0(ref[sel][motion_vertical_field_select[0][0]], 0, 0, 0, 16, x, y,
                         PMV[0][0][0], PMV[0][0][1], fld, 0);
            } else if (motion_type == 2) {
                _getRef0(ref[sel][motion_vertical_field_select[0][0]], 0, 0, 0, 8, x, y,
                         PMV[0][0][0], PMV[0][0][1], fld, 0);
                sel = 0;
                if (_picture_coding_type == 2 && _isSecondField) {
                    if (bot != motion_vertical_field_select[1][0])
                        sel = 1;
                    else
                        sel = 0;
                }
                _getRef0(ref[sel][motion_vertical_field_select[1][0]], 0, 0, 8, 8, x, y,
                         PMV[1][0][0], PMV[1][0][1], fld, 0);
            } else if (motion_type == 3) {
                if (_isSecondField)
                    sel = 1;
                else
                    sel = 0;
                _dualPrimeVector(DMV, dmvector, PMV[0][0][0], PMV[0][0][1]);
                _getRef0(ref[0][bot], 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], fld, 0);
                _getRef0(ref[sel][!bot], 0, 0, 0, 16, x, y, DMV[0][0], DMV[0][1], fld, 1);
            } else {
                _Error1("(b) invalid motion_type(%d)-1", motion_type);
            }
        }
        avg = 1;
    }
    if (macroblock_type & 4) {
        if (_picture_structure == 3) {
            fld = 1;
            if (motion_type == 2) {
                _getRef0(_backFrame, 0, 0, 0, 16, x, y, PMV[0][1][0], PMV[0][1][1], 0, avg);
            } else {
                _getRef0(_backFrame, motion_vertical_field_select[0][1], 0, 0, 8, x, y,
                         PMV[0][1][0], PMV[0][1][1] >> 1, fld, avg);
                _getRef0(_backFrame, motion_vertical_field_select[1][1], 1, 0, 8, x, y,
                         PMV[1][1][0], PMV[1][1][1] >> 1, fld, avg);
            }
        } else {
            fld = 0;
            if (motion_type == 1) {
            _getRef0(motion_vertical_field_select[0][1] ? _backBot : _backTop, 0, 0, 0, 16, x, y,
                     PMV[0][1][0], PMV[0][1][1], fld, avg);
        } else if (motion_type == 2) {
            _getRef0(motion_vertical_field_select[0][1] ? _backBot : _backTop, 0, 0, 0, 8, x, y,
                     PMV[0][1][0], PMV[0][1][1], fld, avg);
            _getRef0(motion_vertical_field_select[1][1] ? _backBot : _backTop, 0, 0, 8, 8, x, y,
                     PMV[1][1][0], PMV[1][1][1], fld, avg);
        } else {
            _Error1("(c) invalid motion_type(%d)-2", motion_type);
        }
        }
    }
}
