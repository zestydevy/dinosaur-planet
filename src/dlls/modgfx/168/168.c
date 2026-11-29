#include "sys/math.h"
#include "game/objects/object.h"
#include "dlls/engine/14_modgfx.h"
#include "sys/gfx/textable.h"
#include "sys/rand.h"
#include "dll.h"

/*0x0*/ static s16 data_0[] = {
    0, 0, 1000, 0, 0, -707, 0, 707, 15, 0, -1000, 0, 0, 31, 0, -707,
    0, -707, 47, 0, 0, 0, -1000, 63, 0, 707, 0, -707, 79, 0, 1000, 0,
    0, 95, 0, 707, 0, 707, 111, 0, 0, 0, 1000, 127, 0, 0, 2000, 1000,
    0, 31, -707, 2000, 707, 15, 31, -1000, 2000, 0, 31, 31, -707, 2000, -707, 47,
    31, 0, 2000, -1000, 63, 31, 707, 2000, -707, 79, 31, 1000, 2000, 0, 95, 31,
    707, 2000, 707, 111, 31, 0, 2000, 1000, 127, 31
};
/*0xB4*/ static s16 data_B4[] = {
    0, 0, 1000, 0, 0, -707, 0, 707, 15, 0, -1000, 0, 0, 31, 0, -707,
    0, -707, 47, 0, 0, 0, -1000, 63, 0, 707, 0, -707, 79, 0, 1000, 0,
    0, 95, 0, 707, 0, 707, 111, 0, 0, 0, 1000, 127, 0, 0, -2000, 1000,
    0, 31, -707, -2000, 707, 15, 31, -1000, -2000, 0, 31, 31, -707, -2000, -707, 47,
    31, 0, -2000, -1000, 63, 31, 707, -2000, -707, 79, 31, 1000, -2000, 0, 95, 31,
    707, -2000, 707, 111, 31, 0, -2000, 1000, 127, 31
};
/*0x168*/ static s16 data_168[] = {
    0, 1, 10, 0, 10, 9, 1, 2, 11, 1, 11, 10, 2, 3, 12, 2,
    12, 11, 3, 4, 13, 3, 13, 12, 4, 5, 14, 4, 14, 13, 5, 6,
    15, 5, 15, 14, 6, 7, 16, 6, 16, 15, 7, 8, 17, 7, 17, 16,
    0, 1, 2, 3, 4, 5, 6, 7, 8, 0
};
/*0x1DC*/ static s16 data_1DC[] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
    16, 17, 9, 10, 11, 12, 13, 14, 15, 16, 17, 0
};
/*0x214*/ static s16 data_214[] = { 0, 100, 100, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

// offset: 0x0 | ctor
void dll_168_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_168_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_168_modgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, void* data) {
    ModgfxStruct sp350;
    ModgfxStruct_0 sp50[32];
    ModgfxStruct_0 *temp;
    s32 pad[2];
    s32 i;
    s32 var_v0;
    s16* var_a3;

    data_214[1] = (mathRnd(0, 30) + 30);
    data_214[2] = data_214[1];

    temp = sp50;
    temp->unk16 = 0;
    temp->unk14 = 0x12;
    temp->unk10 = data_1DC;
    temp->unk0 = 4;
    temp->unk4.f[0] = 0.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 0;
    temp->unk14 = 0x12;
    // FAKE
    if (type) {}
    temp->unk10 = data_1DC;
    temp->unk0 = 2;
    temp->unk4.f[0] = 0.22f;
    temp->unk4.f[1] = 0.3f;
    temp->unk4.f[2] = 0.22f;
    temp++;

    temp->unk16 = 1;
    temp->unk14 = 0x12;
    temp->unk10 = data_1DC;
    temp->unk0 = 4;
    temp->unk4.f[0] = 255.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 1;
    temp->unk14 = 0x12;
    temp->unk10 = data_1DC;
    temp->unk0 = 0x400000;
    temp->unk4.f[0] = 0.0f;
    if (data != NULL) {
        temp->unk4.f[1] = -7.0f;
    } else {
        temp->unk4.f[1] = 7.0f;
    }
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 1;
    temp->unk14 = 0x12;
    temp->unk10 = data_1DC;
    temp->unk0 = 0x4000;
    temp->unk4.f[0] = 0.0f;
    if (data != NULL) {
        temp->unk4.f[1] = 1.0f;
    } else {
        temp->unk4.f[1] = -1.0f;
    }
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 2;
    temp->unk14 = 0x12;
    temp->unk10 = data_1DC;
    temp->unk0 = 4;
    temp->unk4.f[0] = 0.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 2;
    temp->unk14 = 0x12;
    temp->unk10 = data_1DC;
    temp->unk0 = 0x400000;
    temp->unk4.f[0] = 0.0f;
    if (data != NULL) {
        temp->unk4.f[1] = -7.0f;
    } else {
        temp->unk4.f[1] = 7.0f;
    }
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 2;
    temp->unk14 = 0x12;
    temp->unk10 = data_1DC;
    temp->unk0 = 0x4000;
    temp->unk4.f[0] = 0.0f;
    if (data != NULL) {
        temp->unk4.f[1] = 1.0f;
    } else {
        temp->unk4.f[1] = -1.0f;
    }
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 2;
    temp->unk14 = 0x12;
    temp->unk10 = data_1DC;
    temp->unk0 = 2;
    temp->unk4.f[0] = 1.0f;
    temp->unk4.f[1] = 1.0f;
    temp->unk4.f[2] = 1.0f;
    temp++;

    sp350.unk58 = 0;
    sp350.unk44 = type;
    sp350.unk4 = obj;
    sp350.unk2C.f[0] = 0.0f;
    if (data != NULL) {
        sp350.unk2C.f[1] = -2.0f;
    } else {
        sp350.unk2C.f[1] = 2.0f;
    }
    sp350.unk2C.f[2] = 0.0f;
    sp350.unk40 = 1;
    sp350.unk54 = 0x04080400;
    sp350.unk20 = 0.0f;
    sp350.unk24 = 0.0f;
    sp350.unk28 = 0.0f;
    sp350.unk38 = 1.0f;
    sp350.unk3C = 0;
    sp350.unk59 = 0x12;
    sp350.unk5A = 0;
    sp350.unk5B = 0x10;
    sp350.unk5D = temp - sp50;
    for (i = 0; i < 7; i++) { sp350.unk46[i] = data_214[i]; }
    sp350.unk0 = sp50;
    sp350.unk54 |= flags;
    if (sp350.unk54 & 1) {
        if (sp350.unk4 != NULL) {
            sp350.unk2C.f[0] += sp350.unk4->globalPosition.f[0];
            sp350.unk2C.f[1] += sp350.unk4->globalPosition.f[1];
            sp350.unk2C.f[2] += sp350.unk4->globalPosition.f[2];
        } else {
            sp350.unk2C.f[0] += transform->transl.f[0];
            sp350.unk2C.f[1] += transform->transl.f[1];
            sp350.unk2C.f[2] += transform->transl.f[2];
        }
    }

    if (type == 0) {
        var_v0 = TEXTABLE_3E9;
    } else if (type == 1) {
        var_v0 = TEXTABLE_3F0;
    } else {
        var_v0 = TEXTABLE_3F3;
    }

    if (data != NULL) {
        var_a3 = data_B4;
    } else {
        var_a3 = data_0;
    }

    return dll_modgfx->Func1(&sp350, 0, 0x12, var_a3, 0x10, data_168, var_v0, NULL);
}
