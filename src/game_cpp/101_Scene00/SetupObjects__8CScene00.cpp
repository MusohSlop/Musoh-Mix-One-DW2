/* Scene00.cpp: CScene00::SetupObjects loads the textures, models, motions and cloth data of the
   opening from the arena, then builds the leaders, horses, soldiers, cloth, stage and sprite.
   The model-object constructors are the inline ones of ModelObj.h / HumanObj.h. */
#include "101_Scene00.h"

static const int MODEL2FTX_TABLE[87] __attribute__((section(".rodata.model2ftx"))) = {
    5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19,
    20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34,
    35, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
    3, 3, 3, 3, 3, 3, 3, 3, 4, 36, 37, 38, 39, 40, 41,
    42, 43, 1, 44, 45, 37, 46, 38, 39, 47, 48, 40, 49, 50, 41,
    51, 52, 42, 53, 43, 2, 54, 42, 55, 56, 0, 3
};

struct SFlagDefs {
    int width, height;                  /* 0x00 */
    float sizeX, sizeY;                 /* 0x08 */
    float wind[3];                      /* 0x10 */
    float rot[3];                       /* 0x1c */
    float pos[3];                       /* 0x28 */
};
extern SFlagDefs s_flagDefs;

struct SClothDef {                      /* 0x54 bytes */
    int cloth;                          /* index into m_clothDataArray */
    int leader;                         /* index into m_leaderArray */
    SEulerClothDefs defs;
};
extern const SClothDef s_clothDefs[23];

