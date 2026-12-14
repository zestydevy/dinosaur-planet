#include "dlls/engine/18_objfsa.h"
#include "dlls/engine/33_BaddieControl.h"
#include "dlls/objects/common/sidekick.h"
#include "dlls/objects/common/weapon.h"
#include "game/objects/object_id.h"
#include "game/objects/setups/29_Baddie.h"
#include "sys/main.h"
#include "sys/objects.h"
#include "sys/objprint.h"
#include "sys/objtype.h"
#include "sys/objlib.h"
#include "sys/objmsg.h"
#include "dll.h"

typedef struct {
    f32 unk0;
    u32 _unk4_0 : 16;
    u32 unk4_16 : 1;
    u32 unk4_17 : 1;
    u32 unk4_18 : 1;
} SandGrabber_Data;

/*0x0*/ static s8 data_0[] = {
    -1, -1, -1, -1, 
    -1, -1, -1, -1, 
    -1, -1, -1, -1, 
    -1, -1, -1, -1, 
    -1, -1, -1, -1, 
    -1, -1, -1, -1, 
    -1, -1
};

/*0x0*/ static ObjFSA_StateCallback bss_0[4];
/*0x10*/ static ObjFSA_StateCallback bss_10[1];

static s32 SandGrabber_state0(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 SandGrabber_state1(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 SandGrabber_state2(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 SandGrabber_state3(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 SandGrabber_aiState0(Object* self, ObjFSA_Data* fsa, f32 updateRate);

// offset: 0x0 | ctor
void SandGrabber_ctor(void* dll) {
    bss_0[0] = SandGrabber_state0;
    bss_0[1] = SandGrabber_state1;
    bss_0[2] = SandGrabber_state2;
    bss_0[3] = SandGrabber_state3;
    bss_10[0] = SandGrabber_aiState0;
}

// offset: 0x60 | dtor
void SandGrabber_dtor(void* dll) { }

// offset: 0x6C | func: 0 | export: 0
void SandGrabber_obj_Setup(Object* self, Baddie_Setup* setup, s32 reset) {
    Baddie* baddie;
    SandGrabber_Data* objdata;
    u8 var_v0;

    baddie = self->data;
    var_v0 = 2;
    if (reset) {
        var_v0 |= 1;
    }
    if (!(setup->unk2B & 0x20)) {
        var_v0 |= 8;
    }
    dll_BaddieControl->setup(self, setup, baddie, 4, 1, 0, var_v0, 20.0f);
    self->animCallback = NULL;
    objdata = baddie->objdata;
    bzero(objdata, sizeof(SandGrabber_Data));
    objdata->unk4_16 = 1;
    objdata->unk0 = 0.0f;
    objAnimSet(self, 0, 0.0f, 0);
    baddie->fsa.animState = 0;
    baddie->fsa.logicState = 0;
    baddie->fsa.flags |= OBJFSA_FLAG_1000000;
    baddie->fsa.hitpoints = 1;
    baddie->unk3B6 = 0;
    baddie->unk3B4 = 0;
    baddie->fsa.unk4.mode = 0;
    func_800267A4(self);
    objAddObjectType(self, OBJTYPE_TrickyTarget);
}

// offset: 0x1BC | func: 1
static void SandGrabber_func_1BC(Object* self, Object* player) {
    Baddie* baddie = self->data;

    objSendMesg(player, MSG_Hurt_Player_Knock_Down_Reverse, self, /*damage*/(ObjMesg)1);
    dll_amSfx->Play(self, SOUND_AE1, MAX_VOLUME, &baddie->unk3A8, NULL, 0, NULL);
}

// offset: 0x250 | func: 2 | export: 1
void SandGrabber_obj_Control(Object* self) {
    s16 spB0[] = {0x0206, 0x0167, 0x0165, 0x0206};
    Baddie_Setup* setup;
    s32 var_v1_2;
    Baddie* baddie;
    SandGrabber_Data* objdata;
    SRT sp88;
    UnkFunc_80024108Struct sp6C;
    s32 partCounter;
    s32 _pad2;
    Object* sidekick;
    s32 i;
    s32 _pad;
    Object* player;

    baddie = self->data;
    setup = (Baddie_Setup*)self->setup;
    objdata = baddie->objdata;
    if (self->unkDC == 0) {
        if (self->unkE0 == 0) {
            self->srt.transl.x = setup->base.x;
            self->srt.transl.y = setup->base.y;
            self->srt.transl.z = setup->base.z;
            gDLL_3_Animation->vtbl->start_obj_sequence(setup->unk2E, self, -1);
            self->unkE0 = 1;
            return;
        }
        if (dll_BaddieControl->func11(self, baddie, 0) != 0) {
            if (!(objdata->unk4_18) && (objRegisterTouchCallback(self, objGetPlayer(), SandGrabber_func_1BC) != 0)) {
                objdata->unk4_18 = 1;
            }
            objdata->unk4_17 = objAnimAdvance(self, objdata->unk0, gUpdateRateF, &sp6C);
            for (i = 0; i < sp6C.unk1B; i++) {
                switch (sp6C.unk13[i]) {
                default:
                    break;
                case 0:
                    dll_amSfx->Play(self, SOUND_AE2, MAX_VOLUME, NULL, NULL, 0, NULL);
                    break;
                case 7:
                    dll_amSfx->Play(self, SOUND_AE4, MAX_VOLUME, NULL, NULL, 0, NULL);
                    break;
                case 9:
                    dll_partfx->spawn(self, PARTICLE_3CA, NULL, 1, -1, NULL);
                    dll_partfx->spawn(self, PARTICLE_3CA, NULL, 1, -1, NULL);
                    break;
                }
            }
            if (!(baddie->unk3B0 & 0x20)) {
                dll_BaddieControl->func14(self, &baddie->fsa, &baddie->unk3B2, -1, -1, baddie->unk3A6, baddie->unk3A4);
            }
            dll_BaddieControl->func20(self, &baddie->fsa, &baddie->unk34C, baddie->unk39E, NULL, 0, 0, 0);
            if (baddie->fsa.hitpoints > 0) {
                player = objGetPlayer();
                if (dll_BaddieControl->check_hit(self, &baddie->fsa, &baddie->unk34C, baddie->unk39E, NULL, data_0, 0, &baddie->unk3A8, &sp88) != 0) {
                    var_v1_2 = ((DLL_IWeapon*)player->linkedObject->dll)->vtbl->func19(player->linkedObject);
                    if (var_v1_2 >= 4) {
                        var_v1_2 = 3;
                    }
                    sp88.scale = spB0[var_v1_2];
                    dll_partfx->spawn(self, PARTICLE_323, &sp88, PARTFXFLAG_200000 | PARTFXFLAG_1, -1, NULL);
                    sp88.transl.x = sp88.transl.x - self->srt.transl.x;
                    sp88.transl.y -= self->srt.transl.y;
                    sp88.transl.z -= self->srt.transl.z;
                    sp88.scale = spB0[var_v1_2];
                    partCounter = 4;
                    while (partCounter--) {
                        dll_partfx->spawn(self, PARTICLE_324, &sp88, PARTFXFLAG_2, -1, NULL);
                    }
                }
                sidekick = objGetSidekick();
                if ((sidekick != NULL) && (vec3DistanceSquared(&self->globalPosition, &player->globalPosition) <= 40000.0f)) {
                    ((DLL_ISidekick*)sidekick->dll)->vtbl->EnableCommand(sidekick, Sidekick_Command_INDEX_1_Find);
                }
                dummy_label_632622: ; // @fake
            } else {
                if ((baddie->fsa.animState != 2) && (baddie->fsa.animState != 3)) {
                    gDLL_18_objfsa->vtbl->set_anim_state(self, &baddie->fsa, 2);
                    objdata->unk4_16 = 1;
                }
                objFreeObjectType(self, OBJTYPE_TrickyTarget);
                objFreeObjectType(self, OBJTYPE_Baddie);
            }
            dll_BaddieControl->func10(self, &baddie->fsa, 0.0f, -1);
            baddie->unk3AC = self->animObj;
            self->animObj = NULL;
            gDLL_18_objfsa->vtbl->tick(self, &baddie->fsa, gUpdateRateF, gUpdateRateF, bss_0, bss_10);
            self->animObj = baddie->unk3AC;
        }
    }
}

// offset: 0x8D8 | func: 3 | export: 2
void SandGrabber_obj_Update(Object* self) { }

// offset: 0x8E4 | func: 4 | export: 3
void SandGrabber_obj_Print(Object* self, Gfx** gdl, Mtx** mtxs, Vtx** vtxs, DLTri** pols, s8 visibility) {
    if ((visibility != 0) && (self->unkDC == 0)) {
        objprintDrawModel(self, gdl, mtxs, vtxs, pols, 1.0f);
    }
}

// offset: 0x944 | func: 5 | export: 4
void SandGrabber_obj_Free(Object* self, s32 onlySelf) {
    Baddie* baddie = self->data;

    objFreeObjectType(self, OBJTYPE_Baddie);
    objFreeObjectType(self, OBJTYPE_TrickyTarget);
    if (self->linkedObject != NULL) {
        objFreeObject(self->linkedObject);
        self->linkedObject = NULL;
    }
    dll_BaddieControl->free(self, baddie, 0x20);
}

// offset: 0x9F8 | func: 6 | export: 5
u32 SandGrabber_obj_GetModelFlags(Object* self) {
    return MODFLAGS_EVENTS | MODFLAGS_1 | MODFLAGS_8;
}

// offset: 0xA08 | func: 7 | export: 6
u32 SandGrabber_obj_GetDataSize(Object* self, u32 offsetAddr) {
    return sizeof(Baddie) + sizeof(SandGrabber_Data);
}

// offset: 0xA1C | func: 8
static s32 SandGrabber_state0(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    SandGrabber_Data* objdata;
    Object* nearbyObj;
    f32 dist;

    baddie = self->data;
    objdata = baddie->objdata;
    fsa->unk341 = 0;
    if (objdata->unk4_16) {
        objdata->unk4_16 = 0;
        objdata->unk0 = 0.0f;
        objAnimSet(self, 0, 0.0f, 0);
        func_800267A4(self);
        self->srt.flags |= OBJFLAG_INVISIBLE;
    }
    func_80026128(self, 0xA, 1, -1);
    self->objhitInfo->unk5D = 0xA;
    self->objhitInfo->unk5E = 1;
    func_80028D2C(self);
    fsa->target = NULL;
    fsa->targetDist = 0.0f;
    dist = baddie->unk3E2;
    nearbyObj = objFindClosestObject(self, -1, &dist);
    if (nearbyObj != NULL) {
        if (nearbyObj->id == OBJ_projball) {
            return 0;
        } else {
            fsa->target = nearbyObj;
            fsa->targetDist = dist;
            self->srt.yaw = mathAtan2f(self->srt.transl.x - nearbyObj->srt.transl.x, self->srt.transl.z - nearbyObj->srt.transl.z);
            gDLL_18_objfsa->vtbl->set_anim_state(self, fsa, 1);
            objdata->unk4_16 = 1;
            self->srt.flags &= ~OBJFLAG_INVISIBLE;
        }
    }
    return 0;
}

// offset: 0xBFC | func: 9
static s32 SandGrabber_state1(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    SandGrabber_Data* objdata;
    Object* sidekick;
    s32 modanim;

    baddie = self->data;
    objdata = baddie->objdata;
    fsa->unk341 = 1;
    if (objdata->unk4_16) {
        func_8002674C(self);
        objdata->unk4_16 = 0;
        objdata->unk0 = 0.01f;
        modanim = (s32)((fsa->targetDist / baddie->unk3E2) * 2) + 2;
        objAnimSet(self, modanim, 0.0f, 0);
        func_8002674C(self);
        dll_amSfx->Play(self, SOUND_AE0, MAX_VOLUME, &baddie->unk3A8, NULL, 0, NULL);
    }
    if (fsa->target != NULL) {
        self->srt.yaw = mathAtan2f(self->srt.transl.x - fsa->target->srt.transl.x, self->srt.transl.z - fsa->target->srt.transl.z);
    }
    func_80026128(self, 0xA, 1, -1);
    self->objhitInfo->unk5D = 0xA;
    self->objhitInfo->unk5E = 1;
    func_80028D2C(self);
    if ((self->animProgress > 0.5f) && (fsa->target != NULL)) {
        sidekick = objGetSidekick();
        if (sidekick == fsa->target) {
            ((DLL_ISidekick*)sidekick->dll)->vtbl->Func23(sidekick);
            fsa->target = NULL;
        }
    }
    if ((self->curModAnimId > 0) && (objdata->unk4_17)) {
        gDLL_18_objfsa->vtbl->set_anim_state(self, fsa, 0);
        objdata->unk4_16 = 1;
    }
    return 0;
}

// offset: 0xE70 | func: 10
static s32 SandGrabber_state2(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    SandGrabber_Data* objdata;

    baddie = self->data;
    objdata = baddie->objdata;
    fsa->unk341 = 0;
    if (objdata->unk4_16) {
        objdata->unk4_16 = 0;
        objdata->unk0 = 0.0042f;
        objAnimSet(self, 1, 0.0f, 0);
        dll_amSfx->Play(self, SOUND_AE3, MAX_VOLUME, NULL, NULL, 0, NULL);
        func_800267A4(self);
    }
    self->objhitInfo->unk5E = 0;
    if ((self->curModAnimId == 1) && (objdata->unk4_17)) {
        gDLL_18_objfsa->vtbl->set_anim_state(self, fsa, 3);
        objdata->unk4_16 = 1;
    }
    return 0;
}

// offset: 0xFB0 | func: 11
static s32 SandGrabber_state3(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    SandGrabber_Data* objdata;

    baddie = self->data;
    objdata = baddie->objdata;
    fsa->unk341 = 0;
    if (objdata->unk4_16) {
        objdata->unk4_16 = 0;
        objSendMesgMany(0, OBJMSG_SEND_IGNORE_SENDER | OBJMSG_SEND_ALL, self, MSG_Clear_Target, self);
        dll_BaddieControl->drop_collectable(self, baddie->unk3E0, -1, 0);
        gDLL_18_objfsa->vtbl->func21(self, fsa, 0x3C, 0xA, 0);
        baddie->unk3B4 = 0;
    }
    self->objhitInfo->unk5E = 0;
    if (self->opacity >= (gUpdateRate * 2)) {
        self->opacity = self->opacity - (gUpdateRate * 2);
    } else {
        self->opacity = 0;
    }
    if (self->opacity == 0) {
        objFreeObject(self);
    }
    return 0;
}

// offset: 0x10F4 | func: 12
static s32 SandGrabber_aiState0(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    return 0;
}

/*0x0*/ static const char str_0[] = " Loack Range %f ";
/*0x14*/ static const char str_14[] = " Attack Anim %i ";
