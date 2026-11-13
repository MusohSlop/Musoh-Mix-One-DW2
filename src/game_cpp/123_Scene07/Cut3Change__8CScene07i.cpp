/* Scene07.cpp: CScene07::Cut3Change(int step): actor / horse visibility for the four sub-shots of cut 3. */
#include "123_Scene07.h"
extern "C" void Cut3Change__8CScene07i(Scene207 *s, int step)
{
    int i;
    bool on, draw;
    switch (step) {
    case 0:
        for (i = 1; i < 7; i++) {
            if (i >= 3 && i <= 5)
                on = true;
            else
                on = false;
            s->actors[i]->Visible(on);
            s->actors[i]->SetDraw(on, on);
            AttachHorse__9CHumanObjP9CHorseObj(s->actors[i], _10CBaseScene$m_horseArray[i]);
            _10CBaseScene$m_horseArray[i]->Visible(on);
            _10CBaseScene$m_horseArray[i]->SetDraw(on, on);
            if (on) {
                s->actors[i]->ResetCloth();
                _10CBaseScene$m_horseArray[i]->secondary.current = _13CSceneManager$m_nCurrentTick;
            }
        }
        for (i = 0; i < nMaxSoldier; i++) {
            int half = nMaxSoldier / 2;
            if (i >= half && i <= half + 5)
                on = true;
            else
                on = false;
            draw = false;
            if (i == half || i == half + 1)
                draw = true;
            s->soldiers[i]->Visible(on);
            s->soldiers[i]->SetDraw(false, on);
            AttachHorse__9CHumanObjP9CHorseObj(s->soldiers[i], _10CBaseScene$m_horseArray[7 + i]);
            _10CBaseScene$m_horseArray[7 + i]->Visible(on);
            _10CBaseScene$m_horseArray[7 + i]->SetDraw(draw, on);
            if (on)
                _10CBaseScene$m_horseArray[7 + i]->secondary.current = _13CSceneManager$m_nCurrentTick;
        }
        for (i = nMaxSoldier + 7; i < 33; i++)
        {
            _10CBaseScene$m_horseArray[i]->Visible(false);
            _10CBaseScene$m_horseArray[i]->active = false;
        }
        InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(13, _10CBaseScene$m_clothArray);
        break;
    case 2:
        for (i = 1; i < 7; i++) {
            if (i >= 3 && i <= 5)
                on = true;
            else
                on = false;
            s->actors[i]->Visible(on);
            s->actors[i]->SetDraw(on, on);
            _10CBaseScene$m_horseArray[i]->Visible(on);
            _10CBaseScene$m_horseArray[i]->SetDraw(on, on);
            if (on) {
                s->actors[i]->ResetCloth();
                _10CBaseScene$m_horseArray[i]->secondary.current = _13CSceneManager$m_nCurrentTick;
            }
        }
        for (i = 0; i < nMaxSoldier; i++) {
            int half = nMaxSoldier / 2;
            on = i >= half;
            draw = false;
            if (i == half + 3 || i == half + 4 || i == half + 6)
                draw = true;
            s->soldiers[i]->Visible(on);
            s->soldiers[i]->SetDraw(false, on);
            _10CBaseScene$m_horseArray[7 + i]->Visible(on);
            _10CBaseScene$m_horseArray[7 + i]->SetDraw(draw, on);
            if (on)
                _10CBaseScene$m_horseArray[7 + i]->secondary.current = _13CSceneManager$m_nCurrentTick;
        }
        InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(13, _10CBaseScene$m_clothArray);
        break;
    case 1:
        for (i = 1; i < 7; i++) {
            if (i >= 3 && i <= 5)
                on = false;
            else
                on = true;
            draw = on;
            s->actors[i]->Visible(on);
            s->actors[i]->SetDraw(on, on);
            if (on)
                s->actors[i]->ResetCloth();
            _10CBaseScene$m_horseArray[i]->Visible(on);
            _10CBaseScene$m_horseArray[i]->SetDraw(draw, on);
            if (on)
                _10CBaseScene$m_horseArray[i]->secondary.current = _13CSceneManager$m_nCurrentTick;
        }
        for (i = 0; i < nMaxSoldier; i++) {
            on = i < 3;
            draw = i == 1;
            s->soldiers[i]->Visible(on);
            s->soldiers[i]->SetDraw(false, on);
            _10CBaseScene$m_horseArray[7 + i]->Visible(on);
            _10CBaseScene$m_horseArray[7 + i]->SetDraw(draw, on);
            if (on)
                _10CBaseScene$m_horseArray[7 + i]->secondary.current = _13CSceneManager$m_nCurrentTick;
        }
        InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(14, _10CBaseScene$m_clothArray);
        break;
    case 3:
        for (i = 1; i < 7; i++) {
            if (i >= 3 && i <= 5)
                on = false;
            else
                on = true;
            draw = false;
            s->actors[i]->Visible(on);
            s->actors[i]->SetDraw(false, on);
            if (on)
                s->actors[i]->ResetCloth();
            _10CBaseScene$m_horseArray[i]->Visible(on);
            _10CBaseScene$m_horseArray[i]->SetDraw(draw, on);
            if (on)
                _10CBaseScene$m_horseArray[i]->secondary.current = _13CSceneManager$m_nCurrentTick;
        }
        for (i = 0; i < nMaxSoldier; i++) {
            int half = nMaxSoldier / 2;
            on = i < half;
            draw = false;
            if (i == 0 || i == 2 || i == 5 || i == 6)
                draw = true;
            s->soldiers[i]->Visible(on);
            s->soldiers[i]->SetDraw(false, on);
            _10CBaseScene$m_horseArray[7 + i]->Visible(on);
            _10CBaseScene$m_horseArray[7 + i]->SetDraw(draw, on);
            if (on)
                _10CBaseScene$m_horseArray[7 + i]->secondary.current = _13CSceneManager$m_nCurrentTick;
        }
        InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(14, _10CBaseScene$m_clothArray);
        break;
    }
}
