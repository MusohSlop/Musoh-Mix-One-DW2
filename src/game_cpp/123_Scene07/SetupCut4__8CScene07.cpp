/* Scene07.cpp: CScene07::SetupCut4 */
#include "123_Scene07.h"

extern "C" void SetupCut4__8CScene07(Scene207 *s)
{
    Human207 **soldiers = s->soldiers;
    int i;

    ClearSmoke__9CEffect3D(_10CBaseScene$m_pEffect3D);
    SetSmokeAutoMove__9CEffect3DUc(_10CBaseScene$m_pEffect3D, 1);
    ClearFrameBuffEffect__9CEffect2D(_10CBaseScene$m_pEffect2D);
    for (i = 0; i < 7; i++) {
        s->actors[i]->ResetCloth();
        if (i != 3 && i != 6) {
            s->actors[i]->Visible(false);
            s->actors[i]->Enable(false);
            Horse207 *h = _10CBaseScene$m_horseArray[i];
            h->Visible(false);
            h->Enable(false);
        }
    }
    for (i = 3; i < 7; i += 3) {
        s->actors[i]->Visible(true);
        s->actors[i]->Enable(true);
        Horse207 *h = _10CBaseScene$m_horseArray[i];
        h->Visible(true);
        h->Enable(true);
        SetMotion__13CBaseModelObjP11CMotionData(h, _13CSceneManager$m_motionArray[130]);
        if (i == 3)
            h->secondary.Assign(_13CSceneManager$m_motionArray[176]);
        else
            h->secondary.Assign(_13CSceneManager$m_motionArray[177]);
        h->motion.Current(15);
        AttachHorse__9CHumanObjP9CHorseObj(s->actors[i], h);
        SetSmokeObj__9CEffect3DP13CBaseModelObjUc(_10CBaseScene$m_pEffect3D, h, 1);
    }
    for (i = 0; i < nMaxSoldier; i++) {
        soldiers[i]->Visible(false);
        soldiers[i]->Enable(false);
        Horse207 *h = _10CBaseScene$m_horseArray[7 + i];
        h->Visible(false);
        h->Enable(false);
    }
    InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(15, _10CBaseScene$m_clothArray);
}
