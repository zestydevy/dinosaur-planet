#include "dlls/engine/6_amsfx.h"
#include "dlls/objects/572_SB_Galleon.h"
#include "game/gamebits.h"
#include "game/objects/object.h"
#include "game/objects/object_id.h"
#include "game/objects/setups/51_Generic.h"
#include "sys/main.h"
#include "sys/objanim.h"
#include "sys/objects.h"
#include "sys/objprint.h"
#include "sys/objexpr.h"
#include "dll.h"

typedef struct {
/*00*/ Object *cloudrunner;
/*04*/ s16 _unk4;
/*06*/ s16 unk6;
/*08*/ s16 unk8;
/*0A*/ s16 unkA;
/*0C*/ s8 state;
/*0D*/ s8 unkD;
/*0E*/ s8 unkE;
/*0F*/ u8 unkF;
/*10*/ u8 unk10;
} SB_ShipGun_Data;

typedef enum {
    STATE_0,
    STATE_1,
    STATE_2,
    STATE_3,
    STATE_4
} SB_ShipGun_State;

// offset: 0x0 | ctor
void SB_ShipGun_ctor(void *dll) { }

// offset: 0xC | dtor
void SB_ShipGun_dtor(void *dll) { }

// offset: 0x18 | func: 0 | export: 0
void SB_ShipGun_setup(Object *self, Generic_Setup *setup, s32 arg2) {
    SB_ShipGun_Data *objdata;

    objdata = self->data;
    objdata->unkF = 0;
    objdata->unkE = 2;
    objdata->unk10 = 0;
}

