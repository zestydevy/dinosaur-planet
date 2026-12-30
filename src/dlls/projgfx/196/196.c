#include "game/objects/object.h"
#include "dlls/engine/15_projgfx.h"
#include "sys/objects.h"
#include "dll.h"

// offset: 0x0 | ctor
void dll_196_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_196_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_196_projgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s32 arg5, void* data) {
    u8 pad[0x10];
    f32 subTemp;
    f32 subTemp2;
    f32 subTemp3;
    ProjgfxStruct sp4C;
    f32 temp;
    f32 temp2;
    ProjgfxStruct* tempProjgfx;
    Object* player;

    player = objGetPlayer();
    if (player == NULL) {
        return 0;
    }

    tempProjgfx = &sp4C;

    sp4C.unk4C = 0;
    sp4C.unk48 = flags | 1;

    sp4C.unk8C = player->globalPosition.x - obj->globalPosition.x;
    sp4C.unkA4 = (player->globalPosition.y + 5.0f) - obj->globalPosition.y;
    sp4C.unkBC = player->globalPosition.z - obj->globalPosition.z;

    sp4C.unk7C.y = 0.0f;
    sp4C.unk98 = 5.0f;
    sp4C.unkB0 = 0.0f;

    subTemp = tempProjgfx->unk8C - tempProjgfx->unk7C.y;
    sp4C.unk7C.z = (subTemp * 0.33f) + tempProjgfx->unk7C.y;
    subTemp2 = tempProjgfx->unkA4 - tempProjgfx->unk98;
    temp = tempProjgfx->unk98;
    temp2 = 20.0f + temp;
    sp4C.unk9C = (subTemp2 * 0.33f) + temp2;
    subTemp3 = tempProjgfx->unkBC - tempProjgfx->unkB0;
    sp4C.unkB4 = (subTemp3 * 0.33f) + tempProjgfx->unkB0;

    sp4C.unk7C.x = ((tempProjgfx->unk7C.z - tempProjgfx->unk7C.y) * -1.0f) + tempProjgfx->unk7C.y;
    sp4C.unk94 = ((tempProjgfx->unk9C - tempProjgfx->unk98) * -1.0f) + tempProjgfx->unk98;
    sp4C.unkAC = ((tempProjgfx->unkB4 - tempProjgfx->unkB0) * -1.0f) + tempProjgfx->unkB0;

    sp4C.unk88 = (subTemp * 0.66f) + tempProjgfx->unk7C.y;
    sp4C.unkA0 = (subTemp2 * 0.66f) + temp2;
    sp4C.unkB8 = (subTemp3 * 0.66f) + tempProjgfx->unkB0;

    sp4C.unk90 = ((tempProjgfx->unk88 - tempProjgfx->unk8C) * -1.0f) + tempProjgfx->unk8C;
    sp4C.unkA8 = ((tempProjgfx->unkA0 - tempProjgfx->unkA4) * -1.0f) + tempProjgfx->unkA4;
    sp4C.unkC0 = ((tempProjgfx->unkB8 - tempProjgfx->unkBC) * -1.0f) + tempProjgfx->unkBC;

    sp4C.unk62 = 0;
    sp4C.unk0 = 0;
    if (obj != NULL) {
        sp4C.unk4.transl.x = obj->globalPosition.x;
        sp4C.unk4.transl.y = obj->globalPosition.y;
        sp4C.unk4.transl.z = obj->globalPosition.z;
    } else {
        sp4C.unk4.transl.x = transform->transl.x;
        sp4C.unk4.transl.y = transform->transl.y;
        sp4C.unk4.transl.z = transform->transl.z;
    }
    sp4C.unk66 = 2;
    sp4C.unk63 = 1;
    sp4C.unk44 = 0xC;
    sp4C.unk68 = -1;
    sp4C.unk6A = 6;
    sp4C.unk1C = &sp4C.unk7C.x;
    sp4C.unk6B = 3;
    sp4C.unk50 = 1;
    sp4C.unk64 = 0x37;
    sp4C.unk65 = 0xC;
    sp4C.unk4.scale = 1.0f;
    sp4C.unk4.roll = 0;
    sp4C.unk4.pitch = 0;
    sp4C.unk4.yaw = 0;
    sp4C.unk20.x = 0.0f;
    sp4C.unk20.y = 0.0f;
    sp4C.unk20.z = 0.0f;
    sp4C.unk38 = 1.0f;
    sp4C.unk67 = 0;
    sp4C.unk69 = 0;
    sp4C.unk54 = 0;
    sp4C.unk56 = 0;
    sp4C.unk58 = 0;
    sp4C.unk70 = 0xFF;
    sp4C.unk71 = 0xFF;
    sp4C.unk72 = 0xFF;
    sp4C.unk73 = 0xFF;
    sp4C.unk74 = 0xFF;
    sp4C.unk75 = 0xFF;
    sp4C.unk76 = 0xFF;
    sp4C.unk77 = 0xFF;
    sp4C.unk5A = -0xC;
    sp4C.unk5C = 0;
    sp4C.unk6C = 0;
    sp4C.unk6D = 0;
    sp4C.unk6E = 0;
    sp4C.unk6F = 0;
    sp4C.unk5E = 0x15C;
    sp4C.unk60 = 0;
    sp4C.unk40 = 0.8f;
    gDLL_15_Projgfx->vtbl->Func1(&sp4C, obj, 0U);
    return 0;
}
