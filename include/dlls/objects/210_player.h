#ifndef _DLLS_210_H
#define _DLLS_210_H

#include "PR/ultratypes.h"
#include "dlls/engine/18_objfsa.h"
#include "dlls/engine/27.h"
#include "dlls/engine/29_gplay.h"
#include "game/objects/object.h"
#include "dll_def.h"
#include "sys/curves.h"
#include "sys/objexpr.h"
#include "sys/rand.h"
#include "sys/main.h"

// size: 0x3C
typedef struct Player_Data3B4 {
    s16 unk0;
    s16 unk2;
    u32 unk4;
    s8 unk8;
    s8 unk9;
    s16 padA;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    s16 unk2C; //soundID?
    s16 unk2E;
    u8 unk30;
    BinFileEntry unk34;
} Player_Data3B4;

// size: 0x48
typedef struct Player_Data490 {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    Vec4f unk1C;
    Vec3f unk2C;
    Vec3f unk38;
    s16 unk44;
    u8 unk46;
    u8 unk47;
} Player_Data490;

// TODO: not necessarily in story order
// Which spirit the player is currently holding
enum PlayerSpirit {
    PLAYER_NO_SPIRIT = 0x0,
    PLAYER_SPIRIT_1 = 0x1, // Krystal (DF)
    PLAYER_SPIRIT_2 = 0x2, // Sabre (DB)
    PLAYER_SPIRIT_3 = 0x4, // Krystal (MMP, implied)
    PLAYER_SPIRIT_4 = 0x8, // Sabre (EC/WC)
    PLAYER_SPIRIT_6 = 0x20, // Krystal (CC, implied)
    PLAYER_SPIRIT_7 = 0x40, // Sabre (WG, implied)
    PLAYER_SPIRIT_8 = 0x80, // Krystal (GP, implied)
    PLAYER_SPIRIT_5 = 0x10, // Sabre (NW, implied)
    // Mask to check for any spirit flag
    PLAYER_SPIRIT_ANY = 0xFF
};

// It's possible this is the same as ObjectStruct74
// size: 0x58
typedef struct UnkArg4 {
    Vec3f unk0;
    Vec3f unkC;
    UNK_TYPE_32 pad18;
    Vec3f unk1C;
    Vec3f unk28;
    Object *unk34;
    Object *unk38;
    f32 unk3C;
    f32 unk40;
    u8 pad44;
    s8 unk45;
    s8 unk46;
    u8 pad47;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    s16 unk54;
} UnkArg4;

// size: 0x60
typedef struct UnkArg3 {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    s8 unk3;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    Vec4f unk28;
    Vec4f unk38;
    Vec3f unk48;
    Vec3f unk54;
} UnkArg3;

// size: 0x60
typedef struct Player_Data430 {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    s8 unk3;
    f32 unk4;
    f32 unk8;
    u8 padC[0x18 - 0xC];
    Vec3f unk18;
    Vec4f unk24;
    Vec4f unk34;
    Vec3f unk44;
    Vec3f unk50;
    s16 unk5C;
    s16 unk5E;
} Player_Data430;

// size: 0x30
typedef struct UnkArg2 {
    Vec4f unk0;
    Vec3f unk10;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    Object *unk28;
    s8 unk2C;
    s8 unk2D;
    s8 unk2E;
    u8 pad2F;
} UnkArg2;

enum PlayerAirState {
    PLAYER_AIR_STATE_Grounded = 0,
    PLAYER_AIR_STATE_Jumping = 1,
    PLAYER_AIR_STATE_Falling = 2,
    // does not count rolling landings from freefall
    PLAYER_AIR_STATE_Landing = 3
};

struct Player_Data;

typedef void (*Player3BCCallback)(Object* self, struct Player_Data* objdata, f32 updateRate);

