#include "dlls/engine/18_objfsa.h"
#include "dlls/engine/33_BaddieControl.h"
#include "game/objects/interaction_arrow.h"
#include "sys/main.h"
#include "sys/math.h"
#include "sys/objects.h"
#include "sys/objprint.h"
#include "sys/objtype.h"
#include "sys/objmsg.h"
#include "dll.h"

/*0x0*/ static s32 data_0[] = {
    2, 2, 2, 2, 2, 2, 2, 2, 
    2, 2, 2, 2, 2, 2, 2, 2, 
    2, 2, 2, 2, 2, 2, 2, 2, 
    2, 2
};
/*0x68*/ static s8 data_68[] = {
    -1, -1, -1, -1, 
    -1, -1, -1, -1, 
    -1, -1, -1, -1, 
    -1, -1, -1, -1, 
    -1, -1, -1, -1, 
    -1, -1, -1, -1, 
    -1, -1
};

/*0x0*/ static ObjFSA_StateCallback sStateFuncs[4];
/*0x10*/ static ObjFSA_StateCallback sAIStateFuncs[6];

static s32 WallCrawler_state0(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 WallCrawler_state1(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 WallCrawler_state2(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 WallCrawler_state3(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 WallCrawler_aiState0(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 WallCrawler_aiState1(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 WallCrawler_aiState2(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 WallCrawler_aiState3(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 WallCrawler_aiState4(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 WallCrawler_aiState5(Object* self, ObjFSA_Data* fsa, f32 updateRate);

static int WallCrawler_animCallback(Object* self, Object* animObj, AnimObj_Data* animObjData, s8);

static void WallCrawler_func_768(Object* self, Baddie* baddie, ObjFSA_Data* fsa);
static void WallCrawler_func_964(Object* self, AnimObj_Data* animObjData, Baddie* baddie, ObjFSA_Data* fsa);
static void WallCrawler_func_AFC(Object* self, Baddie* baddie, ObjFSA_Data* fsa);

// offset: 0x0 | func: 0
static void WallCrawler_fsaSetup(void) {
    sStateFuncs[0] = WallCrawler_state0;
    sStateFuncs[1] = WallCrawler_state1;
    sStateFuncs[2] = WallCrawler_state2;
    sStateFuncs[3] = WallCrawler_state3;
    sAIStateFuncs[0] = WallCrawler_aiState0;
    sAIStateFuncs[1] = WallCrawler_aiState1;
    sAIStateFuncs[2] = WallCrawler_aiState2;
    sAIStateFuncs[3] = WallCrawler_aiState3;
    sAIStateFuncs[4] = WallCrawler_aiState4;
    sAIStateFuncs[5] = WallCrawler_aiState5;
}

// offset: 0x9C | ctor
void WallCrawler_ctor(void* dll) {
    WallCrawler_fsaSetup();
}

// offset: 0xDC | dtor
void WallCrawler_dtor(void* dll) { }

// offset: 0xE8 | func: 1 | export: 0
void WallCrawler_obj_Setup(Object* self, Baddie_Setup* setup, s32 reset) {
    Baddie* baddie = self->data;
    u8 var_v0 = 0x16;

    if (reset) {
        var_v0 |= 1;
    }
    if (!(setup->unk2B & 1)) {
        var_v0 |= 8;
    }
    self->srt.pitch = setup->unk28 << 8;
    self->srt.roll = setup->initialWeaponID << 8;
    gDLL_33_BaddieControl->vtbl->setup(self, setup, baddie, 4, 6, 0x82, var_v0, 20.0f);
    self->animCallback = WallCrawler_animCallback;
    gDLL_18_objfsa->vtbl->set_anim_state(self, &baddie->fsa, 0);
    baddie->fsa.logicState = 0;
    if (baddie->unk3E2 < 50) {
        baddie->unk3E2 = 50;
    }
}

// offset: 0x1EC | func: 2 | export: 1
void WallCrawler_obj_Control(Object* self) {
    Baddie* baddie = self->data;
    Baddie_Setup* setup = (Baddie_Setup*)self->setup;

    if (self->unkDC == 0) {
        if (self->unkE0 == 0) {
            self->srt.transl.x = setup->base.x;
            self->srt.transl.y = setup->base.y;
            self->srt.transl.z = setup->base.z;
            self->unkE0 = 1;
            return;
        }
        if (baddie->unk3B2 & 2) {
            gDLL_33_BaddieControl->vtbl->func9(self, &baddie->fsa, &baddie->unk34C, baddie->unk39E, &baddie->unk3B4, 0, 0, 0, 1);
            baddie->unk3B2 &= ~2;
        }
        if (gDLL_33_BaddieControl->vtbl->func11(self, baddie, 1) != 0) {
            WallCrawler_func_768(self, baddie, &baddie->fsa);
            WallCrawler_func_AFC(self, baddie, &baddie->fsa);
        }
    }
}

// offset: 0x334 | func: 3 | export: 2
void WallCrawler_obj_Update(Object* self) {
    Baddie* baddie = self->data;
    gDLL_18_objfsa->vtbl->func2(self, &baddie->fsa, sStateFuncs);
}

// offset: 0x384 | func: 4 | export: 3
void WallCrawler_obj_Print(Object* self, Gfx** gdl, Mtx** mtxs, Vtx** vtxs, DLTri** pols, s8 visibility) {
    if ((visibility != 0) && (self->unkDC == 0)) {
        objprintDrawModel(self, gdl, mtxs, vtxs, pols, 1.0f);
    }
}

// offset: 0x3E4 | func: 5 | export: 4
void WallCrawler_obj_Free(Object* self, s32 onlySelf) {
    Baddie* baddie = self->data;
    
    objFreeObjectType(self, OBJTYPE_Baddie);
    if (self->linkedObject != NULL) {
        objFreeObject(self->linkedObject);
        self->linkedObject = NULL;
    }
    gDLL_33_BaddieControl->vtbl->free(self, baddie, 1);
}

// offset: 0x488 | func: 6 | export: 5
u32 WallCrawler_obj_GetModelFlags(Object* self) {
    return MODFLAGS_100 | MODFLAGS_EVENTS | MODFLAGS_1 | MODFLAGS_SHADOW | MODFLAGS_8;
}

// offset: 0x498 | func: 7 | export: 6
u32 WallCrawler_obj_GetDataSize(Object* self, u32 offsetAddr) {
    return sizeof(Baddie);
}

// offset: 0x4AC | func: 8 | export: 7
s16 WallCrawler_baddie_GetState(Object* self) {
    Baddie* baddie = self->data;
    return baddie->fsa.animState;
}

// offset: 0x4BC | func: 9 | export: 8
void WallCrawler_baddie_SendMessage(Object* self, u8 message) {

}

// offset: 0x4CC | func: 10
static int WallCrawler_animCallback(Object* self, Object* animObj, AnimObj_Data* animObjData, s8 arg3) {
    Baddie_Setup* setup;
    Baddie* baddie;

    setup = (Baddie_Setup*)self->setup;
    baddie = self->data;
    if (self->unkDC != 0) {
        return 0;
    }
    if (self->seqSlot != -1) {
        if (gDLL_33_BaddieControl->vtbl->func11(self, baddie, 1) == 0) {
            return 1;
        }
        WallCrawler_func_768(self, baddie, &baddie->fsa);
        if ((baddie->unk3A0 != -1) && (mainGetBits(baddie->unk3A0) != 0)) {
            gDLL_3_Animation->vtbl->func21(animObjData, setup->unk2C);
            baddie->unk3A0 = -1;
        }
        switch (baddie->unk3B4) {
        case 2:
            animObjData->unk7A = 0;
            WallCrawler_func_964(self, animObjData, baddie, &baddie->fsa);
            if (baddie->unk3B4 == 1) {
                baddie->fsa.logicState = 5;
                gDLL_18_objfsa->vtbl->tick(self, &baddie->fsa, 1.0f, 1.0f, sStateFuncs, sAIStateFuncs);
                animObjData->unk62 = 0;
            }
            break;
        case 1:
            if (gDLL_33_BaddieControl->vtbl->func12(self, animObjData, baddie, sStateFuncs, sAIStateFuncs, 0) != 0) {
                gDLL_33_BaddieControl->vtbl->func10(self, &baddie->fsa, 0.17f, 1);
            }
            break;
        case 0:
        default:
            animObjData->unk7A = -1;
            animObjData->unk7A &= ~0x40;
            WallCrawler_func_AFC(self, baddie, &baddie->fsa);
            break;
        }
    }
    if (self->seqSlot == -1) {
        baddie->unk3B2 |= 2;
        return 0;
    }
    return baddie->unk3B4 != 0;
}

// offset: 0x768 | func: 11
static void WallCrawler_func_768(Object* self, Baddie* baddie, ObjFSA_Data* fsa) {
    Vec3f sp4C;
    s32 _pad;

    if (self->linkedObject != NULL) {
        self->linkedObject->parent = self->parent;
    }
    if (fsa->target != NULL) {
        sp4C.f[0] = fsa->target->globalPosition.x - self->globalPosition.x;
        sp4C.f[1] = fsa->target->globalPosition.y - self->globalPosition.y;
        sp4C.f[2] = fsa->target->globalPosition.z - self->globalPosition.z;
        fsa->targetDist = sqrtf(SQ(sp4C.f[0]) + SQ(sp4C.f[1]) + SQ(sp4C.f[2]));
    }
    objExprEyeIdle(self, &baddie->unk3BC);
    if (!(baddie->unk3B0 & 1)) {
        gDLL_33_BaddieControl->vtbl->func14(self, fsa, &baddie->unk3B2, 2, 3, baddie->unk3A6, baddie->unk3A4);
    }
    gDLL_33_BaddieControl->vtbl->func20(self, fsa, &baddie->unk34C, baddie->unk39E, &baddie->unk3B4, 0, 0, 0);
    if (gDLL_33_BaddieControl->vtbl->check_hit(self, fsa, &baddie->unk34C, baddie->unk39E, data_0, data_68, 1, &baddie->unk3A8, NULL) >= 4) {
        baddie->unk3B4 = 2;
        fsa->target = objGetPlayer();
    }
}

// offset: 0x964 | func: 12
static void WallCrawler_func_964(Object* self, AnimObj_Data* animObjData, Baddie* baddie, ObjFSA_Data* fsa) {
    Baddie_Setup* setup = (Baddie_Setup*)self->setup;

    fsa->unk33A = 1;
    if (gDLL_33_BaddieControl->vtbl->func16(self, fsa, baddie->unk3E2, 1) != 0) {
        fsa->target = baddie->unk3AC;
        fsa->unk33D = 0;
        if (setup->unk2E != -1) {
            if (animObjData != NULL) {
                gDLL_3_Animation->vtbl->func21(animObjData, setup->unk24);
            }
            baddie->unk3B4 = 1;
        } else {
            fsa->target = NULL;
        }
    }
    gDLL_33_BaddieControl->vtbl->func10(self, fsa, 0.17f, 1);
    baddie->unk3AC = self->animObj;
    self->animObj = NULL;
    gDLL_18_objfsa->vtbl->tick(self, fsa, gUpdateRateF, gUpdateRateF, sStateFuncs, sAIStateFuncs);
    self->animObj = baddie->unk3AC;
}

// offset: 0xAFC | func: 13
static void WallCrawler_func_AFC(Object* self, Baddie* baddie, ObjFSA_Data* fsa) {
    UnkCurvesStruct* temp_s0 = baddie->unk3F8;

    if (baddie->unk3B2 & 8) {
        if (((curves_func_800053B0(&temp_s0->unk0, fsa->unk278) != 0) || (temp_s0->unk0.unk10 != 0)) 
                && (gDLL_26_Curves->vtbl->func_4704(temp_s0) != 0)) {
            baddie->unk3B2 &= 0xFFF7;
        }
        fsa->unk278 = 0.1f;
        self->srt.yaw = mathAtan2f(temp_s0->unk0.unk74, temp_s0->unk0.unk7C) + M_180_DEGREES;
        self->srt.pitch = mathAtan2f(temp_s0->unk0.unk7C, temp_s0->unk0.unk78) + M_90_DEGREES;
        self->srt.roll = mathAtan2f(temp_s0->unk0.unk78, temp_s0->unk0.unk74) + M_90_DEGREES;
        self->srt.transl.x = temp_s0->unk0.unk68.x;
        self->srt.transl.y = temp_s0->unk0.unk68.y;
        self->srt.transl.z = temp_s0->unk0.unk68.z;
    }
}

// offset: 0xC44 | func: 14
static s32 WallCrawler_state0(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    fsa->unk278 = 0.0f;
    fsa->unk27C = 0.0f;
    fsa->unk4.mode = 1;
    fsa->animTickDelta = 0;
    self->srt.roll = fsa->unk4.relativeFloorRollSmooth;
    self->srt.pitch = fsa->unk4.relativeFloorPitchSmooth;
    gDLL_18_objfsa->vtbl->turn_to_target(self, fsa, updateRate, 5);
    return 0;
}

// offset: 0xCC4 | func: 15
static s32 WallCrawler_state1(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie = self->data;

    if (fsa->enteredAnimState != 0) {
        objAnimSet(self, 0, 0.0f, 0);
        fsa->unk33A = 0;
    }
    fsa->unk4.mode = 1;
    self->srt.roll = fsa->unk4.relativeFloorRollSmooth;
    self->srt.pitch = fsa->unk4.relativeFloorPitchSmooth;
    gDLL_33_BaddieControl->vtbl->func3(self, fsa, baddie, 1.0f, 12.0f);
    fsa->animTickDelta = fsa->unk278 * 0.075f;
    return 0;
}

// offset: 0xD94 | func: 16
static s32 WallCrawler_state2(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    fsa->unk278 = 0.0f;
    fsa->unk27C = 0.0f;
    fsa->unk4.mode = 1;
    self->srt.roll = fsa->unk4.relativeFloorRollSmooth;
    self->srt.pitch = fsa->unk4.relativeFloorPitchSmooth;
    return 0;
}

// offset: 0xDD4 | func: 17
static s32 WallCrawler_state3(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie = self->data;

    if (self->opacity >= gUpdateRate) {
        self->opacity -= gUpdateRate;
    } else {
        self->opacity = 0;
    }
    if (self->opacity == 0) {
        mainSetBits(baddie->unk39E, 0);
        mainSetBits(baddie->unk39C, 1);
    }
    return 0;
}

// offset: 0xE70 | func: 18
static s32 WallCrawler_aiState0(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    return FSA_NEXT(5);
}

// offset: 0xE88 | func: 19
static s32 WallCrawler_aiState1(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    if (fsa->hitpoints <= 0) {
        return FSA_NEXT(2);
    }
    return FSA_NEXT(5);
}
// offset: 0xEB0 | func: 20
static s32 WallCrawler_aiState2(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    if (fsa->enteredLogicState) {
        gDLL_18_objfsa->vtbl->set_anim_state(self, fsa, 3);
        fsa->target = NULL;
        fsa->unk4.mode = 0;
        fsa->unk33D = 0;
        self->objhitInfo->unk58 &= ~1;
        self->unkAF |= ARROW_FLAG_8_No_Targetting;
    } else {
        if (self->setup == NULL) {
            objFreeObject(self);
        }
        objSendMesg(objGetPlayer(), MSG_Clear_Target, self, NULL);
        return FSA_NEXT(3);
    }

    return 0;
}

// offset: 0xFA8 | func: 21
static s32 WallCrawler_aiState3(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie = self->data;

    if (fsa->enteredLogicState) {
        gDLL_33_BaddieControl->vtbl->drop_collectable(self, baddie->unk3E0, -1, 0);
    }
    return 0;
}

// offset: 0x1010 | func: 22
static s32 WallCrawler_aiState4(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    if (fsa->enteredLogicState) {
        gDLL_18_objfsa->vtbl->set_anim_state(self, fsa, 0);
        self->velocity.y = 5.0f;
        fsa->unk278 = 5.0f;
        fsa->speed = 5.0f;
    }
    if (self->velocity.y < 0.25) {
        self->velocity.y = 0.0f;
        fsa->unk278 = 0.0f;
        fsa->speed = 0.0f;
        return FSA_NEXT(5);
    }
    self->velocity.y = self->velocity.y / 1.1f;
    fsa->unk278 /= 1.1f;
    fsa->speed /= 1.1f;
    return 0;
}

// offset: 0x10F4 | func: 23
static s32 WallCrawler_aiState5(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Unk80009024* temp_s0;
    Baddie* baddie = self->data;

    if (fsa->target != NULL) {
        gDLL_18_objfsa->vtbl->set_anim_state(self, fsa, 1);
        temp_s0 = &baddie->unk34C;
        fsa->xAnalogInput = 0.0f;
        fsa->yAnalogInput = 0.0f;
        bcopy(&self->srt.transl, &temp_s0->unk0, sizeof(Vec3f));
        bcopy(&fsa->target->srt.transl, &baddie->unk34C.unkC, sizeof(Vec3f));
        vox_func_80009024(temp_s0, &baddie->unk374);
        if ((fsa->targetDist < 50.0f) && (baddie->unk3B4 == 2)) {
            return FSA_NEXT(4);
        }
        if (temp_s0->unk25 == 0) {
            gDLL_18_objfsa->vtbl->func6(self, fsa, temp_s0->unk18.x, temp_s0->unk18.z, 0.0f, 0.0f, 60.0f);
        } else {
            gDLL_18_objfsa->vtbl->func6(self, fsa, temp_s0->unk18.x, temp_s0->unk18.z, 15.0f, 30.0f, 60.0f);
        }
    } else {
        gDLL_18_objfsa->vtbl->set_anim_state(self, fsa, 0);
        fsa->unk33A = 0;
    }
    return 0;
}
