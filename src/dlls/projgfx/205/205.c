#include "game/objects/object.h"
#include "dlls/engine/15_projgfx.h"
#include "sys/rand.h"
#include "dll.h"

// offset: 0x0 | ctor
void dll_205_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_205_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_205_projgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s32 arg5, SRT* data) {
    u8 pad[0x1C];
    ProjgfxStruct sp2C;
    f32 temp;
    s32 pad2;

    sp2C.unk48 = 1;
    sp2C.unk4C = 0;
    if (type == 0) {
        if (data == NULL) {
            return -1;
        }
        sp2C.unk7C.y = 0.0f;
        sp2C.unk98 = 35.0f;
        sp2C.unkB0 = 0.0f;
        sp2C.unk8C = data->transl.x - obj->srt.transl.x;
        sp2C.unkA4 = (data->transl.y - obj->srt.transl.y) + 15.0f;
        sp2C.unkBC = data->transl.z - obj->srt.transl.z;

        temp = mathRnd(-30, 30) + sp2C.unk7C.y;
        sp2C.unk7C.z = ((sp2C.unk8C - sp2C.unk7C.y) * 0.33f) + temp;
        temp = mathRnd(-30, 30) + sp2C.unk98;
        sp2C.unk9C = ((sp2C.unkA4 - sp2C.unk98) * 0.33f) + temp;
        temp = mathRnd(-30, 30) + sp2C.unkB0;
        sp2C.unkB4 = ((sp2C.unkBC - sp2C.unkB0) * 0.33f) + temp;

        temp = mathRnd(-30, 30) + sp2C.unk7C.y;
        sp2C.unk7C.x = ((sp2C.unk7C.z - sp2C.unk7C.y) * -1.0f) + temp;
        temp = mathRnd(-30, 30) + sp2C.unk98;
        sp2C.unk94 = ((sp2C.unk9C - sp2C.unk98) * -1.0f) + temp;
        temp = mathRnd(-30, 30) + sp2C.unkB0;
        sp2C.unkAC = ((sp2C.unkB4 - sp2C.unkB0) * -1.0f) + temp;

        temp = mathRnd(-10, 10) + sp2C.unk7C.y;
        sp2C.unk88 = ((sp2C.unk8C - sp2C.unk7C.y) * 0.66f) + temp;
        temp = mathRnd(-10, 10) + sp2C.unk98;
        sp2C.unkA0 = ((sp2C.unkA4 - sp2C.unk98) * 0.66f) + temp;
        temp = mathRnd(-10, 10) + sp2C.unkB0;
        sp2C.unkB8 = ((sp2C.unkBC - sp2C.unkB0) * 0.66f) + temp;

        sp2C.unkC0 = sp2C.unkBC;
        sp2C.unk90 = sp2C.unk8C;
        sp2C.unkA8 = sp2C.unkA4;
    } else {
        sp2C.unk8C = 0.0f;
        sp2C.unkA4 = 0.0f;
        sp2C.unkBC = 0.0f;
        if (type == 1) {
            sp2C.unk7C.y = 170.0f;
            sp2C.unk98 = 20.0f;
            sp2C.unkB0 = 170.0f;
        } else if (type == 2) {
            sp2C.unk7C.y = 170.0f;
            sp2C.unk98 = 20.0f;
            sp2C.unkB0 = -170.0f;
        } else if (type == 3) {
            sp2C.unk7C.y = -170.0f;
            sp2C.unk98 = 20.0f;
            sp2C.unkB0 = 170.0f;
        } else if (type == 4) {
            sp2C.unk7C.y = -170.0f;
            sp2C.unk98 = 20.0f;
            sp2C.unkB0 = -170.0f;
        }

        temp = mathRnd(-18, 18) + sp2C.unk7C.y;
        sp2C.unk7C.z = ((sp2C.unk8C - sp2C.unk7C.y) * 0.33f) + temp;
        temp = mathRnd(-18, 18) + sp2C.unk98;
        sp2C.unk9C = ((sp2C.unkA4 - sp2C.unk98) * 0.33f) + temp;
        temp = mathRnd(-18, 18) + sp2C.unkB0;
        sp2C.unkB4 = ((sp2C.unkBC - sp2C.unkB0) * 0.33f) + temp;

        temp = mathRnd(-18, 18) + sp2C.unk7C.y;
        sp2C.unk7C.x = ((sp2C.unk7C.z - sp2C.unk7C.y) * -1.0f) + temp;
        temp = mathRnd(-18, 18) + sp2C.unk98;
        sp2C.unk94 = ((sp2C.unk9C - sp2C.unk98) * -1.0f) + temp;
        temp = mathRnd(-18, 18) + sp2C.unkB0;
        sp2C.unkAC = ((sp2C.unkB4 - sp2C.unkB0) * -1.0f) + temp;

        temp = mathRnd(-18, 18) + sp2C.unk7C.y;
        sp2C.unk88 = ((sp2C.unk8C - sp2C.unk7C.y) * 0.66f) + temp;
        temp = mathRnd(-18, 18) + sp2C.unk98;
        sp2C.unkA0 = ((sp2C.unkA4 - sp2C.unk98) * 0.66f) + temp;
        temp = mathRnd(-18, 18) + sp2C.unkB0;
        sp2C.unkB8 = ((sp2C.unkBC - sp2C.unkB0) * 0.66f) + temp;

        temp = mathRnd(-18, 18) + sp2C.unk8C;
        sp2C.unk90 = ((sp2C.unk88 - sp2C.unk8C) * -1.0f) + temp;
        temp = mathRnd(-18, 18) + sp2C.unkA4;
        sp2C.unkA8 = ((sp2C.unkA0 - sp2C.unkA4) * -1.0f) + temp;
        temp = mathRnd(-18, 18) + sp2C.unkBC;
        sp2C.unkC0 = ((sp2C.unkB8 - sp2C.unkBC) * -1.0f) + temp;
    }

    sp2C.unk62 = 0;
    sp2C.unk0 = NULL;
    if (obj != NULL) {
        sp2C.unk4.transl.x = obj->globalPosition.x;
        sp2C.unk4.transl.y = obj->globalPosition.y;
        sp2C.unk4.transl.z = obj->globalPosition.z;
    } else {
        sp2C.unk4.transl.x = transform->transl.x;
        sp2C.unk4.transl.y = transform->transl.y;
        sp2C.unk4.transl.z = transform->transl.z;
    }
    sp2C.unk4.roll = 0;
    sp2C.unk4.pitch = 0;
    sp2C.unk4.yaw = 0;
    sp2C.unk4.scale = 1.0f;
    sp2C.unk66 = 2;
    sp2C.unk20.x = 0.0f;
    sp2C.unk20.y = mathRnd(-2, 2) * 0.1f;
    sp2C.unk63 = 1;
    sp2C.unk20.z = 0.0f;
    sp2C.unk38 = 1.0f;
    if (type == 0) {
        sp2C.unk44 = mathRnd(0, 0xC) + 2;
    } else {
        sp2C.unk44 = 0x14;
    }
    sp2C.unk67 = 0x10;
    sp2C.unk68 = -1;
    sp2C.unk69 = 0;
    sp2C.unk6A = 6;
    sp2C.unk1C = &sp2C.unk7C.x;
    sp2C.unk6B = 3;
    sp2C.unk50 = 1;
    sp2C.unk64 = 0;
    sp2C.unk65 = 0xC;
    if (type == 0) {
        sp2C.unk40 = ((f32) mathRnd(0, 0xC8) * 0.01f) + 4.0f;
    } else {
        sp2C.unk40 = 2.9f;
    }
    sp2C.unk70 = 0xFF;
    sp2C.unk54 = 0;
    sp2C.unk56 = 0;
    sp2C.unk58 = 0;
    sp2C.unk71 = 0xFF;
    sp2C.unk72 = 0xFF;
    sp2C.unk73 = 0xFF;
    sp2C.unk74 = 0xFF;
    sp2C.unk75 = 0xFF;
    sp2C.unk76 = 0xFF;
    sp2C.unk77 = 0xFF;
    sp2C.unk5A = 0;
    sp2C.unk5C = -0x10;
    sp2C.unk6C = 0;
    sp2C.unk6D = 0;
    sp2C.unk6E = 0;
    sp2C.unk6F = 0;
    sp2C.unk5E = 0x2E;
    sp2C.unk60 = 0;
    gDLL_15_Projgfx->vtbl->Func1(&sp2C, obj, 0U);
    return 0;
}