typedef struct Player_Data {
/*000*/ ObjFSA_Data fsa;
/*34C*/ PlayerStats* stats; //health, Dusters, etc!
/*350*/ s32 flags;
/*354*/ HeadAnimation unk354;
/*378*/ HeadAnimation unk378;
/*39C*/ Vec3f unk39C;
/*3A8*/ u8 pad3A8[0x3B4 - 0x3A8];
/*3B4*/ Player_Data3B4* unk3B4;
/*3B8*/ u16* unk3B8; // sound IDs
/*3BC*/ Player3BCCallback unk3BC;
/*3C0*/ s16* modAnims; //current modanim index array?
/*3C4*/ f32* unk3C4; //array of floats - seem to be speed thresholds for different walking animations?
/*3C8*/ f32 unk3C8;
/*3CC*/ UnkArg3 unk3CC;
/*42C*/ s16 unk42C;
/*42E*/ u16 unk42E;
/*430*/ Player_Data430 unk430;
/*490*/ Player_Data490 unk490;
/*4D8*/ Vec4f unk4D8;
/*4E8*/ CurvesStruct unk4E8;
/*584*/ f32 unk584;
/*588*/ u8 pad588[0x5D4 - 0x588];
/*5D4*/ f32 unk5D4;
/*5D8*/ u8 pad5D8[0x624 - 0x5D8];
/*624*/ f32 unk624;
/*628*/ u8 pad628[0x674 - 0x628];
/*674*/ f32 unk674;
/*678*/ f32 unk678;
/*67C*/ u8 unk67C;
/*67D*/ s8 pad67D;
/*67E*/ s8 pad67E;
/*67F*/ s8 pad67F;
/*680*/ UnkArg2 unk680;
/*6B0*/ UnkArg4 unk6B0;
/*708*/ Object* unk708; //collected Object
/*70C*/ s16 unk70C;
/*70E*/ u16 pad70E;
/*710*/ f32 unk710;
/*70E*/ s8 unk714[0x728 - 0x714];
/*728*/ f32 unk728;
/*72C*/ Vec3f unk72C; // This might be the end of an SRT? unk728 would be the scale
/*738*/ Vec3f unk738;
/*744*/ Vec3f unk744;
/*750*/ u8 unk750;
/*751*/ u8 pad751;
/*752*/ u8 pad752;
/*753*/ u8 pad753;
/*754*/ s32 unk754;
/*758*/ s32 unk758;
/*75C*/ f32 unk75C;
/*760*/ f32 unk760;
/*764*/ u16 unk764;
/*766*/ u16 unk766;
/*768*/ u16 unk768;
/*76A*/ u16 pad76A;
/*76C*/ s16* unk76C; // mod anim indexes
/*770*/ u8 unk770;
/*771*/ s8 unk771[0x774 - 0x771];
/*774*/ Vec3f unk774;
/*780*/ u8 pad780[0x7EC - 0x780];
/*7EC*/ Vec3f unk7EC;
/*7F8*/ s32 pad7F8;
/*7FC*/ f32 unk7FC;
/*800*/ f32 unk800;
/*804*/ f32 unk804;
/*808*/ f32 windliftVelocity;
/*80C*/ s32 aimX;
/*810*/ s32 aimY;
/*814*/ s32 aimZ;
/*818*/ f32 unk818;
/*81C*/ f32 unk81C;
/*820*/ Object* unk820;
/*824*/ f32 unk824;
/*828*/ f32 unk828;
/*82C*/ f32 unk82C;
/*830*/ f32 unk830;
/*834*/ f32 unk834;
/*838*/ f32 unk838;
/*83C*/ f32 unk83C;
/*840*/ f32 unk840;
/*844*/ f32 unk844;
/*844*/ u32 unk848;
/*84C*/ f32 unk84C;
/*850*/ Object* unk850;
/*854*/ s32 unk854;
/*858*/ Object* vehicle; // the object's DLL is DLL_IVehicle (or one of it's implementations)
/*85C*/ Object* foodbag; // the object's DLL is DLL_IFoodbag (or one of it's implementations)
/*860*/ Object* sidekickFoodbag;
/*864*/ Object* fishingnet;
/*868*/ Object* heldObj; //held object (baskets etc.)
/*86C*/ f32 unk86C;
/*870*/ u8 unk870;
/*871*/ u8 unk871;
/*872*/ u16 unk872;
/*874*/ s16 unk874; //player yaw?
/*876*/ u16 pad876;
/*878*/ s16 unk878;
/*87A*/ s16 unk87A;
/*87C*/ s16 currSpell; //last used spell's gamebit
/*87E*/ s16 unk87E;
/*880*/ s16 unk880;
/*882*/ u16 pad882;
/*884*/ s16 unk884;
/*886*/ s16 unk886;
/*888*/ s16 unk888;
/*88A*/ u16 unk88A;
/*88C*/ u16 pad88C;
/*88E*/ u16 unk88E;
/*890*/ u16* unk890; // sounds IDs
/*894*/ u16* unk894; // sounds IDs
/*898*/ u16* unk898; // sounds IDs
/*89C*/ u16* unk89C; // sounds IDs
/*8A0*/ u8 unk8A0;
/*8A1*/ u8 unk8A1;
/*8A2*/ u8 lateralAttackSelector; // 0 or 1 to select left -> right attack swing or right -> left
/*8A3*/ u8 pad8A3;
/*8A4*/ u8 unk8A4;
/*8A5*/ u8 unk8A5;
/*8A6*/ u8 unk8A6;
/*8A7*/ s8 unk8A7;
/*8A8*/ u8 unk8A8;
/*8A9*/ u8 unk8A9;
/*8AA*/ u8 unk8AA;
/*8AB*/ u8 unk8AB;
/*8AC*/ u8 pad8AC;
/*8AD*/ u8 unk8AD; //effects count (number of values in unk8AE)
/*8AE*/ s8 unk8AE[4]; //effects (applied through EffectBoxes for example)
/*8B2*/ u8 unk8B2[0x8B4 - 0x8B2];
/*8B4*/ u8 unk8B4; //0 when Krystal, 1 when Sabre
/*8B5*/ s8 unk8B5;
/*8B6*/ u8 unk8B6;
/*8B7*/ u8 unk8B7;
/*8B8*/ s8 airState; // PlayerAirState
/*8B9*/ s8 unk8B9;
/*8BA*/ u8 spirits; //Krazoa Spirit bitfield
/*8BB*/ u8 unk8BB; // player has magic? (bitfield for magic spells obtained?)
/*8BC*/ u8 unk8BC; //Cam DLL ID
/*8BD*/ u8 unk8BD; //Cam flags
/*8BE*/ u8 unk8BE;
/*8BF*/ s8 unk8BF;
/*8C0*/ s8 unk8C0;
} Player_Data;

