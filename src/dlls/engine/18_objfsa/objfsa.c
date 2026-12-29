#include "dlls/engine/18_objfsa.h"
#include "sys/curves.h"
#include "sys/dll.h"
#include "sys/gfx/modgfx.h"
#include "sys/main.h"
#include "sys/objanim.h"
#include "sys/objects.h"
#include "sys/objmsg.h"
#include "dll.h"

/*0x0*/ static SRT* data_0 = NULL;

/*0x0*/ static s8 bss_0;
/*0x1*/ static s8 bss_1;
/*0x2*/ static s8 bss_2;
/*0x4*/ static s16 bss_4;
/*0x8*/ static f32 bss_8;
/*0xC*/ static f32 bss_C;
/*0x10*/ static s8 bss_10;
/*0x14*/ static s32 bss_14;
/*0x18*/ static s32 bss_18;
/*0x1C*/ static s8 bss_1C;

void objfsa_Func_13E4(ObjFSA_Data* data, void* arg1);
void objfsa_Func_1F64(Object* obj, ObjFSA_Data* data, f32 arg2, f32 arg3, f32 arg4, s32 arg5);
static void objfsa_runState(Object* obj, ObjFSA_Data* data, f32 updateRate, ObjFSA_StateCallback* callbacks);
static void objfsa_runAIState(Object* obj, ObjFSA_Data* data, f32 updateRate, ObjFSA_StateCallback* callbacks);
static void objfsa_func_1AC4(Object* obj, ObjFSA_Data* data);
static void objfsa_func_1C70(Object* obj, ObjFSA_Data* data, f32 arg2);
static void objfsa_func_1E30(Object* obj, ObjFSA_Data* data);

// offset: 0x0 | ctor
void objfsa_ctor(void* dll) { }

// offset: 0xC | dtor
void objfsa_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
void objfsa_Init(Object* obj, ObjFSA_Data* fsa, s32 totalStates, s32 totalAIStates) {
    u32 i;
    u8* bytes;

    // zero out fsa memory
    i = 0;
    bytes = (u8*)fsa;
    bytes[0] = 0;
    while (i < sizeof(ObjFSA_Data)) {
        bytes[i] = 0;
        i++;
    }
    fsa->totalStates = totalStates;
    fsa->totalAIStates = totalAIStates;
    fsa->aiState = 0;
    fsa->state = 0;
    fsa->enteredState = TRUE;
    fsa->enteredAIState = TRUE;
    fsa->unk330 = -1;
    fsa->unk334 = -1;
    fsa->unk2B0 = 10.0f;
}

