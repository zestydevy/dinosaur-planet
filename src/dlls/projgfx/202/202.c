#include "game/objects/object.h"
#include "dlls/engine/15_projgfx.h"
#include "sys/rand.h"
#include "dll.h"

// offset: 0x0 | ctor
void dll_202_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_202_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_202_projgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s32 arg5, void* data) {
    u8 pad[0x18];
    ProjgfxStruct *temp;
    ProjgfxStruct sp2C;

    sp2C.unk48 = flags | 0x80084;
    sp2C.unk4C = 8;
    sp2C.unkA4 = 0.0f;
    sp2C.unkCC = 0.0f;
    sp2C.unk7C.x = -60.0f;
    sp2C.unk7C.y = mathRnd(0, 10) + -45.0f;
    sp2C.unkA8 = mathRnd(0, 20);
    sp2C.unkD0 = 0.0f;
    sp2C.unk7C.z = mathRnd(0, 10) + -30.0f;
    sp2C.unkAC = mathRnd(0, 20);
    sp2C.unkD4 = 0.0f;
    sp2C.unk88 = mathRnd(0, 10) + -15.0f;
    sp2C.unkB0 = mathRnd(0, 20);
    sp2C.unkD8 = 0.0f;
    sp2C.unk8C = mathRnd(0, 10);
    sp2C.unkB4 = mathRnd(0, 20);
    sp2C.unkDC = 0.0f;
    sp2C.unk90 = mathRnd(0, 10) + 15.0f;
    sp2C.unkB8 = mathRnd(0, 20);
    sp2C.unkE0 = 0.0f;
    sp2C.unk94 = mathRnd(0, 10) + 30.0f;
    sp2C.unkBC = mathRnd(0, 20);
    sp2C.unkE4 = 0.0f;
    sp2C.unk98 = mathRnd(0, 10) + 45.0f;
    sp2C.unkC0 = mathRnd(0, 20);
    sp2C.unkE8 = 0.0f;
    sp2C.unk9C = mathRnd(0, 10) + 60.0f;
    sp2C.unkC4 = mathRnd(0, 20);
    sp2C.unkEC = 0.0f;
    temp = &sp2C;
    sp2C.unkA0 = ((temp->unk98 - temp->unk9C) * -1.0f) + temp->unk9C;
    sp2C.unkC8 = ((temp->unkC0 - temp->unkC4) * -1.0f) + temp->unkC4;
    sp2C.unkF0 = ((temp->unkE8 - temp->unkEC) * -1.0f) + temp->unkEC;
    sp2C.unk62 = 0;
    sp2C.unk0 = obj;
    sp2C.unk4.transl.x = obj->globalPosition.x;
    sp2C.unk4.transl.y = obj->globalPosition.y;
    sp2C.unk4.transl.z = obj->globalPosition.z;
    sp2C.unk4.scale = 1.0f;
    sp2C.unk4.pitch = 0x3FFF;
    sp2C.unk4.roll = 0;
    sp2C.unk4.yaw = 0;
    sp2C.unk63 = 1;
    sp2C.unk44 = 30;
    sp2C.unk68 = -1;
    sp2C.unk6A = 10;
    sp2C.unk1C = &sp2C.unk7C.x;
    sp2C.unk6B = 3;
    sp2C.unk50 = 1;
    sp2C.unk20.x = 0.0f;
    sp2C.unk20.y = 0.0f;
    sp2C.unk20.z = 0.0f;
    sp2C.unk38 = 1.0f;
    sp2C.unk67 = 0;
    sp2C.unk69 = 0;
    sp2C.unk66 = 0;
    sp2C.unk64 = 0xFF;
    sp2C.unk65 = 0x12;
    sp2C.unk40 = 0.7f;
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
    sp2C.unk77 = 0xFF;
    if (type == 0) {
        sp2C.unk5A = 1;
        sp2C.unk5C = 0;
    } else if (type == 1) {
        sp2C.unk5A = -2;
        sp2C.unk5C = 2;
    }
    sp2C.unk6C = 0;
    sp2C.unk6D = 0;
    sp2C.unk6E = 0;
    sp2C.unk6F = 0;
    sp2C.unk5E = 0x15C;
    sp2C.unk60 = 0x105;
    gDLL_15_Projgfx->vtbl->Func1(&sp2C, obj, 0U);
    return 0;
}
