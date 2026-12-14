#ifndef _DLL_17_H
#define _DLL_17_H

#include "dll_def.h"
#include "game/objects/object.h"

enum ParticleID {
    PARTICLE_2 = 0x2, //cannon blast
    PARTICLE_5 = 0x5,
    PARTICLE_9 = 0x9, //debris explosion
    PARTICLE_26 = 0x26,
    PARTICLE_3C = 0x3C,
    PARTICLE_42 = 0x42,
    PARTICLE_47 = 0x47,
    PARTICLE_56 = 0x56,
    PARTICLE_57 = 0x57,
    PARTICLE_58 = 0x58,
    PARTICLE_5A = 0x5A,
    PARTICLE_5B = 0x5B,
    PARTICLE_69 = 0x69, //nothing?
    PARTICLE_6B = 0x6B,
    PARTICLE_6D = 0x6D,
    PARTICLE_75 = 0x75, //Transporter - horizontal blue magic explosion
    PARTICLE_77 = 0x77,
    PARTICLE_78 = 0x78, //Transporter - large ripple
    PARTICLE_79 = 0x79, //Transporter - blue glow
    PARTICLE_7A = 0x7A, //Transporter - small sparkles (floating outward, then attracting inwards)
    PARTICLE_7B = 0x7B,
    PARTICLE_7E = 0x7E,
    PARTICLE_7F = 0x7F,
    PARTICLE_81 = 0x81,
    PARTICLE_82 = 0x82,
    PARTICLE_83 = 0x83,
    PARTICLE_84 = 0x84, // implemented by DLL 40
    PARTICLE_85 = 0x85, // implemented by DLL 40
    PARTICLE_86 = 0x86,
    /* --- DLL 40 START --- */
    PARTICLE_8A = 0x8A,
    PARTICLE_8C = 0x8C,
    PARTICLE_8D = 0x8D,
    PARTICLE_9B = 0x9B,
    PARTICLE_9D = 0x9D,
    PARTICLE_9F = 0x9F,
    PARTICLE_A0 = 0xA0,
    PARTICLE_A1 = 0xA1,
    PARTICLE_A3 = 0xA3,
    PARTICLE_A4 = 0xA4,
    PARTICLE_A6 = 0xA6,
    PARTICLE_A7 = 0xA7,
    PARTICLE_AA = 0XAA,
    PARTICLE_Explosion = 0xAB,
    PARTICLE_C7 = 0xC7,
    /* --- DLL 40 END --- */
    /* --- DLL 38 START --- */
    PARTICLE_C8 = 0xC8,
    PARTICLE_C9 = 0xC9,
    PARTICLE_CA = 0xCA,
    PARTICLE_CB = 0xCB,
    PARTICLE_12B = 0x12B,
    /* --- DLL 38 END --- */
    /* --- DLL 44 START --- */
    PARTICLE_12C = 0x12C,
    PARTICLE_12E = 0x12E,
    PARTICLE_12F = 0x12F,
    PARTICLE_130 = 0x130,
    PARTICLE_131 = 0x131,
    PARTICLE_136 = 0x136,
    PARTICLE_18F = 0x18F,
    /* --- DLL 44 END --- */
    /* --- DLL 37 START --- */
    PARTICLE_190 = 0x190,
    PARTICLE_19E = 0x19E,
    PARTICLE_19F = 0x19F,
    PARTICLE_1A0 = 0x1A0,
    PARTICLE_1A3 = 0x1A3,
    PARTICLE_1A5 = 0x1A5,
    PARTICLE_1A9 = 0x1A9,
    PARTICLE_1AA = 0x1AA,
    PARTICLE_1AB = 0x1AB,
    PARTICLE_1AC = 0x1AC,
    PARTICLE_1AD = 0x1AD,
    PARTICLE_1AE = 0x1AE,
    PARTICLE_1AF = 0x1AF,
    PARTICLE_1B0 = 0x1B0,
    PARTICLE_1B1 = 0x1B1,
    PARTICLE_1B2 = 0x1B2,
    PARTICLE_1BB = 0x1BB,
    PARTICLE_1BC = 0x1BC,
    PARTICLE_1BD = 0x1BD,
    PARTICLE_1F3 = 0x1F3,
    /* --- DLL 37 END --- */
    /* --- DLL 36 START --- */
    PARTICLE_1F4 = 0x1F4,
    PARTICLE_1F7 = 0x1F7,
    PARTICLE_1F9 = 0x1F9,
    PARTICLE_201 = 0x201,
    PARTICLE_202 = 0x202,
    PARTICLE_203 = 0x203, //fire
    PARTICLE_204 = 0x204, //floating ember
    PARTICLE_205 = 0x205, //smoke rising
    PARTICLE_206 = 0x206, //snow evaporating
    PARTICLE_257 = 0x257,
    /* --- DLL 36 END --- */
    /* --- DLL 35 START --- */
    PARTICLE_258 = 0x258,
    PARTICLE_279 = 0x279, //glowing pink magic flares (DBSH_Symbol)
    PARTICLE_27A = 0x27A, //glowing pink magic flares (DBSH_Symbol)
    PARTICLE_286 = 0x286,
    PARTICLE_289 = 0x289,
    PARTICLE_28A = 0x28A,
    PARTICLE_28B = 0x28B,
    PARTICLE_2BB = 0x2BB,
    /* --- DLL 35 END --- */
    PARTICLE_320 = 0x320, // big expanding cloud of mist         (WaterWallSpray)
    PARTICLE_321 = 0x321, // spray droplet, affected by gravity  (WaterWallSpray)
    PARTICLE_322 = 0x322, // small expanding cloud of mist       (WaterWallSpray)
    PARTICLE_323 = 0x323, // used by objhits.c
    PARTICLE_324 = 0x324, // used by objhits.c
    PARTICLE_325 = 0x325, // used by objhits.c
    PARTICLE_328 = 0x328,
    /* --- DLL 43 START --- */
    PARTICLE_32A = 0x32A,
    PARTICLE_32B = 0x32B,
    PARTICLE_32C = 0x32C,
    PARTICLE_32D = 0x32D,
    PARTICLE_32E = 0x32E,
    PARTICLE_32F = 0x32F,
    PARTICLE_330 = 0x330,
    PARTICLE_331 = 0x331,
    PARTICLE_333 = 0x333,
    PARTICLE_334 = 0x334,
    PARTICLE_Green_Slime_Drop = 0x335,
    PARTICLE_336 = 0x336,
    PARTICLE_340 = 0x340,
    PARTICLE_342 = 0x342,
    PARTICLE_343 = 0x343,
    PARTICLE_344 = 0x344,
    PARTICLE_345 = 0x345,
    PARTICLE_34C = 0x34C,
    PARTICLE_34D = 0x34D,
    PARTICLE_34E = 0x34E,
    PARTICLE_350 = 0x350,
    /* --- DLL 43 END --- */
    PARTICLE_351 = 0x351,  //small cloud of mist, jetting forward (WaterWallSpray)
    /* --- DLL 41 START --- */
    PARTICLE_352 = 0x352,
    PARTICLE_353 = 0x353,
    PARTICLE_354 = 0x354,
    PARTICLE_355 = 0x355,
    PARTICLE_356 = 0x356,
    PARTICLE_357 = 0x357,
    PARTICLE_35B = 0x35B,
    PARTICLE_35C = 0x35C,
    PARTICLE_35E = 0x35E,
    PARTICLE_383 = 0x383,
    /* --- DLL 41 END --- */
    /* --- DLL 34 START --- */
    PARTICLE_384 = 0x384,
    PARTICLE_397 = 0x397,
    PARTICLE_399 = 0x399,
    PARTICLE_3A3 = 0x3A3,
    PARTICLE_3A4 = 0x3A4,
    PARTICLE_3A5 = 0x3A5,
    PARTICLE_3A6 = 0x3A6,
    PARTICLE_3B4 = 0x3B4,
    /* --- DLL 34 END --- */
    PARTICLE_3B5 = 0x3B5,
    /* --- DLL 42 START --- */
    PARTICLE_3B6 = 0x3B6,
    PARTICLE_3B9 = 0x3B9,
    PARTICLE_3BE = 0x3BE,
    PARTICLE_3C4 = 0x3C4,
    PARTICLE_3C5 = 0x3C5,
    PARTICLE_3CA = 0x3CA,
    PARTICLE_3DD = 0x3DD,
    PARTICLE_3DE = 0x3DE,
    /* --- DLL 42 END --- */
    PARTICLE_Gasvent_Gas = 0x3DF,
    /* --- DLL 48 START --- */
    PARTICLE_3E8 = 0x3E8,
    PARTICLE_3E9 = 0x3E9,
    PARTICLE_3EA = 0x3EA,
    PARTICLE_3EB = 0x3EB,
    PARTICLE_3EC = 0x3EC,
    PARTICLE_3ED = 0x3ED,
    PARTICLE_3F1 = 0x3F1,
    PARTICLE_3F3 = 0x3F3,
    PARTICLE_419 = 0x419,
    /* --- DLL 48 END --- */
    /* --- DLL 39 START --- */
    PARTICLE_41A = 0x41A,
    PARTICLE_423 = 0x423,
    PARTICLE_425 = 0x425, //smoke
    PARTICLE_426 = 0x426, //embers
    PARTICLE_427 = 0x427,
    PARTICLE_42B = 0x42B, //dockpoint beacons, DF torches
    PARTICLE_44B = 0x44B,
    /* --- DLL 39 END --- */
    /* --- DLL 46 START --- */
    PARTICLE_44C = 0x44C,
    PARTICLE_47D = 0x47D,
    /* --- DLL 46 END --- */
    /* --- DLL 45 START --- */
    PARTICLE_47E = 0x47E,
    PARTICLE_483 = 0x483,
    PARTICLE_484 = 0x484,
    PARTICLE_486 = 0x486,
    PARTICLE_487 = 0x487,
    PARTICLE_488 = 0x488,
    PARTICLE_48C = 0x48C,
    PARTICLE_4AF = 0x4AF,
    /* --- DLL 45 END --- */
    /* --- DLL 47 START --- */
    PARTICLE_4B0 = 0x4B0,
    PARTICLE_4B2 = 0x4B2,
    PARTICLE_4B3 = 0x4B3,
    PARTICLE_4B5 = 0x4B5,
    PARTICLE_4BA = 0x4BA,
    PARTICLE_4BB = 0x4BB,
    PARTICLE_4BC = 0x4BC,
    PARTICLE_4C6 = 0x4C6,
    PARTICLE_4C7 = 0x4C7,
    PARTICLE_4C8 = 0x4C8,
    PARTICLE_4E1 = 0x4E1,
    /* --- DLL 47 END --- */
    PARTICLE_514 = 0x514,
    PARTICLE_515 = 0x515,
    PARTICLE_516 = 0x516,
    PARTICLE_517 = 0x517,
    PARTICLE_518 = 0x518,
    PARTICLE_51A = 0x51A,
    PARTICLE_51D = 0x51D,
    PARTICLE_51E = 0x51E,
    PARTICLE_51F = 0x51F,
    PARTICLE_521 = 0x521,
    PARTICLE_525 = 0x525,
    PARTICLE_526 = 0x526,
    PARTICLE_529 = 0x529,
    PARTICLE_52A = 0x52A,
    PARTICLE_532 = 0x532,
    PARTICLE_533 = 0x533,
    PARTICLE_535 = 0x535,
    PARTICLE_53C = 0x53C,
    PARTICLE_53D = 0x53D,
    PARTICLE_545 = 0x545,
    PARTICLE_546 = 0x546,
    PARTICLE_547 = 0x547,
    PARTICLE_549 = 0x549,
    PARTICLE_54A = 0x54A,
    PARTICLE_54B = 0x54B,
    PARTICLE_54C = 0x54C,
    PARTICLE_54D = 0x54D,
    PARTICLE_54E = 0x54E,
    PARTICLE_54F = 0x54F,
    PARTICLE_550 = 0x550,
    PARTICLE_551 = 0x551,
    PARTICLE_552 = 0x552,
    PARTICLE_553 = 0x553,
    PARTICLE_554 = 0x554,
    PARTICLE_555 = 0x555,
    PARTICLE_556 = 0x556,
    PARTICLE_55E = 0x55E,
    /* --- DLL 34 START --- */
    PARTICLE_5DD = 0x5DD,
    PARTICLE_5ED = 0x5ED,
    PARTICLE_640 = 0x640,
    PARTICLE_672 = 0x672,
    PARTICLE_673 = 0x673,
    PARTICLE_674 = 0x674,
    PARTICLE_675 = 0x675,
    PARTICLE_676 = 0x676,
    /* --- DLL 34 END --- */
    PARTICLE_680 = 0x680,
    PARTICLE_683 = 0x683,
    PARTICLE_684 = 0x684,
    /* --- DLL 49 START --- */
    PARTICLE_6D7 = 0x6D7,
    PARTICLE_6DB = 0x6DB,
    PARTICLE_6DC = 0x6DC,
    PARTICLE_707 = 0x707,
    /* --- DLL 49 END --- */
    /* --- DLL 51 START --- */
    PARTICLE_708 = 0x708,
    PARTICLE_70D = 0x70D,
    PARTICLE_70E = 0x70E,
    PARTICLE_70F = 0x70F,
    PARTICLE_710 = 0x710,
    PARTICLE_711 = 0x711,
    PARTICLE_713 = 0x713,
    PARTICLE_717 = 0x717,
    PARTICLE_718 = 0x718,
    PARTICLE_724 = 0x724,
    PARTICLE_739 = 0x739,
    /* --- DLL 51 END --- */
    /* --- DLL 50 START --- */
    PARTICLE_73A = 0x73A,
    PARTICLE_73B = 0x73B,
    PARTICLE_73D = 0x73D,
    PARTICLE_73E = 0x73E,
    PARTICLE_73F = 0x73F,
    PARTICLE_740 = 0x740,
    PARTICLE_741 = 0x741,
    PARTICLE_76B = 0x76B,
    /* --- DLL 50 END --- */
    /* --- DLL 52 START --- */
    PARTICLE_76C = 0x76C,
    PARTICLE_79D = 0x79D
    /* --- DLL 52 END --- */
};

