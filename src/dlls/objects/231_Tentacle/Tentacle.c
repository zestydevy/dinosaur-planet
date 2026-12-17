#include "dlls/engine/18_objfsa.h"
#include "dlls/engine/33_BaddieControl.h"
#include "dlls/objects/common/weapon.h"
#include "sys/main.h"
#include "sys/objects.h"
#include "sys/objprint.h"
#include "sys/objtype.h"
#include "sys/objlib.h"
#include "sys/objmsg.h"
#include "sys/rand.h"
#include "dll.h"

#include "prevent_bss_reordering.h"

// size: 0x10
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} Tentacle_Data_Unk0Unk;

// size: 0x100
typedef struct {
    Tentacle_Data_Unk0Unk unk0[15];
    s32 unkF0;
    s16 unkF4;
    s16 unkF6;
    s16 unkF8;
    s16 unkFA;
    s16 unkFC;
} Tentacle_Data_Unk0;

// size: 0x8
typedef struct {
    f32 unk0;
    u8 unk4;
    u8 unk5;
} Tentacle_Data_Unk300;

typedef struct {
    Tentacle_Data_Unk0 unk0[3];
    Tentacle_Data_Unk300 unk300[3*15];
    s32 unk468;
    u16 unk46C;
    s16 unk46E;
    s16 unk470;
    s16 unk472;
    s16 unk474;
    u8 unk476;
    u8 unk477_0 : 1;
    u8 unk477_1 : 1;
    u8 unk477_2 : 6;
    u8 unk478_0 : 7;
    u8 unk478_7 : 1;

    u8 _unk479[0x47A - 0x479];

    u16 unk47A;
    f32 unk47C;

    f32 unk480;
    f32 unk484;
    f32 unk488;
} Tentacle_Data;

/*0x0*/ static u32 data_0[] = {
    0x06050403, 0x02010000, 0x00000000, 0x00000000
};
/*0x10*/ static Texture* data_10 = NULL;
/*0x14*/ static f32 data_14 = 15.0f;
/*0x18*/ static f32 data_18 = 1.0f;

/*0x0*/ static ObjFSA_StateCallback bss_0[1];
/*0x8*/ static ObjFSA_StateCallback bss_8[3];
/*0x14*/ static Vtx* bss_14;
/*0x18*/ static s32 bss_18;
/*0x1C*/ static u8 _bss_1C[0x4];
/*0x20*/ static Tentacle_Data_Unk0 bss_20;