// offset: 0x90 | func: 1 | export: 1
void objfsa_Tick(Object* obj, ObjFSA_Data* fsa, f32 fsaUpdateRate, f32 arg3,
        ObjFSA_StateCallback* stateCallbacks, ObjFSA_StateCallback* aiStateCallbacks) {
    f32 dx;
    f32 var_fv1;
    f32 dz;
    f32 temp_fv0_2;
    f32 temp_fa1;
    f32 temp_ft4;
    SRT* temp_v0_2;
    void* mesgArg;
    s8 sp2F;

    bss_2 = 0;
    sp2F = fsa->unk341;

    if (fsa->target != NULL) {
        dx = fsa->target->srt.transl.x - obj->srt.transl.x;
        dz = fsa->target->srt.transl.z - obj->srt.transl.z;
        fsa->targetDist = sqrtf(SQ(dx) + SQ(dz));
    } else {
        fsa->targetDist = 0.0f;
    }
    if (obj->animObj) { }
    if ((fsa->flags & OBJFSA_AI_Enabled) && (obj->animObj == NULL)) {
        objfsa_runAIState(obj, fsa, fsaUpdateRate, aiStateCallbacks);
        fsa->aiStateTime += fsaUpdateRate;
        if (fsa->aiStateTime > 10000.0f) {
            fsa->aiStateTime = 10000;
        }
    }
    fsa->flags |= OBJFSA_AI_Enabled;
    if (fsa->unk274 != NULL) {
        objfsa_func_1E30(obj, fsa);
    }
    objfsa_func_1AC4(obj, fsa);
    fsa->flags &= ~OBJFSA_No_Gravity;
    fsa->unk341 = 0;
    bss_1C = 0;
    fsa->flags &= ~OBJFSA_80000;
    fsa->unk340 = 0;
    bss_1 = 0;
    objfsa_runState(obj, fsa, fsaUpdateRate, stateCallbacks);
    fsa->stateTime += fsaUpdateRate;
    if (fsa->stateTime > 10000.0f) {
        fsa->stateTime = 10000;
    }
    bss_8 = obj->srt.transl.x;
    bss_C = obj->srt.transl.z;
    if (!(fsa->flags & OBJFSA_Disable_Physics)) {
        objfsa_func_1C70(obj, fsa, fsaUpdateRate);
    }
    temp_v0_2 = data_0;
    if (temp_v0_2 != NULL) {
        temp_fa1 = temp_v0_2->transl.x - bss_8;
        temp_ft4 = temp_v0_2->transl.z - bss_C;
        temp_fv0_2 = sqrtf(SQ(temp_fa1) + SQ(temp_ft4));
        if (temp_fv0_2 < 10.0f) {
            dx = obj->srt.transl.x - bss_8;
            dz = obj->srt.transl.z - bss_C;
            var_fv1 = sqrtf(SQ(dx) + SQ(dz));
            if (var_fv1 < 0.1f) {
                var_fv1 = 0.1f;
            }
            if (temp_fv0_2 < 1.0f) {
                obj->srt.transl.x = temp_v0_2->transl.x;
                obj->srt.transl.z = temp_v0_2->transl.z;
            } else {
                if (temp_fv0_2 < var_fv1) {
                    var_fv1 = temp_fv0_2;
                }
                temp_fa1 /= temp_fv0_2;
                temp_ft4 /= temp_fv0_2;
                obj->srt.transl.x = (temp_fa1 * var_fv1) + bss_8;
                obj->srt.transl.z = (temp_ft4 * var_fv1) + bss_C;
            }
        }
    }
    data_0 = NULL;
    if (!(fsa->flags & OBJFSA_Disable_Physics) && !(fsa->flags & OBJFSA_Disable_Collider)) {
        gDLL_27->vtbl->func_1E8(obj, &fsa->unk4, fsaUpdateRate);
        gDLL_27->vtbl->func_5A8(obj, &fsa->unk4);
        gDLL_27->vtbl->func_624(obj, &fsa->unk4, arg3);
        if (fsa->unk4.unk25C & 0x10) {
            fsa->flags |= OBJFSA_40000;
        } else {
            fsa->flags &= ~OBJFSA_40000;
        }
        if (fsa->flags & OBJFSA_800000) {
            if ((fsa->unk4.unk25C & 2) || (fsa->unk4.hitsTouchBits != 0)) {
                obj->velocity.x = (obj->srt.transl.x - obj->objhitInfo->unk10.x) / fsaUpdateRate;
                obj->velocity.z = (obj->srt.transl.z - obj->objhitInfo->unk10.z) / fsaUpdateRate;
            }
            fsa->flags &= ~OBJFSA_800000;
        }
    }
    if (fsa->target != NULL && sp2F != fsa->unk341) {
        mesgArg = (void*)(s32)fsa->unk341;
        objSendMesg(fsa->target, MSG_B, obj, mesgArg);
    }
}

// offset: 0x5E0 | func: 2 | export: 2
void objfsa_Func_5E0(Object* obj, ObjFSA_Data* fsa, ObjFSA_StateCallback* callbacks) {
    f32 sp24;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv1;

    if (fsa->unk340 & 1) {
        sp24 = mathSinfInterp(obj->srt.yaw);
        temp_fv0 = mathCosfInterp(obj->srt.yaw);
        if (fsa->unk340 & 8) {
            fsa->unk278 = (-obj->velocity.z * temp_fv0) - (obj->velocity.x * sp24);
            fsa->speed = fsa->unk278;
        } else {
            fsa->unk27C = (obj->velocity.x * temp_fv0) - (obj->velocity.z * sp24);
            fsa->unk278 = (-obj->velocity.z * temp_fv0) - (obj->velocity.x * sp24);
            if (fsa->unk340 & 4) {
                fsa->speed = sqrtf(SQ(obj->velocity.x) + SQ(obj->velocity.z));
            }
        }
        fsa->unk340 = 0;
        fsa->flags |= OBJFSA_80000;
        bss_1C = 1;
        bss_1 = 0;
        bss_2 = 1;
        objfsa_runState(obj, fsa, gUpdateRateF, callbacks);
    }
}

