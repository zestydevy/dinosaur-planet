#include "game/objects/object.h"
#include "dlls/engine/15_projgfx.h"
#include "sys/rand.h"
#include "dll.h"

// offset: 0x0 | ctor
void dll_191_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_191_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_191_projgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s32 arg5, void* data) {
    u8 pad[0x18];
    f32 temp;
    ProjgfxStruct sp2C;

    if (transform == NULL) {
        return 0;
    }

    sp2C.unk48 = flags | 0x20001;
    sp2C.unk4C = 1;
    sp2C.unk7C.y = 0.0f;
    sp2C.unk98 = 0.0f;
    sp2C.unkB0 = 0.0f;
    sp2C.unk8C = mathRnd(-20, 20) + sp2C.unk7C.y;
    sp2C.unkA4 = 10.0f;
    sp2C.unkBC = mathRnd(-20, 20) + sp2C.unkB0;
    temp = mathRnd(-10, 10) + sp2C.unk7C.y;
    sp2C.unk7C.z = ((sp2C.unk8C - sp2C.unk7C.y) * 0.33f) + temp;
    temp = mathRnd(0, 15) + sp2C.unk98;
    sp2C.unk9C = ((sp2C.unkA4 - sp2C.unk98) * 0.33f) + temp;
    temp = mathRnd(-10, 10) + sp2C.unkB0;
    sp2C.unkB4 = ((sp2C.unkBC - sp2C.unkB0) * 0.33f) + temp;
    sp2C.unk7C.x = ((sp2C.unk7C.z - sp2C.unk7C.y) * -1.0f) + sp2C.unk7C.y;
    sp2C.unk94 = ((sp2C.unk9C - sp2C.unk98) * -1.0f) + sp2C.unk98;
    sp2C.unkAC = ((sp2C.unkB4 - sp2C.unkB0) * -1.0f) + sp2C.unkB0;
    temp = mathRnd(-10, 10) + sp2C.unk7C.y;
    sp2C.unk88 = ((sp2C.unk8C - sp2C.unk7C.y) * 0.66f) + temp;
    temp = mathRnd(0, 10) + sp2C.unk98;
    sp2C.unkA0 = ((sp2C.unkA4 - sp2C.unk98) * 0.66f) + temp;
    temp = mathRnd(-10, 10) + sp2C.unkB0;
    sp2C.unkB8 = ((sp2C.unkBC - sp2C.unkB0) * 0.66f) + temp;
    sp2C.unk62 = 0;
    sp2C.unk90 = ((sp2C.unk88 - sp2C.unk8C) * -1.0f) + sp2C.unk8C;
    sp2C.unkA8 = ((sp2C.unkA0 - sp2C.unkA4) * -1.0f) + sp2C.unkA4;
    sp2C.unkC0 = ((sp2C.unkB8 - sp2C.unkBC) * -1.0f) + sp2C.unkBC;
    sp2C.unk0 = NULL;
    sp2C.unk4.transl.x = transform->transl.x;
    sp2C.unk4.transl.y = transform->transl.y;
    sp2C.unk4.transl.z = transform->transl.z;
    sp2C.unk66 = 6;
    sp2C.unk63 = 1;
    sp2C.unk44 = 1;
    sp2C.unk68 = -1;
    sp2C.unk6A = 6;
    sp2C.unk1C = &sp2C.unk7C.x;
    sp2C.unk6B = 1;
    sp2C.unk50 = 1;
    sp2C.unk64 = 0xFF;
    sp2C.unk65 = 8;
    sp2C.unk4.scale = 1.0f;
    sp2C.unk4.roll = 0;
    sp2C.unk4.pitch = 0;
    sp2C.unk4.yaw = 0;
    sp2C.unk20.z = 0.0f;
    sp2C.unk20.y = 0.0f;
    sp2C.unk20.x = 0.0f;
    sp2C.unk38 = 1.0f;
    sp2C.unk67 = 0;
    sp2C.unk69 = 0;
    sp2C.unk54 = 0;
    sp2C.unk56 = 0;
    sp2C.unk58 = 0;
    sp2C.unk70 = 0xFF;
    sp2C.unk71 = 0xFF;
    sp2C.unk72 = 0xFF;
    sp2C.unk73 = 0xFF;
    sp2C.unk74 = 0xFF;
    sp2C.unk75 = 0xFF;
    sp2C.unk76 = 0xFF;
    sp2C.unk77 = 0;
    sp2C.unk5A = 0;
    sp2C.unk5C = 0;
    sp2C.unk6C = 0;
    sp2C.unk6D = 0;
    sp2C.unk6E = 0;
    sp2C.unk40 = 2.0f;
    sp2C.unk6F = 0;
    sp2C.unk5E = 0x2E;
    sp2C.unk60 = 0x78;
    gDLL_15_Projgfx->vtbl->Func1(&sp2C, obj, 0U);
    return 0;
}