#ifndef _DLL_18_H
#define _DLL_18_H

#include "dll_def.h"
#include "dlls/engine/27.h"
#include "game/objects/object.h"

typedef enum {
    OBJFSA_Disable_Upright = 0x4000,
    OBJFSA_AI_Enabled = 0x8000,
    OBJFSA_10000 = 0x10000, // Affect velocityY when updating velocity
    OBJFSA_20000 = 0x20000,
    OBJFSA_40000 = 0x40000, // Grounded?
    OBJFSA_80000 = 0x80000,
    OBJFSA_100000 = 0x100000,
    OBJFSA_No_Gravity = 0x200000,
    OBJFSA_Disable_Collider = 0x400000,
    OBJFSA_800000 = 0x800000,
    OBJFSA_Disable_Physics = 0x1000000,
    OBJFSA_2000000 = 0x2000000 // No velocity update?
} ObjFSAFlags;

struct ObjFSA_Data;

/**
 * Callback to run for a given objfsa state.
 * Returns:
 * - zero: Keep current state.
 * - positive number: Switch to new state synchronously (state = return_value - 1)
 * - negative number: Switch to new state asynchronously (state = -return_value)
 *
 * Synchronous transitions will run immediately after this callback, within the same tick.
 * Asynchronous transitions will run on the next tick.
 */
typedef s32 (*ObjFSA_StateCallback)(Object* obj, struct ObjFSA_Data* fsa, f32 updateRate);
typedef void (*ObjFSA_ExitCallback)(Object* obj, struct ObjFSA_Data* fsa);

#define FSA_NEXT(state) (state + 1)
#define FSA_NEXT_ASYNC(state) (-state)

/**
 * objfsa ("object finite-state automata") implements finite-state machines for object related stuff.
 */

// size:0x34C
typedef struct ObjFSA_Data {
/*000*/ u32 flags;
/*004*/ DLL27_Data unk4;
/*264*/ s16 totalStates;
/*266*/ s16 totalAIStates;
/*268*/ s16 aiState; // index of ai state callback to run
/*26A*/ s16 prevAIState;
/*26C*/ s16 state; // index of state callback to run
/*26E*/ s16 prevState;
/*270*/ s16 unk270; // state to transition to when hurt by damage type 0x1B?
        // Whether the current state was just entered 
        // (only true for the first call since transitioning to the state)
/*272*/ s8 enteredState;
        // Whether the current AI state was just entered 
        // (only true for the first call since transitioning to the state)
/*273*/ s8 enteredAIState;
/*274*/ Vec3f* unk274;
/*278*/ f32 unk278; // rate of turning (yaw only)? (forward lateral velocity?)
/*27C*/ f32 unk27C; // rate of turning (yaw only)? (sideways lateral velocity?)
/*280*/ f32 unk280; // (vertical velocity?)
/*284*/ f32 yAnalogInput; // y-axis analog input (-backward/+forward) [-65, 65] (player overflows to [-70, 70])
/*288*/ f32 xAnalogInput; // x-axis analog input (-left/+right) [-65, 65] (player overflows to [-70, 70])
/*28C*/ f32 speed;
/*290*/ f32 analogInputPower; // analog input power [0, 1]
/*294*/ f32 prevAnalogInputPower; // prev analog input power (from last tick)
/*298*/ f32 animTickDelta; // How much the object's animation progresses per fsa tick.
/*29C*/ f32 unk29C; // gravity?
/*2A0*/ f32 unk2A0;
/*2A4*/ f32 unk2A4;
/*2A8*/ s32 unk2A8;
/*2AC*/ f32 unk2AC;
/*2B0*/ f32 unk2B0;
/*2B4*/ f32 unk2B4;
/*2B8*/ f32 targetDist; // distance to target (2D lateral)
/*2BC*/ u8 _unk2BC[0x2C8 - 0x2BC];
/*2C8*/ Object* target;
/*2CC*/ u8 _unk2CC[0x2EC - 0x2CC];
/*2EC*/ Vec3f unk2EC;
/*2F8*/ f32 unk2F8;
        // If set, runs when leaving the current state.
        // Is reset to null after being ran.
/*2FC*/ ObjFSA_ExitCallback exitAction;
/*300*/ u8 _unk300[0x304 - 0x300];
/*304*/ s32 unk304; // effects bitfield (applied through EffectBox)
/*308*/ u32 unk308; // model anim event bits
/*30C*/ s32 unk30C; // value of joyGetButtonsBuffered?
/*310*/ s32 unk310; // value of joyGetPressedBuffered?
/*314*/ u8 _unk314[0x322 - 0x314];
/*322*/ s16 aiStateTime; // time spent in current AI state (caps at 10000)
/*324*/ s16 unk324; // yaw-related?
/*326*/ s16 unk326;
/*328*/ s16 unk328; // yaw in degrees (absolute value) (sorta, more to this)
/*32A*/ s16 unk32A; // yaw in degrees (sorta, more to this)
/*32C*/ s16 stateTime; // time spent in current state (caps at 10000)
/*32E*/ s16 unk32E;
/*330*/ s32 unk330;
/*334*/ s32 unk334;
/*338*/ s8 unk338;
/*339*/ s8 unk339;
/*33A*/ s8 isAnimFinished; // whether the current model animation is finished
/*33B*/ u8 _unk33B[0x33D - 0x33B];
/*33D*/ u8 unk33D;
/*33E*/ u8 unk33E;
/*33F*/ u8 unk33F;
/*340*/ s8 unk340; // bit 0 set when turning?
/*341*/ s8 unk341;
/*342*/ u8 unk342;
/*343*/ s8 lastHitType;
/*344*/ u8 _unk344[0x348 - 0x344];
/*348*/ s8 hitpoints;
/*349*/ u8 _unk349;
/*34A*/ u8 unk34A;
/*34B*/ s8 unk34B;
} ObjFSA_Data;