typedef enum {
    Player_MODANIM_0_Idle = 0,

    Player_MODANIM_C1 = 0xC1,

    Player_MODANIM_C3 = 0xC3,

    Player_MODANIM_C5 = 0xC5,

    Player_MODANIM_426_Hop = 0x426, //For a rarely-used HITS variety (e.g. around WC's Transporter pad)

    Player_MODANIM_447_Carrying_Idle = 0x447,

    Player_MODANIM_450 = 0x450
} Player_Modanims;

enum Player_States {
    PLAYER_STATE_Standing = 1,
    PLAYER_STATE_Idle_Fidget = 2,
    PLAYER_STATE_Turning_On_Spot = 3,
    PLAYER_STATE_Walking = 4,
    PLAYER_STATE_Picking_Up = 5,
    PLAYER_STATE_Placing_Down = 6,
    PLAYER_STATE_Throw = 7, //crashes when no object is held
    PLAYER_STATE_8 = 8,
    PLAYER_STATE_9 = 9,
    PLAYER_STATE_Hop = 10, //used very rarely via HITS lines
    PLAYER_STATE_Jump = 11,
    PLAYER_STATE_Fall_Reset = 12, //used with EffectBoxes
    PLAYER_STATE_Falling = 13, //includes landing phase
    PLAYER_STATE_14 = 14,
    PLAYER_STATE_15 = 15,
    PLAYER_STATE_Ledge_Grab_From_Jump = 16,
    PLAYER_STATE_Ledge_Grab_Start = 17,
    PLAYER_STATE_Ledge_Climb_Over = 18,
    PLAYER_STATE_Ledge_Grab_Holding = 19,
    PLAYER_STATE_Ledge_Grab_Let_Go = 20,
    PLAYER_STATE_21 = 21,
    PLAYER_STATE_22 = 22,
    PLAYER_STATE_Ladder_Get_On = 23, //from bottom or top
    PLAYER_STATE_Ladder_Climbing = 24, //includes idle
    PLAYER_STATE_Ladder_Slide_Down = 25,
    PLAYER_STATE_26 = 26,
    PLAYER_STATE_Wall_Clambering_Start = 27,
    PLAYER_STATE_Wall_Clambering = 28, //e.g. on vines/rock-faces
    PLAYER_STATE_Wall_Clambering_Climb_Over = 29, //reaching top of vine/rock climb
    PLAYER_STATE_Wall_Clambering_Drop_Down = 30,
    PLAYER_STATE_31 = 31, //splash?
    PLAYER_STATE_Swim_Treading_In_Place = 32,
    PLAYER_STATE_Swim_Forward = 33,
    PLAYER_STATE_Vehicle_Getting_On = 34, //includes jetbikes and logs
    PLAYER_STATE_35 = 35,
    PLAYER_STATE_Vehicle_Riding = 36, //includes jetbikes and SnowHorns
    PLAYER_STATE_Log_Riding = 37,
    PLAYER_STATE_Vehicle_Getting_Off = 38, //includes jetbikes and logs
    PLAYER_STATE_Crawl = 39, //includes intro/outro
    PLAYER_STATE_Push_Block_Away = 40, //used by WM Sun/Moon puzzle blocks
    PLAYER_STATE_Block_Pushing = 41,
    PLAYER_STATE_42 = 42, //crash?
    PLAYER_STATE_Collecting = 43, //crashes if there's no object (e.g. Blue Mushrooms)
    PLAYER_STATE_Rope_Climb_Start = 44,
    PLAYER_STATE_Rope_Climb = 45,
    PLAYER_STATE_Rope_Climb_End = 46,
    PLAYER_STATE_47 = 47,
    PLAYER_STATE_Hurt_Tumbling = 48,
    PLAYER_STATE_Hurt_Stunned = 49, //when hurt by Red Mushrooms' spores or pollen cannons
    PLAYER_STATE_Hurt_Flattened = 50, //when squashed by DIM snowballs
    PLAYER_STATE_51 = 51,
    PLAYER_STATE_Dead = 52,
    PLAYER_STATE_Targetting_Idle = 53,
    PLAYER_STATE_Targetting_Moving = 54,
    PLAYER_STATE_Attacking = 55, //with sword, in case it matters (includes Sabre's forward targetting dodge attack)
    PLAYER_STATE_56 = 56,
    PLAYER_STATE_57 = 57,
    PLAYER_STATE_Aiming_Spell = 58,
    PLAYER_STATE_59 = 59,
    PLAYER_STATE_60 = 60,
    PLAYER_STATE_61 = 61,
    PLAYER_STATE_Targetting_Dodge_Neutral = 62,
    PLAYER_STATE_Targetting_Dodge_Left = 63,
    PLAYER_STATE_Targetting_Dodge_Right = 64,
    PLAYER_STATE_65 = 65,
    PLAYER_STATE_Targetting_Dodge_Backflip = 66,
    PLAYER_STATE_67 = 67,
    PLAYER_STATE_68 = 68,
    PLAYER_STATE_69 = 69,
    PLAYER_STATE_70 = 70, //floating?
    PLAYER_STATE_71 = 71,
    PLAYER_STATE_72 = 72,
    PLAYER_STATE_Floating = 73, //when riding CRF's wind lifts
    PLAYER_STATE_74 = 74,
    PLAYER_STATE_75 = 75,
    PLAYER_STATE_76 = 76,
    PLAYER_STATE_Hurt_Knocked_Down = 77, //when knocked to floor by WM lasers, etc.
    PLAYER_STATE_78 = 78, //dying while knocked down?
    PLAYER_STATE_Hurt_Stagger = 79,
    PLAYER_STATE_Hurt_Stagger_2 = 80 //Diamond Bay tendril enemies cause this state
}; 

