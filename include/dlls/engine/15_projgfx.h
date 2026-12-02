#ifndef _DLL_15_H
#define _DLL_15_H

#include "PR/gbi.h"
#include "dll_def.h"
#include "types.h"
#include "game/objects/object.h"
#include "sys/lfx.h"

typedef struct {
    DLTri* unk0;
    union {
        void* unk4_ptr;
        SRT unk4;
    };
    f32* unk1C;
    Vec3f unk20;
    u8 pad2C[0x3C - 0x2C];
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
    u8 pad62[0x65 - 0x62];
    u8 unk65;
    u8 unk66;
    u8 unk67;
    u16 pad68;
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
    u8 pad77;
    u8 unk78;
    u8 pad79[0xA8 - 0x79];
    Vtx_t* unkA8;
    Object* unkAC;
    Object* unkB0;
    Object* unkB4;
    Texture* unkB8;
    LightAction* unkBC;
    f32* unkC0;
    f32* unkC4;
    f32* unkC8;
    f32* unkCC;
    f32* unkD0;
    f32* unkD4;
    f32 unkD8;
    f32 unkDC;
    f32 unkE0;
    f32 unkE4;
    f32 unkE8;
    SRT unkEC;
    f32 unk104;
    f32 unk108;
    Vec3f unk10C;
    f32 unk118;
    s32 unk11C;
    s32 unk120;
    s32 unk124;
    s32 unk128;
    s16 unk12C;
    s16 unk12E;
    s16 unk130;
    s16 unk132;
    s16 unk134;
    s16 unk136;
    s16 unk138;
    s16 unk13A;
    s16 unk13C;
    s16 unk13E;
    s16 unk140;
    s16 unk142;
    s16 unk144;
    s16 unk146;
    s16 unk148; // maybe some sort of id?
    s16 unk14A;
    DLTri* unk14C;
    s8 unk150;
    s8 unk151;
    u8 unk152;
    u8 unk153;
    u8 unk154;
    u8 unk155;
    u8 unk156;
    u8 unk157;
    u8 unk158; // dll id / type
    u8 unk159;
    u8 unk15A;
    u8 unk15B;
    u8 unk15C;
} ProjgfxStruct;

DLL_INTERFACE(DLL_15_projgfx) {
/*:*/ DLL_INTERFACE_BASE(DLL);
/*0*/ void (*Func0)(void);
/*1*/ s16 (*Func1)(ProjgfxStruct*, struct Object*, UNK_TYPE_32);
/*2*/ void (*Func2)(s32 updateRate, struct Object*);
/*3*/ void (*Func3)(void);
/*4*/ void (*Func4)(struct Object*);
/*5*/ void (*Func5)(Gfx **, Mtx **, Vtx **, s32);
/*6*/ s16 (*Func6)(s16 arg0, f32 arg1);
/*7*/ s32 (*Func7)(UNK_TYPE_32 arg0, Vec3f* arg1, Vec3f* arg2, UNK_TYPE_32 arg3);
};

#define dll_projgfx (gDLL_15_Projgfx->vtbl)

#endif // _DLL_15_H
