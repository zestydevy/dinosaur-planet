#include "game/objects/object.h"
#include "dlls/engine/15_projgfx.h"
#include "sys/rand.h"
#include "dll.h"

// offset: 0x0 | ctor
void dll_187_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_187_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_187_projgfx_Spawn(Object* obj, s32 type, Vec3f* transform, u32 flags, s32 arg4, s32 arg5, void* data) {
    u8 pad[0x1C];
    ProjgfxStruct sp9C;
    u8 var_s1;
    s32 sp80[6] = { 0 };
    u8 pad2[0x80 - 0x74];
    Vec3f sp68;
    f32 temp;

    if (data == NULL || transform == NULL || obj == NULL) {
        return 0;
    }

    sp9C.unk48 = flags | 0x040C0001;
    sp9C.unk4C = 0;
    gDLL_15_Projgfx->vtbl->Func7((u32) transform, (Vec3f* ) data, &sp68, 0U);
    sp9C.unk8C = transform->f[0] - obj->globalPosition.f[0];
    sp9C.unkA4 = transform->f[1] - obj->globalPosition.f[1];
    sp9C.unkBC = transform->f[2] - obj->globalPosition.f[2];
    sp9C.unk7C.y = sp68.f[0] - obj->globalPosition.f[0];
    sp9C.unk98 = sp68.f[1] - obj->globalPosition.f[1];
    sp9C.unkB0 = sp68.f[2] - obj->globalPosition.f[2];
    for (var_s1 = 0; var_s1 < 3; var_s1++) {
        temp = mathRnd(-120, 120) + sp9C.unk7C.y;
        sp9C.unk7C.z = temp + ((sp9C.unk8C - sp9C.unk7C.y) * 0.33f);
        temp = mathRnd(0, 120) + sp9C.unk98;
        sp9C.unk9C = temp + ((sp9C.unkA4 - sp9C.unk98) * 0.33f);
        temp = mathRnd(-120, 120) + sp9C.unkB0;
        sp9C.unkB4 = temp + ((sp9C.unkBC - sp9C.unkB0) * 0.33f);
        sp9C.unk7C.x = ((sp9C.unk7C.z - sp9C.unk7C.y) * -1.0f) + sp9C.unk7C.y;
        sp9C.unk94 = ((sp9C.unk9C - sp9C.unk98) * -1.0f) + sp9C.unk98;
        sp9C.unkAC = ((sp9C.unkB4 - sp9C.unkB0) * -1.0f) + sp9C.unkB0;
        temp = mathRnd(-120, 120) + sp9C.unk7C.y;
        sp9C.unk88 = temp + ((sp9C.unk8C - sp9C.unk7C.y) * 0.66f);
        temp = mathRnd(0, 120) + sp9C.unk98;
        sp9C.unkA0 = temp + ((sp9C.unkA4 - sp9C.unk98) * 0.66f);
        temp = mathRnd(-120, 120) + sp9C.unkB0;
        sp9C.unkB8 = temp + ((sp9C.unkBC - sp9C.unkB0) * 0.66f);
        sp9C.unk90 = ((sp9C.unk88 - sp9C.unk8C) * -1.0f) + sp9C.unk8C;
        sp9C.unkA8 = ((sp9C.unkA0 - sp9C.unkA4) * -1.0f) + sp9C.unkA4;
        sp9C.unkC0 = ((sp9C.unkB8 - sp9C.unkBC) * -1.0f) + sp9C.unkBC;
        sp9C.unk62 = 0;
        sp9C.unk0 = NULL;
        sp9C.unk4.transl.f[0] = obj->globalPosition.f[0];
        sp9C.unk4.transl.f[1] = obj->globalPosition.f[1];
        sp9C.unk4.transl.f[2] = obj->globalPosition.f[2];
        sp9C.unk66 = 2;
        sp9C.unk63 = 1;
        sp9C.unk44 = 6;
        sp9C.unk68 = -1;
        sp9C.unk6A = 6;
        sp9C.unk6B = 5;
        sp9C.unk50 = 1;
        sp9C.unk4.roll = 0;
        sp9C.unk4.pitch = 0;
        sp9C.unk4.yaw = 0;
        sp9C.unk20.f[2] = 0.0f;
        sp9C.unk20.f[1] = 0.0f;
        sp9C.unk20.f[0] = 0.0f;
        sp9C.unk67 = 0;
        sp9C.unk69 = 0;
        sp9C.unk1C = &sp9C.unk7C.x;
        sp9C.unk64 = 0xFF;
        sp9C.unk65 = 4;
        sp9C.unk5A = -8;
        sp9C.unk70 = 0xFF;
        sp9C.unk71 = 0xFF;
        sp9C.unk72 = 0xFF;
        sp9C.unk74 = 0xFF;
        sp9C.unk54 = 0;
        sp9C.unk56 = 0;
        sp9C.unk58 = 0;
        sp9C.unk5C = 0;
        sp9C.unk75 = 0xFF;
        sp9C.unk76 = 0xFF;
        sp9C.unk73 = 0xFF;
        sp9C.unk77 = 0xFF;
        sp9C.unk6C = 0x19;
        sp9C.unk6D = 1;
        sp9C.unk6E = 0xB;
        sp9C.unk6F = 1;
        sp9C.unk5E = 0x2E;
        sp9C.unk60 = 0x9E;
        sp9C.unk4.scale = 1.0f;
        sp9C.unk38 = 1.0f;
        sp9C.unk40 = 0.75f;
        gDLL_15_Projgfx->vtbl->Func1(&sp9C, obj, 0U);
    }

    return 0;
}

/*0x0*/ static const char str_0[] = "was from %f %f %f to %f %f %f\n";
/*0x20*/ static const char str_20[] = "now from %f %f %f to %f %f %f\n";
