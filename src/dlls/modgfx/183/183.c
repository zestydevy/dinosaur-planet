#include "sys/math.h"
#include "game/objects/object.h"
#include "dlls/engine/14_modgfx.h"
#include "sys/gfx/textable.h"
#include "dll.h"

/*0x0*/ static s16 data_0[] = {
    -1000, 0, 0, 0, 0, 0, 0, -1000, 0, 0, 1000, 0, 0, 15, 0, 0,
    0, 1000, 15, 0, -1000, 4000, 0, 0, 31, 0, 4000, -1000, 0, 31, 1000, 4000,
    0, 15, 31, 0, 4000, 1000, 15, 31
};
/*0x50*/ static s16 data_50[] = {
    0, 2, 6, 0, 6, 4, 1, 3, 7, 1, 7, 5, 0, 1, 2, 3,
    4, 5, 6, 7
};
/*0x78*/ static s16 data_78[] = { 0, 1, 2, 3, 4, 5, 6, 7, 0, 2, 4, 6, 1, 3, 5, 7 };
/*0x98*/ static s16 data_98[] = { 0, 260, 30, 1, 260, 0, 0, 0, 0, 0, 0, 0 };

// offset: 0x0 | ctor
void dll_183_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_183_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_183_modgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s32* data) {
    ModgfxStruct sp360;
    ModgfxStruct_0 sp60[32];
    ModgfxStruct_0 *temp;
    s32 i;
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fv1;
    s32 var_t0;
    s32 var_t1;
    s32 var_t2;
    s32 var_v1;

    var_v1 = 0x30;
    var_t0 = 0x31;
    var_t1 = 1;
    var_t2 = 0x50;
    temp = sp60;
    if (data != NULL) {
        var_t1 = data[0];
        var_v1 = data[1];
        var_t0 = data[2];
        var_t2 = data[3];
    }

    temp->unk16 = 0;
    temp->unk14 = 8;
    temp->unk10 = data_78;
    temp->unk0 = 4;
    temp->unk4.f[0] = 0.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 0;
    temp->unk14 = 8;
    temp->unk10 = data_78;
    temp->unk0 = 2;
    if (obj != NULL) {
        temp->unk4.x = obj->srt.scale * 7.0f;
        temp->unk4.f[1] = obj->srt.scale * 6.0f;
        temp->unk4.f[2] = obj->srt.scale * 7.0f;
    } else {
        temp->unk4.x = 7.0f;
        temp->unk4.f[1] = 6.0f;
        temp->unk4.f[2] = 7.0f;
    }
    temp++;

    temp->unk16 = 0;
    temp->unk14 = 0;
    temp->unk10 = NULL;
    temp->unk0 = 0x80;
    temp->unk4.x = 0.0f;
    temp->unk4.f[1] = 0.0f;
    if (obj != NULL) {
        temp->unk4.f[2] = obj->srt.yaw;
    } else {
        temp->unk4.f[2] = 0/*.0f*/;
    }
    temp++;

    temp_fv1 = var_t1;
    temp_fa0 = var_v1;
    temp->unk16 = 1;
    temp->unk14 = 8;
    temp->unk10 = data_78;
    temp_fa1 = (f32) var_t0;
    temp->unk0 = 4;
    temp->unk4.x = 255.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 1;
    temp->unk14 = (s16) var_t2;
    temp->unk10 = 0;
    temp->unk0 = 0x20000000;
    temp->unk4.x = temp_fv1;
    temp->unk4.f[1] = temp_fa0;
    temp->unk4.f[2] = temp_fa1;
    temp++;

    if (type != 1) {
        temp->unk16 = 2;
        temp->unk14 = 0x3B;
        temp->unk10 = NULL;
        temp->unk0 = 0x01800000;
        temp->unk4.f[1] = 0.0f;
        temp->unk4.f[0] = 1.0f;
        temp->unk4.f[2] = 10.0f;
        temp++;
    }

    temp->unk16 = 2;
    temp->unk14 = 0;
    temp->unk10 = NULL;
    temp->unk0 = 0x100;
    temp->unk4.x = 0.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 50.0f;
    temp++;

    temp->unk16 = 3;
    temp->unk14 = 1;
    temp->unk10 = 0;
    temp->unk0 = 0x2000;
    temp->unk4.x = 0.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 4;
    temp->unk14 = 8;
    temp->unk10 = data_78;
    temp->unk0 = 4;
    temp->unk4.x = 0.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 4;
    temp->unk14 = 0;
    temp->unk10 = 0;
    temp->unk0 = 0x20000000;
    temp->unk4.x = temp_fv1;
    temp->unk4.f[1] = temp_fa0;
    temp->unk4.f[2] = temp_fa1;
    temp++;

    sp360.unk4 = obj;
    sp360.unk2C.f[0] = 0.0f;
    sp360.unk58 = type;
    sp360.unk44 = type;
    if (transform != NULL) {
        sp360.unk2C.f[1] = transform->transl.f[1];
    } else {
        sp360.unk2C.f[1] = 0.0f;
    }

    sp360.unk40 = 1;
    sp360.unk59 = 8;
    sp360.unk5B = 0x1E;
    sp360.unk2C.f[2] = 0.0f;
    sp360.unk20 = 0.0f;
    sp360.unk24 = 0.0f;
    sp360.unk28 = 0.0f;
    sp360.unk3C = 0;
    sp360.unk5A = 0;
    sp360.unk38 = 1.0f;
    sp360.unk5D = temp - sp60;
    for (i = 0; i < 7; i++) {
        sp360.unk46[i] = data_98[i];
    }
    sp360.unk0 = sp60;
    sp360.unk54 = flags | 0x04000000 | 0x80;
    if (sp360.unk54 & 1) {
        if (sp360.unk4 != NULL) {
            sp360.unk2C.f[0] += sp360.unk4->globalPosition.f[0];
            sp360.unk2C.f[1] += sp360.unk4->globalPosition.f[1];
            sp360.unk2C.f[2] += sp360.unk4->globalPosition.f[2];
        } else {
            sp360.unk2C.f[0] += transform->transl.f[0];
            sp360.unk2C.f[1] += transform->transl.f[1];
            sp360.unk2C.f[2] += transform->transl.f[2];
        }
    }

    return dll_modgfx->Func1(&sp360, 0, 8, data_0, 4, data_50, TEXTABLE_8E, NULL);
}
