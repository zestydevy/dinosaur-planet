#include "game/objects/object.h"
#include "dlls/engine/15_projgfx.h"
#include "sys/rand.h"
#include "dll.h"

// offset: 0x0 | ctor
void dll_188_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_188_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_188_projgfx_Spawn(Object* obj, s32 type, Vec3f* transform, u32 flags, s32 arg4, s32 arg5, void* data) {
    u8 pad[0x28];
    ProjgfxStruct spA0;
    SRT sp88;
    s32 var_s1;
    f32 temp;

    for (var_s1 = 0; var_s1 < 1; var_s1++) {
        spA0.unk48 = flags | 0x04000101;
        spA0.unk4C = 0;
        spA0.unk7C.f[0] = 30.0f;
        spA0.unk7C.f[1] = 0.0f;
        spA0.unk7C.f[2] = 0.0f;
        sp88.transl.f[0] = 0.0f;
        sp88.transl.f[1] = 0.0f;
        sp88.transl.f[2] = 0.0f;
        sp88.scale = 1.0f;
        sp88.roll = 0;
        sp88.pitch = 0;
        sp88.yaw = mathRnd(0, 0xFFFE);
        mathRotateRPY(&sp88, spA0.unk7C.f);
        spA0.unk8C = spA0.unk7C.f[0];
        spA0.unkA4 = spA0.unk7C.f[1];
        spA0.unkBC = spA0.unk7C.f[2];
        spA0.unk7C.f[0] = 110.0f;
        spA0.unk7C.f[1] = 0.0f;
        spA0.unk7C.f[2] = 0.0f;
        mathRotateRPY(&sp88, spA0.unk7C.f);
        spA0.unk98 = spA0.unk7C.f[0];
        spA0.unkB0 = spA0.unk7C.f[1];
        spA0.unkC8 = spA0.unk7C.f[2];
        spA0.unk90 = ((spA0.unk98 - spA0.unk8C) * 0.33f) + spA0.unk8C;
        temp = mathRnd(0, 0x50) + spA0.unkA4;
        spA0.unkA8 = temp + ((spA0.unkB0 - spA0.unkA4) * 0.33f);
        spA0.unkC0 = ((spA0.unkC8 - spA0.unkBC) * 0.33f) + spA0.unkBC;
        spA0.unk88 = ((spA0.unk90 - spA0.unk8C) * -1.0f) + spA0.unk8C;
        spA0.unkA0 = ((spA0.unkA8 - spA0.unkA4) * -1.0f) + spA0.unkA4;
        spA0.unkB8 = ((spA0.unkC0 - spA0.unkBC) * -1.0f) + spA0.unkBC;
        spA0.unk94 = ((spA0.unk98 - spA0.unk8C) * 0.66f) + spA0.unk8C;
        temp = mathRnd(0, 0x50) + spA0.unkA4;
        spA0.unkAC = temp + ((spA0.unkB0 - spA0.unkA4) * 0.66f);
        spA0.unkC4 = ((spA0.unkC8 - spA0.unkBC) * 0.66f) + spA0.unkBC;
        spA0.unk9C = ((spA0.unk94 - spA0.unk98) * -1.0f) + spA0.unk98;
        spA0.unkB4 = ((spA0.unkAC - spA0.unkB0) * -1.0f) + spA0.unkB0;
        spA0.unkCC = ((spA0.unkC4 - spA0.unkC8) * -1.0f) + spA0.unkC8;
        spA0.unk62 = 0;
        spA0.unk0 = NULL;
        spA0.unk4.transl.f[0] = obj->globalPosition.x;
        spA0.unk4.transl.f[1] = obj->globalPosition.f[1];
        spA0.unk4.transl.f[2] = obj->globalPosition.f[2];
        spA0.unk4.scale = 1.0f;
        spA0.unk4.roll = 0;
        spA0.unk4.pitch = 0;
        spA0.unk4.yaw = 0;
        spA0.unk20.f[2] = 0.0f;
        spA0.unk20.f[1] = 0.0f;
        spA0.unk20.f[0] = 0.0f;
        spA0.unk38 = 1.0f;
        spA0.unk67 = 0;
        spA0.unk69 = 0;
        spA0.unk66 = 2;
        spA0.unk63 = 1;
        spA0.unk44 = 4;
        spA0.unk68 = -1;
        spA0.unk6A = 6;
        spA0.unk6B = 5;
        spA0.unk64 = 0xFF;
        spA0.unk65 = 0x10;
        spA0.unk1C = &spA0.unk88;
        spA0.unk50 = 1;
        spA0.unk5C = 2;
        spA0.unk54 = 0;
        spA0.unk56 = 0;
        spA0.unk58 = 0;
        spA0.unk5A = 0;
        spA0.unk70 = 0xFF;
        spA0.unk71 = 0xFF;
        spA0.unk72 = 0xFF;
        spA0.unk74 = 0xFF;
        spA0.unk75 = 0xFF;
        spA0.unk76 = 0xFF;
        spA0.unk77 = 0xFF;
        spA0.unk6C = 0;
        spA0.unk6D = 0;
        spA0.unk6E = 0;
        spA0.unk6F = 0;
        spA0.unk5E = 0x1D9;
        spA0.unk60 = 0x9E;
        spA0.unk40 = 0.1f;
        gDLL_15_Projgfx->vtbl->Func1(&spA0, obj, 0U);
    }

    return 0;
}