static s32 Tentacle_func_2724(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 Tentacle_func_27C8(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 Tentacle_func_280C(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 Tentacle_func_2868(Object* self, ObjFSA_Data* fsa, f32 updateRate);

// offset: 0x0 | func: 0
static void Tentacle_func_0(void) {
    bss_0[0] = Tentacle_func_2724;
    bss_8[0] = Tentacle_func_27C8;
    bss_8[1] = Tentacle_func_280C;
    bss_8[2] = Tentacle_func_2868;
}

// offset: 0x50 | ctor
void Tentacle_ctor(void* dll) {
    Tentacle_func_0();
}

// offset: 0x90 | dtor
void Tentacle_dtor(void* dll) {
    if (data_10 != NULL) {
        texFreeTexture(data_10);
    }
}

// offset: 0xDC | func: 1 | export: 0
void Tentacle_obj_Setup(Object* self, Baddie_Setup* setup, s32 reset) {
    s32 _pad;
    Baddie* baddie;
    Tentacle_Data* objdata;
    ModelInstance* modelInst;
    s32 var_a0;
    u8 var_s1;
    s32 var_s2;
    Tentacle_Data_Unk0* var_s1_2;

    baddie = self->data;
    var_s1 = 2;
    if (data_10 == NULL) {
        data_10 = texLoadTexture(0x463);
    }
    if (reset) {
        var_s1 |= 1;
    }
    dll_BaddieControl->setup(self, setup, baddie, 1, 3, 0x100, var_s1, 20.0f);
    objdata = baddie->objdata;
    bzero(objdata, sizeof(Tentacle_Data));
    objdata->unk46C = 0x2EE;
    objdata->unk46E = 0;
    objdata->unk470 = 0;
    objdata->unk472 = 0;
    objdata->unk476 = 1;
    if (setup->initialWeaponID <= 0) {
        setup->initialWeaponID = 1;
    }
    objdata->unk47C = setup->initialWeaponID * 0.05f;
    objdata->unk484 = objdata->unk47C * 0.15f;
    objdata->unk480 = 1.0f / objdata->unk47C;
    objdata->unk488 = 1.0f / objdata->unk484;
    self->srt.scale = objdata->unk484;
    if (!(setup->unk2B & 1)) {
        objdata->unk477_1 = 1;
    }
    objdata->unk478_0 = setup->unk28;
    self->objhitInfo->unk2C = 500.0f;
    self->objhitInfo->unk30 = 500.0f;
    self->animCallback = NULL;
    self->visRadius = 200.0f;
    var_s1_2 = objdata->unk0;
    var_s2 = 3;
    while (var_s2--) {
        var_s1_2->unkF0 = 0;
        var_s1_2->unkF4 = mathRnd(0, 0xFFFF);
        var_s1_2->unkF6 = mathRnd(450, 1000);
        var_s1_2->unkF8 = 0;
        var_s1_2->unkFA = 0;
        var_s1_2->unkFC = 0;
        var_a0 = 15;
        while (var_a0--) {
            var_s1_2->unk0[var_a0].unk0 = self->srt.transl.x;
            var_s1_2->unk0[var_a0].unk4 = self->srt.transl.y + 15.0f;
            var_s1_2->unk0[var_a0].unk8 = self->srt.transl.z;
        }

        var_s1_2 += 1;
    }
    objAnimSet(self, 0, 0.0f, 0);
    baddie->fsa.animState = 0;
    baddie->fsa.logicState = 0;
    baddie->unk3B6 = 0;
    baddie->unk3B4 = 0;
    baddie->fsa.unk4.mode = 0;
    func_800267A4(self);
    self->modelInstIdx = 0;
    self->objhitInfo->unkA0 = 0;
    modelInst = self->modelInsts[self->modelInstIdx];
    mod_func_8001AF04(modelInst, 0, 1, 0.0f, 0, 0);
    mod_func_8001AFCC(modelInst, 0, 0.0f);
}

// offset: 0x3F8 | func: 2
static f32 Tentacle_func_3F8(s16 arg0, s16 arg1, u16 arg2) {
    s16 sp26 = mathDiffAngle(arg0, arg1);
    return ((Sinf((arg2 >> 1) + 0xC000) + 1.0f) * 0.5f * sp26) + arg0;
}

// offset: 0x49C | func: 3
static void Tentacle_func_49C(Object* self, Tentacle_Data_Unk0* arg1) {
    Baddie* baddie;
    Tentacle_Data* objdata;
    s32 new_var;
    f32 temp_fs1;
    s16 temp_ft3;
    s32 var_s5;
    Tentacle_Data_Unk0Unk* var_s3;
    s32 var_v0;
    s32 temp;

    baddie = self->data;
    objdata = baddie->objdata;
    var_s5 = 15;
    var_s3 = arg1->unk0;
    while (var_s5--) {
        temp = arg1 - objdata->unk0;
        new_var = 15 - var_s5;
        var_v0 = objdata->unk468 - (0x708 * new_var);
        if (var_v0 < 0) {
            var_v0 = 0;
        }
        if (var_v0 > 0xFFFF) {
            var_v0 = 0xFFFF;
        }
        arg1->unkF8 = Tentacle_func_3F8(objdata->unk470, objdata->unk472, var_v0);
        arg1->unkF8 += 0x5555 * temp;
        temp_ft3 = (Sinf(arg1->unkF4 + (-0x1147 * new_var)) * 2000.0f) + 5900.0f;
        temp_fs1 = new_var * 12.0f * data_18 * objdata->unk47C;
        var_s3->unk0 = (Cosf(temp_ft3) * Sinf(arg1->unkF8) * temp_fs1) + self->srt.transl.x;
        var_s3->unk4 = (self->srt.transl.f[1] + Sinf(temp_ft3) * temp_fs1) + (data_14 * objdata->unk47C);
        var_s3->unk8 = (Cosf(temp_ft3) * Cosf(arg1->unkF8) * temp_fs1) + self->srt.transl.z;
        var_s3->unkC = (Sinf(objdata->unk474 + (0x2225 * new_var)) + 3.0f) * Sinf(0x666 * var_s5);
        var_s3++;
    } 
}

// offset: 0x788 | func: 4
static void Tentacle_func_788(Object* self, Tentacle_Data_Unk0* arg1) {
    Baddie* baddie;
    Tentacle_Data* objdata;
    Tentacle_Data_Unk0Unk* var_s3;
    s32 new_var;
    f32 temp_fs1;
    s16 var_s0_2;
    s16 var_s1;
    s32 var_fp;
    s32 var_s0;
    s32 sp7C;

    baddie = self->data;
    objdata = baddie->objdata;
    var_fp = 15;
    var_s3 = arg1->unk0;
    while (var_fp--) {
        sp7C = (arg1 - objdata->unk0);
        new_var = 15 - var_fp;
        var_s0 = objdata->unk468 - (0x708 * new_var);
        if (var_s0 < 0) {
            var_s0 = 0;
        }
        if (var_s0 > 0xFFFF) {
            var_s0 = 0xFFFF;
        }
        var_s1 = Tentacle_func_3F8(objdata->unk470, objdata->unk472, var_s0);
        var_s1 += 0x5555 * sp7C;
        if (sp7C == bss_18) {
            var_s1 += Sinf(var_s0 * 2) * 1000.0f;
            var_s0_2 = ((Cosf(var_s0 * 4) * -0.5f) + 0.5f) * 2000.0f;
            var_s0_2 -= (new_var * 0x14D) - 0x1383;
        } else {
            var_s0_2 = (Sinf(arg1->unkF4 + (new_var * -0x1147)) * 2000) + 5900.0f;
        }
        arg1->unkF8 = var_s1;
        temp_fs1 = new_var * 12.0f * data_18 * objdata->unk47C;
        var_s3->unk0 = self->srt.transl.x + (Cosf(var_s0_2) * Sinf(arg1->unkF8) * temp_fs1);
        var_s3->unk4 = self->srt.transl.y + (Sinf(var_s0_2) * temp_fs1) + (data_14 * objdata->unk47C);
        var_s3->unk8 = self->srt.transl.z + (Cosf(var_s0_2) * Cosf(arg1->unkF8) * temp_fs1);
        var_s3->unkC = (Sinf(objdata->unk474 + (0x2225 * new_var)) + 3.0f) * Sinf(0x666 * var_fp);
        var_s3 += 1;
    }
}

// offset: 0xB60 | func: 5
static void Tentacle_func_B60(Tentacle_Data_Unk0* arg0, Tentacle_Data_Unk0* arg1, s32 arg2) {
    s32 var_a0;
    Tentacle_Data_Unk0Unk* var_v1;
    Tentacle_Data_Unk0Unk* var_a3;
    f32 sp20;

    sp20 = (f32) arg2 / 100000.0f;
    var_v1 = arg1->unk0;
    var_a3 = arg0->unk0;
    var_a0 = 15;
    arg1->unkF8 += ((s16)(s32)mathDiffAngle(arg0->unkF8, arg1->unkF8) * sp20);
    while (var_a0--) {
        var_v1->unk0 += ((var_a3->unk0 - var_v1->unk0) * sp20);
        var_v1->unk4 += ((var_a3->unk4 - var_v1->unk4) * sp20);
        var_v1->unk8 += ((var_a3->unk8 - var_v1->unk8) * sp20);
        var_v1->unkC += ((var_a3->unkC - var_v1->unkC) * sp20);
        var_v1 += 1;
        var_a3 += 1;
    }
}

// offset: 0xC8C | func: 6
static void Tentacle_func_C8C(Object* self) {
    ModelInstance* modelInst;
    Model* model;
    Object* player;
    Tentacle_Data* objdata;
    Tentacle_Data_Unk0* var_s2_2;
    Tentacle_Data_Unk0* var_s2_3;
    Tentacle_Data_Unk0Unk* var_v0;
    s16 temp_s6;
    s32 var_s4;
    s32 var_v1_2;
    s32 var_a0;
    s32 var_a3;
    s32 var_s5;
    s32 var_s5_2;
    s32 var_v1;
    s32 var_v1_3;
    s32 var_a1;
    Baddie* baddie;

    baddie = self->data;
    objdata = baddie->objdata;
    modelInst = self->modelInsts[self->modelInstIdx];
    model = modelInst->model;
    player = objGetPlayer();
    objdata->unk474 -= (gUpdateRate * 0x5DC);
    data_14 = (Sinf(objdata->unk474) * -3.0f) + 15.0f;
    var_v1 = objdata->unk468 < 0xFFFF ? objdata->unk468 : 0xFFFF;
    objdata->unk46E = Tentacle_func_3F8(objdata->unk470, objdata->unk472, var_v1);
    self->srt.yaw = 0;
    objdata->unk468 += (objdata->unk46C * gUpdateRate);
    if ((objdata->unk468 + (objdata->unk46C * gUpdateRate)) > 0x186A0) {
        if (baddie->fsa.logicState == 2) {
            if (player != NULL) {
                temp_s6 = mathAtan2f(self->srt.transl.x - player->srt.transl.x, self->srt.transl.z - player->srt.transl.z) + 0x8000;
                var_s4 = 0x7FFFFFFF;
                var_s5 = 3;
                while (var_s5--) {
                    var_v1_2 = mathDiffAngle(objdata->unk0[var_s5].unkF8, temp_s6);
                    if (var_v1_2 < 0) {
                        var_v1_2 = -var_v1_2;
                    }
                    if (var_v1_2 < var_s4) {
                        var_s4 = var_v1_2;
                        bss_18 = var_s5;
                    }
                }
                if (objdata->unk476 == 1) {
                    objdata->unk476 = 3;
                } else {
                    objdata->unk476 = 2;
                }
                objdata->unk470 = (s16) objdata->unk46E;
                objdata->unk472 = (s16) (temp_s6 - (bss_18 * 0x5555));
            }
        } else {
            if (objdata->unk476 == 2) {
                objdata->unk476 = 4;
            } else {
                objdata->unk476 = 1;
            }
            objdata->unk470 = objdata->unk46E;
            if (1) { } if (1) { } if (1) { } if (1) { } // @fake
            objdata->unk472 = mathRnd(0, 0xFFFF);
        }
        objdata->unk468 = 0;
    }
    var_s5 = 3;
    var_s2_2 = objdata->unk0;
    while (var_s5--) {
        var_s2_2->unkF4 += var_s2_2->unkF6 * gUpdateRate;
        switch (objdata->unk476) {
        case 1:
            Tentacle_func_49C(self, var_s2_2);
            break;
        case 2:
            Tentacle_func_788(self, var_s2_2);
            break;
        case 3:
            Tentacle_func_788(self, var_s2_2);
            bcopy(var_s2_2, &bss_20, sizeof(bss_20));
            Tentacle_func_49C(self, var_s2_2);
            Tentacle_func_B60(&bss_20, var_s2_2, objdata->unk468);
            break;
        case 4:
            Tentacle_func_49C(self, var_s2_2);
            bcopy(var_s2_2, &bss_20, sizeof(bss_20));
            Tentacle_func_788(self, var_s2_2);
            Tentacle_func_B60(&bss_20, var_s2_2, objdata->unk468);
            break;
        }
        var_s2_2 += 1;
    }

    var_v1_3 = 1;
    // @fake: var_a3
    for (var_a3 = 0, var_s2_2 = objdata->unk0; var_a3 < (s32)(sizeof(Tentacle_Data_Unk0) * 3); var_a3 += sizeof(Tentacle_Data_Unk0)) {
        var_v0 = var_s2_2->unk0;
        for (var_a0 = 0; var_a0 < 15; var_a0++, var_v0++) {
            var_v0->unkC = var_v0->unkC * objdata->unk47C;
            model->hitSpheres[var_v1_3].x = (var_v0->unk0 - self->srt.transl.x) * objdata->unk488;
            model->hitSpheres[var_v1_3].y = (var_v0->unk4 - self->srt.transl.y) * objdata->unk488;
            model->hitSpheres[var_v1_3].z = (var_v0->unk8 - self->srt.transl.z) * objdata->unk488;
            model->hitSpheres[var_v1_3].unk2 = (var_v0->unkC * 25.0f) + 20.0f;
            model->hitSpheres[var_v1_3].unkC = var_v1_3;
            model->hitSpheres[var_v1_3].unkD = 1;
            model->hitSpheres[var_v1_3].unkA = 0;
            var_v1_3 += 1;
        }
        var_s2_2++;
    }
}

// offset: 0x1314 | func: 7
static void Tentacle_func_1314(Object* self, Object* player) {
    objSendMesg(player, MSG_Hurt_Player_Knock_Down_Reverse, self, /*damage*/(ObjMesg)1);
}

// offset: 0x1360 | func: 8 | export: 1
void Tentacle_obj_Control(Object* self) {
    /*0x120*/ static SRT bss_120;
    s16 sp88[] = {0x0206, 0x0167, 0x0165, 0x0206};
    Baddie_Setup* setup;
    Baddie* baddie;
    Tentacle_Data* objdata;
    s32 var_v1;
    Object* player;
    ModelInstance* modelInst;
    Object* sp6C;
    Vec3f sp60;
    s32 var_t0;
    s32 sp5C;

    baddie = self->data;
    setup = (Baddie_Setup*)self->setup;
    objdata = baddie->objdata;
    player = objGetPlayer();
    modelInst = self->modelInsts[self->modelInstIdx];
    if ((self->unkDC == 0) && (player != NULL)) {
        if (self->unkE0 == 0) {
            self->srt.transl.x = setup->base.x;
            self->srt.transl.y = setup->base.y;
            self->srt.transl.z = setup->base.z;
            gDLL_3_Animation->vtbl->start_obj_sequence(setup->unk2E, self, -1);
            self->unkE0 = 1;
            return;
        }
        if (dll_BaddieControl->func11(self, baddie, 0) != 0) {
            if ((!objdata->unk477_0) && (objRegisterTouchCallback(self, player, Tentacle_func_1314) != 0)) {
                objdata->unk477_0 = 1;
            }
            if (objdata->unk47A != 0) {
                if (gUpdateRateF < objdata->unk47A) {
                    objdata->unk47A -= gUpdateRateF;
                    if (data_18 > 0.0f) {
                        data_18 -= 0.05f;
                    }
                } else {
                    objdata->unk47A = 0;
                }
            } else {
                if (mathRnd(0, 0xA) == 0) {
                    dll_amSfx->Play(self, SOUND_B07, MAX_VOLUME, NULL, NULL, 0, NULL);
                }
                if (data_18 < 1.0f) {
                    data_18 += 0.05f;
                }
            }
            mod_func_8001AFCC(modelInst, 0, (Sinf(objdata->unk474) * 0.5f) + 0.5f);
            Tentacle_func_C8C(self);
            if (baddie->unk3B4 == 0) {
                sp6C = dll_BaddieControl->func17(self, &baddie->fsa, baddie->unk3E2, 0x8000);
                if (sp6C != NULL) {
                    dll_BaddieControl->func9(self, &baddie->fsa, &baddie->unk34C, baddie->unk39E, NULL, 0, 0, 0, -1);
                    baddie->fsa.unk33D = 0;
                    baddie->unk3B6 = 1;
                    baddie->unk3B4 = 2;
                    baddie->fsa.target = sp6C;
                }
            } else {
                if (dll_BaddieControl->func16(self, &baddie->fsa, baddie->unk3E2 * 1.2f, 1) != 0) {
                    baddie->fsa.target = NULL;
                    baddie->fsa.unk33D = 0;
                    baddie->unk3B6 = 2;
                    baddie->unk3B4 = 0;
                }
            }
            if (baddie->fsa.target != NULL) {
                sp60.f[0] = baddie->fsa.target->globalPosition.x - self->globalPosition.x;
                sp60.f[1] = baddie->fsa.target->globalPosition.y - self->globalPosition.y;
                sp60.f[2] = baddie->fsa.target->globalPosition.z - self->globalPosition.z;
                baddie->fsa.targetDist = sqrtf(SQ(sp60.f[0]) + SQ(sp60.f[1]) + SQ(sp60.f[2]));
            }
            dll_BaddieControl->func20(self, &baddie->fsa, &baddie->unk34C, baddie->unk39E, NULL, 0, 0, 0);
            if ((baddie->fsa.hitpoints > 0) && (dll_BaddieControl->check_hit(self, &baddie->fsa, &baddie->unk34C, baddie->unk39E, NULL, NULL, 1, &baddie->unk3A8, &bss_120) != 0)) {
                objdata->unk47A = objdata->unk478_0 * 60;
                var_v1 = ((DLL_IWeapon*)player->linkedObject->dll)->vtbl->func19(player->linkedObject);
                if (var_v1 >= 4) {
                    var_v1 = 3;
                }
                bss_120.scale = sp88[var_v1];
                dll_partfx->spawn(self, PARTICLE_323, &bss_120, PARTFXFLAG_200000 | PARTFXFLAG_1, -1, NULL);
                bss_120.transl.x -= self->srt.transl.x;
                bss_120.transl.y -= self->srt.transl.y;
                bss_120.transl.z -= self->srt.transl.z;
                bss_120.scale = sp88[var_v1];
                var_t0 = 4;
                while (var_t0--) {
                    dll_partfx->spawn(self, PARTICLE_324, & bss_120, PARTFXFLAG_2, -1, NULL);
                }
                dll_amSfx->Play(self, SOUND_B06, MAX_VOLUME, NULL, NULL, 0, NULL);
            }
            dll_BaddieControl->func10(self, &baddie->fsa, 0.0f, -1);
            baddie->unk3AC = self->animObj;
            self->animObj = NULL;
            gDLL_18_objfsa->vtbl->tick(self, &baddie->fsa, gUpdateRateF, gUpdateRateF, bss_0, bss_8);
            self->animObj = baddie->unk3AC;
        }
    }
}

// offset: 0x1B1C | func: 9 | export: 2
void Tentacle_obj_Update(Object* self) { }

// offset: 0x1B28 | func: 10
#ifndef NON_MATCHING
void Tentacle_func_1B28(Object* self, Tentacle_Data_Unk0Unk* arg1, Gfx** gdl, Mtx** mtxs, s32 arg4, s32 arg5);
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/231_Tentacle/Tentacle_func_1B28.s")
#else
// stack: https://decomp.me/scratch/MQgwj
void Tentacle_func_1B28(Object* self, Tentacle_Data_Unk0Unk* arg1, Gfx** gdl, Mtx** mtxs, s32 arg4, s32 arg5) {
    Tentacle_Data_Unk0Unk* temp_v0_2;
    MtxF* sp98;
    f32 var_fv0;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f32 var_fv1;
    f32 sp70[2];
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    s16 sp5E;
    Vtx* sp58;
    Vtx* sp40;
    f32 temp;
    f32 temp2;
    f32 temp3;

    sp98 = camGetViewMtx();
    temp_v0_2 = arg1 + 1;
    mathMtxXFMF(sp98, arg1->unk0 - gWorldX, arg1->unk4, arg1->unk8 - gWorldZ, &sp90, &sp8C, &sp88);
    mathMtxXFMF(sp98, temp_v0_2->unk0 - gWorldX, temp_v0_2->unk4, temp_v0_2->unk8 - gWorldZ, &sp84, &sp80, &sp7C);
    if ((sp88 > -10.0f) && (sp7C > -10.0f)) {
        return;
    }

    if (sp88 > -10.0f) {
        sp90 += (sp84 - sp90) * ((-10.0f - sp88) / (sp7C - sp88));
        sp8C += (sp80 - sp8C) * ((-10.0f - sp88) / (sp7C - sp88));
        sp88 = -10.0f;
    } else if (sp7C > -10.0f) {
        sp84 += (sp90 - sp84) * ((-10.0f - sp7C) / (sp88 - sp7C));
        sp80 += (sp8C - sp80) * ((-10.0f - sp7C) / (sp88 - sp7C));
        sp7C = -10.0f;
    }

    if ((camWorldToScreen(sp90, sp8C, sp88, &sp6C, &sp68, FALSE) == 0) || (camWorldToScreen(sp84, sp80, sp7C, &sp64, &sp60, FALSE) == 0)) {
        return;
    }

    sp70[1] = sp64 - sp6C;
    sp70[0] = sp60 - sp68;
    if ((SQ(sp70[0]) + SQ(sp70[1])) > 0.0f) {
        temp2 = (arg1->unkC * 3.0f) / sqrtf(SQ(sp70[0]) + SQ(sp70[1]));
        sp70[1] *= temp2;
        sp70[0] *= temp2;
    }
    temp = ((15 - arg5) / 15.0f);
    mathMtxXFMF(sp98, arg1->unk0 - gWorldX, arg1->unk4, arg1->unk8 - gWorldZ, &sp90, &sp8C, &sp88);
    temp3 = sp70[1];
    temp2 = sp70[0];
    sp5E = Arctanf(temp3, temp2) & 0xFFFF;
    var_fv1 = sp70[1];
    var_fv0 = sp70[0];
    sp58 = &bss_14[(arg4 * 15 + arg5) * 2];
    sp40 = sp58 + 1;
    sp58->v.ob[0] = sp90 + var_fv0;
    sp58->v.ob[1] = sp8C + var_fv1;
    sp58->v.ob[2] = sp88;
    sp40->v.ob[0] = sp90 - var_fv0;
    sp40->v.ob[1] = sp8C - var_fv1;
    sp40->v.ob[2] = sp88;
    sp58->v.tc[0] = 512.0f - (Sinf(sp5E + 0x8000) * 430.0f);
    sp40->v.tc[0] = 0x200;
    sp58->v.tc[1] = 512.0f - (Cosf(sp5E + 0x8000) * 430.0f);
    sp40->v.tc[1] = 0x200;
    sp58->v.cn[0] = ((29.0f * (temp)) + 59.0f);
    sp58->v.cn[1] = ((61.0f * (temp)) + 123.0f);
    sp58->v.cn[2] = ((10.0f * (temp)) + 21.0f);
    sp58->v.cn[3] = ((207.0f * (temp)) + 48.0f);
    sp40->v.cn[0] = ((29.0f * (temp)) + 59.0f);
    sp40->v.cn[1] = ((61.0f * (temp)) + 123.0f);
    sp40->v.cn[2] = ((10.0f * (temp)) + 21.0f);
    sp40->v.cn[3] = ((207.0f * (temp)) + 48.0f);
    if (arg5 < 13) {
        gSPForceMatrix((*gdl)++, OS_PHYSICAL_TO_K0(camGetRSPProjectionMtx()));
        gSPVertex((*gdl)++, OS_PHYSICAL_TO_K0(sp58), 4, 0);
        gSP2Triangles2((*gdl)++, 0, 1, 2, 0, 1, 3, 2, 0);
    }
}
#endif

// offset: 0x2300 | func: 11
#ifndef NON_MATCHING
void Tentacle_func_2300(Object* self, Gfx** gdl, Mtx** mtxs, Vtx** vtxs);
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/231_Tentacle/Tentacle_func_2300.s")
#else
void Tentacle_func_2300(Object* self, Gfx** gdl, Mtx** mtxs, Vtx** vtxs) {
    Baddie* baddie;
    Tentacle_Data* objdata;
    f32 temp_fv0;
    s32 var_s3;
    s32 var_v1;
    s32 var_s2;
    s32 var_s5;
    u8 temp_t2;
    Tentacle_Data_Unk300* var_s0;
    Tentacle_Data_Unk300* sp50;
    Tentacle_Data_Unk0Unk* temp;

    baddie = self->data;
    objdata = baddie->objdata;
    sp50 = objdata->unk300;
    var_s3 = 0;
    bss_14 = *vtxs;
    *vtxs = bss_14 + (30 * 3);
    var_s0 = sp50;
    for (var_s5 = 0; var_s5 < 3; var_s5++) {
        temp = objdata->unk0[var_s5].unk0;
        var_s2 = 0;
        while (var_s2 < 15) {
            temp_fv0 = camGetAngleToPoint(
                temp->unk0, 
                temp->unk4, 
                temp->unk8
            );
            var_s0->unk5 = var_s2;
            var_s0->unk0 = -temp_fv0;
            var_s0->unk4 = var_s5;
            var_s0 += 1;
            var_s3 += 1;
            var_s2++;
            temp++;
        }
    }
    
    if (var_s3 == 0) {
        return;
    }

    do {
        var_v1 = FALSE;
        var_s2 = var_s3 - 1;
        var_s0 = sp50;
        while (var_s2-- > 0) {
            if (var_s0->unk0 < (var_s0 + 1)->unk0) {
                temp_fv0 = var_s0->unk0;
                temp_t2 = (var_s0)->unk4;
                var_s0->unk4 = (var_s0 + 1)->unk4;
                (var_s0 + 1)->unk4 = temp_t2;

                temp_t2 = var_s0->unk5;
                var_s0->unk5 = (var_s0 + 1)->unk5;
                (var_s0 + 1)->unk5 = temp_t2;

                var_s0->unk0 = (var_s0 + 1)->unk0;
                (var_s0 + 1)->unk0 = temp_fv0;
                
                var_v1 = TRUE;
            }
            var_s0 += 1;
        }
    } while (var_v1 != FALSE);

    gDPPipeSync((*gdl)++);
    if (objdata->unk477_1) {
        texDPTextures(gdl, data_10, NULL, 
            RENDER_NO_CULL | RENDER_UNK10 | RENDER_SEMI_TRANSPARENT | RENDER_Z_COMPARE | RENDER_ANTI_ALIASING, 
            0, FALSE, TRUE);
    } else {
        texDPTextures(gdl, data_10, NULL, 
            RENDER_NO_CULL | RENDER_Z_COMPARE | RENDER_ANTI_ALIASING, 
            0, FALSE, TRUE);
    }
    gDPPipeSync((*gdl)++);

    var_s0 = sp50;
    var_s2 = var_s3 - 1;
    if ((var_s3 - 2) != -2) {
        do {
            if (var_s0->unk5 < 14) {
                Tentacle_func_1B28(self, &objdata->unk0[var_s0->unk4].unk0[var_s0->unk5], gdl, mtxs, var_s0->unk4, var_s0->unk5);
            }
            var_s0 += 1;
        } while (var_s2--);
    }

    gDPPipeSync((*gdl)++);
}
#endif

// offset: 0x25A8 | func: 12 | export: 3
#ifndef NON_MATCHING
void Tentacle_obj_Print(Object* self, Gfx** gdl, Mtx** mtxs, Vtx** vtxs, DLTri** pols, s8 visibility);
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/231_Tentacle/Tentacle_obj_Print.s")
#else
void Tentacle_obj_Print(Object* self, Gfx** gdl, Mtx** mtxs, Vtx** vtxs, DLTri** pols, s8 visibility) {
    if ((visibility != 0) && (self->unkDC == 0)) {
        objprintDrawModel(self, gdl, mtxs, vtxs, pols, 1.0f);
        if (data_18 > 0.0f) {
            Tentacle_func_2300(self, gdl, mtxs, vtxs);
        }
    }
}
#endif

// offset: 0x265C | func: 13 | export: 4
void Tentacle_obj_Free(Object* self, s32 onlySelf) {
    Baddie* baddie = self->data;

    objFreeObjectType(self, OBJTYPE_Baddie);
    if (self->linkedObject != NULL) {
        objFreeObject(self->linkedObject);
        self->linkedObject = NULL;
    }
    dll_BaddieControl->free(self, baddie, 0);
}

// offset: 0x2700 | func: 14 | export: 5
u32 Tentacle_obj_GetModelFlags(Object* self) {
    return MODFLAGS_NONE;
}

// offset: 0x2710 | func: 15 | export: 6
u32 Tentacle_obj_GetDataSize(Object* self, u32 offsetAddr) {
    return sizeof(Baddie) + sizeof(Tentacle_Data);
}

// offset: 0x2724 | func: 16
static s32 Tentacle_func_2724(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    fsa->unk341 = 1;
    if (fsa->enteredAnimState) {}
    if (fsa->enteredAnimState) {
        func_8002674C(self);
    }
    func_80026128(self, 0xA, 1, -1);
    self->objhitInfo->unk5D = 0xA;
    self->objhitInfo->unk5E = 1;
    func_80028D2C(self);
    return 0;
}

// offset: 0x27C8 | func: 17
static s32 Tentacle_func_27C8(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    if (fsa->target != NULL) {
        fsa->animState = 0;
        fsa->unk27C = 0.0f;
        fsa->unk278 = 0.0f;
        return FSA_NEXT(1);
    }
    return 0;
}

// offset: 0x280C | func: 18
static s32 Tentacle_func_280C(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie = self->data;

    if (fsa->targetDist < baddie->unk3E2) {
        return FSA_NEXT(2);
    }
    return 0;
}

// offset: 0x2868 | func: 19
static s32 Tentacle_func_2868(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie = self->data;

    if ((baddie->unk3E2 * 1.2f) < fsa->targetDist) {
        return FSA_NEXT(1);
    }
    return 0;
}

/*0x0*/ static const char str_0[] = "New State [%s]\n";
/*0x10*/ static const char str_10[] = "normalState";
/*0x1C*/ static const char str_1C[] = "New AI State [%s]\n";
/*0x30*/ static const char str_30[] = "aiTop";
/*0x38*/ static const char str_38[] = "New AI State [%s]\n";
/*0x4C*/ static const char str_4C[] = "aiIdle";
/*0x54*/ static const char str_54[] = "New AI State [%s]\n";
/*0x68*/ static const char str_68[] = "aiFlailAtPlayer";