// offset: 0x3C | func: 1 | export: 1
void SB_ShipGun_control(Object *self) {
    s32 _pad7;
    s32 _pad6;
    s32 _pad8;
    Object *parent;
    Object *player;
    s32 _pad9;
    Generic_Setup *setup;
    s32 _pad10;
    ObjSetup *cannonballSetup;
    ObjSetup *debrisSetup;
    Object **objects;
    Object *cannonballObj;
    s32 _pad11;
    s32 _pad12;
    s32 var_s0_2;
    s32 _pad13;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 sp98;
    f32 sp94;
    f32 sp90;
    Vec3f sp84;
    s32 _pad;
    s32 _pad3;
    s32 _pad4;
    s32 objIndex;
    s32 objCount;
    s32 _pad5;
    s32 i;
    SB_ShipGun_Data *objdata;
    s32 _pad2;
    SRT transform;
    SeqJoint *sp44;

    player = objGetPlayer();
    objdata = self->data;
    setup = (Generic_Setup*)self->setup;
    sp44 = objExpr_func_80034804(self, 0);
    if (self->parent->id == OBJ_WL_Galleon) {
        self->objhitInfo->unk58 &= ~1;
        objdata->unkF = 0;
        return;
    }
    if (objdata->cloudrunner == NULL) {
        objects = objGetObjects(&objIndex, &objCount);
        for (i = objIndex; i < objCount; i++) {
            if (objects[i]->id == OBJ_SB_Cloudrunner) {
                objdata->cloudrunner = objects[i];
                i = objCount;
            }
        }
    }
    parent = self->parent;
    var_s0_2 = 0;
    if ((parent != NULL) && (parent->id == OBJ_SB_Galleon)) {
        var_s0_2 = ((DLL_572_SB_Galleon*)parent->dll)->vtbl->func8(parent);
    } else {
        objdata->state = STATE_4;
    }
    objdata->unkF = 1;
    switch (objdata->state) {
    case STATE_0:
        objdata->unkF = 0;
        if (self->curModAnimId != 1) {
            objAnimSet(self, 1, 0.0f, 0);
        }
        objAnimAdvance(self, 0.0f, gUpdateRate, NULL);
        if ((parent != NULL) && (((DLL_572_SB_Galleon*)parent->dll)->vtbl->func9(parent) == 0)) {
            if (setup->type == 0) { // right gun
                if ((var_s0_2 == 0) || (var_s0_2 == 3)) {
                    objdata->state = STATE_1;
                }
            } else { // left gun
                if ((var_s0_2 == 1) || (var_s0_2 == 4)) {
                    objdata->state = STATE_1;
                }
            }
        }
        if (objdata->state == STATE_1) {
            dll_amSfx->Play(NULL, SOUND_174_Machinery_Move_A, MAX_VOLUME, NULL, NULL, 0, NULL);
        }
        self->objhitInfo->unk58 &= ~1;
        break;
    case STATE_1:
        if ((parent != NULL) && (((DLL_572_SB_Galleon*)parent->dll)->vtbl->func9(parent) != 0)) {
            objdata->state = STATE_3;
        }
        self->objhitInfo->unk58 &= ~1;
        if (self->curModAnimId != 1) {
            objAnimSet(self, 1, 0.0f, 0);
        }
        if (objAnimAdvance(self, 0.01f, gUpdateRate, NULL) != 0) {
            objdata->state = STATE_2;
        }
        objdata->unk8 = 80;
        break;
    case STATE_2:
        if (self->curModAnimId != 0) {
            objAnimSet(self, 0, 0.5f, 0);
        }
        self->objhitInfo->unk58 |= 1;
        if (func_80025F40(self, NULL, NULL, NULL) != 0) {
            objdata->unkA = 255;
            dll_amSfx->Play(NULL, SOUND_176_Explosion_A, MAX_VOLUME, NULL, NULL, 0, NULL);
            objdata->unkD++;
            if (objdata->unkD == 2) {
                objdata->state = STATE_3;
                if (parent != NULL) {
                    ((DLL_572_SB_Galleon*)parent->dll)->vtbl->func7(parent);
                }
            } else if (objdata->unkD == 4) {
                dll_amSfx->Play(NULL, SOUND_177_Explosion_B, MAX_VOLUME, NULL, NULL, 0, NULL);
                objdata->state = STATE_3;
                for (i = 5; i != 0; i--) {
                    dll_partfx->spawn(self, PARTICLE_9B, NULL, PARTFXFLAG_2, -1, NULL);
                }
                if (parent != NULL) {
                    ((DLL_572_SB_Galleon*)parent->dll)->vtbl->func7(parent);
                }
            }
        }
        if ((parent != NULL) && (((DLL_572_SB_Galleon*)parent->dll)->vtbl->func9(parent) != 0)) {
            objdata->state = STATE_3;
        }
        dx = player->globalPosition.f[0] - self->globalPosition.f[0];
        dz = player->globalPosition.f[2] - self->globalPosition.f[2];
        self->srt.yaw = mathAtan2f(-dz, dx) * 2;
        dy = player->globalPosition.f[1] - self->globalPosition.f[1];
        objdata->unk6 = mathAtan2f(-dy, sqrtf((dx * dx) + (dz * dz)));
        if (objdata->unk6 >= 0x1F41) {
            objdata->unk6 = 0x1F40;
        } else if (objdata->unk6 < (-0x1F40)) {
            objdata->unk6 = -0x1F40;
        }
        sp44->pitch = objdata->unk6;
        objdata->unk8 -= gUpdateRate;
        if (objdata->unk8 < 0) {
            camGetObjectChildPosition(self, &sp98, &sp94, &sp90);
            transform.transl.x = 0.0f;
            transform.transl.y = 0.0f;
            transform.transl.z = 0.0f;
            transform.scale = 1.0f;
            transform.yaw = self->srt.yaw;
            transform.pitch = 0;
            transform.roll = 0;
            sp84.x = 100.0f;
            sp84.y = 135.f;
            sp84.z = 0.0f;
            mathRotateRPY(&transform, sp84.f);
            cannonballSetup = objAllocSetup(sizeof(ObjSetup), OBJ_SB_CannonBall);
            cannonballSetup->x = sp84.x + sp98;
            cannonballSetup->y = sp84.y + sp94;
            cannonballSetup->z = sp84.z + sp90;
            cannonballSetup->loadFlags = OBJSETUP_LOAD_MANUAL;
            cannonballSetup->fadeFlags = OBJSETUP_FADE_MANUAL;
            cannonballSetup->loadDistance = 255;
            cannonballSetup->fadeDistance = 255;
            cannonballObj = objSetupObject(cannonballSetup, OBJINIT_STANDALONE | OBJINIT_FLAG4, -1, -1, NULL);
            if (0) { } // @fake
            dx = objdata->cloudrunner->globalPosition.x - self->globalPosition.x;
            dy = objdata->cloudrunner->globalPosition.y - (self->globalPosition.y + 100.0f);
            dz = objdata->cloudrunner->globalPosition.z - self->globalPosition.z;
            sp98 = 10.0f / sqrtf(SQ(dx) + SQ(dy) + SQ(dz));
            cannonballObj->velocity.x = dx * sp98;
            cannonballObj->velocity.y = dy * sp98;
            cannonballObj->velocity.z = dz * sp98;
            cannonballObj->srt.transl.x += cannonballObj->velocity.x * 8.0f;
            cannonballObj->srt.transl.y += cannonballObj->velocity.y * 8.0f;
            cannonballObj->srt.transl.z += cannonballObj->velocity.z * 8.0f;
            cannonballObj->srt.yaw = mathAtan2f(cannonballObj->velocity.x, cannonballObj->velocity.z);
            cannonballObj->unkDC = 0xB4;
            cannonballObj->unkE0 = (s32) objdata->cloudrunner;
            camUseShake();
            camSetShakeOffset(0.1f);
            dll_amSfx->Play(NULL, SOUND_96_Cannon, MAX_VOLUME, NULL, NULL, 0, NULL);
            objdata->unk10++;
            if (objdata->unk10 == 3) {
                objdata->unk8 = 270;
                objdata->unk10 = 0;
            } else {
                objdata->unk8 = 160;
            }
        }
        break;
    case STATE_3:
        self->objhitInfo->unk58 &= ~1;
        camGetObjectChildPosition(self, &sp98, &sp94, &sp90);
        if (self->curModAnimId != 1) {
            for (i = 0; i != 6; i++) {
                if (objdata->unkE == 1) {
                    debrisSetup = objAllocSetup(sizeof(ObjSetup), OBJ_SB_Debris);
                    debrisSetup->x = sp98;
                    debrisSetup->y = sp94 + 135.0f;
                    debrisSetup->z = sp90;
                    debrisSetup->loadFlags = OBJSETUP_LOAD_MANUAL;
                    debrisSetup->fadeFlags = OBJSETUP_FADE_MAIN;
                    debrisSetup->loadDistance = 255;
                    debrisSetup->fadeDistance = 255;
                    objSetupObject(debrisSetup, OBJINIT_STANDALONE | OBJINIT_FLAG4, -1, -1, NULL);
                }
                gDLL_17_partfx->vtbl->spawn(self, PARTICLE_9B, NULL, PARTFXFLAG_2, -1, NULL);
                mainSetBits(setup->type + BIT_SB_Destroyed_Right_Gun, 1);
            }
            if (objdata->unkE > 0) {
                objdata->unkE--;
            }
            objAnimSet(self, 1, 1.0f, 0);
            dll_amSfx->Play(NULL, SOUND_175_Machinery_Move_B, MAX_VOLUME, NULL, NULL, 0, NULL);
        }
        if (objAnimAdvance(self, -0.01f, gUpdateRate, NULL) != 0) {
            objdata->state = STATE_0;
        }
        break;
    case STATE_4:
        objFreeObject(self);
        break;
    }
}

