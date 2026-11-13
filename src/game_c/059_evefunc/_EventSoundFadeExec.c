#include "059_evefunc.h"

void msSeModifyIdEvent(int id, int volume, int pan, int frames, int group);
void msSeOffIdEvent(int id, int group);
int NowBgmVolumGet(void);
void kSndWrapBGMvolume(int volume);

void _EventSoundFadeExec(void)
{
    int i;
    struct SeFade *fade;

    for (i = 7, fade = _sMotEveData.se_fade; i >= 0; i--, fade++) {
        if (fade->active && fade->count) {
            fade->count--;
            if (fade->count == 0) {
                fade->start = fade->volume = fade->target;
            } else {
                fade->volume = fade->target - (fade->target - fade->start) * fade->count / fade->frames;
            }
            if (fade->volume) {
                msSeModifyIdEvent(fade->id, fade->volume, fade->pan, 60, fade->group);
            } else {
                msSeOffIdEvent(fade->id, fade->group);
                fade->active = 0;
            }
        }
    }
    if (_sMotEveData.bgm_fade) {
        if (_sMotEveData.bgm_count == 0) {
            _sMotEveData.bgm_fade = 0;
            _sMotEveData.bgm_start = _sMotEveData.bgm_target;
            kSndWrapBGMvolume(NowBgmVolumGet() * _sMotEveData.bgm_target / 127);
        } else {
            int volume = _sMotEveData.bgm_target - (_sMotEveData.bgm_target - _sMotEveData.bgm_start) * _sMotEveData.bgm_count / 30;
            kSndWrapBGMvolume(volume * NowBgmVolumGet() / 127);
        }
        _sMotEveData.bgm_count--;
    }
}
