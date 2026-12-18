#include "dlls/objects/common/sidekick.h"
#include "dlls/objects/210_player.h"
#include "dlls/objects/735_DRbullet.h"
#include "game/objects/object.h"
#include "game/objects/object_id.h"
#include "game/objects/setups/103.h"
#include "game/objects/setups/51_Generic.h"
#include "sys/dll.h"
#include "sys/gfx/modgfx.h"
#include "sys/objanim.h"
#include "sys/objprint.h"
#include "sys/objtype.h"
#include "sys/objlib.h"
#include "sys/print.h"
#include "dll.h"

/** @file official filename: DRlaserturret.c */

// probably a HeadAnimation?
// size: 0x24
typedef struct {
    u8 _unk0[0x14 - 0x0];
    s16 unk14; // headGoalAngle?
    u8 _unk16[0x24 - 0x16];
} DRLaserTurret_Data_Unk34;

typedef struct {
    Object* bullets[5];
    Object* lastHitBy;
    Vec3f unk18;
    s32 dtime; // distract timer
    u8 isDead : 1;
    u8 unk28_1 : 1;
    u32 timer;
    u32 unk30;
    DRLaserTurret_Data_Unk34 unk34[2];
    s8 health;
    u8 unk7D_0 : 1;
    u8 targetTooClose : 1;
} DRLaserTurret_Data;

static Object* DRLaserTurret_getTarget(Object* self, s32* dtime);
static s32 DRLaserTurret_rotateHead(Object* self, Object* target, DRLaserTurret_Data_Unk34* arg2, s32 maxAngle);
static s32 DRLaserTurret_shootBullet(Object* self, Object* target, f32 speed, Vec3f* srcPos);
static Object* DRLaserTurret_createBullet(Object* self);
static void DRLaserTurret_doTexAnim(Object* self, s32 anim);

// offset: 0x0 | ctor
void DRLaserTurret_ctor(void* dll) { }

// offset: 0xC | dtor
void DRLaserTurret_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
void DRLaserTurret_obj_Setup(Object* self, Generic_Setup* setup, s32 reset) {
    DRLaserTurret_Data* objdata;
    s32 i;

    objdata = self->data;
    objdata->health = 5;
    func_8002674C(self);
    if (mainGetBits(setup->bitA) != 0) {
        self->srt.flags |= OBJFLAG_INVISIBLE;
        objDisable(self);
        func_800267A4(self);
    }
    objAddObjectType(self, OBJTYPE_Baddie);
    if (self->id != OBJ_DR_LaserCannon) {
        objAnimSet(self, 3, 1.0f, 0);
    }
    if (reset == 0) {
        for (i = 0; i < 5; i++) {
            objdata->bullets[i] = DRLaserTurret_createBullet(self);
        }
    }
    self->srt.yaw = setup->yaw << 8;
    objdata->dtime = 600;
}

// offset: 0x16C | func: 1 | export: 1
void DRLaserTurret_obj_Control(Object* self) {
    Object* target;
    DRLaserTurret_Data* objdata;
    s32 _pad;
    Generic_Setup* setup;
    f32 targDist;
    Object* sidekick;

    objdata = self->data;
    setup = (Generic_Setup*)self->setup;
    if (objdata->isDead) {
        self->srt.flags |= OBJFLAG_INVISIBLE;
        objDisable(self);
        func_800267A4(self);
    } else {
        target = DRLaserTurret_getTarget(self, &objdata->dtime);
        if (target != NULL) {
            targDist = vec3DistanceXZ(&target->globalPosition, &self->globalPosition);
            objdata->timer += gUpdateRate;
            if (targDist < setup->genericA) {
                if ((objGetSidekick() != target) && (self->id == OBJ_DR_LaserCannon)) {
                    if (!objdata->targetTooClose && (targDist < 150.0f)) {
                        dll_anim->start_obj_sequence(4, self, -1);
                        objdata->targetTooClose = TRUE;
                        return;
                    }
                    if (objdata->targetTooClose && (targDist > 170.0f)) {
                        dll_anim->start_obj_sequence(3, self, -1);
                        objdata->targetTooClose = FALSE;
                        return;
                    }
                }
                if (!objdata->targetTooClose) {
                    if (self->id == OBJ_DR_LaserCannon) {
                        DRLaserTurret_doTexAnim(self, 0);
                    }
                    if (!objdata->unk28_1) {
                        dll_anim->start_obj_sequence(1, self, -1);
                        objdata->unk28_1 = TRUE;
                        return;
                    }
                    if ((u32)(setup->type * 4) < objdata->timer) {
                        if (setup->genericB == 360 || M_ABS(objAngleToObjectXZ(self, target, NULL)) < (s16)(setup->genericB * 182.04f)) {
                            dll_amSfx->Play(self, SOUND_84A, MAX_VOLUME, NULL, NULL, 0, NULL);
                            DRLaserTurret_shootBullet(self, target, 6.0f, &objdata->unk18);
                            objAnimSet(self, 0, 0.0f, 0);
                            dll_amSfx->Play(self, SOUND_84B, MAX_VOLUME, NULL, NULL, 0, NULL);
                            objdata->timer = 0;
                        }
                    }
                    if (DRLaserTurret_rotateHead(self, target, objdata->unk34, setup->genericB) && !dll_amSfx->IsPlaying(objdata->unk30)) {
                        dll_amSfx->Play(self, SOUND_850, 0x64, &objdata->unk30, NULL, 0, NULL);
                    }
                }
            } else if (objdata->unk28_1) {
                dll_anim->start_obj_sequence(2, self, -1);
                objdata->unk28_1 = FALSE;
            }
        }
        diPrintf(" Turret Timer %i ", objdata->timer);
        sidekick = objGetSidekick();
        if (sidekick != NULL) {
            ((DLL_ISidekick*)sidekick->dll)->vtbl->EnableCommand(sidekick, Sidekick_Command_INDEX_2_Distract);
        }
        objAnimAdvance(self, 0.018f, gUpdateRateF, NULL);
    }
}