// offset: 0xB40 | func: 2 | export: 2
void SB_ShipGun_update(Object *self) {
    SB_ShipGun_Data *objdata;

    objdata = self->data;
    if (objdata->unkA > 0) {
        objdata->unkA -= gUpdateRate * 3;
        if (objdata->unkA < 0) {
            objdata->unkA = 0;
        }
    }
}

// offset: 0xB8C | func: 3 | export: 3
void SB_ShipGun_print(Object *self, Gfx **gdl, Mtx **mtxs, Vtx **vtxs, DLTri **pols, s8 visibility) {
    SB_ShipGun_Data *objdata;

    objdata = self->data;
    if (self->parent && self->parent->id == OBJ_WL_Galleon)
        return;
    if (visibility && objdata->unkE != 0 && objdata->unkF != 0) {
        if (objdata->unkA != 0) {
            objprintSetMultiplierColor(255, 255 - objdata->unkA, 255 - objdata->unkA);
        }
        objprintDrawModel(self, gdl, mtxs, vtxs, pols, 1.0f);
    }
}

// offset: 0xC70 | func: 4 | export: 4
void SB_ShipGun_free(Object *self, s32 a1) {
    gDLL_13_Expgfx->vtbl->func5(self);
}

// offset: 0xCB8 | func: 5 | export: 5
u32 SB_ShipGun_get_model_flags(Object *self) {
    return MODFLAGS_NONE;
}

// offset: 0xCC8 | func: 6 | export: 6
u32 SB_ShipGun_get_data_size(Object *self, u32 a1) {
    return sizeof(SB_ShipGun_Data);
}
