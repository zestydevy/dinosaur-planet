#include "dlls/engine/17_partfx.h"
#include "dlls/engine/18_objfsa.h"
#include "dlls/engine/33_BaddieControl.h"
#include "dlls/objects/common/weapon.h"
#include "sys/main.h"
#include "sys/objects.h"
#include "sys/objprint.h"
#include "sys/objtype.h"
#include "sys/rand.h"
#include "dll.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 _unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
} BassaltWeavel_Data;

typedef void (*UnkBassaltWeavelFunc)(Object* self, SRT* srt, s32 arg2);

/*0x0*/ static u8 data_0[] = {
    0x06, 0x05, 0x04, 0x03, 
    0x02, 0x01, 0x00, 0x00
};

/*0x0*/ static ObjFSA_StateCallback sStateFuncs[1];
/*0x8*/ static ObjFSA_StateCallback sAIStateFuncs[10];
/*0x30*/ static SRT bss_30[8];
/*0xF0*/ static UnkBassaltWeavelFunc bss_F0[8];

static s32 BassaltWeavel_state0(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 BassaltWeavel_aiState0(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 BassaltWeavel_aiState1(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 BassaltWeavel_aiState2(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 BassaltWeavel_aiState3(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 BassaltWeavel_aiState4(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 BassaltWeavel_aiState5(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 BassaltWeavel_aiState6(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 BassaltWeavel_aiState7(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 BassaltWeavel_aiState8(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 BassaltWeavel_aiState9(Object* self, ObjFSA_Data* fsa, f32 updateRate);

static void BassaltWeavel_func_1A74(void);

// offset: 0x0 | func: 0
static void BassaltWeavel_fsaSetup(void) {
    sStateFuncs[0] = BassaltWeavel_state0;
    sAIStateFuncs[0] = BassaltWeavel_aiState0;
    sAIStateFuncs[1] = BassaltWeavel_aiState1;
    sAIStateFuncs[2] = BassaltWeavel_aiState2;
    sAIStateFuncs[3] = BassaltWeavel_aiState3;
    sAIStateFuncs[4] = BassaltWeavel_aiState4;
    sAIStateFuncs[5] = BassaltWeavel_aiState5;
    sAIStateFuncs[6] = BassaltWeavel_aiState6;
    sAIStateFuncs[7] = BassaltWeavel_aiState7;
    sAIStateFuncs[8] = BassaltWeavel_aiState8;
    sAIStateFuncs[9] = BassaltWeavel_aiState9;
}

// offset: 0xA4 | ctor
void BassaltWeavel_ctor(void* dll) {
    BassaltWeavel_fsaSetup();
    BassaltWeavel_func_1A74();
}

// offset: 0xF8 | dtor
void BassaltWeavel_dtor(void* dll) { }

// offset: 0x104 | func: 1 | export: 0
void BassaltWeavel_obj_Setup(Object* self, Baddie_Setup* setup, s32 reset) {
    BassaltWeavel_Data* objdata;
    Baddie* baddie = self->data;
    u8 var_v0 = 6;

    if (reset) {
        var_v0 |= 1;
    }
    if (!(setup->unk2B & 0x20)) {
        var_v0 |= 8;
    }
    dll_BaddieControl->setup(self, setup, baddie, 1, 0xA, 0x108, var_v0, 20.0f);
    self->animCallback = NULL;
    self->visRadius *= 3.0f;
    objdata = baddie->objdata;
    bzero(objdata, sizeof(BassaltWeavel_Data));
    objdata->unk10 = self->srt.yaw;
    objdata->unk12 = self->srt.yaw;
    objdata->unk14 = 0;
    objdata->unk19 = 0;
    objdata->unk1A = 0;
    objdata->unk0 = 0.0f;
    objdata->unk4 = 0.0f;
    objAnimSet(self, 0, 0.0f, 0);
    baddie->fsa.animState = 0;
    baddie->fsa.logicState = 0;
    baddie->unk3B6 = 0;
    baddie->unk3B4 = 0;
    baddie->fsa.unk4.mode = 0;
    func_800267A4(self);
}

// offset: 0x24C | func: 2
static void BassaltWeavel_func_24C(Object* arg0, Baddie* arg1) {
    s32 var_s3;
    TrackHeightResult** sp90;
    f32 var_fs0;
    f32 var_fv0;
    s32 i;
    s32 var_s0;
    s32 var_v1;

    var_s3 = 7;
    i = var_s3 - 1;
    while (var_s3--) {
        var_v1 = trackGetHeight(arg0, 
            bss_30[i].transl.x + gWorldX, 
            arg0->srt.transl.y, 
            bss_30[i].transl.z + gWorldZ, 
            &sp90, 0, 0);
        var_s0 = -1;
        var_fs0 = 10000.0f;
        while (var_v1--) {
            var_fv0 = sp90[var_v1]->y - arg0->srt.transl.y;
            if (var_fv0 < 0.0f) {
                var_fv0 *= -1.0f;
            }
            if (var_fv0 < var_fs0) {
                var_s0 = var_v1;
                var_fs0 = var_fv0;
            }
        }
        if (var_s0 != -1) {
            var_fv0 = bss_30[i].transl.y - arg0->srt.transl.y;
            bss_30[i].transl.y = sp90[var_s0]->y + var_fv0;
        }
        i--;
    }
}

// offset: 0x3E4 | func: 3 | export: 1
void BassaltWeavel_obj_Control(Object* self) {
    s16 sp78[] = {518, 359, 357, 518};
    Baddie_Setup* setup;
    s32 var_v1;
    Baddie* baddie;
    BassaltWeavel_Data* objdata;
    Object* player;
    Object* sp60;
    Vec3f sp54;
    s32 sp50;
    SRT* srt7;

    baddie = self->data;
    setup = (Baddie_Setup*)self->setup;
    objdata = baddie->objdata;
    player = objGetPlayer();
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
            if (objdata->unk19 == 0) {
                objdata->unk0 = 0.0f;
                objdata->unk4 = 0.0f;
            } else {
                objdata->unk0 += (objdata->unk4 * gUpdateRateF);
            }
            if ((objdata->unk0 >= 2.0f) && (objdata->unk4 != 0.0f)) {
                objdata->unk0 = 2.0f;
                objdata->unk4 = 0.0f;
                if (objdata->unk1A != 0) {
                    self->srt.yaw = objdata->unk12;
                }
            }
            if (baddie->unk3B6 != 1) {
                sp60 = dll_BaddieControl->func17(self, &baddie->fsa, baddie->unk3E2, 0x8000);
                if (sp60 != NULL) {
                    dll_BaddieControl->func9(self, &baddie->fsa, &baddie->unk34C, baddie->unk39E, NULL, 0, 0, 0, -1);
                    baddie->fsa.unk33D = 0;
                    baddie->unk3B6 = 1;
                    baddie->unk3B4 = 2;
                    baddie->fsa.target = sp60;
                }
                if ((baddie->fsa.target != NULL) && (baddie->unk3B6 == 2)) {
                    if (baddie->fsa.targetDist <= baddie->unk3E2) {
                        baddie->unk3B6 = 1;
                    }
                }
            }
            if (baddie->fsa.target != NULL) {
                sp54.f[0] = baddie->fsa.target->globalPosition.x - self->globalPosition.x;
                sp54.f[1] = baddie->fsa.target->globalPosition.y - self->globalPosition.y;
                sp54.f[2] = baddie->fsa.target->globalPosition.z - self->globalPosition.z;
                baddie->fsa.targetDist = sqrtf(SQ(sp54.f[0]) + SQ(sp54.f[1]) + SQ(sp54.f[2]));
            }
            if (!(baddie->unk3B0 & 0x20)) {
                dll_BaddieControl->func14(self, &baddie->fsa, &baddie->unk3B2, -1, -1, baddie->unk3A6, baddie->unk3A4);
            }
            dll_BaddieControl->func20(self, &baddie->fsa, &baddie->unk34C, baddie->unk39E, NULL, 0, 0, 0);
            srt7 = &bss_30[7];
            if ((baddie->fsa.hitpoints > 0) && (dll_BaddieControl->check_hit(self, &baddie->fsa, &baddie->unk34C, baddie->unk39E, NULL, NULL, 1, &baddie->unk3A8, srt7) != 0)) {
                var_v1 = ((DLL_IWeapon*)player->linkedObject->dll)->vtbl->func19(player->linkedObject);
                if (var_v1 > 3) {
                    var_v1 = 3;
                }
                srt7->scale = sp78[var_v1];
                dll_partfx->spawn(self, PARTICLE_323, srt7, PARTFXFLAG_200000 | PARTFXFLAG_1, -1, NULL);
                srt7->transl.x -= self->srt.transl.x;
                srt7->transl.y -= self->srt.transl.y;
                srt7->transl.z -= self->srt.transl.z;
                srt7->scale = sp78[var_v1];
                sp50 = 4;
                while (sp50--) {
                    dll_partfx->spawn(self, PARTICLE_324, srt7, PARTFXFLAG_2, -1, NULL);
                }
            }
            dll_BaddieControl->func10(self, &baddie->fsa, 0.0f, -1);
            baddie->unk3AC = self->animObj;
            self->animObj = NULL;
            gDLL_18_objfsa->vtbl->tick(self, &baddie->fsa, gUpdateRateF, gUpdateRateF, sStateFuncs, sAIStateFuncs);
            self->animObj = baddie->unk3AC;
        }
    }
}

// offset: 0x9D0 | func: 4 | export: 2
void BassaltWeavel_obj_Update(Object* self) { }

// offset: 0x9DC | func: 5
static void BassaltWeavel_func_9DC(Object* self, SRT* srt, s32 arg2) {
    f32 sp24;

    sp24 = arg2 - 3.5f;
    srt->yaw = self->srt.yaw;
    srt->pitch = self->srt.pitch;
    srt->roll = self->srt.roll;
    srt->transl.x = (Sinf(self->srt.yaw) * 9.0f * sp24) + self->srt.transl.x;
    srt->transl.y = self->srt.transl.y + 5.0f;
    srt->transl.z = (Cosf(self->srt.yaw) * 9.0f * sp24) + self->srt.transl.z;
    srt->scale = self->srt.scale;
}

// offset: 0xACC | func: 6
static void BassaltWeavel_func_ACC(Object* self, SRT* srt, s32 arg2) {
    Baddie* baddie;
    BassaltWeavel_Data* objdata;
    f32 temp;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    s32 _pad2;
    s16 sp2A;

    baddie = self->data;
    objdata = baddie->objdata;
    sp38 = arg2 - 3.5f;
    sp34 = (objdata->unk0 - (arg2 / 7.0f)) * 65536;
    if (sp34 >= 65536.0f) {
        sp34 = 65536.0f;
    } else if (sp34 < 0.0f) {
        sp34 = 0.0f;
    }
    sp30 = (Cosf(sp34) * -0.5f) + 0.5f;
    temp = (Cosf(sp34 / 2) * -0.5f) + 0.5f;
    sp2A = (objdata->unk10 + (objdata->unk14 * temp));
    srt->yaw = sp2A;
    srt->pitch = self->srt.pitch;
    srt->roll = self->srt.roll;
    srt->transl.x = (Sinf(sp2A) * 9.0f * sp38) + self->srt.transl.x;
    srt->transl.y = self->srt.transl.y + (sp30 * 8.0f) + 5.0f;
    srt->transl.z = (Cosf(sp2A) * 9.0f * sp38) + self->srt.transl.z;
    srt->scale = self->srt.scale;
}

// offset: 0xCE4 | func: 7
static void BassaltWeavel_func_CE4(Object* self, SRT* srt, s32 arg2) {
    s32 _pad;
    s32 var_v0;
    Baddie* baddie;
    f32 sp48;
    BassaltWeavel_Data* objdata;
    f32 sp40;
    s16 sp2C;
    f32 sp38;
    f32 sp34;

    baddie = self->data;
    objdata = baddie->objdata;
    sp48 = arg2 - 3.5f;
    var_v0 = objdata->unk0 * 65536.0f;
    if (var_v0 >= 0x10000) {
        var_v0 = 0x10000;
    } else if (var_v0 < 0) {
        var_v0 = 0;
    }
    sp40 = Sinf((var_v0 >> 2) - 0x4000) + 1.0f;
    sp2C = ((arg2 / 7.0f) * 65536.0f) + 32768.0f;
    sp38 = (Sinf(sp2C) * sp40 * 12.0f) + ((1.0f - sp40) * 9.0f * sp48) + (sp40 * 9.0f * 7.0f * 0.5f);
    sp34 = (Cosf(sp2C) * sp40 * 12.0f) + (sp40 * 12.0f * 0.5f) + (sp40 * 4.0f);
    srt->yaw = self->srt.yaw;
    srt->pitch = self->srt.pitch + (sp40 * sp2C);
    srt->roll = self->srt.roll;
    srt->transl.x = (Sinf(self->srt.yaw) * sp38) + self->srt.transl.x;
    srt->transl.y = self->srt.transl.y + sp34 + 5.0f;
    srt->transl.z = (Cosf(self->srt.yaw) * sp38) + self->srt.transl.z;
    srt->scale = self->srt.scale;
}

// offset: 0xF60 | func: 8
static void BassaltWeavel_func_F60(Object* self, SRT* srt, s32 arg2) {
    Baddie* baddie;
    BassaltWeavel_Data* objdata;
    s32 _pad;
    s16 sp32;
    f32 sp2C;
    f32 sp28;

    baddie = self->data;
    objdata = baddie->objdata;
    sp32 = (s32) ((objdata->unk0 + (arg2 / 7.0f)) * 65536.0f) + 0x8000;
    sp2C = (Sinf(sp32) * 12.0f) + (objdata->unk0 * 75.56637f);
    sp28 = (Cosf(sp32) * 12.0f) + 6.0f + 4.0f;
    srt->yaw = self->srt.yaw;
    srt->pitch = self->srt.pitch + sp32;
    srt->roll = self->srt.roll;
    srt->transl.x = (Sinf(self->srt.yaw) * sp2C) + self->srt.transl.x;
    srt->transl.y = self->srt.transl.y + sp28 + 5.0f;
    srt->transl.z = (Cosf(self->srt.yaw) * sp2C) + self->srt.transl.z;
    srt->scale = self->srt.scale;
}

// offset: 0x10F4 | func: 9
static void BassaltWeavel_func_10F4(Object* self, SRT* srt, s32 arg2) {
    s32 _pad;
    BassaltWeavel_Data* objdata;
    Baddie* baddie;
    f32 sp48;
    s16 sp2C;
    f32 sp40;
    s32 var_v0;
    f32 sp38;
    f32 sp34;

    baddie = self->data;
    objdata = baddie->objdata;
    sp48 = arg2 - 3.5f;
    var_v0 = (s32) (objdata->unk0 * 65536.0f);
    if (var_v0 >= 0x10000) {
        var_v0 = 0x10000;
    } else if (var_v0 < 0) {
        var_v0 = 0;
    }
    sp40 = 1.0f;
    sp40 = Sinf((var_v0 >> 2) - 0x8000) + sp40;
    sp2C = ((arg2 / 7.0f) * 65536.0f) + 32768.0f;
    sp38 = ((1.0f - sp40) * 9.0f) * sp48;
    sp38 = (Sinf(sp2C) * sp40 * 12.0f) + sp38 + (((1.0f - sp40) * 9.0f) * 7.0f * 0.5f);
    sp34 = (Cosf(sp2C) * sp40 * 12.0f) + (sp40 * 12.0f * 0.5f) + (sp40 * 4.0f);
    srt->yaw = self->srt.yaw;
    srt->pitch = self->srt.pitch + (sp40 * sp2C);
    srt->roll = self->srt.roll;
    srt->transl.x = (Sinf(self->srt.yaw) * sp38) + self->srt.transl.x;
    srt->transl.y = self->srt.transl.y + sp34 + 5.0f;
    srt->transl.z = (Cosf(self->srt.yaw) * sp38) + self->srt.transl.z;
    srt->scale = self->srt.scale;
}

// offset: 0x136C | func: 10
static void BassaltWeavel_func_136C(Object* self, SRT* srt, s32 arg2) {
    Baddie* baddie;
    BassaltWeavel_Data* objdata;
    f32 sp44;
    s32 _pad;
    f32 temp_fv1;
    f32 var_fv1;
    f32 sp34;
    s16 sp32;

    baddie = self->data;
    objdata = baddie->objdata;
    sp44 = arg2 / 7.0f;
    var_fv1 = (objdata->unk0 - (sp44 * 0.1f)) * 65536.0f;
    if (var_fv1 >= 65536.0f) {
        var_fv1 = 65536.0f;
    } else if (var_fv1 < 0.0f) {
        var_fv1 = 0.0f;
    }
    temp_fv1 = ((Cosf(var_fv1 / 2) * -0.5f) + 0.5f) * sp44;
    sp32 = objdata->unk10 + (objdata->unk14 * temp_fv1);
    srt->yaw = sp32;
    srt->pitch = self->srt.pitch;
    srt->roll = self->srt.roll;
    sp34 = (1.0f - Cosf((temp_fv1 * 32768.0f))) * objdata->unk8;
    srt->transl.x = (Sinf(sp32) * (9.0f * (arg2 - 3.5f))) + self->srt.transl.x;
    srt->transl.y = self->srt.transl.y + sp34 + 5.0f;
    srt->transl.z = (Cosf(sp32) * (9.0f * (arg2 - 3.5f))) + self->srt.transl.z;
    srt->scale = self->srt.scale;
}

// offset: 0x1580 | func: 11
static void BassaltWeavel_func_1580(Object* self, SRT* srt, s32 arg2) {
    s32 _pad;
    Baddie* baddie;
    f32 sp54;
    BassaltWeavel_Data* objdata;
    s16 temp_ft1_2;
    f32 sp48;
    f32 var_fv0;
    s16 sp42;
    s16 temp;

    baddie = self->data;
    objdata = baddie->objdata;
    sp54 = arg2 / 7.0f;
    var_fv0 = (objdata->unk0 - (sp54 * 0.1f)) * 65536.0f;
    if (var_fv0 >= 65536.0f) {
        var_fv0 = 65536.0f;
    } else if (var_fv0 < 0.0f) {
        var_fv0 = 0.0f;
    }
    temp = objdata->unk14 * sp54;
    temp_ft1_2 = (objdata->unk14 + objdata->unk16) * sp54;
    sp42 = temp_ft1_2 - temp;
    temp_ft1_2 = (((Cosf(var_fv0 / 2) * -0.5f) + 0.5f) * sp42) + (objdata->unk10 + (objdata->unk14 * sp54));
    srt->yaw = temp_ft1_2;
    srt->pitch = self->srt.pitch;
    srt->roll = self->srt.roll;
    sp48 = (((Cosf(var_fv0 / 2) * 0.5f) + 0.5f) * objdata->unk8) + (((Cosf(var_fv0 / 2) * -0.5f) + 0.5f) * objdata->unkC);
    sp48 = sp48 * (1.0f - Cosf(sp54 * 32768.0f));
    srt->transl.x = (Sinf(temp_ft1_2) * (9.0f * (arg2 - 3.5f))) + self->srt.transl.x;
    srt->transl.y = self->srt.transl.y + sp48 + 5.0f;
    srt->transl.z = (Cosf(temp_ft1_2) * (9.0f * (arg2 - 3.5f))) + self->srt.transl.z;
    srt->scale = self->srt.scale;
}

// offset: 0x1868 | func: 12
static void BassaltWeavel_func_1868(Object* self, SRT* srt, s32 arg2) {
    Baddie* baddie;
    BassaltWeavel_Data* objdata;
    f32 sp44;
    s32 _pad;
    f32 temp_fv1;
    f32 var_fv1;
    f32 sp34;
    s16 sp32;

    baddie = self->data;
    objdata = baddie->objdata;
    sp44 = arg2 / 7.0f;
    var_fv1 = (objdata->unk0 - (sp44 * 0.1f)) * 65536.0f;
    if (var_fv1 >= 65536.0f) {
        var_fv1 = 65536.0f;
    } else if (var_fv1 < 0.0f) {
        var_fv1 = 0.0f;
    }
    temp_fv1 = ((Cosf(var_fv1 / 2) * 0.5f) + 0.5f) * sp44;
    sp32 = (s32) (objdata->unk10 + (objdata->unk14 * temp_fv1));
    srt->yaw = (s16) sp32;
    srt->pitch = self->srt.pitch;
    srt->roll = self->srt.roll;
    sp34 = (1.0f - Cosf(temp_fv1 * 32768.0f)) * objdata->unkC;
    srt->transl.x = (Sinf(sp32) * (9.0f * (arg2 - 3.5f))) + self->srt.transl.x;
    srt->transl.y = self->srt.transl.y + sp34 + 5.0f;
    srt->transl.z = (Cosf(sp32) * (9.0f * (arg2 - 3.5f))) + self->srt.transl.z;
    srt->scale = self->srt.scale;
}

// offset: 0x1A74 | func: 13
static void BassaltWeavel_func_1A74(void) {
    bss_F0[0] = BassaltWeavel_func_9DC;
    bss_F0[1] = BassaltWeavel_func_ACC;
    bss_F0[2] = BassaltWeavel_func_CE4;
    bss_F0[3] = BassaltWeavel_func_F60;
    bss_F0[4] = BassaltWeavel_func_10F4;
    bss_F0[5] = BassaltWeavel_func_136C;
    bss_F0[6] = BassaltWeavel_func_1580;
    bss_F0[7] = BassaltWeavel_func_1868;
}

// offset: 0x1AF0 | func: 14
static void BassaltWeavel_func_1AF0(SRT* arg0, SRT* arg1) {
    f32 xDiff;
    f32 yDiff;
    f32 zDiff;

    xDiff = arg0->transl.x - arg1->transl.x;
    yDiff = arg0->transl.y - arg1->transl.y;
    zDiff = arg0->transl.z - arg1->transl.z;
    arg0->pitch = mathAtan2f(yDiff, sqrtf(SQ(xDiff) + SQ(zDiff)));
}

// offset: 0x1B78 | func: 15
static void BassaltWeavel_func_1B78(Object* self) {
    Baddie* baddie;
    BassaltWeavel_Data* objdata;
    ModelInstance* temp_s5;
    UnkBassaltWeavelFunc temp_s3;
    s32 var_s1;
    Model* sp40;
    MtxF *new_var;
    s32 temp;

    baddie = self->data;
    objdata = baddie->objdata;
    temp_s3 = bss_F0[objdata->unk19];
    temp_s5 = self->modelInsts[self->modelInstIdx];
    if (temp_s5 != NULL) {
        if (self->parent == NULL) {
            self->srt.transl.x -= gWorldX;
            self->srt.transl.z -= gWorldZ;
        }
        if (!(temp_s5->unk34 & 8)) {
            sp40 = temp_s5->model;
            var_s1 = sp40->jointCount;
            while (var_s1--) {
                temp_s3(self, &bss_30[var_s1], data_0[var_s1]);
            }
            BassaltWeavel_func_24C(self, baddie);
            if (!((1 << objdata->unk19) & 0x1C)) {
                var_s1 = sp40->jointCount - 1;
                while (var_s1--) {
                    BassaltWeavel_func_1AF0(&bss_30[var_s1 + 1], &bss_30[var_s1]);
                }
                bss_30[0].pitch = bss_30[1].pitch;
            }
            temp_s5->unk34 ^= 1;
            temp = temp_s5->unk34 & 1;
            new_var = temp_s5->matrices[temp];
            var_s1 = sp40->jointCount;
            while (var_s1--) {
                mathYprXyzMtx(new_var, &bss_30[var_s1]);
                new_var += 1;
            }
            camAddMatrixToPool(temp_s5->matrices[temp], sp40->jointCount);
            temp_s5->unk34 ^= 2;
            temp_s5->unk34 |= 8;
            if (sp40->hitSphereCount != 0) {
                mod_func_8001A8EC(temp_s5, sp40, self, NULL, self);
            }
        }
        if (self->parent == NULL) {
            self->srt.transl.x += gWorldX;
            self->srt.transl.z += gWorldZ;
        }
    }
}

// offset: 0x1E80 | func: 16 | export: 3
void BassaltWeavel_obj_Print(Object* self, Gfx** gdl, Mtx** mtxs, Vtx** vtxs, DLTri** pols, s8 visibility) {
    BassaltWeavel_func_1B78(self);
    if ((visibility != 0) && (self->unkDC == 0)) {
        objprintDrawModel(self, gdl, mtxs, vtxs, pols, 1.0f);
    }
}

// offset: 0x1F10 | func: 17 | export: 4
void BassaltWeavel_obj_Free(Object* self, s32 onlySelf) {
    Baddie* baddie = self->data;

    objFreeObjectType(self, OBJTYPE_Baddie);
    if (self->linkedObject != NULL) {
        objFreeObject(self->linkedObject);
        self->linkedObject = NULL;
    }
    dll_BaddieControl->free(self, baddie, 0x20);
}

// offset: 0x1FB4 | func: 18 | export: 5
u32 BassaltWeavel_obj_GetModelFlags(Object* self) {
    return MODFLAGS_EVENTS | MODFLAGS_1 | MODFLAGS_8;
}

// offset: 0x1FC4 | func: 19 | export: 6
u32 BassaltWeavel_obj_GetDataSize(Object* self, u32 offsetAddr) {
    return sizeof(Baddie) + sizeof(BassaltWeavel_Data);
}

// offset: 0x1FD8 | func: 20 | export: 7
s16 BassaltWeavel_Func_1FD8(Object* self, s32 arg1) {
    Baddie* baddie = self->data;
    return baddie->fsa.animState;
}

// offset: 0x1FEC | func: 21 | export: 8
void BassaltWeavel_Func_1FEC(Object* self, u8 message, s32 arg2) {

}

// offset: 0x2000 | func: 22
static s32 BassaltWeavel_state0(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    fsa->unk341 = 1;
    if (fsa->enteredAnimState != 0) {
        func_8002674C(self);
    }
    func_80026128(self, 0xA, 1, -1);
    self->objhitInfo->unk5D = 0xA;
    self->objhitInfo->unk5E = 1;
    gDLL_27->vtbl->func_624(self, &fsa->unk4, gUpdateRateF);
    return 0;
}

// offset: 0x20C8 | func: 23
static s32 BassaltWeavel_aiState0(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    fsa->unk27C = 0.0f;
    fsa->unk278 = 0.0f;
    fsa->animState = 0;
    return FSA_NEXT(1);
}

// offset: 0x20F8 | func: 24
static s32 BassaltWeavel_aiState1(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    BassaltWeavel_Data* objdata;
    Baddie* baddie;
    s32 temp_v0_2;

    baddie = self->data;
    objdata = baddie->objdata;
    if (fsa->enteredLogicState) {
        objdata->unk19 = 0;
        objdata->unk0 = 0.0f;
        objdata->unk4 = 0.01f;
        objdata->unk10 = self->srt.yaw;
        objdata->unk12 = self->srt.yaw;
        objdata->unk14 = 0;
        objdata->unk1A = 0;
    }
    if (baddie->unk3B6 == 1) {
        return FSA_NEXT(6);
    }
    temp_v0_2 = mathRnd(1, 100);
    if (temp_v0_2 < 4) {
        return FSA_NEXT(2);
    }
    if (temp_v0_2 < 10) {
        return FSA_NEXT(5);
    }
    return 0;
}

// offset: 0x21B8 | func: 25
static s32 BassaltWeavel_aiState2(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    BassaltWeavel_Data* objdata;
    f32 temp_fv0;
    s32 var_v0;

    baddie = self->data;
    objdata = baddie->objdata;
    if (fsa->enteredLogicState) {
        objdata->unk19 = 5;
        objdata->unk0 = 0.0f;
        objdata->unk4 = 0.04f;
        objdata->unk10 = self->srt.yaw;
        objdata->unk14 = mathRnd(-0x8000, 0x7FFF);
        objdata->unk12 = self->srt.yaw + objdata->unk14;
        objdata->unk1A = 0;
        objdata->unk16 = 0;
        temp_fv0 = mathRnd(500, 1200) * 0.01f;
        objdata->unk8 = temp_fv0;
        objdata->unkC = temp_fv0;
    }
    if (objdata->unk0 == 2.0f) {
        return FSA_NEXT(3);
    }
    return 0;
}

// offset: 0x22C0 | func: 26
static s32 BassaltWeavel_aiState3(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    BassaltWeavel_Data* objdata;
    s32 temp_v1;

    baddie = self->data;
    objdata = baddie->objdata;
    if (fsa->enteredLogicState) {
        objdata->unk19 = 6;
        objdata->unk0 = 0.0f;
        objdata->unk4 = 0.03f;
    }
    if (objdata->unk0 == 2.0f) {
        objdata->unk14 = (s16) (objdata->unk14 + objdata->unk16);
        objdata->unk12 = (s16) (objdata->unk10 + objdata->unk14);
        if (mathRnd(1, 3) == 1) {
            return FSA_NEXT(4);
        }
        do {
            objdata->unk16 = mathRnd(-0x8000, 0x7FFF);
            temp_v1 = objdata->unk14 + objdata->unk16;
        } while (temp_v1 >= 0x8000 || temp_v1 < -0x8000);
        objdata->unk8 = objdata->unkC;
        objdata->unkC = mathRnd(500, 1200) * 0.01f;
        return FSA_NEXT(3);
    }
    return 0;
}

// offset: 0x2410 | func: 27
static s32 BassaltWeavel_aiState4(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    BassaltWeavel_Data* objdata;

    baddie = self->data;
    objdata = baddie->objdata;
    if (fsa->enteredLogicState) {
        objdata->unk19 = 7;
        objdata->unk0 = 0.0f;
        objdata->unk4 = 0.04f;
    }
    if (objdata->unk0 == 2.0f) {
        return FSA_NEXT(1);
    }
    return 0;
}

// offset: 0x247C | func: 28
static s32 BassaltWeavel_aiState5(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    BassaltWeavel_Data* objdata;
    s16 temp_v0;
    s32 var_a0;

    baddie = self->data;
    objdata = baddie->objdata;
    if (fsa->enteredLogicState) {
        temp_v0 = mathRnd(-8000, 8000);
        if (temp_v0 > 0) {
            temp_v0 = temp_v0 + 0x1388;
        } else {
            temp_v0 = temp_v0 - 0x1388;
        }
        objdata->unk19 = 1;
        objdata->unk0 = 0.0f;
        if (temp_v0 > 0) {
            var_a0 = temp_v0;
        } else {
            var_a0 = -temp_v0;
        }
        objdata->unk4 = ((var_a0 - 0x800) * 0.000032552085f * 0.02f) + 0.04f;
        objdata->unk10 = self->srt.yaw;
        objdata->unk12 = self->srt.yaw + temp_v0;
        objdata->unk14 = temp_v0;
        objdata->unk1A = 1;
    }
    if (objdata->unk0 == 2.0f) {
        return FSA_NEXT(1);
    }
    return 0;
}

// offset: 0x25A8 | func: 29
static s32 BassaltWeavel_func_25A8(Object* self, f32 x, f32 z) {
    Vec3f p2;
    TrackLineIntersectResult result;
    s32 _pad;
    s32 _pad2;
    Baddie* baddie;

    baddie = self->data;
    p2.x = x;
    p2.y = self->srt.transl.y + 10.0f;
    p2.z = z;
    return trackGetLineIntersect(&self->srt.transl, &p2, 20.0f, 0, &result, self, baddie->fsa.unk4.unk259, -1, 0, 0);
}

// offset: 0x2640 | func: 30
static s32 BassaltWeavel_aiState6(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    BassaltWeavel_Data* objdata;
    s16 sp36;
    s16 var_v1;
    s32 var_a0;
    Unk80009024* sp24;

    baddie = self->data;
    objdata = baddie->objdata;
    sp24 = &baddie->unk34C;
    bcopy(&self->srt.transl, &baddie->unk34C.unk0, sizeof(baddie->unk34C.unk0));
    bcopy(&fsa->target->srt.transl, &baddie->unk34C.unkC, sizeof(baddie->unk34C.unkC));
    objdata->unk1B = vox_func_80009024(&baddie->unk34C, &baddie->unk374);
    if (objdata->unk0 >= 2.0f) {
        if (fsa->target == NULL || ((baddie->unk3E2 * 2.5f) < fsa->targetDist) || (objdata->unk1B == 0)) {
            baddie->unk3B6 = 2;
            return FSA_NEXT(1);
        }

        if (BassaltWeavel_func_25A8(self, sp24->unk18.x, sp24->unk18.z) != 0) {
            baddie->unk3B6 = 2;
            return FSA_NEXT(1);
        }
    }

    if (((objdata->unk0 == 0.0f) || (objdata->unk0 == 2.0f)) && (objdata->unk4 == 0.0f)) {
        sp36 = mathAtan2f(self->srt.transl.x - sp24->unk18.x, self->srt.transl.z - sp24->unk18.z);
        var_v1 = mathDiffAngle((s16)(s32)sp36, self->srt.yaw);
        var_a0 = 1;
        var_v1 = var_v1 + 0x8000;
        if (sp24->unk24 != 0) {
            if ((var_v1 > -0xBB8) && (var_v1 < 0xBB8) && (fsa->targetDist < 31.5f)) {
                var_a0 = 0;
            }
        } else {
            if ((var_v1 > -0xBB8) && (var_v1 < 0xBB8) && (fsa->targetDist < 500.0f)) {
                var_a0 = 0;
            }
        }
        switch (var_a0) {
        case 0:
            return FSA_NEXT(7);
        case 1:
            objdata->unk19 = 1;
            /* fallthrough */
        default:
            var_v1 = mathDiffAngle(self->srt.yaw, sp36 + 0x8000) & 0xFFFF;
            CLAMP(var_v1, -9000, 9000);
            objdata->unk0 = 0.0f;
            objdata->unk4 = (((var_v1 > 0 ? var_v1 : -var_v1) - 0x800) * 0.000032552085f * 0.02f) + 0.04f;
            objdata->unk10 = self->srt.yaw;
            objdata->unk12 = self->srt.yaw + var_v1;
            objdata->unk14 = var_v1;
            objdata->unk1A = 1;
        }
    }
    return 0;
}

// offset: 0x29E4 | func: 31
static s32 BassaltWeavel_aiState7(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    s32 _pad;
    BassaltWeavel_Data* objdata;
    s16 new_var;
    s16 sp38;
    s32 _pad2;

    baddie = self->data;
    objdata = baddie->objdata;
    new_var = (u16)mathAtan2f(self->srt.transl.x - baddie->unk34C.unk18.x, self->srt.transl.z - baddie->unk34C.unk18.z);
    sp38 = mathDiffAngle(self->srt.yaw, new_var + 0x8000);
    if (fsa->enteredLogicState) {
        objdata->unk19 = 2;
        objdata->unk0 = 0.0f;
        objdata->unk4 = 0.05f;
        objdata->unk10 = self->srt.yaw;
        objdata->unk12 = objdata->unk10 + sp38;
        objdata->unk14 = sp38;
        objdata->unk1A = 0;
        if (BassaltWeavel_func_25A8(self, (Sinf(objdata->unk12) * 138.56638f) + self->srt.transl.x, (Cosf(objdata->unk12) * 138.56638f) + self->srt.transl.z) != 0) {
            baddie->unk3B6 = 2;
            return FSA_NEXT(1);
        }
    }
    objdata->unk14 = sp38;
    objdata->unk12 = objdata->unk10 + sp38;
    self->srt.yaw = objdata->unk10 + (objdata->unk14 * objdata->unk0);
    if (objdata->unk0 >= 1.0f) {
        objMove(self, Sinf(self->srt.yaw) * 9.0f * 7.0f * 0.5f, 0.0f, Cosf(self->srt.yaw) * 9.0f * 7.0f * 0.5f);
        objdata->unk19 = 0;
        objdata->unk0 = 0.0f;
        objdata->unk4 = 0.0f;
        return FSA_NEXT(8);
    }
    return 0;
}

// offset: 0x2C60 | func: 32
static s32 BassaltWeavel_aiState8(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    BassaltWeavel_Data* objdata;
    Unk80009024* temp2;
    s32 _pad;
    s16 temp_v0_2;
    s16 temp;

    baddie = self->data;
    objdata = baddie->objdata;
    if (fsa->enteredLogicState) {
        objdata->unk19 = 3;
        objdata->unk0 = 0.0f;
        objdata->unk4 = 0.03f;
        objdata->unk10 = self->srt.yaw;
        objdata->unk12 = self->srt.yaw;
        objdata->unk14 = 0;
        objdata->unk1A = 0;
    }
    if (objdata->unk0 >= 1.0f) {
        temp2 = &baddie->unk34C;
        objMove(self, Sinf(self->srt.yaw) * 75.56637f, 0.0f, Cosf(self->srt.yaw) * 75.56637f);
        temp = (u16)mathAtan2f(self->srt.transl.x - temp2->unk18.x, self->srt.transl.z - temp2->unk18.z);
        temp_v0_2 = (u16)mathDiffAngle(self->srt.yaw, temp + 0x8000);
        if ((temp_v0_2 < -0xBB8) || (temp_v0_2 > 0xBB8)) {
            objdata->unk19 = 0;
            objdata->unk0 = 0.0f;
            objdata->unk4 = 0.0f;
            return FSA_NEXT(9);
        }
        if (BassaltWeavel_func_25A8(self, (Sinf(self->srt.yaw) * 107.06637f) + self->srt.transl.x, (Cosf(self->srt.yaw) * 107.06637f) + self->srt.transl.z) != 0) {
            baddie->unk3B6 = 2;
            return FSA_NEXT(1);
        }
        objdata->unk0 -= 1.0f;
    }
    return 0;
}

// offset: 0x2E8C | func: 33
static s32 BassaltWeavel_aiState9(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    BassaltWeavel_Data* objdata;

    baddie = self->data;
    objdata = baddie->objdata;
    if (fsa->enteredLogicState) {
        objdata->unk19 = 4;
        objdata->unk0 = 0.0f;
        objdata->unk4 = 0.05f;
        objdata->unk10 = self->srt.yaw;
        objdata->unk12 = self->srt.yaw;
        objdata->unk14 = 0;
        objdata->unk1A = 0;
    }
    if (objdata->unk0 >= 1.0f) {
        objMove(self, Sinf(self->srt.yaw) * 9.0f * 7.0f * 0.5f, 0.0f, Cosf(self->srt.yaw) * 9.0f * 7.0f * 0.5f);
        objdata->unk19 = 0;
        objdata->unk0 = 0.0f;
        objdata->unk4 = 0.0f;
        return FSA_NEXT(6);
    }
    return 0;
}