// offset: 0x75C | func: 3 | export: 3
void objfsa_Func_75C(SRT* srt) {
    data_0 = srt;
}

// offset: 0x778 | func: 4 | export: 4
void objfsa_SetState(Object* obj, ObjFSA_Data* fsa, s32 state) {
    ObjFSA_ExitCallback callback;

    if (state != fsa->state) {
        callback = fsa->exitAction;
        if (callback != NULL) {
            callback(obj, fsa);
            fsa->exitAction = NULL;
        }
        fsa->prevState = fsa->state;
        fsa->state = (s16)state;
    }
    fsa->stateTime = 0;
    fsa->enteredState = TRUE;
    fsa->unk341 = 0;
    fsa->unk340 = 0;
    fsa->unk34A = 0;
    fsa->unk270 = 0;
    if (obj->objhitInfo != NULL) {
        obj->objhitInfo->unk61 = 0;
    }
}

// offset: 0x81C | func: 5
static void objfsa_runState(Object* obj, ObjFSA_Data* fsa, f32 updateRate, ObjFSA_StateCallback* callbacks) {
    s32 prevState;
    s32 nextState;
    s32 stop;
    s32 transitionCount;
    u32 asyncTransition;
    s32 i;
    s32 _pad;
    UnkFunc_80024108Struct sp50;
    ObjFSA_StateCallback callback;

    asyncTransition = FALSE;
    transitionCount = 0;
    bss_0 = 0;
    bss_10 = 0;
    if (fsa->state != fsa->prevState) {
        fsa->enteredState = TRUE;
        fsa->stateTime = 0;
    }
    do {
        stop = FALSE;
        prevState = fsa->state;
        callback = callbacks[fsa->state];
        nextState = callback(obj, fsa, updateRate);
        if (nextState > 0) {
            // Switch to next state (run synchronously)
            if (fsa->exitAction != NULL) {
                fsa->exitAction(obj, fsa);
                fsa->exitAction = NULL;
            }
            fsa->prevState = fsa->state;
            fsa->state = nextState - 1;
            fsa->enteredState = TRUE;
            fsa->stateTime = 0;
            fsa->unk341 = 0;
            fsa->unk340 = 0;
            fsa->unk34A = 0;
            fsa->unk270 = 0;
            if (obj->objhitInfo != NULL) {
                obj->objhitInfo->unk61 = 0;
            }
        } else if (nextState < 0) {
            // Switch to next state (run asynchronously (i.e. on next tick))
            asyncTransition = TRUE;
            nextState = -nextState;
            if (nextState != prevState) {
                if (fsa->exitAction != NULL) {
                    fsa->exitAction(obj, fsa);
                    fsa->exitAction = NULL;
                }
                fsa->prevState = prevState;
                fsa->enteredState = TRUE;
                fsa->stateTime = 0;
                fsa->unk341 = 0;
                fsa->unk340 = 0;
                fsa->unk34A = 0;
                fsa->unk270 = 0;
                if (obj->objhitInfo != NULL) {
                    obj->objhitInfo->unk61 = 0;
                }
            }
            fsa->state = nextState;
            stop = TRUE;
        } else {
            stop = TRUE;
        }
        transitionCount += 1;
        // Bail after too many synchronous transitions
        if (transitionCount >= 256) {
            stop = TRUE;
        }
    } while (!stop);
    fsa->prevState = fsa->state;
    if (!asyncTransition) {
        fsa->enteredState = FALSE;
    }
    if ((bss_10 == 0) && !(fsa->unk340 & 1)) {
        sp50.unk1B = 0;
        fsa->isAnimFinished = objAnimAdvance(obj, fsa->animTickDelta, updateRate, &sp50);
        fsa->unk308 = 0;
        for (i = 0; i < sp50.unk1B; i++) {
            fsa->unk308 |= 1 << sp50.unk13[i];
        }
        objAnim_func_80025780(obj, updateRate, &sp50, NULL);
        fsa->flags &= ~OBJFSA_10000;
    }
    if (!(fsa->flags & OBJFSA_Disable_Upright)) {
        obj->srt.pitch -= (s32)((f32)obj->srt.pitch * updateRate * 0.125f) & 0xFFFF & 0xFFFF;
        obj->srt.roll -= (s32)((f32)obj->srt.roll * updateRate * 0.125f) & 0xFFFF & 0xFFFF;
    }
}