enum PartfxFlags {
    PARTFXFLAG_NONE = 0x0,
    PARTFXFLAG_1 = 0x1,
    PARTFXFLAG_2 = 0x2,
    PARTFXFLAG_4 = 0x4,
    PARTFXFLAG_10 = 0x10,
    PARTFXFLAG_800 = 0x800,
    PARTFXFLAG_10000 = 0x10000,
    PARTFXFLAG_200000 = 0x200000, //Use fxTransform SRT (arg2 of spawn func) as the particle origin, instead of the caller Object's own SRT
    PARTFXFLAG_2000000 = 0x2000000,
    PARTFXFLAG_4000000 = 0x4000000
};

// Interface for DLLs 34-52, which implement many of the particle routines that DLL 17 does not handle.
DLL_INTERFACE(DLL_IPartfx) {
/*:*/ DLL_INTERFACE_BASE(DLL);
/*0*/ void (*func0)(void);
/*1*/ s32 (*spawn)(Object *obj, s32 id, SRT *transform, s32 flags, s8 arg4, void *data);
/*2*/ void (*func2)(s32 arg0);
};

DLL_INTERFACE(DLL_17) {
/*:*/ DLL_INTERFACE_BASE(DLL);
/*0*/ void (*func0)(void);
      // Spawn one instance of a particle.
      // The last argument varies in datatype depending on the type of particle being spawned.
/*1*/ s32 (*spawn)(Object *obj, s32 id, SRT *transform, u32 flags, s8 arg4, void *data);
/*2*/ s32 (*func2)(s32 arg0);
};

#define dll_partfx (gDLL_17_partfx->vtbl)

#endif // _DLL_17_H
