#include "game/objects/object.h"
#include "dlls/engine/15_projgfx.h"
#include "dll.h"

// offset: 0x0 | ctor
void dll_207_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_207_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_207_projgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s32 arg5, void* data) {
    u8 pad[0x18];
    ProjgfxStruct* temp;
    ProjgfxStruct sp44;
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_ft4;

    temp = &sp44;

    sp44.unk48 = flags | 0x04000000;
    sp44.unk4C = 0;

    sp44.unk8C = 0.0f;
    sp44.unkA4 = 0.0f;
    sp44.unk98 = 0.0f;
    sp44.unk7C.y = 130.0f;
    sp44.unkBC = 0.0f;
    sp44.unkB0 = 0.0f;
    
    temp_fa0 = temp->unk8C - temp->unk7C.y;
    sp44.unk7C.z = (temp_fa0 * 0.33f) + temp->unk7C.y;
    temp_fa1 = temp->unkA4 - temp->unk98;
    sp44.unk9C = (temp_fa1 * 0.33f) + temp->unk98;
    temp_ft4 = temp->unkBC - temp->unkB0;
    sp44.unkB4 = (temp_ft4 * 0.33f) + temp->unkB0;

    sp44.unk7C.x = ((temp->unk7C.z - temp->unk7C.y) * -1.0f) + temp->unk7C.y;
    sp44.unk94 = ((temp->unk9C - temp->unk98) * -1.0f) + temp->unk98;
    sp44.unkAC = ((temp->unkB4 - temp->unkB0) * -1.0f) + temp->unkB0;

    sp44.unk88 = (temp_fa0 * 0.66f) + temp->unk7C.y;
    sp44.unkA0 = (temp_fa1 * 0.66f) + temp->unk98;
    sp44.unkB8 = (temp_ft4 * 0.66f) + temp->unkB0;

    sp44.unk90 = ((temp->unk88 - temp->unk8C) * -1.0f) + temp->unk8C;
    sp44.unkA8 = ((temp->unkA0 - temp->unkA4) * -1.0f) + temp->unkA4;
    sp44.unkC0 = ((temp->unkB8 - temp->unkBC) * -1.0f) + temp->unkBC;

    sp44.unk66 = 2;
    sp44.unk63 = 1;
    sp44.unk68 = -1;
    sp44.unk6A = 6;
    sp44.unk1C = &sp44.unk7C.x;
    sp44.unk6B = 1;
    sp44.unk50 = 1;
    sp44.unk0 = obj;
    sp44.unk62 = 0;
    sp44.unk4.scale = 1.0f;
    sp44.unk4.transl.x = 0.0f;
    sp44.unk4.transl.y = 0.0f;
    sp44.unk4.transl.z = 0.0f;
    sp44.unk4.roll = 0;
    sp44.unk4.pitch = 0;
    sp44.unk4.yaw = 0;
    sp44.unk20.x = 0.0f;
    sp44.unk20.y = 0.0f;
    sp44.unk20.z = 0.0f;
    sp44.unk67 = 0;
    sp44.unk69 = 0;
    sp44.unk64 = 0xFF;
    sp44.unk65 = 12;
    sp44.unk44 = 2;
    sp44.unk5E = 0x89;
    sp44.unk54 = 0;
    sp44.unk56 = 0;
    sp44.unk58 = 0;
    sp44.unk5A = 0;
    sp44.unk5C = -3;
    sp44.unk70 = 0xFF;
    sp44.unk71 = 0x69;
    sp44.unk72 = 0x37;
    sp44.unk74 = 0xFF;
    sp44.unk75 = 0xFF;
    sp44.unk76 = 0xE1;
    sp44.unk77 = 0xFF;
    sp44.unk6C = 0;
    sp44.unk6D = 0;
    sp44.unk6E = 0;
    sp44.unk6F = 0;
    sp44.unk60 = 0;
    sp44.unk38 = 1.0f;
    sp44.unk40 = 1.0f;
    gDLL_15_Projgfx->vtbl->Func1(&sp44, obj, 0U);
    return 0;
}
