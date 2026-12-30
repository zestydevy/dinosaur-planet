#include "game/objects/object.h"
#include "dlls/engine/15_projgfx.h"
#include "sys/rand.h"
#include "dll.h"

// offset: 0x0 | ctor
void dll_203_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_203_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_203_projgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s32 arg5, void* data) {
    u8 pad[0x28];
    ProjgfxStruct sp60;
    s32 sp48[6] = { 0 };
    SRT sp30;
    f32 temp;

    if (transform == NULL) {
        return 0;
    }

    sp60.unk48 = flags | 1;
    sp60.unk8C = 0.0f;
    sp60.unkA4 = 10.0f;
    sp60.unkBC = 0.0f;
    if (flags & 0x01000000) {
        sp60.unk7C.x = 0.0f;
        sp60.unk7C.y = 10.0f;
        sp60.unk7C.z = 0.0f;
        sp30.transl.x = 0.0f;
        sp30.transl.y = 0.0f;
        sp30.transl.z = 0.0f;
        sp30.roll = 0;
        sp30.pitch = 0;
        sp30.scale = 1.0f;
        sp30.yaw = obj->srt.yaw;
        mathRotateRPY(&sp30, &sp60.unk7C.x);
        sp60.unk8C = sp60.unk7C.x;
        sp60.unkA4 = sp60.unk7C.y;
        sp60.unkBC = sp60.unk7C.z;
    }

    sp60.unk98 = transform->transl.x - obj->srt.transl.x;
    sp60.unkB0 = transform->transl.y - obj->srt.transl.y;
    sp60.unkC8 = transform->transl.z - obj->srt.transl.z;

    temp = (10 - mathRnd(0, 20)) + sp60.unk8C;
    sp60.unk90 = ((sp60.unk98 - sp60.unk8C) * 0.33f) + temp;
    sp60.unkA8 = ((sp60.unkB0 - sp60.unkA4) * 0.33f) + (8.0f + sp60.unkA4);
    temp = (10 - mathRnd(0, 20)) + sp60.unkBC;
    sp60.unkC0 = ((sp60.unkC8 - sp60.unkBC) * 0.33f) + temp;

    sp60.unk88 = ((sp60.unk90 - sp60.unk8C) * -1.0f) + sp60.unk8C;
    sp60.unkA0 = ((sp60.unkA8 - sp60.unkA4) * -1.0f) + sp60.unkA4;
    sp60.unkB8 = ((sp60.unkC0 - sp60.unkBC) * -1.0f) + sp60.unkBC;

    temp = (10 - mathRnd(0, 20)) + sp60.unk8C;
    sp60.unk94 = ((sp60.unk98 - sp60.unk8C) * 0.66f) + temp;
    sp60.unkAC = ((sp60.unkB0 - sp60.unkA4) * 0.66f) + (8.0f + sp60.unkA4);
    temp = (10 - mathRnd(0, 20)) + sp60.unkBC;
    sp60.unkC4 = ((sp60.unkC8 - sp60.unkBC) * 0.66f) + temp;

    sp60.unk9C = ((sp60.unk94 - sp60.unk98) * -1.0f) + sp60.unk98;
    sp60.unkB4 = ((sp60.unkAC - sp60.unkB0) * -1.0f) + sp60.unkB0;
    sp60.unkCC = ((sp60.unkC4 - sp60.unkC8) * -1.0f) + sp60.unkC8;

    sp60.unk62 = 0;
    sp60.unk0 = NULL;
    sp60.unk4.transl.x = obj->globalPosition.x;
    sp60.unk4.transl.y = obj->globalPosition.y;
    sp60.unk4.transl.z = obj->globalPosition.z;
    sp60.unk66 = 2;
    sp60.unk63 = 1;
    sp60.unk44 = 3;
    sp60.unk67 = 0x10;
    sp60.unk68 = -1;
    sp60.unk6A = 6;
    sp60.unk1C = &sp60.unk88;
    sp60.unk6B = 3;
    sp60.unk50 = 1;
    sp60.unk64 = 0xFF;
    sp60.unk65 = 8;
    sp60.unk5A = -4;
    sp60.unk4.roll = 0;
    sp60.unk4.pitch = 0;
    sp60.unk4.yaw = 0;
    sp60.unk20.z = 0.0f;
    sp60.unk20.y = 0.0f;
    sp60.unk20.x = 0.0f;
    sp60.unk69 = 0;
    sp60.unk54 = 0;
    sp60.unk56 = 0;
    sp60.unk58 = 0;
    sp60.unk5C = 0;
    sp60.unk70 = 0xFF;
    sp60.unk71 = 0xFF;
    sp60.unk72 = 0xFF;
    sp60.unk74 = 0xA5;
    sp60.unk75 = 0xA5;
    sp60.unk76 = 0xFF;
    sp60.unk77 = 0xFF;
    sp60.unk6C = 0;
    sp60.unk6D = 0;
    sp60.unk6E = 0;
    sp60.unk6F = 0;
    sp60.unk5E = 0x2E;
    sp60.unk60 = 0xA5;
    sp60.unk4.scale = 1.0f;
    sp60.unk38 = 1.0f;
    sp60.unk40 = 16.0f;
    gDLL_15_Projgfx->vtbl->Func1(&sp60, obj, 0x1FEU);
    return 0;
}
