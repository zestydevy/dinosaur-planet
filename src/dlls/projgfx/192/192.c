#include "game/objects/object.h"
#include "dlls/engine/15_projgfx.h"
#include "sys/rand.h"
#include "dll.h"

/*0x0*/ static s32 data_0 = 0;
/*0x4*/ static s32 data_4 = 0;
/*0x8*/ static s32 data_8 = 0;

// offset: 0x0 | ctor
void dll_192_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_192_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_192_projgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s32 arg5, void* data) {
    u8 pad[0x1C];
    ProjgfxStruct sp3C;
    f32 temp;
    s32 var_s1;

    var_s1 = 20;
    sp3C.unk48 = flags | 0x40;
    sp3C.unk4C = 1;
    if (type == 1) {
        sp3C.unk7C.y = mathRnd(-40, 40) + transform->transl.x;
        sp3C.unk98 = 390.0f;
        sp3C.unkB0 = mathRnd(-40, 40) + transform->transl.z;
        sp3C.unk0 = obj;
        data_0 = sp3C.unk7C.y;
        data_4 = sp3C.unk98;
        data_8 = sp3C.unkB0;
        sp3C.unk8C = transform->transl.x;
        sp3C.unkA4 = 100.0f;
        sp3C.unkBC = transform->transl.z;
    } else if (type == 0) {
        sp3C.unk7C.y = transform->transl.x;
        sp3C.unk98 = 100.0f;
        sp3C.unkB0 = transform->transl.z;
        sp3C.unk8C = mathRnd(-20, 20) + transform->transl.x;
        sp3C.unkA4 = mathRnd(-10, 10) + 20.0f;
        sp3C.unkBC = mathRnd(-20, 20) + transform->transl.z;
        var_s1 = 6;
        sp3C.unk0 = obj;
    } else if (type == 2) {
        sp3C.unk7C.y = data_0;
        sp3C.unk98 = data_4;
        sp3C.unkB0 = data_8;
        sp3C.unk8C = mathRnd(-330, 330) + (f32) data_0;
        sp3C.unkA4 = mathRnd(-330, -100) + (f32) data_4;
        sp3C.unkBC = mathRnd(-330, 330) + (f32) data_8;
        sp3C.unk0 = obj;
    }

    temp = mathRnd(-var_s1, var_s1) + sp3C.unk7C.y;
    sp3C.unk7C.z = ((sp3C.unk8C - sp3C.unk7C.y) * 0.33f) + temp;
    sp3C.unk9C = ((sp3C.unkA4 - sp3C.unk98) * 0.33f) + (var_s1 + sp3C.unk98);
    temp = mathRnd(-var_s1, var_s1) + sp3C.unkB0;
    sp3C.unkB4 = ((sp3C.unkBC - sp3C.unkB0) * 0.33f) + temp;

    sp3C.unk7C.x = ((sp3C.unk7C.z - sp3C.unk7C.y) * -1.0f) + sp3C.unk7C.y;
    sp3C.unk94 = ((sp3C.unk9C - sp3C.unk98) * -1.0f) + sp3C.unk98;
    sp3C.unkAC = ((sp3C.unkB4 - sp3C.unkB0) * -1.0f) + sp3C.unkB0;

    temp = mathRnd(-var_s1, var_s1) + sp3C.unk7C.y;
    sp3C.unk88 = ((sp3C.unk8C - sp3C.unk7C.y) * 0.66f) + temp;
    sp3C.unkA0 = ((sp3C.unkA4 - sp3C.unk98) * 0.66f) + (var_s1 + sp3C.unk98);
    temp = mathRnd(-var_s1, var_s1) + sp3C.unkB0;
    sp3C.unkB8 = ((sp3C.unkBC - sp3C.unkB0) * 0.66f) + temp;

    sp3C.unk62 = 0;
    sp3C.unk90 = ((sp3C.unk88 - sp3C.unk8C) * -1.0f) + sp3C.unk8C;
    sp3C.unkA8 = ((sp3C.unkA0 - sp3C.unkA4) * -1.0f) + sp3C.unkA4;
    sp3C.unkC0 = ((sp3C.unkB8 - sp3C.unkBC) * -1.0f) + sp3C.unkBC;
    if (sp3C.unk0 != NULL) {
        sp3C.unk4.transl.x = obj->globalPosition.x;
        sp3C.unk4.transl.y = obj->globalPosition.y;
        sp3C.unk4.transl.z = obj->globalPosition.z;
    } else {
        sp3C.unk4.transl.x = 0.0f;
        sp3C.unk4.transl.y = 0.0f;
        sp3C.unk4.transl.z = 0.0f;
    }

    sp3C.unk4.scale = 1.0f;
    sp3C.unk4.roll = 0;
    sp3C.unk4.pitch = 0;
    sp3C.unk4.yaw = 0;
    sp3C.unk66 = 6;
    sp3C.unk20.x = 0.0f;
    sp3C.unk20.y = 0.0f;
    sp3C.unk20.z = 0.0f;
    sp3C.unk38 = 1.0f;
    sp3C.unk63 = 1;
    if (type == 1) {
        sp3C.unk44 = 3;
    } else {
        sp3C.unk44 = 3;
    }

    sp3C.unk68 = -1;
    sp3C.unk6A = 6;
    sp3C.unk1C = &sp3C.unk7C.x;
    sp3C.unk6B = 3;
    sp3C.unk50 = 1;
    sp3C.unk64 = 0xFF;
    sp3C.unk65 = 8;
    sp3C.unk67 = 0;
    sp3C.unk69 = 0;
    sp3C.unk54 = 0;
    sp3C.unk56 = 0;
    sp3C.unk58 = 0;
    sp3C.unk70 = 0xF8;
    sp3C.unk71 = 0xDC;
    sp3C.unk72 = 0xFF;
    sp3C.unk73 = 0xFF;
    sp3C.unk74 = 0xF8;
    sp3C.unk75 = 0xDC;
    sp3C.unk76 = 0xFF;
    sp3C.unk77 = 0xFF;
    sp3C.unk5A = 0;
    sp3C.unk5C = 0;
    sp3C.unk6C = 0;
    sp3C.unk6D = 0;
    sp3C.unk6E = 6;
    sp3C.unk6F = 1;
    sp3C.unk5E = 0x2E;
    sp3C.unk60 = 0x78;
    sp3C.unk40 = 2.0f;
    gDLL_15_Projgfx->vtbl->Func1(&sp3C, obj, 0U);
    return 0;
}