// offset: 0x69C | func: 2 | export: 2
void DRLaserTurret_obj_Update(Object* self) {
    DRLaserTurret_Data* objdata = self->data;
    s32 damageType;
    s32 damage;
    s16 sp50[] = {15, 20}; // @bug: modgfx 180 expects 3 s16s
    DLL_IModgfx* modgfx;
    Object* sidekick;
    Object* hitBy;
    Generic_Setup* setup;
    SRT sp28;

    sidekick = objGetSidekick();
    setup = (Generic_Setup*)self->setup;
    bzero(&sp28, sizeof(SRT));
    if (!objdata->isDead) {
        damageType = func_80025F40(self, &hitBy, NULL, &damage);
        if (damageType != 0) {
            STUBBED_PRINTF(" HHITS %i %i ", damageType, damage);
        }
        if ((damageType == Damage_Type_Explosion) && (hitBy != objdata->lastHitBy)) {
            objdata->lastHitBy = hitBy;
            objdata->health -= damage;
            if (objdata->health <= 0) {
                objdata->isDead = TRUE;
                mainSetBits(setup->bitA, 1);
                if (sidekick != NULL) {
                    ((DLL_ISidekick*)sidekick->dll)->vtbl->Func21(sidekick, 0, 0);
                }
                modgfx = dllLoad(DLL_ID_180, 1);
                modgfx->vtbl->Spawn(self, 0, &sp28, 2, -1, sp50);
                dllFree(modgfx);
                dll_anim->start_obj_sequence(0, self, -1);
            }
        }
        if (damageType == 0) {
            objdata->lastHitBy = NULL;
        }
    }
}

// offset: 0x868 | func: 3 | export: 3
void DRLaserTurret_obj_Print(Object* self, Gfx** gdl, Mtx** mtxs, Vtx** vtxs, DLTri** pols, s8 visibility) {
    DRLaserTurret_Data* objdata = self->data;

    if (visibility != 0) {
        objprintDrawModel(self, gdl, mtxs, vtxs, pols, 1.0f);
        objGetAttachPointWorldSpace(self, 0, &objdata->unk18.x, &objdata->unk18.y, &objdata->unk18.z, 0);
    }
}

// offset: 0x8F0 | func: 4 | export: 4
void DRLaserTurret_obj_Free(Object* self, s32 onlySelf) {
    DRLaserTurret_Data* objdata = self->data;
    s32 i;

    objFreeObjectType(self, OBJTYPE_Baddie);
    if (!onlySelf) {
        for (i = 0; i < 5; i++) {
            ((DLL_735_DRbullet*)objdata->bullets[i]->dll)->vtbl->free_if_inactive(objdata->bullets[i]);
        }
    }
}

// offset: 0x980 | func: 5 | export: 5
u32 DRLaserTurret_obj_GetModelFlags(Object* self) {
    return MODFLAGS_NONE;
}

// offset: 0x990 | func: 6 | export: 6
u32 DRLaserTurret_obj_GetDataSize(Object* self, u32 offsetAddr) {
    return sizeof(DRLaserTurret_Data);
}

// offset: 0x9A4 | func: 7
static Object* DRLaserTurret_getTarget(Object* self, s32* dtime) {
    Object* sidekick;
    Object* player;
    Object* plVehicle;

    sidekick = objGetSidekick();
    diPrintf(" DTIME %i ", *dtime);
    if ((sidekick != NULL) && (dtime != NULL) && (((DLL_ISidekick*)sidekick->dll)->vtbl->Func24(sidekick) != 0)) {
        *dtime -= gUpdateRate;
        if (*dtime < 0) {
            ((DLL_ISidekick*)sidekick->dll)->vtbl->Func21(sidekick, 0, 0);
            *dtime = 600;
        }
        return sidekick;
    }
    player = objGetPlayer();
    if (player != NULL) {
        plVehicle = ((DLL_210_Player*)player->dll)->vtbl->GetVehicle(player);
        if ((plVehicle != NULL) && !(plVehicle->stateFlags & OBJSTATE_IN_SEQ)) {
            return plVehicle;
        }
        if (!(player->stateFlags & OBJSTATE_IN_SEQ)) {
            return player;
        }
    }
    return NULL;
}

