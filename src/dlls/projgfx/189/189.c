#include "game/objects/object.h"
#include "dlls/engine/15_projgfx.h"
#include "sys/rand.h"
#include "dll.h"

// offset: 0x0 | ctor
void dll_189_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_189_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_189_projgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s32 arg5, void* data) {
    u8 pad[0x10];
    f32 new_var;
    f32 new_var2;
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fv1;
    f32 temp;
    ProjgfxStruct sp60;
    SRT sp48;

    if (type == 10) {
        sp60.unk48 = flags | 0x101;
    } else {
        sp60.unk48 = flags | 0x04000101;
    }

    sp60.unk4C = 0;
    sp48.transl.f[0] = 0.0f;
    sp48.transl.f[1] = 0.0f;
    sp48.transl.f[2] = 0.0f;
    sp48.roll = 0;
    sp48.pitch = 0;
    sp48.yaw = 0;
    sp48.scale = 1.0f;
    if (type < 3) {
        sp60.unk7C.f[0] = transform->transl.x;
        sp60.unk7C.f[1] = transform->transl.f[1];
        sp60.unk7C.f[2] = transform->transl.f[2];
        mathRotateRPY(&sp48, &sp60.unk7C.x);
        sp60.unk8C = sp60.unk7C.f[0];
        sp60.unkA4 = sp60.unk7C.f[1];
        sp60.unkBC = sp60.unk7C.f[2];
        sp60.unk7C.f[0] = 0.0f;
        sp60.unk7C.f[1] = 15.0f;
        sp60.unk7C.f[2] = 0.0f;
        mathRotateRPY(&sp48, sp60.unk7C.f);
        sp60.unk98 = sp60.unk7C.f[0];
        sp60.unkB0 = sp60.unk7C.f[1];
        sp60.unkC8 = sp60.unk7C.f[2];
    } else if (type == 10) {
        sp60.unk7C.f[0] = transform->transl.x;
        sp60.unk7C.f[1] = transform->transl.f[1];
        sp60.unk7C.f[2] = transform->transl.f[2];
        mathRotateRPY(&sp48, sp60.unk7C.f);
        sp60.unk98 = sp60.unk7C.f[0];
        sp60.unkB0 = sp60.unk7C.f[1];
        sp60.unkC8 = sp60.unk7C.f[2];
        sp60.unk7C.f[0] = 0.0f;
        sp60.unk7C.f[1] = 0.0f;
        sp60.unk7C.f[2] = 0.0f;
        mathRotateRPY(&sp48, sp60.unk7C.f);
        sp60.unk8C = 0.0f;
        sp60.unkBC = 0.0f;
        sp60.unkA4 = 0.0f;
    } else {
        sp60.unk7C.f[0] = transform->transl.x;
        sp60.unk7C.f[1] = transform->transl.f[1];
        sp60.unk7C.f[2] = transform->transl.f[2];
        mathRotateRPY(&sp48, sp60.unk7C.f);
        sp60.unk98 = sp60.unk7C.f[0];
        sp60.unkB0 = sp60.unk7C.f[1];
        sp60.unkC8 = sp60.unk7C.f[2];
        sp60.unk7C.f[0] = 0.0f;
        sp60.unk7C.f[1] = 15.0f;
        sp60.unk7C.f[2] = 0.0f;
        mathRotateRPY(&sp48, sp60.unk7C.f);
        sp60.unk8C = sp60.unk7C.f[0];
        sp60.unkA4 = sp60.unk7C.f[1];
        sp60.unkBC = sp60.unk7C.f[2];
    }

    if (type == 10) {
        sp60.unk90 = ((sp60.unk98 - sp60.unk8C) * 0.33f) + sp60.unk8C;
        temp = mathRnd(0, 10) + sp60.unkA4;
        sp60.unkA8 = temp + ((sp60.unkB0 - sp60.unkA4) * 0.33f);
        sp60.unkC0 = ((sp60.unkC8 - sp60.unkBC) * 0.33f) + sp60.unkBC;
        sp60.unk88 = ((sp60.unk90 - sp60.unk8C) * -1.0f) + sp60.unk8C;
        temp = mathRnd(0, 10) + sp60.unkA4;
        sp60.unkA0 = temp + ((sp60.unkA8 - sp60.unkA4) * -1.0f);
        sp60.unkB8 = ((sp60.unkC0 - sp60.unkBC) * -1.0f) + sp60.unkBC;
        sp60.unk94 = ((sp60.unk98 - sp60.unk8C) * 0.66f) + sp60.unk8C;
        temp = mathRnd(0, 10) + sp60.unkA4;
        sp60.unkAC = temp + ((sp60.unkB0 - sp60.unkA4) * 0.66f);
        sp60.unkC4 = ((sp60.unkC8 - sp60.unkBC) * /*0*/.66f) + sp60.unkBC;
        sp60.unk9C = ((sp60.unk94 - sp60.unk98) * -1.0f) + sp60.unk98;
        sp60.unkB4 = ((sp60.unkAC - sp60.unkB0) * -1.0f) + sp60.unkB0;
        sp60.unkCC = ((sp60.unkC4 - sp60.unkC8) * -1.0f) + sp60.unkC8;
    } else {
        new_var2 = sp60.unk8C;
        new_var = sp60.unkBC;
        temp_fv1 = sp60.unk98 - new_var2;
        temp_fa0 = sp60.unkB0 - sp60.unkA4;
        temp_fa1 = sp60.unkC8 - new_var;
        sp60.unk90 = (temp_fv1 * 0.33f) + new_var2;
        sp60.unkA8 = (temp_fa0 * 0.33f) + sp60.unkA4;
        sp60.unkC0 = (temp_fa1 * 0.33f) + new_var;
        sp60.unk88 = ((sp60.unk90 - new_var2) * -1.0f) + new_var2;
        sp60.unkA0 = ((sp60.unkA8 - sp60.unkA4) * -1.0f) + sp60.unkA4;
        sp60.unkB8 = ((sp60.unkC0 - new_var) * -1.0f) + new_var;
        sp60.unk94 = (temp_fv1 * 0.66f) + new_var2;
        sp60.unkAC = (temp_fa0 * 0.66f) + sp60.unkA4;
        sp60.unkC4 = (temp_fa1 * 0.66f) + new_var;
        sp60.unk9C = ((sp60.unk94 - sp60.unk98) * -1.0f) + sp60.unk98;
        sp60.unkB4 = ((sp60.unkAC - sp60.unkB0) * -1.0f) + sp60.unkB0;
        sp60.unkCC = ((sp60.unkC4 - sp60.unkC8) * -1.0f) + sp60.unkC8;
    }
    sp60.unk62 = 0;
    sp60.unk0 = NULL;
    sp60.unk4.transl.f[0] = obj->srt.transl.x;
    sp60.unk4.transl.f[1] = obj->srt.transl.f[1];
    sp60.unk4.transl.f[2] = obj->srt.transl.f[2];
    sp60.unk4.roll = 0;
    sp60.unk4.pitch = 0;
    sp60.unk4.yaw = 0;
    sp60.unk4.scale = 1.0f;
    if (type == 10) {
        sp60.unk66 = 1;
    } else {
        sp60.unk66 = 2;
    }
    sp60.unk20.f[0] = 0.0f;
    sp60.unk20.f[1] = 0.0f;
    sp60.unk20.f[2] = 0.0f;
    sp60.unk38 = 1.0f;
    sp60.unk63 = 1;
    sp60.unk67 = 0;
    sp60.unk68 = -1;
    sp60.unk69 = 0;
    sp60.unk6A = 6;
    sp60.unk1C = &sp60.unk88;
    sp60.unk6B = 1;
    sp60.unk50 = 1;
    sp60.unk64 = 0xFF;
    sp60.unk65 = 0xC;
    if (type < 3) {
        sp60.unk40 = 1.0f;
        sp60.unk44 = 8;
        sp60.unk5E = 360;
    } else if (type == 10) {
        sp60.unk44 = 12;
        sp60.unk5E = 217;
        sp60.unk40 = 0.5f;
    } else {
        sp60.unk40 = 1.0f;
        sp60.unk44 = 6;
        sp60.unk5E = 217;
    }
    sp60.unk54 = 0;
    sp60.unk56 = 0;
    sp60.unk58 = 0;
    switch (type) {
    case 0:
        sp60.unk70 = 0xFF;
        sp60.unk71 = 50;
        sp60.unk72 = 50;
        sp60.unk74 = 0xFF;
        sp60.unk75 = 0xFF;
        sp60.unk76 = 0xFF;
        sp60.unk77 = 0xFF;
        sp60.unk5A = 4;
        sp60.unk5C = 0;
        break;
    case 1:
        sp60.unk70 = 50;
        sp60.unk71 = 0xFF;
        sp60.unk72 = 50;
        sp60.unk74 = 0xFF;
        sp60.unk75 = 0xFF;
        sp60.unk76 = 0xFF;
        sp60.unk77 = 0xFF;
        sp60.unk5A = 4;
        sp60.unk5C = 0;
        break;
    case 2:
        sp60.unk70 = 50;
        sp60.unk71 = 50;
        sp60.unk72 = 0xFF;
        sp60.unk74 = 0xFF;
        sp60.unk75 = 0xFF;
        sp60.unk76 = 0xFF;
        sp60.unk77 = 0xFF;
        sp60.unk5A = 4;
        sp60.unk5C = 0;
        break;
    case 3:
        sp60.unk70 = 0xFF;
        sp60.unk71 = 0xFF;
        sp60.unk72 = 0xFF;
        sp60.unk74 = 0xFF;
        sp60.unk75 = 55;
        sp60.unk76 = 55;
        sp60.unk77 = 0xFF;
        sp60.unk5A = 4;
        sp60.unk5C = 2;
        break;
    case 4:
        sp60.unk70 = 0xFF;
        sp60.unk71 = 0xFF;
        sp60.unk72 = 0xFF;
        sp60.unk74 = 55;
        sp60.unk75 = 0xFF;
        sp60.unk76 = 55;
        sp60.unk77 = 0xFF;
        sp60.unk5A = 4;
        sp60.unk5C = 2;
        break;
    case 5:
        sp60.unk70 = 0xFF;
        sp60.unk71 = 0xFF;
        sp60.unk72 = 0xFF;
        sp60.unk74 = 55;
        sp60.unk75 = 55;
        sp60.unk76 = 0xFF;
        sp60.unk77 = 0xFF;
        sp60.unk5A = 4;
        sp60.unk5C = 2;
        break;
    case 10:
        sp60.unk70 = 0xFF;
        sp60.unk71 = 0xFF;
        sp60.unk72 = 0xFF;
        sp60.unk74 = 0xFF;
        sp60.unk75 = 0xFF;
        sp60.unk76 = 0xFF;
        break;
    default:
        sp60.unk70 = 0xFF;
        sp60.unk71 = 0xFF;
        sp60.unk72 = 0xFF;
        sp60.unk74 = 0xFF;
        sp60.unk75 = 0xFF;
        sp60.unk76 = 0xFF;
        sp60.unk77 = 0xFF;
        break;
    }
    sp60.unk6C = 0;
    sp60.unk6D = 0;
    sp60.unk6E = 0;
    sp60.unk6F = 0;
    sp60.unk60 = 0;
    gDLL_15_Projgfx->vtbl->Func1(&sp60, obj, 0U);
    return 0;
}
