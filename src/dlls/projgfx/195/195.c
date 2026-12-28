#include "game/objects/object.h"
#include "dlls/engine/15_projgfx.h"
#include "dll.h"

// offset: 0x0 | ctor
void dll_195_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_195_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_195_projgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s32 arg5, void* data) {
    u8 pad[0x20];
    f32 temp;
    ProjgfxStruct sp24;

    sp24.unk48 = flags | 0x04000081;
    temp = 20.0f;
    sp24.unk4C = 0;
    sp24.unkD4 = -temp;
    sp24.unkA4 = 0.0f;
    sp24.unkF0 = 0.0f;
    sp24.unkB0 = 10.0f;
    sp24.unk90 = -temp;
    sp24.unkB8 = 30.0f;
    sp24.unkBC = 40.0f;
    sp24.unkE4 = -temp;
    sp24.unkC0 = 50.0f;
    sp24.unkA0 = -temp;
    sp24.unkCC = 80.0f;
    sp24.unkF4 = -temp;
    sp24.unkC8 = 60.0f;
    sp24.unk7C.f[2] = 0.0f;
    sp24.unkAC = 0.0f;
    sp24.unk88 = temp;
    sp24.unkD8 = 0.0f;
    sp24.unkA8 = ((sp24.unkA0 - sp24.unkA4) * -1.0f) + sp24.unkA4;
    sp24.unk8C = 0.0f;
    sp24.unkB4 = temp;
    sp24.unkDC = temp;
    sp24.unkE0 = 0.0f;
    sp24.unk94 = 0.0f;
    sp24.unk98 = temp;
    sp24.unkD0 = ((sp24.unkC8 - sp24.unkCC) * -1.0f) + sp24.unkCC;
    sp24.unkE8 = 0.0f;
    sp24.unk9C = 0.0f;
    sp24.unkC4 = 60.0f;
    sp24.unkEC = temp;
    sp24.unk62 = 0;
    sp24.unk0 = NULL;
    sp24.unkF8 = ((sp24.unkF0 - sp24.unkF4) * -1.0f) + sp24.unkF4;
    sp24.unk4.transl.f[0] = obj->globalPosition.x;
    sp24.unk4.transl.f[1] = obj->globalPosition.f[1];
    sp24.unk4.transl.f[2] = obj->globalPosition.f[2];
    sp24.unk4.scale = 1.0f;
    sp24.unk4.roll = obj->srt.roll;
    sp24.unk4.pitch = obj->srt.pitch;
    sp24.unk4.yaw = obj->srt.yaw;
    sp24.unk20.f[2] = 0.0f;
    sp24.unk20.f[1] = 0.0f;
    sp24.unk20.f[0] = 0.0f;
    sp24.unk38 = 1.0f;
    sp24.unk63 = 1;
    sp24.unk44 = 0x28;
    sp24.unk67 = 0;
    sp24.unk68 = -1;
    sp24.unk69 = 0;
    sp24.unk6A = 0xA;
    sp24.unk1C = &sp24.unk7C.f[2];
    sp24.unk6B = 3;
    if (type == 0) {
        sp24.unk66 = 2;
    } else if (type == 1) {
        sp24.unk66 = 1;
    }
    sp24.unk50 = 1;
    sp24.unk64 = 0x9B;
    sp24.unk65 = 0x1E;
    sp24.unk54 = 0;
    sp24.unk56 = 0;
    sp24.unk58 = 0;
    sp24.unk70 = 0xFF;
    sp24.unk71 = 0xFF;
    sp24.unk72 = 0xFF;
    sp24.unk73 = 0xFF;
    sp24.unk74 = 0xFF;
    sp24.unk75 = 0xFF;
    sp24.unk76 = 0xFF;
    sp24.unk77 = 0xFF;
    sp24.unk40 = 0.35f;
    if (type == 0) {
        sp24.unk5A = 6;
        sp24.unk5C = -2;
    } else if (type == 1) {
        sp24.unk5A = 2;
        sp24.unk5C = -2;
    }
    sp24.unk6C = 0;
    sp24.unk6D = 0;
    sp24.unk6E = 0;
    sp24.unk6F = 0;
    sp24.unk5E = 0x15C;
    sp24.unk60 = 0;
    gDLL_15_Projgfx->vtbl->Func1(&sp24, obj, 0U);
    return 0;
}
