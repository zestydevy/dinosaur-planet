#include "sys/math.h"
#include "game/objects/object.h"
#include "dlls/engine/14_modgfx.h"
#include "sys/gfx/textable.h"
#include "dll.h"

/*0x0*/ static s16 data_0[] = {
    -1000, 1400, 0, 0, 0, 0, 400, 0, 0, 0, 1000, 1400, 0, 15, 0, 0,
    2400, 0, 15, 0, -1000, 1400, 4000, 0, 31, 0, 400, 4000, 0, 31, 1000, 1400,
    4000, 15, 31, 0, 2400, 4000, 15, 31
};
/*0x50*/ static s16 data_50[] = { 0, 2, 6, 0, 6, 4, 1, 3, 7, 1, 7, 5 };
/*0x68*/ static s16 data_68[] = { 0, 1, 2, 3 };
/*0x70*/ static s16 data_70[] = { 4, 5, 6, 7 };
/*0x78*/ static s16 data_78[] = { 0, 1, 2, 3, 4, 5, 6, 7, 0, 2, 4, 6, 1, 3, 5, 7 };
/*0x98*/ static s16 data_98[] = { 0, 130, 26, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

// offset: 0x0 | ctor
void dll_181_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_181_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_181_modgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, void* data) {
    ModgfxStruct sp358;
    ModgfxStruct_0 sp58[32];
    ModgfxStruct_0 *temp;
    s32 pad[6];
    s32 i;

    temp = sp58;
    temp->unk16 = 0;
    temp->unk14 = 8;
    temp->unk10 = data_78;
    temp->unk0 = 4;
    temp->unk4.f[0] = 0.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 0;
    temp->unk14 = 4;
    temp->unk10 = data_68;
    temp->unk0 = 2;
    temp->unk4.f[0] = 1.0f;
    temp->unk4.f[1] = 1.0f;
    temp->unk4.f[2] = 1.26f;
    temp++;

    temp->unk16 = 0;
    temp->unk14 = 4;
    temp->unk10 = data_70;
    temp->unk0 = 2;
    temp->unk4.f[0] = 1.9f;
    temp->unk4.f[1] = 1.9f;
    temp->unk4.f[2] = 1.26f;
    temp++;

    temp->unk16 = 0;
    temp->unk14 = 0;
    temp->unk10 = NULL;
    temp->unk0 = 0x80;
    temp->unk4.f[0] = 0.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = obj->srt.yaw;
    temp++;

    temp->unk16 = 0;
    temp->unk14 = 0xA7E;
    temp->unk10 = NULL;
    temp->unk0 = 0x10000;
    temp->unk4.f[0] = 0.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 0;
    temp->unk14 = 0xA80;
    temp->unk10 = NULL;
    temp->unk0 = 0x10000;
    temp->unk4.f[0] = 0.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 1;
    temp->unk14 = 8;
    temp->unk10 = data_78;
    temp->unk0 = 4;
    temp->unk4.f[0] = 255.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 1;
    temp->unk14 = 0x50;
    temp->unk10 = NULL;
    temp->unk0 = 0x20000000;
    temp->unk4.f[0] = 1.0f;
    temp->unk4.f[1] = 48.0f;
    temp->unk4.f[2] = 49.0f;
    temp++;

    temp->unk16 = 1;
    temp->unk14 = 0;
    temp->unk10 = NULL;
    temp->unk0 = 0x400000;
    temp->unk4.f[0] = 0.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 1.0f;
    temp++;

    temp->unk16 = 1;
    temp->unk14 = 8;
    temp->unk10 = data_78;
    temp->unk0 = 2;
    temp->unk4.f[0] = 1.0f;
    temp->unk4.f[1] = 1.0f;
    temp->unk4.f[2] = 3.0f;
    temp++;

    temp->unk16 = 1;
    temp->unk14 = 0x3A1;
    temp->unk10 = NULL;
    temp->unk0 = 0x01800000;
    temp->unk4.f[0] = 1.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 2.0f;
    temp++;

    temp->unk16 = 2;
    temp->unk14 = 0xA7F;
    temp->unk10 = NULL;
    temp->unk0 = 0x10000;
    temp->unk4.f[0] = 0.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 2;
    temp->unk14 = 8;
    temp->unk10 = data_78;
    temp->unk0 = 4;
    temp->unk4.f[0] = 0.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;

    temp->unk16 = 2;
    temp->unk14 = 0;
    temp->unk10 = NULL;
    temp->unk0 = 0x20000000;
    temp->unk4.f[0] = 1.0f;
    temp->unk4.f[1] = 48.0f;
    temp->unk4.f[2] = 49.0f;
    temp++;

    temp->unk16 = 2;
    temp->unk14 = 0;
    temp->unk10 = NULL;
    temp->unk0 = 0x400000;
    temp->unk4.f[0] = 0.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 25.0f;
    temp++;

    temp->unk16 = 2;
    temp->unk14 = 0x3A0;
    temp->unk10 = NULL;
    temp->unk0 = 0x800000;
    temp->unk4.f[0] = 1.0f;
    temp->unk4.f[1] = 0.0f;
    temp->unk4.f[2] = 0.0f;
    temp++;
    
    sp358.unk4 = obj;
    sp358.unk58 = type;
    sp358.unk44 = type;
    sp358.unk40 = 1;
    sp358.unk2C.f[0] = 0.0f;
    sp358.unk2C.f[1] = 0.0f;
    sp358.unk2C.f[2] = 0.0f;
    sp358.unk20 = 0.0f;
    sp358.unk24 = 0.0f;
    sp358.unk28 = 0.0f;
    sp358.unk38 = 1.0f;
    sp358.unk3C = 0;
    sp358.unk59 = 8;
    sp358.unk5A = 0;
    sp358.unk5B = 0x3C;
    sp358.unk5D = temp - sp58;
    for (i = 0; i < 7; i++) { sp358.unk46[i] = data_98[i]; }
    sp358.unk0 = sp58;
    sp358.unk54 = flags | 0x04000000 | 0x80;
    if (sp358.unk54 & 1) {
        if (sp358.unk4 != NULL) {
            sp358.unk2C.f[0] += sp358.unk4->globalPosition.f[0];
            sp358.unk2C.f[1] += sp358.unk4->globalPosition.f[1];
            sp358.unk2C.f[2] += sp358.unk4->globalPosition.f[2];
        } else {
            sp358.unk2C.f[0] += transform->transl.f[0];
            sp358.unk2C.f[1] += transform->transl.f[1];
            sp358.unk2C.f[2] += transform->transl.f[2];
        }
    }

    return dll_modgfx->Func1(&sp358, 0, 8, data_0, 4, data_50, TEXTABLE_8E, NULL);
}
