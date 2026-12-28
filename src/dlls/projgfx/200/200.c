#include "game/objects/object.h"
#include "dlls/engine/15_projgfx.h"
#include "sys/rand.h"
#include "dll.h"

// offset: 0x0 | ctor
void dll_200_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_200_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_200_projgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s32 arg5, f32* data) {
    u8 pad[0x20];
    ProjgfxStruct sp30;
    f32* var_v0;
    f32 temp;

    var_v0 = NULL;
    if (data != NULL) {
        var_v0 = data;
    }
    if (var_v0 == NULL) {
        return -1;
    }

    sp30.unk48 = flags | 0x42;
    sp30.unk4C = 0;
    sp30.unk90 = var_v0[0];
    sp30.unkA8 = var_v0[1];
    sp30.unkC0 = var_v0[2];
    sp30.unk7C.z = var_v0[3];
    sp30.unk9C = var_v0[4];
    sp30.unkB4 = var_v0[5];

    temp = mathRnd(-2, 2) + sp30.unk7C.z;
    sp30.unk88 = ((sp30.unk90 - sp30.unk7C.z) * 0.33f) + temp;
    temp = mathRnd(-2, 2) + sp30.unk9C;
    sp30.unkA0 = ((sp30.unkA8 - sp30.unk9C) * 0.33f) + temp;
    temp = mathRnd(-2, 2) + sp30.unkB4;
    sp30.unkB8 = ((sp30.unkC0 - sp30.unkB4) * 0.33f) + temp;

    temp = mathRnd(-2, 2) + sp30.unk7C.z;
    sp30.unk7C.y = ((sp30.unk88 - sp30.unk7C.z) * -1.0f) + temp;
    sp30.unk98 = ((sp30.unkA0 - sp30.unk9C) * -1.0f) + sp30.unk9C;
    temp = mathRnd(-2, 2) + sp30.unkB4;
    sp30.unkB0 = ((sp30.unkB8 - sp30.unkB4) * -1.0f) + temp;

    temp = mathRnd(-2, 2) + sp30.unk7C.z;
    sp30.unk8C = ((sp30.unk90 - sp30.unk7C.z) * 0.66f) + temp;
    temp = mathRnd(-2, 2) + sp30.unk9C;
    sp30.unkA4 = ((sp30.unkA8 - sp30.unk9C) * 0.66f) + temp;
    temp = mathRnd(-2, 2) + sp30.unkB4;
    sp30.unkBC = ((sp30.unkC0 - sp30.unkB4) * 0.66f) + temp;

    temp = mathRnd(-2, 2) + sp30.unk90;
    sp30.unk94 = ((sp30.unk8C - sp30.unk90) * -1.0f) + temp;
    sp30.unkAC = ((sp30.unkA4 - sp30.unkA8) * -1.0f) + sp30.unkA8;
    temp = mathRnd(-2, 2) + sp30.unkC0;
    sp30.unkC4 = ((sp30.unkBC - sp30.unkC0) * -1.0f) + temp;
    sp30.unk62 = 0;
    sp30.unk0 = NULL;
    if (obj != NULL) {
        sp30.unk4.transl.x = obj->globalPosition.x;
        sp30.unk4.transl.y = obj->globalPosition.y;
        sp30.unk4.transl.z = obj->globalPosition.z;
    } else {
        sp30.unk4.transl.x = transform->transl.x;
        sp30.unk4.transl.y = transform->transl.y;
        sp30.unk4.transl.z = transform->transl.z;
    }

    sp30.unk66 = 6;
    sp30.unk63 = 1;
    sp30.unk44 = 2;
    sp30.unk67 = 0x10;
    sp30.unk68 = -1;
    sp30.unk6A = 6;
    sp30.unk1C = &sp30.unk7C.y;
    sp30.unk6B = 1;
    sp30.unk50 = 1;
    sp30.unk64 = 0xFF;
    sp30.unk65 = 8;
    sp30.unk4.scale = 1.0f;
    sp30.unk4.roll = 0;
    sp30.unk4.pitch = 0;
    sp30.unk4.yaw = 0;
    sp30.unk20.x = 0.0f;
    sp30.unk20.y = 0.0f;
    sp30.unk20.z = 0.0f;
    sp30.unk38 = 1.0f;
    sp30.unk69 = 0;
    sp30.unk54 = 0;
    sp30.unk56 = 0;
    sp30.unk58 = 0;
    sp30.unk70 = 0xFF;
    sp30.unk71 = 0xFF;
    sp30.unk72 = 0xFF;
    sp30.unk73 = 0xFF;
    sp30.unk74 = 0xFF;
    sp30.unk75 = 0xFF;
    sp30.unk76 = 0xFF;
    sp30.unk77 = 0xFF;
    sp30.unk5A = -1;
    sp30.unk5C = 0;
    sp30.unk6C = 0;
    sp30.unk6D = 0;
    sp30.unk6E = 0;
    sp30.unk6F = 0;
    sp30.unk5E = 0x2E;
    sp30.unk60 = 0;
    sp30.unk40 = 2.9f;
    gDLL_15_Projgfx->vtbl->Func1(&sp30, obj, 0U);
    return 0;
}