// offset: 0xB34 | func: 6
static void objfsa_runAIState(Object* obj, ObjFSA_Data* fsa, f32 updateRate, ObjFSA_StateCallback* callbacks) {
    s32 prevState;
    s32 nextState;
    s32 stop;
    s32 transitionCount;
    u32 asyncTransition;
    ObjFSA_StateCallback callback;

    asyncTransition = FALSE;
    transitionCount = 0;
    if (fsa->aiState != fsa->prevAIState) {
        fsa->enteredAIState = TRUE;
        fsa->aiStateTime = 0;
    }
    do {
        prevState = fsa->aiState;
        stop = FALSE;
        callback = callbacks[fsa->aiState];
        nextState = callback(obj, fsa, updateRate);
        if (nextState > 0) {
            // Switch to next state (run synchronously)
            fsa->prevAIState = fsa->aiState;
            fsa->aiState = nextState - 1;
            fsa->enteredAIState = TRUE;
            fsa->aiStateTime = 0;
        } else if (nextState < 0) {
            // Switch to next state (run asynchronously (i.e. on next tick))
            nextState = -nextState;
            asyncTransition = TRUE;
            if (nextState != prevState) {
                fsa->prevAIState = prevState;
                fsa->enteredAIState = TRUE;
                fsa->aiStateTime = 0;
            } else {
                fsa->enteredAIState = FALSE;
            }
            fsa->aiState = nextState;
            stop = TRUE;
        } else {
            stop = TRUE;
        }
        transitionCount += 1;
        // Bail after too many synchronous transitions
        if (transitionCount >= 256) {
            stop = TRUE;
        }
    } while (!stop);
    fsa->prevAIState = fsa->aiState;
    if (!asyncTransition) {
        fsa->enteredAIState = FALSE;
    }
}

// offset: 0xC84 | func: 7 | export: 7
void objfsa_Func_C84(Object* obj, ObjFSA_Data* fsa, f32 updateRate, s32 flags) {
    UnkFunc_80024108Struct sp34;
    s32 var_v1;

    sp34.unk12 = 0;
    fsa->isAnimFinished = objAnimAdvance(obj, fsa->animTickDelta, updateRate, &sp34);
    fsa->unk308 = 0;
    for (var_v1 = 0; var_v1 < sp34.unk1B; var_v1++) {
        fsa->unk308 |= 1 << sp34.unk13[var_v1];
    }
    objAnim_func_80025780(obj, updateRate, &sp34, NULL);
    fsa->flags &= ~OBJFSA_10000;
    if (sp34.unk12 != 0) {
        if (flags & 0x10) {
            if (flags & 1) {
                fsa->unk2AC = -sp34.unk0[2];
            }
            if (flags & 2) {
                fsa->unk2AC = sp34.unk0[0];
            }
            if (flags & 4) {
                fsa->unk2AC = sp34.unk0[1];
            }
            if (flags & 8) {
                obj->srt.yaw += sp34.unkC[1];
            }
        } else {
            if (flags & 1) {
                fsa->unk278 = -sp34.unk0[2] / updateRate;
            }
            if (flags & 2) {
                fsa->unk27C = sp34.unk0[0] / updateRate;
            }
            if (flags & 8) {
                obj->srt.yaw += sp34.unkC[1];
            }
            if (flags & 4) {
                fsa->unk280 = sp34.unk0[1] / updateRate;
                fsa->flags |= 0x10000;
            }
        }
    } else {
        fsa->unk278 = 0.0f;
        fsa->unk27C = 0.0f;
    }
    bss_10 = 1;
}

// offset: 0xE60 | func: 8 | export: 8
void objfsa_Func_E60(Object* obj, ObjFSA_Data* fsa, f32 updateRate, f32 turnRate, f32 arg4) {
    if (fsa->analogInputPower > 0.1f) {
        obj->srt.yaw += (((turnRate * updateRate) / arg4) * 182.0f);
    }
}

