#include "game/objects/object.h"
#include "dlls/engine/15_projgfx.h"
#include "sys/rand.h"
#include "dll.h"

// offset: 0x0 | ctor
void dll_201_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_201_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_201_projgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s32 arg5, void* data) {
    u8 pad[0x18];
    f32 temp;
    ProjgfxStruct sp34;

    sp34.unk48 = flags | 0x41;
    sp34.unk4C = 0;
    sp34.unk8C = 0.0f;
    sp34.unkA4 = -20.0f;
    sp34.unkBC = 30.0f;
    sp34.unk7C.y = 0.0f;
    sp34.unk98 = 10.0f;
    sp34.unkB0 = 0.0f;

    temp = mathRnd(-20, 20) + sp34.unk7C.y;
    sp34.unk7C.z = ((sp34.unk8C - sp34.unk7C.y) * 0.33f) + temp;
    temp = mathRnd(-2, 2) + sp34.unk98;
    sp34.unk9C = ((sp34.unkA4 - sp34.unk98) * 0.33f) + temp;
    temp = mathRnd(-20, 20) + sp34.unkB0;
    sp34.unkB4 = ((sp34.unkBC - sp34.unkB0) * 0.33f) + temp;

    temp = mathRnd(-20, 20) + sp34.unk7C.y;
    sp34.unk7C.x = ((sp34.unk7C.z - sp34.unk7C.y) * -1.0f) + temp;
    sp34.unk94 = ((sp34.unk9C - sp34.unk98) * -1.0f) + sp34.unk98;
    temp = mathRnd(-20, 20) + sp34.unkB0;
    sp34.unkAC = ((sp34.unkB4 - sp34.unkB0) * -1.0f) + temp;

    temp = mathRnd(-20, 20) + sp34.unk7C.y;
    sp34.unk88 = ((sp34.unk8C - sp34.unk7C.y) * 0.66f) + temp;
    temp = mathRnd(-2, 2) + sp34.unk98;
    sp34.unkA0 = ((sp34.unkA4 - sp34.unk98) * 0.66f) + temp;
    temp = mathRnd(-20, 20) + sp34.unkB0;
    sp34.unkB8 = ((sp34.unkBC - sp34.unkB0) * 0.66f) + temp;

    temp = mathRnd(-20, 20) + sp34.unk8C;
    sp34.unk90 = ((sp34.unk88 - sp34.unk8C) * -1.0f) + temp;
    sp34.unkA8 = ((sp34.unkA0 - sp34.unkA4) * -1.0f) + sp34.unkA4;
    temp = mathRnd(-20, 20) + sp34.unkBC;
    sp34.unkC0 = ((sp34.unkB8 - sp34.unkBC) * -1.0f) + temp;

    sp34.unk62 = 0;
    sp34.unk0 = 0;
    if (obj != NULL) {
        sp34.unk4.transl.x = obj->globalPosition.x;
        sp34.unk4.transl.y = obj->globalPosition.y;
        sp34.unk4.transl.z = obj->globalPosition.z;
    } else {
        sp34.unk4.transl.x = transform->transl.x;
        sp34.unk4.transl.y = transform->transl.y;
        sp34.unk4.transl.z = transform->transl.z;
    }
    sp34.unk66 = 6;
    sp34.unk63 = 1;
    sp34.unk44 = 0xD;
    sp34.unk67 = 0x10;
    sp34.unk68 = -1;
    sp34.unk6A = 6;
    sp34.unk1C = &sp34.unk7C.x;
    sp34.unk6B = 1;
    sp34.unk50 = 1;
    sp34.unk64 = 0xFF;
    sp34.unk65 = 8;
    sp34.unk4.scale = 1.0f;
    sp34.unk4.roll = 0;
    sp34.unk4.pitch = 0;
    sp34.unk4.yaw = 0;
    sp34.unk20.x = 0.0f;
    sp34.unk20.y = 0.0f;
    sp34.unk20.z = 0.0f;
    sp34.unk38 = 1.0f;
    sp34.unk69 = 0;
    sp34.unk54 = 0;
    sp34.unk56 = 0;
    sp34.unk58 = 0;
    sp34.unk70 = 0xFF;
    sp34.unk71 = 0xFF;
    sp34.unk72 = 0xFF;
    sp34.unk73 = 0xFF;
    sp34.unk74 = 0xFF;
    sp34.unk75 = 0xFF;
    sp34.unk76 = 0xFF;
    sp34.unk77 = 0xFF;
    sp34.unk5A = -1;
    sp34.unk5C = 0;
    sp34.unk6C = 0;
    sp34.unk6D = 0;
    sp34.unk6E = 0;
    sp34.unk6F = 0;
    sp34.unk5E = 0x2E;
    sp34.unk60 = 0;
    sp34.unk40 = 1.9f;
    gDLL_15_Projgfx->vtbl->Func1(&sp34, obj, 0U);
    return 0;
}
