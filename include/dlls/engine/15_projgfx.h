#ifndef _DLL_15_H
#define _DLL_15_H

#include "PR/gbi.h"
#include "dll_def.h"
#include "types.h"
#include "game/objects/object.h"
#include "sys/lfx.h"

typedef struct {
    DLTri* unk0;
    u8 pad4[0xA8 - 0x4];
    Vtx_t* unkA8;
    Object* unkAC;
    Object* unkB0;
    u32 padB4;
    Texture* unkB8;
    LightAction* unkBC;
    u8 padC0[0xEC - 0xC0];
    s16 unkEC;
    s16 unkEE;
    s16 unkF0;
    u16 padF2;
    u32 padF4;
    Vec3f unkF8;
    u8 pad104[0x118 - 0x104];
    f32 unk118;
    s32 unk11C;
    u32 pad120;
    s32 unk124;
    s32 unk128;
    u8 pad12C[0x134 - 0x12C];
    s16 unk134;
    s16 unk136;
    s16 unk138;
    u8 pad13A[0x148 - 0x13A];
    s16 unk148; // maybe some sort of id?
    UNK_PTR* unk14C;
    u8 pad150[0x153 - 0x150];
    u8 unk153;
    s32 unk154;
    u8 pad158[0x15B - 0x158];
    u8 unk15B;
} ProjgfxStruct;

DLL_INTERFACE(DLL_15_projgfx) {
/*:*/ DLL_INTERFACE_BASE(DLL);
/*0*/ void (*Func0)(void);
/*1*/ UnknownDLLFunc Func1;
/*2*/ void (*Func2)(s32 updateRate, struct Object*);
/*3*/ UnknownDLLFunc Func3;
/*4*/ void (*Func4)(struct Object*);
/*5*/ void (*Func5)(Gfx **, Mtx **, Vtx **, s32);
/*6*/ s16 (*Func6)(s16 arg0, f32 arg1);
/*7*/ s32 (*Func7)(UNK_TYPE_32 arg0, Vec3f* arg1, Vec3f* arg2, UNK_TYPE_32 arg3);
};

#define dll_projgfx (gDLL_15_Projgfx->vtbl)

#endif // _DLL_15_H
