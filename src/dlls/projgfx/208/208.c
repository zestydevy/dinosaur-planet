#include "game/objects/object.h"
#include "dlls/engine/15_projgfx.h"
#include "sys/rand.h"
#include "dll.h"

// offset: 0x0 | ctor
void dll_208_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_208_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_208_projgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s32 arg5, void* data) {
    u8 pad[0x18];
    ProjgfxStruct* tempProjgfx;
    ProjgfxStruct sp34;
    f32 temp;

    tempProjgfx = &sp34;
    sp34.unk48 = flags | 0x04400000;
    sp34.unk4C = 0;
    sp34.unkA4 = 25.0f;
    sp34.unk7C.y = 0.0f;
    sp34.unk98 = 25.0f;
    sp34.unkB0 = 0.0f;
    sp34.unk8C = 0.0f;
    sp34.unkBC = 140.0f;

    sp34.unk7C.z = ((tempProjgfx->unk8C - tempProjgfx->unk7C.y) * 0.33f) + tempProjgfx->unk7C.y;
    temp = mathRnd(-10, 10) + sp34.unk98;
    sp34.unk9C = ((tempProjgfx->unkA4 - tempProjgfx->unk98) * 0.33f) + temp;
    sp34.unkB4 = ((tempProjgfx->unkBC - tempProjgfx->unkB0) * 0.33f) + tempProjgfx->unkB0;

    sp34.unk7C.x = ((tempProjgfx->unk7C.z - tempProjgfx->unk7C.y) * -1.0f) + tempProjgfx->unk7C.y;
    temp = mathRnd(-10, 10) + sp34.unk98;
    sp34.unk94 = ((tempProjgfx->unk9C - tempProjgfx->unk98) * -1.0f) + temp;
    sp34.unkAC = ((tempProjgfx->unkB4 - tempProjgfx->unkB0) * -1.0f) + tempProjgfx->unkB0;

    sp34.unk88 = ((tempProjgfx->unk8C - tempProjgfx->unk7C.y) * 0.66f) + tempProjgfx->unk7C.y;
    temp = mathRnd(-10, 10) + sp34.unk98;
    sp34.unkA0 = ((tempProjgfx->unkA4 - tempProjgfx->unk98) * 0.66f) + temp;
    sp34.unkB8 = ((tempProjgfx->unkBC - tempProjgfx->unkB0) * 0.66f) + tempProjgfx->unkB0;

    sp34.unk90 = ((tempProjgfx->unk88 - tempProjgfx->unk8C) * -1.0f) + tempProjgfx->unk8C;
    temp = mathRnd(-10, 10) + sp34.unkA4;
    sp34.unkA8 = ((tempProjgfx->unkA0 - tempProjgfx->unkA4) * -1.0f) + temp;
    sp34.unkC0 = ((tempProjgfx->unkB8 - tempProjgfx->unkBC) * -1.0f) + tempProjgfx->unkBC;

    sp34.unk66 = 2;
    sp34.unk63 = 1;
    sp34.unk68 = -1;
    sp34.unk6A = 6;
    sp34.unk1C = &sp34.unk7C.x;
    sp34.unk6B = 1;
    sp34.unk50 = 1;
    sp34.unk64 = 0xFF;
    sp34.unk65 = 3;
    sp34.unk44 = 4;
    sp34.unk5E = 0x89;
    sp34.unk5C = -3;
    sp34.unk62 = 0;
    sp34.unk4.transl.x = 0.0f;
    sp34.unk4.transl.y = 0.0f;
    sp34.unk4.transl.z = 0.0f;
    sp34.unk4.roll = 0;
    sp34.unk4.pitch = 0;
    sp34.unk4.yaw = 0;
    sp34.unk20.x = 0.0f;
    sp34.unk20.y = 0.0f;
    sp34.unk20.z = 0.0f;
    sp34.unk67 = 0;
    sp34.unk69 = 0;
    sp34.unk54 = 0;
    sp34.unk56 = 0;
    sp34.unk58 = 0;
    sp34.unk5A = 0;
    sp34.unk70 = 0xFF;
    sp34.unk71 = 0x69;
    sp34.unk72 = 0x37;
    sp34.unk74 = 0xFF;
    sp34.unk75 = 0xFF;
    sp34.unk76 = 0xE1;
    sp34.unk77 = 0xFF;
    sp34.unk6C = 0x2C;
    sp34.unk6D = 1;
    sp34.unk6E = 0;
    sp34.unk6F = 0;
    sp34.unk60 = 0;
    sp34.unk4.scale = 1.0f;
    sp34.unk38 = 1.0f;
    sp34.unk0 = obj;
    sp34.unk40 = 0.7f;
    gDLL_15_Projgfx->vtbl->Func1(&sp34, obj, 0U);
    return 0;
}