void CScene00::SetupObjects()
{
    int texIndex[57];
    int handler = AddIntcHandler(2, OnHandleVSync, 0);

    g_pCurrentArena = g_pArena;
    for (int i = 0; i < 57; i++) {
        if (bUseTexture[i]) {
            const int &sectors = g_sdfTexInfo[i].size;
            int size = sectors << 11;

            texIndex[i] = CSceneManager::m_pTexManager->m_textures.m_num;
            CSceneManager::m_pTexManager->AddTextureFromFTX((UI80 *)g_pCurrentArena);
            g_pCurrentArena = (char *)g_pCurrentArena + size;
            Trace("Texture [%d] Index %d\n", i, texIndex[i]);
        }
    }

    for (int i = 0; i < 87; i++) {
        CModelData *model = 0;

        if (bUseModel[i]) {
            UI80 *data = (UI80 *)g_pCurrentArena;
            const int &sectors = g_sdfModelInfo[i].size;
            int size = sectors << 11;

            model = new CModelData;
            model->Create(data, texIndex[MODEL2FTX_TABLE[i]]);
            g_pCurrentArena = (char *)g_pCurrentArena + size;
            Trace("Model [%d]\n", i);
        }
        CSceneManager::m_modelArray.Add(model);
    }

    for (int i = 0; i < 318; i++) {
        CMotionData *motion = 0;

        if (bUseMotion[i]) {
            UI80 *data = (UI80 *)g_pCurrentArena;
            const int &sectors = g_sdfMotionInfo[i].size;
            int size = sectors << 11;

            motion = new CMotionData;
            motion->Create(data);
            g_pCurrentArena = (char *)g_pCurrentArena + size;
            Trace("Motion [%d] Frame %d\n", i, motion->m_pHeader->frameNum);
        }
        CSceneManager::m_motionArray.Add(motion);
    }

    const _SOpeningInfo *info = m_pOpeningInfo;
    int flagTexture;

    switch (GetLeaderArea(info->leader)) {
    case 1: flagTexture = 6; break;
    case 2: flagTexture = 14; break;
    case 3: flagTexture = 19; break;
    case 5: flagTexture = 0; break;
    case 4: flagTexture = 2; break;
    case 0:
    default: flagTexture = 5; break;
    }
    CClothData *flagData = CClothData::CreateFlagData(s_flagDefs.width, s_flagDefs.height,
                                                      s_flagDefs.sizeX, s_flagDefs.sizeY, flagTexture, true);
    m_clothDataArray.Add(flagData);
    Trace("nClothDataNum = %d\n", 22);
    for (int i = 0; i < 22; i++) {
        const int &sectors = g_sdfUserDataInfo[i].size;
        int size = sectors << 11;

        m_clothDataArray.Add(CClothData::CreateFromSDF((UI80 *)g_pCurrentArena, 0));
        g_pCurrentArena = (char *)g_pCurrentArena + size;
        Trace("Flag [%d]\n", i);
    }

    for (int i = 0; i < 28; i++) {
        CModelData *model = CSceneManager::m_modelArray.m_items[i];

        if (model) {
            SModelInfo *modelInfo = model->info;

            Trace("[LEADER %d] TexID = %d\n", i, modelInfo->texture);
            CHumanObj *leader = new CHumanObj(model, CSceneManager::m_modelArray[31], modelInfo->texture);
            if (!leader) {
                Trace("(CBaseScene::Create) Cannot create leader object.\n");
                return;
            }
            leader->SetVisible(false);
            leader->SetActive(false);
            CSceneManager::m_objArray.Add(leader);
            m_leaderArray.Add(leader);
        } else
            m_leaderArray.Add(0);
    }
    Trace("(CBaseScene::Create) Leader %d ... OK\n", 28);

    for (int i = 0; i < 33; i++) {
        CModelData *model = CSceneManager::m_modelArray[i <= 6 ? 53 : 54];

        if (model) {
            SModelInfo *modelInfo = model->info;

            Trace("[HORSE %d] TexID = %d\n", i, modelInfo->texture);
            CHorseObj *horse = new CHorseObj(model, modelInfo->texture);
            m_horseArray.Add(horse);
            CSceneManager::m_objArray.Add(horse);
        } else
            m_horseArray.Add(0);
    }

    int special = rand() % 16;
    if (special == 4)
        special++;
    int type = rand() % 15;

    for (int i = 0; i < 16; i++) {
        CModelData *model;

        if (info->bAltSoldier)
            model = CSceneManager::m_modelArray[28 + ((i & 1) ^ 1)];
        else {
            switch (type) {
            case 1: case 2: case 3: case 4: case 5:
                model = CSceneManager::m_modelArray[i == special ? 30 : 28 + rand() % 2];
                break;
            case 6: case 7:
                if (i == 4)
                    model = CSceneManager::m_modelArray[28 + rand() % 2];
                else
                    model = CSceneManager::m_modelArray[28 + rand() % 3];
                break;
            default:
                model = CSceneManager::m_modelArray[28 + rand() % 2];
                break;
            }
        }

        if (model) {
            SModelInfo *modelInfo = model->info;
            CHumanObj *soldier = new CHumanObj(model, CSceneManager::m_modelArray[31], modelInfo->texture);
            if (!soldier) {
                Trace("(CBaseScene::Create) Cannot create soldier object.\n");
                return;
            }
            soldier->SetVisible(false);
            soldier->SetActive(false);
            CSceneManager::m_objArray.Add(soldier);
            m_soldierArray.Add(soldier);
        } else
            m_soldierArray.Add(0);
    }
    Trace("(CBaseScene::Create) Soldier %d ... OK\n", 16);

    CEulerClothObj *flag = new CEulerClothObj(*flagData, 0, s_clothDefs[0].defs);
    m_clothArray.Add(flag);
    flag->SetWind(CVector(s_flagDefs.wind[0], s_flagDefs.wind[1], s_flagDefs.wind[2], 0));
    flag->SetVisible(false);
    flag->Activate(false);
    flag->RotateX(s_flagDefs.rot[0]);
    flag->RotateY(s_flagDefs.rot[1]);
    flag->RotateZ(s_flagDefs.rot[2]);
    flag->position.x = s_flagDefs.pos[0];
    flag->position.y = s_flagDefs.pos[1];
    flag->position.z = s_flagDefs.pos[2];
    for (int i = 1; i < 23; i++) {
        const SClothDef *def = &s_clothDefs[i];

        int leader = def->leader;

        if (bUseModel[leader] && def->cloth < 23) {
            int data = def->cloth;
            CEulerClothObj *cloth = new CEulerClothObj(*m_clothDataArray[data], m_leaderArray[leader], s_clothDefs[i].defs);
            m_clothDataArray[data]->SetTextureID(m_leaderArray[leader]->texture);
            m_clothArray.Add(cloth);
            m_leaderArray[leader]->AttachCloth(cloth);
        } else
            m_clothArray.Add(0);
    }
    Trace("(CBaseScene::Create) Cloth %d ... OK\n", 23);

    SR::CreateStage();
    Trace("(CBaseScene::Create) Stage ... OK\n");

    CSpriteManager *spriteManager = CSceneManager::m_pSpriteManager;
    STextureHeader *texture = CSceneManager::m_pTexManager->m_textures[1]->header;
    short width = texture->width;
    short height = texture->height;
    CSprite *sprite = new CSprite(0.0f, 0.0f, 640.0f, 224.0f);

    CU::CPtrArray<CSprite, 4096> &sprites = spriteManager->m_sprites;

    for (int i = 0; i < 2; i++) {
        SColor color = { 128, 128, 128, 127 };
        int j;

        CSprite::SSpritePacket *packet = &sprite->m_packet[i];

        packet->height = height << 4;
        packet->u = 0;
        packet->v = 0;
        packet->width = width << 4;
        for (j = 0; j < 4; j++) {
            sprite->m_packet[i].color0[j] = (&color.r)[j];
            sprite->m_packet[i].color1[j] = (&color.r)[j];
        }
        sprite->MakePacket();
        sprite->ChangeActiveBuff();
    }
    sprites.Add(sprite);
    sprite = CSceneManager::m_pSpriteManager->m_sprites[0];
    sprite->m_bVisible = 0;
    Trace("(CBaseScene::Create) Sprite ... OK\n");
    Trace("(CBaseScene::Create) Font ... OK\n");

    if (CSceneManager::m_modelArray[30]) {
        CSceneManager::m_pTexManager->FixTexture(texIndex[MODEL2FTX_TABLE[30]]);
        FlushCache(0);
        sceGsSyncPath(0, 0);
    }
    if (CSceneManager::m_modelArray[28]) {
        CSceneManager::m_pTexManager->FixTexture(texIndex[MODEL2FTX_TABLE[28]]);
        FlushCache(0);
        sceGsSyncPath(0, 0);
    }
    if (CSceneManager::m_modelArray[29]) {
        CSceneManager::m_pTexManager->FixTexture(texIndex[MODEL2FTX_TABLE[29]]);
        FlushCache(0);
        sceGsSyncPath(0, 0);
    }
    FlushCache(0);
    sceGsSyncPath(0, 0);
    for (int i = 31; i < 53; i++) {
        CSceneManager::m_pTexManager->FixTexture(texIndex[MODEL2FTX_TABLE[i]]);
        FlushCache(0);
        sceGsSyncPath(0, 0);
    }

    DisableIntc(2);
    RemoveIntcHandler(2, handler);
    EnableIntc(2);
}