// offset: 0xED4 | func: 9 | export: 9
void objfsa_Func_ED4(Object* obj, ObjFSA_Data* fsa, f32 arg2, f32 arg3) {
    f32 temp_fa0;
    f32 var_fv0;

    var_fv0 = fsa->unk2A4 + (arg3 * arg2);
    if (var_fv0 > 1.0f) {
        var_fv0 = 1.0f;
    }
    temp_fa0 = var_fv0 - fsa->unk2A4;
    if (temp_fa0 > 0.0f) {
        obj->srt.transl.x += fsa->unk2EC.x * temp_fa0;
        obj->srt.transl.y += fsa->unk2EC.y * temp_fa0;
        obj->srt.transl.z += fsa->unk2EC.z * temp_fa0;
        fsa->unk2A4 = var_fv0;
    }
}

// offset: 0xF78 | func: 10 | export: 10
void objfsa_Func_F78(Object* obj, ObjFSA_Data* fsa, f32 arg2, f32 arg3) {
    f32 temp_fa0;
    f32 var_fv0;

    var_fv0 = fsa->unk2A0 + (arg3 * arg2);
    if (var_fv0 > 1.0f) {
        var_fv0 = 1.0f;
    }
    temp_fa0 = var_fv0 - fsa->unk2A0;
    if (temp_fa0 > 0.0f) {
        obj->srt.yaw += (s16)(s32)(fsa->unk2F8 * temp_fa0);
        fsa->unk2A0 = var_fv0;
    }
}

// offset: 0x1008 | func: 11 | export: 11
void objfsa_TurnToTarget(Object* obj, ObjFSA_Data* fsa, f32 updateRate, s32 turnDuration) {
    f32 dx;
    f32 dz;
    s32 dYaw;

    if (fsa->target != NULL) {
        if (fsa->target->parent == obj->parent) {
            dx = fsa->target->srt.transl.x - obj->srt.transl.x;
            dz = fsa->target->srt.transl.z - obj->srt.transl.z;
        } else {
            dx = obj->globalPosition.x - fsa->target->globalPosition.x;
            dz = obj->globalPosition.z - fsa->target->globalPosition.z;
        }
        dYaw = mathAtan2f(-dx, -dz) - (obj->srt.yaw & 0xFFFF);
        CIRCLE_WRAP(dYaw)
        obj->srt.yaw += (s32)((dYaw * gUpdateRateF) / (turnDuration * 3.0f));
    }
}

// offset: 0x1120 | func: 12 | export: 12
void objfsa_Func_1120(Object* obj, ObjFSA_Data* fsa, s32 bitIdx, s32 soundIdx, u32* soundIDs) {
    s32 bitMask;

    bitMask = 1 << bitIdx;
    if (fsa->unk308 & bitMask) {
        fsa->unk308 &= ~bitMask;
        dll_amSfx->Play(obj, soundIDs[soundIdx], MAX_VOLUME, NULL, NULL, 0, NULL);
    }
}

// offset: 0x11BC | func: 13 | export: 13
void objfsa_Func_11BC(Object* obj, ObjFSA_Data* fsa, s32 bitIdx, s32 soundIdx, u32* soundIDs, f32 pitch, u8 volume) {
    s32 bitMask;
    u32 soundHandle;

    bitMask = 1 << bitIdx;
    if (fsa->unk308 & bitMask) {
        fsa->unk308 &= ~bitMask;
        soundHandle = dll_amSfx->Play(obj, soundIDs[soundIdx], volume, NULL, NULL, 0, NULL);
        if (soundHandle != 0) {
            dll_amSfx->SetPitch(soundHandle, pitch);
        }
    }
}

// offset: 0x1280 | func: 14 | export: 14
void objfsa_Func_1280(Object* obj, ObjFSA_Data* fsa, s32 arg2) {
    fsa->unk330 = gDLL_26_Curves->vtbl->func_1E4(
            obj->srt.transl.x, obj->srt.transl.y, obj->srt.transl.z,
            &arg2, 1, fsa->unk338);
}

