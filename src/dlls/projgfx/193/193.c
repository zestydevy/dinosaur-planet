#include "game/objects/object.h"
#include "dlls/engine/15_projgfx.h"
#include "dll.h"

// offset: 0x0 | ctor
void dll_193_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_193_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_193_projgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s32 arg5, SRT* data) {
    u8 pad2[0x1C];
    ProjgfxStruct sp8C;
    Object *new_var2;
    s32 sp70[6] = { 0 };
    f32 temp;
    f32 temp2;
    f32 temp3;
    f32 new_var;
    u8 pad[0x1C];

    sp8C.unk48 = flags | 0x04404001;
    sp8C.unk4C = 0;
    if (obj == NULL) {
        return 0;
    }

    sp8C.unk7C.y = transform->transl.x - obj->globalPosition.x;
    sp8C.unk98 = transform->transl.y - obj->globalPosition.y;
    sp8C.unkB0 = transform->transl.z - obj->globalPosition.z;
    
    if (temp) {}
    new_var2 = obj;
    sp8C.unk8C = data->transl.x - new_var2->globalPosition.x;
    sp8C.unkA4 = data->transl.y - new_var2->globalPosition.y;
    sp8C.unkBC = data->transl.z - new_var2->globalPosition.z;
    temp = sp8C.unk98;
    temp2 = sp8C.unkB0;
    temp3 = sp8C.unk7C.y;
    new_var = sp8C.unk8C;
    sp8C.unk7C.z = ((new_var - temp3) * 0.33f) + temp3;
    sp8C.unk9C = ((sp8C.unkA4 - temp) * 0.33f) + temp;
    sp8C.unkB4 = ((sp8C.unkBC - temp2) * 0.33f) + temp2;

    sp8C.unk7C.x = ((sp8C.unk7C.z - temp3) * -1.0f) + temp3;
    sp8C.unk94 = ((sp8C.unk9C - temp) * -1.0f) + temp;
    sp8C.unkAC = ((sp8C.unkB4 - temp2) * -1.0f) + temp2;

    sp8C.unk88 = ((new_var - temp3) * 0.66f) + temp3;
    sp8C.unkA0 = ((sp8C.unkA4 - temp) * 0.66f) + temp;
    sp8C.unkB8 = ((sp8C.unkBC - temp2) * 0.66f) + temp2;

    sp8C.unk90 = ((sp8C.unk88 - new_var) * -1.0f) + new_var;
    sp8C.unkA8 = ((sp8C.unkA0 - sp8C.unkA4) * -1.0f) + sp8C.unkA4;
    sp8C.unkC0 = ((sp8C.unkB8 - sp8C.unkBC) * -1.0f) + sp8C.unkBC;

    sp8C.unk62 = 0;
    sp8C.unk0 = 0;
    sp8C.unk4.transl.x = obj->globalPosition.x;
    sp8C.unk4.transl.y = obj->globalPosition.y;
    sp8C.unk4.transl.z = obj->globalPosition.z;
    sp8C.unk4.roll = 0;
    sp8C.unk4.pitch = 0;
    sp8C.unk4.yaw = 0;
    sp8C.unk66 = 2;
    sp8C.unk63 = 1;
    sp8C.unk44 = 10;
    sp8C.unk67 = 0;
    sp8C.unk68 = -1;
    sp8C.unk69 = 0;
    sp8C.unk6A = 6;
    sp8C.unk1C = &sp8C.unk7C.x;
    sp8C.unk6B = 3;
    sp8C.unk4.scale = 1.0/*f*/;
    sp8C.unk20.f[0] = .0f; sp8C.unk20.f[1] = 0.0f; sp8C.unk20.f[2] = 0.f;
    sp8C.unk38 = 1.0f;
    if (type == 1) {
        sp8C.unk50 = 4;
        sp8C.unk64 = 0x7D;
        sp8C.unk65 = 4;
        sp8C.unk40 = 4.0f;
    } else {
        sp8C.unk50 = 1;
        sp8C.unk64 = 0x7D;
        sp8C.unk65 = 4;
        sp8C.unk40 = 4.0f;
    }

    sp8C.unk54 = 0;
    sp8C.unk56 = 0;
    sp8C.unk58 = 0;
    sp8C.unk5A = 0;
    sp8C.unk5C = 0;
    sp8C.unk70 = 0xFF;
    sp8C.unk71 = 0xFF;
    sp8C.unk72 = 0xFF;
    sp8C.unk74 = 0xFF;
    sp8C.unk75 = 0xFF;
    sp8C.unk76 = 0xFF;
    sp8C.unk77 = 0xFF;
    sp8C.unk6C = 0x87;
    sp8C.unk6D = 4;
    sp8C.unk6E = 0;
    sp8C.unk6F = 0;
    sp8C.unk5E = 0x16B;
    sp8C.unk60 = 0;
    gDLL_15_Projgfx->vtbl->Func1(&sp8C, obj, 0U);
    return 0;
}
