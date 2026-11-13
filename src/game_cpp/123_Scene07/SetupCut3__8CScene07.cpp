/* Scene07.cpp: CScene07::SetupCut3 */
#include "123_Scene07.h"

extern "C" void SetupCut3__8CScene07(Scene207 *s)
{


    ClearSmoke__9CEffect3D(_10CBaseScene$m_pEffect3D);
    SetSmokeAutoMove__9CEffect3DUc(_10CBaseScene$m_pEffect3D, 0);
    SetSmokeColor__9CEffect3DUcUcUc(_10CBaseScene$m_pEffect3D, 120, 110, 80);
    s->actors[0]->Visible(false);
    s->actors[0]->Enable(false);
    {
        Horse207 *h = _10CBaseScene$m_horseArray[0];
        h->Visible(false);
        h->Enable(false);
    }
    for (int i = 1; i < 7; i++) {
        s->actors[i]->Visible(false);
        s->actors[i]->Enable(false);
        AttachHorse__9CHumanObjP9CHorseObj(s->actors[i], 0);
    }
    for (int i = 0; i < nMaxSoldier; i++) {
        s->soldiers[i] = _10CBaseScene$m_soldierArray[i];
        s->soldiers[i]->Visible(false);
        s->soldiers[i]->Enable(false);
        AttachHorse__9CHumanObjP9CHorseObj(s->soldiers[i], 0);
    }
    for (int i = 1; i < 33; i++) {
        Horse207 *h = _10CBaseScene$m_horseArray[i];
        int n;
        h->Show(true);
        SetMotion__13CBaseModelObjP11CMotionData(h, _13CSceneManager$m_motionArray[130]);
        Motion207 &m = h->motion;
        m.current = rand() % (m.end + 1);
        if (i == 6)
            n = 143;
        else if (i < 3)
            n = i + 143;
        else if (i < 6)
            n = i + 156;
        else {
            int half = nMaxSoldier / 2;
            if (i < half + 7)
                n = i + 139;
            else if (i < nMaxSoldier + 7) {
                int d = half - 155;
                n = i - d;
            } else {
                int m;
                if (i & 1) {
                    int k = i - 7;
                    m = (k - nMaxSoldier) / 2 + 146;
                } else {
                    int k = i - 8;
                    m = (k - nMaxSoldier) / 2 + 162;
                }
                n = half + m;
            }
        }
        h->secondary.Assign(_13CSceneManager$m_motionArray[n]);
        if (i < 7)
            SetSmokeObj__9CEffect3DP13CBaseModelObjUc(_10CBaseScene$m_pEffect3D, h, 1);
    }
    SetFrameBuffEffectInfo__9CEffect2DUcUci(_10CBaseScene$m_pEffect2D, 3, 5, 1);
    InitStage__2SRi7OP_TIME10OP_WEATHERfb(57, 0, 0, 0.0f, false);
    _13CSceneManager$m_pSpriteManager->sprite->enabled = 0;
    SetSunDisp__9CEffect3Di(_10CBaseScene$m_pEffect3D, 0);
    SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(_13CSceneManager$m_pLightManager,
        _13CSceneManager$m_pCamera, 0, 0, 7);
    InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(12, _10CBaseScene$m_clothArray);
    _23CEulerGlobalInteraction$s_bUseWorldWind = false;
}
