#include "game/gamebits.h"
#include "game/objects/object.h"
#include "dlls/engine/15_projgfx.h"
#include "sys/main.h"
#include "sys/objects.h"
#include "sys/rand.h"
#include "dll.h"

// offset: 0x0 | ctor
void dll_209_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_209_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_209_projgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s32 arg5, void* data) {
    u8 pad[0x24];
    f32 temp;
    ProjgfxStruct sp50;
    u8 pad2[0x18];
    Object* player;

    player = objGetPlayer();
    if (mainGetBits(BIT_Player_Immune_to_Rainbow_Scarabs) != 0) {
        sp50.unk48 = flags;
    } else {
        sp50.unk48 = flags | 0x400000;
    }
    sp50.unk4C = 0;
    mathRnd(-0x7FFF, 0x7FFF);
    sp50.unk7C.x = 80.0f;
    sp50.unk7C.y = mathRnd(-25, 25);
    sp50.unk7C.z = 0.0f;
    mathRotateRPY((SRT* ) &transform, &sp50.unk7C.x);
    sp50.unk8C = sp50.unk7C.x;
    sp50.unkA4 = sp50.unk7C.y;
    sp50.unkBC = sp50.unk7C.z;
    sp50.unk98 = player->srt.transl.x - obj->srt.transl.x;
    sp50.unkB0 = (player->srt.transl.y + 20.0f) - obj->srt.transl.y;
    sp50.unkC8 = player->srt.transl.z - obj->srt.transl.z;

    sp50.unk90 = ((sp50.unk98 - sp50.unk7C.x) * 0.33f) + sp50.unk7C.x;
    temp = mathRnd(-4, 4) + sp50.unkA4;
    sp50.unkA8 = ((sp50.unkB0 - sp50.unkA4) * 0.33f) + temp;
    sp50.unkC0 = ((sp50.unkC8 - sp50.unkBC) * 0.33f) + sp50.unkBC;

    sp50.unk88 = ((sp50.unk90 - sp50.unk8C) * -1.0f) + sp50.unk8C;
    temp = mathRnd(-4, 4) + sp50.unkA4;
    sp50.unkA0 = ((sp50.unkA8 - sp50.unkA4) * -1.0f) + temp;
    sp50.unkB8 = ((sp50.unkC0 - sp50.unkBC) * -1.0f) + sp50.unkBC;

    sp50.unk94 = ((sp50.unk98 - sp50.unk8C) * 0.66f) + sp50.unk8C;
    temp = mathRnd(-4, 4) + sp50.unkA4;
    sp50.unkAC = ((sp50.unkB0 - sp50.unkA4) * 0.66f) + temp;
    sp50.unkC4 = ((sp50.unkC8 - sp50.unkBC) * 0.66f) + sp50.unkBC;

    sp50.unk9C = ((sp50.unk94 - sp50.unk98) * -1.0f) + sp50.unk98;
    temp = mathRnd(-4, 4) + sp50.unkB0;
    sp50.unkB4 = ((sp50.unkAC - sp50.unkB0) * -1.0f) + temp;
    sp50.unkCC = ((sp50.unkC4 - sp50.unkC8) * -1.0f) + sp50.unkC8;

    sp50.unk66 = 2;
    sp50.unk63 = 1;
    sp50.unk68 = -1;
    sp50.unk6A = 6;
    sp50.unk1C = &sp50.unk88;
    sp50.unk6B = 1;
    sp50.unk50 = 1;
    sp50.unk64 = 0xFF;
    sp50.unk65 = 0xC;
    sp50.unk44 = 3;
    sp50.unk5E = 0x46C;
    sp50.unk5C = -3;
    sp50.unk0 = obj;
    sp50.unk62 = 0;
    sp50.unk4.transl.x = 0.0f;
    sp50.unk4.transl.y = 0.0f;
    sp50.unk4.transl.z = 0.0f;
    sp50.unk4.roll = 0;
    sp50.unk4.pitch = 0;
    sp50.unk4.yaw = 0;
    sp50.unk20.x = 0.0f;
    sp50.unk20.y = 0.0f;
    sp50.unk20.z = 0.0f;
    sp50.unk67 = 0;
    sp50.unk69 = 0;
    sp50.unk54 = 0;
    sp50.unk56 = 0;
    sp50.unk58 = 0;
    sp50.unk5A = 0;
    sp50.unk70 = 0xFF;
    sp50.unk71 = 0xFF;
    sp50.unk72 = 0xFF;
    sp50.unk74 = 0xFF;
    sp50.unk75 = 0xFF;
    sp50.unk76 = 0xE1;
    sp50.unk77 = 0xFF;
    sp50.unk6C = 0x2C;
    sp50.unk6D = 1;
    sp50.unk6E = 0;
    sp50.unk6F = 0;
    sp50.unk60 = 0x356;
    sp50.unk4.scale = 1.0f;
    sp50.unk38 = 1.0f;
    sp50.unk40 = 2.7f;
    gDLL_15_Projgfx->vtbl->Func1(&sp50, obj, 0U);
    return 0;
}