// offset: 0x12F4 | func: 15 | export: 15
void objfsa_Func_12F4(Object* obj, ObjFSA_Data* fsa, f32 arg2, f32 arg3) {
    CurveSetup* curve;

    if (fsa->unk330 == -1) {
        fsa->unk2B4 = 0.0f;
        return;
    }
    curve = gDLL_26_Curves->vtbl->FindByUID(fsa->unk330);
    if (curve == NULL) {
        fsa->unk2B4 = 0.0f;
        return;
    }
    objfsa_Func_1F64(obj, fsa, curve->pos.x, curve->pos.z, arg2, 1);
    if (fsa->unk2B4 < 20.0f) {
        objfsa_Func_13E4(fsa, NULL);
    }
}

// offset: 0x13E4 | func: 16 | export: 22
void objfsa_Func_13E4(ObjFSA_Data* fsa, void* arg1) { }

// offset: 0x13F4 | func: 17 | export: 16
void objfsa_Func_13F4(Object* obj, ObjFSA_Data* fsa, f32 arg2, f32 arg3) {
    f32 var_fa0;
    f32 var_fa1;
    f32 sp2C;
    f32 temp_fv0_4;

    fsa->unk340 |= 1;
    if (bss_1C == 0) {
        var_fa0 = -mathSinfInterp(bss_4) * fsa->analogInputPower * arg3;
        var_fa1 = -mathCosfInterp(bss_4) * fsa->analogInputPower * arg3;
        if (fsa->analogInputPower < 0.02f) {
            var_fa0 = 0.0f;
            var_fa1 = 0.0f;
        }
        obj->velocity.x = obj->velocity.x + (((var_fa0 - obj->velocity.x) * arg2) / fsa->unk2B0);
        obj->velocity.z = obj->velocity.z + (((var_fa1 - obj->velocity.z) * arg2) / fsa->unk2B0);
    } else {
        fsa->unk340 &= ~0x1;
    }
    fsa->speed = sqrtf(SQ(obj->velocity.x) + SQ(obj->velocity.z));
    if (fsa->speed < 0.04f) {
        fsa->speed = 0.0f;
        obj->velocity.x = 0.0f;
        obj->velocity.z = 0.0f;
    }
    sp2C = mathSinfInterp(obj->srt.yaw);
    temp_fv0_4 = mathCosfInterp(obj->srt.yaw);
    fsa->unk27C = (obj->velocity.x * temp_fv0_4) - (obj->velocity.z * sp2C);
    fsa->unk278 = (-obj->velocity.z * temp_fv0_4) - (obj->velocity.x * sp2C);
}

// offset: 0x15D0 | func: 18 | export: 17
void objfsa_Func_15D0(Object* obj, ObjFSA_Data* fsa) {
    obj->velocity.x = 0.0f;
    obj->velocity.z = 0.0f;
    fsa->speed = 0.0f;
    fsa->unk278 = 0.0f;
    fsa->unk27C = 0.0f;
}

// offset: 0x1600 | func: 19 | export: 18
void objfsa_Func_1600(Object* obj, ObjFSA_Data* fsa, s32 arg2, s32 arg3) {
    bss_14 = arg2;
    bss_18 = arg3;
}

// offset: 0x162C | func: 20 | export: 19
void objfsa_Func_162C(Object* obj, ObjFSA_Data* fsa, s32 arg2, s32 arg3) {
    f32 sp34;
    f32 sp30;
    s32 blendAmt;

    if (bss_1C != 0) {
        if ((fsa->unk278 > 0.0f) && (bss_14 != obj->curModAnimId)) {
            objAnimSet(obj, bss_14, obj->animProgress, 0);
            fsa->isAnimFinished = FALSE;
        } else if ((fsa->unk278 < 0.0f) && (bss_18 != obj->curModAnimId)) {
            objAnimSet(obj, bss_18, obj->animProgress, 0);
            fsa->isAnimFinished = FALSE;
        }
        sp30 = sqrtf(SQ(fsa->unk278) + SQ(fsa->unk27C));
        if (objGetAnimChange(obj, sp30, &sp34) != 0) {
            fsa->animTickDelta = sp34;
        }
        if (sp30 != 0.0f) {
            sp34 = fsa->unk27C / sp30;
        } else {
            sp34 = 0.0f;
        }
        blendAmt = (s32)(sp34 * 1023.0f);
        if (blendAmt < 0) {
            blendAmt = -blendAmt;
        }
        if (blendAmt > 1023) {
            blendAmt = 1023;
        }
        if (fsa->unk27C > 0.0f) {
            objAnimSetBlend(obj, arg3, blendAmt);
        } else {
            objAnimSetBlend(obj, arg2, blendAmt);
        }
    }
}