DLL_INTERFACE(DLL_18_objfsa) {
/*:*/ DLL_INTERFACE_BASE(DLL);
/*0*/ void (*Init)(Object* obj, ObjFSA_Data* fsa, s32 totalStates, s32 totalAIStates);
/*1*/ void (*Tick)(Object* obj, ObjFSA_Data* fsa, f32 fsaUpdateRate, f32 arg3, ObjFSA_StateCallback* stateCallbacks, ObjFSA_StateCallback* aiStateCallbacks);
/*2*/ void (*Func2)(Object* obj, ObjFSA_Data* fsa, ObjFSA_StateCallback* callbacks);
/*3*/ void (*Func3)(SRT* srt);
/*4*/ void (*SetState)(Object* obj, ObjFSA_Data* fsa, s32 state);
/*5*/ void (*Func5)(Object* obj, ObjFSA_Data* fsa, f32 arg2, f32 arg3, f32 arg4, s32 arg5);
/*6*/ void (*Func6)(Object* obj, ObjFSA_Data* fsa, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
/*7*/ void (*Func7)(Object* obj, ObjFSA_Data* fsa, f32 updateRate, s32 arg3);
/*8*/ void (*Func8)(Object* obj, ObjFSA_Data* fsa, f32 updateRate, f32 turnRate, f32 arg4);
/*9*/ void (*Func9)(Object* obj, ObjFSA_Data* fsa, f32 arg2, f32 arg3);
/*10*/ void (*Func10)(Object* obj, ObjFSA_Data* fsa, f32 arg2, f32 arg3);
       // turnDuration = duration of the turn in 3rds of a second.
/*11*/ void (*TurnToTarget)(Object* obj, ObjFSA_Data* fsa, f32 updateRate, s32 turnDuration);
/*12*/ void (*Func12)(Object* obj, ObjFSA_Data* fsa, s32 bitIdx, s32 soundIdx, u32* soundIDs);
/*13*/ void (*Func13)(Object* obj, ObjFSA_Data* fsa, s32 bitIdx, s32 soundIdx, u32* soundIDs, f32 pitch, u8 volume);
/*14*/ void (*Func14)(Object* obj, ObjFSA_Data* fsa, s32 arg2);
/*15*/ void (*Func15)(Object* obj, ObjFSA_Data* fsa, f32 arg2, f32 arg3);
/*16*/ void (*Func16)(Object* obj, ObjFSA_Data* fsa, f32 arg2, f32 arg3);
/*17*/ void (*Func17)(Object* obj, ObjFSA_Data* fsa);
/*18*/ void (*Func18)(Object* obj, ObjFSA_Data* fsa, s32 arg2, s32 arg3);
/*19*/ void (*Func19)(Object* obj, ObjFSA_Data* fsa, s32 arg2, s32 arg3);
/*20*/ void (*SpawnModgfx)(Object* obj, ObjFSA_Data* fsa, s32 modgfxID, s32 count, s32 arg5, s32 mode);
/*21*/ void (*SpawnParticles)(Object* obj, ObjFSA_Data* fsa, s32 partfxID, s32 count, s32 mode);
/*22*/ void (*Func22)(ObjFSA_Data* fsa, void* arg1);
};

#define dll_objfsa (gDLL_18_objfsa->vtbl)

#endif // _DLL_18_H
