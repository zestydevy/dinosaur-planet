#ifndef _DLL_15_H
#define _DLL_15_H

#include "PR/gbi.h"
#include "dll_def.h"
#include "types.h"
#include "game/objects/object.h"
#include "sys/lfx.h"

typedef struct {
    Object* unk0;
    SRT unk4;
    f32* unk1C;
    Vec3f unk20;
    u8 pad2C[0x38 - 0x2C];
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s16 unk54;
    s16 unk56;
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    s16 unk5E;
    u16 unk60;
    u8 unk62;
    u8 unk63;
    u8 unk64;
    u8 unk65;
    u8 unk66;
    u8 unk67;
    s8 unk68; // unused in projgfx_Func1
    s8 unk69; // unused in projgfx_Func1
    u8 unk6A;
    u8 unk6B;
    u8 unk6C;
    u8 unk6D;
    u8 unk6E;
    u8 unk6F;
    u8 unk70;
    u8 unk71;
    u8 unk72;
    u8 unk73;
    u8 unk74;
    u8 unk75;
    u8 unk76;
    u8 unk77;
    u8 unk78;
    Vec3f unk7C;
    f32 unk88;
    f32 unk8C;
    f32 unk90;
    f32 unk94;
    f32 unk98;
    f32 unk9C;
    f32 unkA0;
    f32 unkA4;
    f32 unkA8;
    f32 unkAC;
    f32 unkB0;
    f32 unkB4;
    f32 unkB8;
    f32 unkBC;
    f32 unkC0;
    f32 unkC4;
    f32 unkC8;
    f32 unkCC;
    f32 unkD0;
    f32 unkD4;
    f32 unkD8;
    f32 unkDC;
    f32 unkE0;
    f32 unkE4;
    f32 unkE8;
    f32 unkEC;
    f32 unkF0;
    f32 unkF4;
    f32 unkF8;
    u8 padFC[0x160 - 0xFC];
} ProjgfxStruct;

DLL_INTERFACE(DLL_15_projgfx) {
/*:*/ DLL_INTERFACE_BASE(DLL);
/*0*/ void (*Func0)(void);
/*1*/ s16 (*Func1)(ProjgfxStruct*, Object*, UNK_TYPE_32);
/*2*/ void (*Func2)(s32 updateRate, Object*);
/*3*/ void (*Func3)(void);
/*4*/ void (*Func4)(Object*);
/*5*/ void (*Func5)(Gfx **, Mtx **, Vtx **, s32);
/*6*/ s16 (*Func6)(s16 arg0, f32 arg1);
/*7*/ s32 (*Func7)(UNK_TYPE_32 arg0, Vec3f* arg1, Vec3f* arg2, UNK_TYPE_32 arg3);
};

#define dll_projgfx (gDLL_15_Projgfx->vtbl)

#endif // _DLL_15_H
