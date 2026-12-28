#include "game/objects/object.h"
#include "dlls/engine/15_projgfx.h"
#include "sys/rand.h"
#include "dll.h"

// offset: 0x0 | ctor
void dll_194_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_194_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_194_projgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s32 arg5, void* data) {
    u8 pad[0x1C];
    ProjgfxStruct sp24;
    f32 temp;

    sp24.unk48 = flags | 0x80041;
    sp24.unk4C = 1;
    sp24.unk8C = mathRnd(-200, 200) + -180.0f;
    sp24.unkA4 = -280.0f;
    sp24.unkBC = mathRnd(-200, 200);
    sp24.unk7C.y = mathRnd(-100, 100) + -180.0f;
    sp24.unk98 = 425.0f;
    sp24.unkB0 = mathRnd(-100, 100);
    temp = mathRnd(-40, 40) + sp24.unk7C.y;
    sp24.unk7C.z = ((sp24.unk8C - sp24.unk7C.y) * 0.33f) + temp;
    sp24.unk9C = ((sp24.unkA4 - sp24.unk98) * 0.33f) + (20.0f + sp24.unk98);
    temp = mathRnd(-40, 40) + sp24.unkB0;
    sp24.unkB4 = ((sp24.unkBC - sp24.unkB0) * 0.33f) + temp;
    sp24.unk7C.x = ((sp24.unk7C.z - sp24.unk7C.y) * -1.0f) + sp24.unk7C.y;
    sp24.unk94 = ((sp24.unk9C - sp24.unk98) * -1.0f) + sp24.unk98;
    sp24.unkAC = ((sp24.unkB4 - sp24.unkB0) * -1.0f) + sp24.unkB0;
    temp = mathRnd(-40, 40) + sp24.unk7C.y;
    sp24.unk88 = ((sp24.unk8C - sp24.unk7C.y) * 0.66f) + temp;
    sp24.unkA0 = ((sp24.unkA4 - sp24.unk98) * 0.66f) + (20.0f + sp24.unk98);
    temp = mathRnd(-40, 40) + sp24.unkB0;
    sp24.unkB8 = ((sp24.unkBC - sp24.unkB0) * 0.66f) + temp;
    sp24.unk62 = 0;
    sp24.unk0 = 0;
    sp24.unk90 = ((sp24.unk88 - sp24.unk8C) * -1.0f) + sp24.unk8C;
    sp24.unkA8 = ((sp24.unkA0 - sp24.unkA4) * -1.0f) + sp24.unkA4;
    sp24.unkC0 = ((sp24.unkB8 - sp24.unkBC) * -1.0f) + sp24.unkBC;
    if (obj != NULL) {
        sp24.unk4.transl.x = obj->globalPosition.x;
        sp24.unk4.transl.y = obj->globalPosition.y;
        sp24.unk4.transl.z = obj->globalPosition.z;
    } else {
        sp24.unk4.transl.x = transform->transl.x;
        sp24.unk4.transl.y = transform->transl.y;
        sp24.unk4.transl.z = transform->transl.z;
    }

    sp24.unk66 = 6;
    sp24.unk63 = 1;
    sp24.unk44 = 0x1E;
    sp24.unk67 = 0x10;
    sp24.unk68 = -1;
    sp24.unk6A = 6;
    sp24.unk1C = &sp24.unk7C.x;
    sp24.unk6B = 3;
    sp24.unk50 = 1;
    sp24.unk64 = 0xFF;
    sp24.unk65 = 8;
    sp24.unk70 = 0xFF;
    sp24.unk71 = 0xFF;
    sp24.unk4.scale = 1.0f;
    sp24.unk4.roll = 0;
    sp24.unk4.pitch = 0;
    sp24.unk4.yaw = 0;
    sp24.unk20.x = 0.0f;
    sp24.unk20.y = 0.0f;
    sp24.unk20.z = 0.0f;
    sp24.unk38 = 1.0f;
    sp24.unk69 = 0;
    sp24.unk54 = 0;
    sp24.unk56 = 0;
    sp24.unk58 = 0;
    sp24.unk72 = 0xFF;
    sp24.unk73 = 0xFF;
    sp24.unk74 = 0xFF;
    sp24.unk75 = 0xFF;
    sp24.unk76 = 0xFF;
    sp24.unk77 = 0xFF;
    sp24.unk5A = 0;
    sp24.unk5C = -0xA;
    sp24.unk6C = 0;
    sp24.unk6D = 0;
    sp24.unk6E = 0;
    sp24.unk6F = 0;
    sp24.unk5E = 0x2E;
    sp24.unk60 = 0x78;
    sp24.unk40 = 1.6f;
    gDLL_15_Projgfx->vtbl->Func1(&sp24, obj, 0U);
    gDLL_9_Newclouds->vtbl->func6(NULL, 0U, 1);
    return 0;
}
