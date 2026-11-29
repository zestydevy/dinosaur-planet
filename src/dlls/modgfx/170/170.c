#include "sys/math.h"
#include "game/objects/object.h"
#include "dlls/engine/14_modgfx.h"
#include "sys/gfx/textable.h"
#include "sys/rand.h"
#include "dll.h"

/*0x0*/ static s16 data_0[] = { 0, 230, 1800, 0, 31, 0, -230, 1800, 31, 31, 0, 0, 0, 15, 16, 0 };
/*0x20*/ static s16 data_20[] = { 0, 1, 2, 0 };
/*0x28*/ static s16 data_28[] = { 2, 0, 1, 0, 1, 2 };
/*0x34*/ static s16 data_34[] = { 0, 1, 2, 0 };

// offset: 0x0 | ctor
void dll_170_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_170_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_170_modgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, void* data) {
    ModgfxStruct sp378;
    ModgfxStruct_0 sp78[32];
    ModgfxStruct_0 *temp;
    float zero;
    s32 pad[1];
    s32 i;
    f32 sp64;
    f32 sp60;
    s16 sp50[7] = { 0, 10, 40, 60, 40, 0, 0 };
    s32 pad2[2];

    sp50[1] += mathRnd(0, 20);
    sp50[2] += mathRnd(-20, 20);
    sp50[3] += mathRnd(-20, 20);
    sp50[4] += mathRnd(-20, 20);

    temp = sp78;
    if (type == 0) {
        temp->unk16 = 0;
        temp->unk14 = 3;
        temp->unk10 = data_34;
        temp->unk0 = 8;
        temp->unk4.f[0] = mathRnd(0, 105) + 140;
        temp->unk4.f[1] = mathRnd(0, 105) + 140;
        temp->unk4.f[2] = mathRnd(0, 30) + 225;
        temp++;
    } else if (type == 1) {
        temp->unk16 = 0;
        temp->unk14 = 3;
        temp->unk10 = data_34;
        temp->unk0 = 8;
        temp->unk4.f[0] = mathRnd(0, 30) + 225;
        temp->unk4.f[1] = mathRnd(0, 105) + 140;
        temp->unk4.f[2] = mathRnd(0, 65) + 120;
        temp++;
    }

    sp64 = mathRnd(-14000, 14000);
    sp60 = mathRnd(-12000, 12000);
    temp->unk16 = 0;
    temp->unk14 = 0;
    temp->unk10 = NULL;
    temp->unk0 = 0x80;
    temp->unk4.f[0] = 0.0f;
    temp->unk4.f[1] = sp60;
    temp->unk4.f[2] = sp64;
    temp++;

    temp->unk16 = 0;
    temp->unk14 = 3;
    temp->unk10 = data_34;
    temp->unk0 = 4;
    temp->unk4.f[0] = 0.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 0;
    temp->unk14 = 3;
    temp->unk10 = data_34;
    temp->unk0 = 2;
    temp->unk4.f[0] = 1.0f;
    temp->unk4.f[1] = (mathRnd(0, 50) * 0.01f) + 0.2f;
    temp->unk4.f[2] = (mathRnd(4, 6) * 0.01f) + 0.8f;
    temp++;

    temp->unk16 = 1;
    temp->unk14 = 1;
    temp->unk10 = data_28;
    temp->unk0 = 4;
    temp->unk4.f[0] = 255.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 1;
    temp->unk14 = 0;
    temp->unk10 = data_28;
    temp->unk0 = 0x4000;
    temp->unk4.f[0] = 1.8f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 1;
    temp->unk14 = 3;
    temp->unk10 = data_34;
    temp->unk0 = 2;
    temp->unk4.f[0] = 3.0f;
    temp->unk4.f[1] = 4.0f;
    temp->unk4.f[2] = 4.0f;
    temp++;

    temp->unk16 = 1;
    temp->unk14 = 0;
    temp->unk10 = 0;
    temp->unk0 = 0x80;
    temp->unk4.f[0] = mathRnd(-32000, 32000);
    temp->unk4.f[1] = mathRnd(-1, 1) * sp60;
    temp->unk4.f[2] = mathRnd(-1, 1) * sp64;
    temp++;

    temp->unk16 = 2;
    temp->unk14 = 0;
    temp->unk10 = 0;
    temp->unk0 = 0x80;
    temp->unk4.f[0] = mathRnd(-32000, 32000);
    temp->unk4.f[1] = mathRnd(-1, 1) * sp60;
    temp->unk4.f[2] = mathRnd(-1, 1) * sp64;
    temp++;

    temp->unk16 = 2;
    temp->unk14 = 0;
    temp->unk10 = data_28;
    temp->unk0 = 0x4000;
    temp->unk4.f[0] = 1.8f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 3;
    temp->unk14 = 0;
    temp->unk10 = 0;
    temp->unk0 = 0x80;
    temp->unk4.f[0] = mathRnd(-32000, 32000);
    temp->unk4.f[1] = mathRnd(-1, 1) * sp60;
    temp->unk4.f[2] = mathRnd(-1, 1) * sp64;
    temp++;

    temp->unk16 = 3;
    temp->unk14 = 0;
    temp->unk10 = data_28;
    temp->unk0 = 0x4000;
    temp->unk4.f[0] = 1.8f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    zero = 0.0f;

    temp->unk16 = 4;
    temp->unk14 = 0;
    temp->unk10 = 0;
    temp->unk0 = 0x80;
    temp->unk4.f[0] = mathRnd(-32000, 32000);
    temp->unk4.f[1] = mathRnd(-1, 1) * sp60;
    temp->unk4.f[2] = mathRnd(-1, 1) * sp64;
    temp++;

    temp->unk16 = 4;
    temp->unk14 = 0;
    temp->unk10 = data_28;
    temp->unk0 = 0x4000;
    temp->unk4.f[0] = 1.8f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 4;
    temp->unk14 = 1;
    temp->unk10 = data_28;
    temp->unk0 = 4;
    temp->unk4.f[0] = zero;
    temp->unk4.f[1] = zero;
    temp->unk4.f[2] = zero;
    temp++;

    sp378.unk58 = 0;
    sp378.unk2C.f[0] = 0.0f;
    sp378.unk4 = obj;
    sp378.unk44 = type;
    if (type == 0) {
        sp378.unk2C.f[1] = 0.0f;
    } else if (type == 1) {
        sp378.unk2C.f[1] = 200.0f;
    }
    sp378.unk2C.f[2] = 0.0f;
    sp378.unk20 = 0.0f;
    sp378.unk24 = 0.0f;
    sp378.unk28 = 0.0f;
    sp378.unk40 = 1;
    sp378.unk3C = 0;
    sp378.unk59 = 3;
    sp378.unk5A = 0;
    sp378.unk5B = 0;
    sp378.unk38 = 4.0f;
    sp378.unk5D = temp - sp78;
    for (i = 0; i < 7; i++) { sp378.unk46[i] = sp50[i]; }
    sp378.unk0 = sp78;
    sp378.unk54 = flags | 0x04000410;
    if (sp378.unk54 & 1) {
        if ((sp378.unk4 != NULL) && (transform != NULL)) {
            sp378.unk2C.f[0] += sp378.unk4->globalPosition.f[0] + transform->transl.f[0];
            sp378.unk2C.f[1] += sp378.unk4->globalPosition.f[1] + transform->transl.f[1];
            sp378.unk2C.f[2] += sp378.unk4->globalPosition.f[2] + transform->transl.f[2];
        } else if (sp378.unk4 != NULL) {
            sp378.unk2C.f[0] += sp378.unk4->globalPosition.f[0];
            sp378.unk2C.f[1] += sp378.unk4->globalPosition.f[1];
            sp378.unk2C.f[2] += sp378.unk4->globalPosition.f[2];
        } else if (transform != NULL) {
            sp378.unk2C.f[0] += transform->transl.f[0];
            sp378.unk2C.f[1] += transform->transl.f[1];
            sp378.unk2C.f[2] += transform->transl.f[2];
        }
    }

    return dll_modgfx->Func1(&sp378, 0, 3, data_0, 1, data_20, TEXTABLE_31, NULL);
}