// offset: 0x1824 | func: 21 | export: 20
void objfsa_SpawnModgfx(Object* obj, ObjFSA_Data* fsa, s32 modgfxID, s32 count, s32 arg5, s32 mode) {
    DLL_IModgfx* modgfx;

    modgfx = dllLoad((modgfxID + DLL_ID_MODGFX_BASE), 1);
    while (count != 0) {
        if (mode == 0) {
            modgfx->vtbl->Spawn(obj, 0, 0, 1, -1, 0);
        } else if (mode == 1) {
            modgfx->vtbl->Spawn(obj, 0, 0, 2, -1, 0);
        } else if (mode == 2) {
            modgfx->vtbl->Spawn(obj, 0, 0, 4, -1, 0);
        }
        count--;
    }
    dllFree(modgfx);
}

// offset: 0x1978 | func: 22 | export: 21
void objfsa_SpawnParticles(Object* obj, ObjFSA_Data* fsa, s32 partfxID, s32 count, s32 mode) {
    while ((count != 0) && (obj != NULL)) {
        if (mode == 0) {
            dll_partfx->spawn(obj, partfxID, NULL, PARTFXFLAG_2, -1, NULL);
        } else if (mode == 1) {
            dll_partfx->spawn(obj, partfxID, NULL, PARTFXFLAG_2, -1, NULL);
        } else if (mode == 2) {
            dll_partfx->spawn(obj, partfxID, NULL, PARTFXFLAG_4, -1, NULL);
        }
        count -= 1;
    }
}

// offset: 0x1AC4 | func: 23
static void objfsa_func_1AC4(Object* obj, ObjFSA_Data* fsa) {
    f32 xInput;
    f32 yInput;
    s32 var_v0;
    s32 var_v1;

    xInput = fsa->xAnalogInput;
    yInput = fsa->yAnalogInput;
    fsa->prevAnalogInputPower = fsa->analogInputPower;
    fsa->analogInputPower = sqrtf((xInput * xInput) + (yInput * yInput));
    if (fsa->analogInputPower > 65.0f) {
        fsa->analogInputPower = 65.0f;
    }
    fsa->analogInputPower /= 65.0f;
    bss_4 = mathAtan2f(fsa->xAnalogInput, -fsa->yAnalogInput);
    bss_4 -= fsa->unk324;
    var_v1 = bss_4;
    var_v1 -= (obj->srt.yaw & 0xFFFF);
    CIRCLE_WRAP(var_v1)
    fsa->unk32A = (s16)(s32)((f32)var_v1 / 182.04f);
    if (var_v1 < 0) {
        fsa->unk328 = -fsa->unk32A;
    } else {
        fsa->unk328 = fsa->unk32A;
    }
    var_v0 = 0x8000 - -var_v1;
    if (var_v0) { }
    var_v0 += 0x2000;
    if (fsa->analogInputPower < 0.05f) {
        fsa->unk33F = 0;
        return;
    }
    if (var_v0 < 0) {
        var_v0 += 0xFFFF;
    }
    if (var_v0 >= 0x10000) {
        var_v0 += 0xFFFF0001;
    }
    fsa->unk33F = 4 - (var_v0 / 16384);
}