// AKA. krystal
DLL_INTERFACE(DLL_210_Player) {
    /*:*/ DLL_INTERFACE_BASE(DLL_IObject);
    /*7*/ Object *(*GetVehicle)(Object* player);
    /*8*/ s32 (*Func8)(Object* player, Object** arg1);
    /*9*/ void (*Func9)(Object* player, Object *arg1);
    /*10*/ s32 (*GetHeldObj)(Object* player, Object** heldObj);
    /*11*/ s32 (*SetHeldObj)(Object* player, Object* obj);
    /*12*/ void (*SetMagic)(Object* player, s32 amount);
    /*13*/ void (*SetMagicMax)(Object* player, s32 magicMax);
    /*14*/ void (*AddMagic)(Object* player, s32 amount);
    /*15*/ void (*IncreaseMagicMax)(Object* player, s32 amount);
    /*16*/ s16 (*GetMagic)(Object* player);
    /*17*/ s16 (*GetMagicMax)(Object* player);
    /*18*/ void (*SetScarabs)(Object* player, s32 scarabs);
    /*19*/ void (*AddScarabs)(Object *player, s32 amount);
    /*20*/ u16 (*GetScarabs)(Object* player);
    /*21*/ s8 (*GetScarabsLargestRecentlyCollected)(Object* player); //Returns the largest Scarab size recently collected, and resets the recent Scarab record to 0. (Used to cause the Scarab UI to spin upon collection, etc.)
    /*22*/ void (*SetHealth)(Object* player, s32 health);
    /*23*/ void (*SetHealthMax)(Object* player, s32 healthMax);
    /*24*/ void (*AddHealth)(Object* player, s32 amount);
    /*25*/ void (*IncreaseHealthMax)(Object* player, s32 amount);
    /*26*/ s8 (*GetHealth)(Object* player);
    /*27*/ s8 (*GetHealthMax)(Object* player);
    /*28*/ void (*Func28)(Object* player, s32 arg1);
    /*29*/ void (*Func29)(Object* player, s32 arg1);
    /*30*/ s32 (*Func30)(Object* player);
    /*31*/ void (*Func31)(Object* player, s32 arg1);
    /*32*/ u8 (*Func32)(Object* player);
    /*33*/ void (*Func33)(Object* player, s32 arg1);
    /*34*/ s32 (*Func34)(Object* player);
    /*35*/ s32 (*Func35)(s32 player);
    /*36*/ u8 (*Func36)(Object* player, f32* arg1);
    /*37*/ void (*Func37)(Object* player, s32 arg1);
    /*38*/ s32 (*GetSpiritBits)(Object* player, s32 mask); //Get Krazoa Spirit bit value (see PlayerSpirit enum)
    /*39*/ void (*SetSpiritBits)(Object* player, s32 mask, s32 value); //Set Krazoa Spirit bit value (see PlayerSpirit enum)
    /*40*/ s32 (*Func40)(Object* player, u32 arg1);
    /*41*/ void (*Func41)(Object* player, UNK_TYPE_32 arg1, UNK_TYPE_32 arg2);
    /*42*/ u8 (*GetAirState)(Object* player);
    /*43*/ int (*IsSwimming)(Object* player);
    /*44*/ s32 (*Func44)(Object* player); //is player currently blinking
    /*45*/ Object* (*Func45)(Object* player); //get player's DFropenode Object?
    /*46*/ u8 (*Func46)(Object* player);
    /*47*/ u8 (*Func47)(Object* player, Object *arg1, u8* arg2);
    /*48*/ s16 (*Func48)(Object* player); //returns objectID of player's held object (returns 0 if none held, or when player's objData->flags 0x10000 is set)
    /*49*/ s16 (*Func49)(Object* player);
    /*50*/ s32 (*GetCurrentSpell)(Object* player); //get used spell gamebitID
    /*51*/ void (*Func51)(Object* player, s32 arg1); //unequip spells
    /*52*/ void* (*Func52)(Object* player);
    /*53*/ Object* (*GetTarget)(Object* player);
    /*54*/ HeadAnimation* (*Func54)(Object* player);
    /*55*/ void (*Func55)(Object* player, f32 arg1, void** arg2, s8* arg3, Vec3f** arg4);
    /*56*/ f32 (*Func56)(Object* player);
    /*57*/ DLL27_Data* (*Func57)(Object* player);
    /*58*/ void (*SetWindLiftVelocity)(Object* player, f32 velocity);
    /*59*/ void (*Func59)(Object* player, u8 arg1, f32 arg2, f32 arg3, Object *arg4);
    /*60*/ s32 (*Func60)(Object* player);
    /*61*/ void (*Func61)(Object* player, s32 arg1);
    /*62*/ void (*Func62)(Object* player, s16* arg1, s16* arg2);
    /*63*/ s32 (*Func63)(Object* player);
    /*64*/ void (*Func64)(Object* player, Object *arg1, s32 arg2);
    /*65*/ void (*Func65)(Object* player, f32 arg1, f32 arg2, f32 arg3);
    // Returns an object pointer if arg1 is 15 or 16
    /*66*/ void* (*Func66)(Object* player, s32 arg1);
    /*67*/ void (*Func67)(Object* player, s32 arg1, f32 arg2);
    /*68*/ void (*Func68)(Object* player);
    /*69*/ void (*Func69)(Object* player, s32 arg1);
    /*70*/ s8 (*Func70)(Object* player);
    // arg2 might be an s16 *
    /*71*/ void (*Func71)(Object* player, Vec3f* arg1, SRT* arg2, UNK_TYPE_32 arg3);
    /*72*/ void (*Func72)(Object* player, s16 arg1);
    /*73*/ void (*Func73)(Object* player, f32 arg1, f32 arg2);
    /*74*/ s16 (*Func74)(Object* player);
    /*75*/ s32 (*Func75)(Object* player, s32 arg1);
    /*76*/ void (*Func76)(Object* player);
    /*77*/ s32 (*Func77)(Object* player, s32* arg1, s32* arg2);
    /*78*/ Object* (*GetFishingNet)(Object* player);
    /*79*/ f32 (*Func79)(Object* player);
};

#define dll_player(obj) (((DLL_210_Player*)obj->dll)->vtbl)

#endif //_DLLS_210_H