// offset: 0xAF0 | func: 8
static s32 DRLaserTurret_rotateHead(Object* self, Object* target, DRLaserTurret_Data_Unk34* arg2, s32 maxAngle) {
    f32 diffX;
    f32 diffZ;
    f32 diffY;
    f32 dist;
    SeqJoint* seqJoint;
    s32 i;
    s16 angles[2];

    seqJoint = objExpr_func_80034804(self, 0);
    if (seqJoint == NULL) {
        STUBBED_PRINTF(" WARNING EXPR: This Object has no Head ");
        return 0;
    }
    if (target == NULL) {
        seqJoint->yaw = seqJoint->yaw >> 1;
        seqJoint->pitch = seqJoint->pitch >> 1;
        return 0;
    }
    diffX = target->srt.transl.x - self->srt.transl.x;
    diffZ = target->srt.transl.z - self->srt.transl.z;
    diffY = target->srt.transl.y - self->srt.transl.y;
    dist = sqrtf(SQ(diffX) + SQ(diffZ));
    angles[0] = (s16)(s32)mathAtan2f(diffX, diffZ) - (self->srt.yaw & 0xFFFF);
    CIRCLE_WRAP(angles[0]);
    angles[1] = mathAtan2f(diffY, dist);
    if (self->id != OBJ_DR_LaserCannon) {
        angles[0] += 0x8000;
    }
    if (maxAngle < 360) {
        maxAngle = (s16)(maxAngle * 182.04f);
        for (i = 0; i < 2; i++) {
            arg2[i].unk14 = angles[i];
            if (arg2[i].unk14 > maxAngle) {
                arg2[i].unk14 = maxAngle;
            }
            if (arg2[i].unk14 < -maxAngle) {
                arg2[i].unk14 = -maxAngle;
            }
        }
    } else {
        arg2->unk14 = angles[0];
        (arg2 + 1)->unk14 = angles[1];
    }
    seqJoint->yaw = (arg2->unk14 + seqJoint->yaw) >> 1;
    seqJoint->pitch = ((arg2 + 1)->unk14 + seqJoint->pitch) >> 1;
    return M_ABS(seqJoint->yaw - arg2->unk14) > 0x100;
}

// offset: 0xD74 | func: 9
static s32 DRLaserTurret_shootBullet(Object* self, Object* target, f32 speed, Vec3f* srcPos) {
    DRLaserTurret_Data* objdata;
    s32 i;
    SRT src;
    SRT dst;
    Object* bullet;

    objdata = self->data;
    i = 0;
    while (i < 5 && !((DLL_735_DRbullet*)objdata->bullets[i]->dll)->vtbl->check_if_recycleable(objdata->bullets[i])) {
        i++;
    }
    if (i == 5) {
        return 0;
    }
    bullet = objdata->bullets[i];
    src.transl.x = srcPos->x;
    src.transl.y = srcPos->y;
    src.transl.z = srcPos->z;
    dst.transl.x = target->srt.transl.x;
    dst.transl.y = target->srt.transl.y + 20.0f;
    dst.transl.z = target->srt.transl.z;
    ((DLL_735_DRbullet*)bullet->dll)->vtbl->recycle(bullet, &src, &dst, speed);
    return 1;
}

// offset: 0xE98 | func: 10
static Object* DRLaserTurret_createBullet(Object* self) {
    Ctrl103_Setup* bullet;

    bullet = objAllocSetup(sizeof(Ctrl103_Setup), OBJ_DRbullet);
    bullet->base.objId = OBJ_DRbullet;
    bullet->base.quarterSize = sizeof(Ctrl103_Setup) / 4;
    bullet->base.loadFlags = OBJSETUP_LOAD_MANUAL;
    bullet->base.loadDistance = 255;
    bullet->base.fadeFlags = OBJSETUP_FADE_MANUAL;
    bullet->base.fadeDistance = 255;
    bullet->base.x = self->srt.transl.x;
    bullet->base.y = self->srt.transl.y + 80.0f;
    bullet->base.z = self->srt.transl.z;
    return objSetupObject(&bullet->base, OBJINIT_STANDALONE | OBJINIT_FLAG4, -1, -1, NULL);
}

// offset: 0xF54 | func: 11
static void DRLaserTurret_doTexAnim(Object* self, s32 anim) {
    TextureAnimator* texAnim;
    s32 frame;

    texAnim = objExprGetTexAnimator(self, anim, 0);
    if (texAnim != NULL) {
        diPrintf(" Anim %i ", anim);
        frame = texAnim->frame + (gUpdateRate * 8);
        if (frame > 0x200) {
            frame -= 0x200;
        }
        texAnim->frame = frame;
    }
}