// offset: 0x1C70 | func: 24
static void objfsa_func_1C70(Object* obj, ObjFSA_Data* fsa, f32 updateRate) {
    SRT velocityXfm;
    MtxF mtx;
    f32 velocityY;
    f32 velocityX;
    f32 velocityZ;

    if (!(fsa->flags & OBJFSA_2000000)) {
        if (!(fsa->flags & OBJFSA_No_Gravity)) {
            obj->velocity.y *= 0.97f;
            obj->velocity.y -= fsa->unk29C * updateRate;
        }

        if (!(fsa->unk340 & 1) || (fsa->unk340 & 4)) {
            velocityXfm.yaw = obj->srt.yaw;
            velocityXfm.pitch = obj->srt.pitch;
            velocityXfm.roll = 0;
            velocityXfm.transl.x = 0;
            velocityXfm.transl.y = 0;
            velocityXfm.transl.z = 0;
            velocityXfm.scale = 1.0f;
            mathYprXyzMtx(&mtx, &velocityXfm);
            if (fsa->flags & OBJFSA_10000) {
                mathMtxXFMF(&mtx, fsa->unk27C, fsa->unk280, -fsa->unk278, &velocityX, &obj->velocity.y, &velocityZ);
            } else {
                mathMtxXFMF(&mtx, fsa->unk27C, 0.0f, -fsa->unk278, &velocityX, &velocityY, &velocityZ);
            }
            obj->velocity.x = velocityX;
            obj->velocity.z = velocityZ;
        }
        objMove(obj, obj->velocity.x * updateRate, obj->velocity.y * updateRate, obj->velocity.z * updateRate);
    }
}

// offset: 0x1E30 | func: 25
static void objfsa_func_1E30(Object* obj, ObjFSA_Data* fsa) {
    MtxF sp50;
    SRT sp38;

    sp38.yaw = obj->srt.yaw;
    sp38.pitch = obj->srt.pitch;
    sp38.roll = obj->srt.roll;
    sp38.transl.x = 0;
    sp38.transl.y = 0;
    sp38.transl.z = 0;
    sp38.scale = 1.0f;
    mathYprXyzMtx(&sp50, &sp38);

    mathMtxXFMF(&sp50, 0.0f, 0.0f, 1.0f, &fsa->unk274[0].x, &fsa->unk274[0].y, &fsa->unk274[0].z);
    mathMtxXFMF(&sp50, 0.0f, 1.0f, 0.0f, &fsa->unk274[1].x, &fsa->unk274[1].y, &fsa->unk274[1].z);
    mathMtxXFMF(&sp50, 1.0f, 0.0f, 0.0f, &fsa->unk274[2].x, &fsa->unk274[2].y, &fsa->unk274[2].z);
}

// offset: 0x1F64 | func: 26 | export: 5
void objfsa_Func_1F64(Object* obj, ObjFSA_Data* fsa, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    f32 temp_fv1;
    f32 temp_fa1;
    f32 var_ft4;
    f32 temp;

    fsa->flags &= ~OBJFSA_100000;
    temp_fv1 = obj->srt.transl.x - arg2;
    temp_fa1 = obj->srt.transl.z - arg3;
    fsa->unk2B4 = sqrtf(SQ(temp_fv1) + SQ(temp_fa1));
    temp = fsa->unk2B4;
    if (1) { }
    var_ft4 = 65.0f;
    if (fsa->unk2B4 < 15.0f) {
        var_ft4 = fsa->unk2B4 * 3.0f;
        fsa->speed *= 0.9f;
    }
    if (var_ft4 < temp) {
        temp /= var_ft4;
        temp_fv1 /= temp;
        temp_fa1 /= temp;
    }
    fsa->xAnalogInput = temp_fv1 * arg4;
    fsa->yAnalogInput = -temp_fa1 * arg4;
    CLAMP(fsa->xAnalogInput, -65.0f, 65.0f)
    CLAMP(fsa->yAnalogInput, -65.0f, 65.0f)
}

// offset: 0x20CC | func: 27 | export: 6
void objfsa_Func_20CC(Object* obj, ObjFSA_Data* fsa, f32 x, f32 z, f32 arg4, f32 arg5, f32 power) {
    f32 dx;
    f32 dz;
    f32 dist;

    dx = obj->srt.transl.x - x;
    dz = obj->srt.transl.z - z;
    dist = sqrtf(SQ(dx) + SQ(dz));
    fsa->unk2B4 = dist;
    // normalize
    if (dist != 0.0f) {
        dx /= dist;
        dz /= dist;
    }
    if ((arg4 + arg5) < fsa->unk2B4) {
        fsa->xAnalogInput = dx * power;
        fsa->yAnalogInput = -dz * power;
    } else {
        fsa->speed *= 0.9f;
        fsa->xAnalogInput = 0.0f;
        fsa->yAnalogInput = 0.0f;
    }
    CLAMP(fsa->xAnalogInput, -65.0f, 65.0f)
    CLAMP(fsa->yAnalogInput, -65.0f, 65.0f)
}
