#include "game/objects/object.h"
#include "dlls/engine/15_projgfx.h"
#include "sys/rand.h"
#include "dll.h"

// offset: 0x0 | ctor
void dll_204_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_204_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_204_projgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s32 arg5, void* data) {
    u8 pad[0x18];
    f32 temp;
    ProjgfxStruct sp24;

    sp24.unk48 = 1;
    sp24.unk4C = 0;
    if (type == 0) {
        sp24.unk8C = 0.0f;
        sp24.unkA4 = 0.0f;
        sp24.unkBC = 0.0f;
        sp24.unk7C.y = 14726.0f - obj->srt.transl.x;
        sp24.unk98 = 517.0f - obj->srt.transl.y;
        sp24.unkB0 = 2889.0f - obj->srt.transl.z;
        temp = mathRnd(-40, 40) + sp24.unk7C.y;
        sp24.unk7C.z = ((sp24.unk8C - sp24.unk7C.y) * 0.33f) + temp;
        temp = mathRnd(-40, 40) + sp24.unk98;
        sp24.unk9C = ((sp24.unkA4 - sp24.unk98) * 0.33f) + temp;
        temp = mathRnd(-40, 40) + sp24.unkB0;
        sp24.unkB4 = ((sp24.unkBC - sp24.unkB0) * 0.33f) + temp;

        temp = mathRnd(-40, 40) + sp24.unk7C.y;
        sp24.unk7C.x = ((sp24.unk7C.z - sp24.unk7C.y) * -1.0f) + temp;
        temp = mathRnd(-40, 40) + sp24.unk98;
        sp24.unk94 = ((sp24.unk9C - sp24.unk98) * -1.0f) + temp;
        temp = mathRnd(-40, 40) + sp24.unkB0;
        sp24.unkAC = ((sp24.unkB4 - sp24.unkB0) * -1.0f) + temp;

        temp = mathRnd(-40, 40) + sp24.unk7C.y;
        sp24.unk88 = ((sp24.unk8C - sp24.unk7C.y) * 0.66f) + temp;
        temp = mathRnd(-40, 40) + sp24.unk98;
        sp24.unkA0 = ((sp24.unkA4 - sp24.unk98) * 0.66f) + temp;
        temp = mathRnd(-40, 40) + sp24.unkB0;
        sp24.unkB8 = ((sp24.unkBC - sp24.unkB0) * 0.66f) + temp;

        temp = mathRnd(-40, 40) + sp24.unk8C;
        sp24.unk90 = ((sp24.unk88 - sp24.unk8C) * -1.0f) + temp;
        temp = mathRnd(-40, 40) + sp24.unkA4;
        sp24.unkA8 = ((sp24.unkA0 - sp24.unkA4) * -1.0f) + temp;
        temp = mathRnd(-40, 40) + sp24.unkBC;
        sp24.unkC0 = ((sp24.unkB8 - sp24.unkBC) * -1.0f) + temp;
    } else {
        sp24.unk8C = 0.0f;
        sp24.unkA4 = 0.0f;
        sp24.unkBC = 0.0f;
        if (type == 1) {
            sp24.unk7C.y = 170.0f;
            sp24.unkB0 = 170.0f;
            sp24.unk98 = 20.0f;
        } else if (type == 2) {
            sp24.unk7C.y = 170.0f;
            sp24.unkB0 = -170.0f;
            sp24.unk98 = 20.0f;
        } else if (type == 3) {
            sp24.unkB0 = 170.0f;
            sp24.unk7C.y = -170.0f;
            sp24.unk98 = 20.0f;
        } else if (type == 4) {
            sp24.unk7C.y = -170.0f;
            sp24.unkB0 = -170.0f;
            sp24.unk98 = 20.0f;
        }
        temp = mathRnd(-18, 18) + sp24.unk7C.y;
        sp24.unk7C.z = ((sp24.unk8C - sp24.unk7C.y) * 0.33f) + temp;
        temp = mathRnd(-18, 18) + sp24.unk98;
        sp24.unk9C = ((sp24.unkA4 - sp24.unk98) * 0.33f) + temp;
        temp = mathRnd(-18, 18) + sp24.unkB0;
        sp24.unkB4 = ((sp24.unkBC - sp24.unkB0) * 0.33f) + temp;

        temp = mathRnd(-18, 18) + sp24.unk7C.y;
        sp24.unk7C.x = ((sp24.unk7C.z - sp24.unk7C.y) * -1.0f) + temp;
        temp = mathRnd(-18, 18) + sp24.unk98;
        sp24.unk94 = ((sp24.unk9C - sp24.unk98) * -1.0f) + temp;
        temp = mathRnd(-18, 18) + sp24.unkB0;
        sp24.unkAC = ((sp24.unkB4 - sp24.unkB0) * -1.0f) + temp;

        temp = mathRnd(-18, 18) + sp24.unk7C.y;
        sp24.unk88 = ((sp24.unk8C - sp24.unk7C.y) * 0.66f) + temp;
        temp = mathRnd(-18, 18) + sp24.unk98;
        sp24.unkA0 = ((sp24.unkA4 - sp24.unk98) * 0.66f) + temp;
        temp = mathRnd(-18, 18) + sp24.unkB0;
        sp24.unkB8 = ((sp24.unkBC - sp24.unkB0) * 0.66f) + temp;

        temp = mathRnd(-18, 18) + sp24.unk8C;
        sp24.unk90 = ((sp24.unk88 - sp24.unk8C) * -1.0f) + temp;
        temp = mathRnd(-18, 18) + sp24.unkA4;
        sp24.unkA8 = ((sp24.unkA0 - sp24.unkA4) * -1.0f) + temp;
        temp = mathRnd(-18, 18) + sp24.unkBC;
        sp24.unkC0 = ((sp24.unkB8 - sp24.unkBC) * -1.0f) + temp;
    }

    sp24.unk62 = 0;
    sp24.unk0 = NULL;
    if (obj != NULL) {
        sp24.unk4.transl.x = obj->globalPosition.x;
        sp24.unk4.transl.y = obj->globalPosition.y;
        sp24.unk4.transl.z = obj->globalPosition.z;
    } else {
        sp24.unk4.transl.x = transform->transl.x;
        sp24.unk4.transl.y = transform->transl.y;
        sp24.unk4.transl.z = transform->transl.z;
    }

    sp24.unk4.roll = 0;
    sp24.unk4.pitch = 0;
    sp24.unk4.yaw = 0;
    sp24.unk4.scale = 1.0f;
    sp24.unk66 = 2;
    sp24.unk20.x = 0.0f;
    sp24.unk20.y = mathRnd(-2, 2) * 0.1f;
    sp24.unk20.z = 0.0f;
    sp24.unk63 = 1;
    sp24.unk38 = 1.0f;
    if (type == 0) {
        sp24.unk44 = mathRnd(0, 1) + 8;
    } else {
        sp24.unk44 = 0x14;
    }
    sp24.unk67 = 0x10;
    sp24.unk68 = -1;
    sp24.unk69 = 0;
    sp24.unk6A = 6;
    sp24.unk1C = &sp24.unk7C.x;
    sp24.unk6B = 3;
    sp24.unk50 = 1;
    sp24.unk64 = 0;
    sp24.unk65 = 0xC;
    if (type == 0) {
        sp24.unk40 = 8.8f;
    } else {
        sp24.unk40 = 2.9f;
    }
    sp24.unk70 = 0xFF;
    sp24.unk54 = 0;
    sp24.unk56 = 0;
    sp24.unk58 = 0;
    sp24.unk71 = 0xFF;
    sp24.unk72 = 0xFF;
    sp24.unk73 = 0xFF;
    sp24.unk74 = 0xFF;
    sp24.unk75 = 0xFF;
    sp24.unk76 = 0xFF;
    sp24.unk77 = 0xFF;
    sp24.unk5A = 0;
    sp24.unk5C = -0x10;
    sp24.unk6C = 0;
    sp24.unk6D = 0;
    sp24.unk6E = 0;
    sp24.unk6F = 0;
    sp24.unk5E = 0x2E;
    sp24.unk60 = 0;
    gDLL_15_Projgfx->vtbl->Func1(&sp24, obj, 0U);
    return 0;
}
