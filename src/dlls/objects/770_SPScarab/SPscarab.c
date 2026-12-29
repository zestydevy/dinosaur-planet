#include "dlls/engine/6_amsfx.h"
#include "dlls/objects/768_SPshop.h"
#include "game/objects/object.h"
#include "game/objects/setups/51_Generic.h"
#include "sys/intersect.h"
#include "sys/objects.h"
#include "sys/rand.h"
#include "dll.h"

typedef struct {
    f32 floorY;
    f32 speed;
    Object* levCtrl;
} SPScarab_Data;

// offset: 0x0 | ctor
void SPScarab_ctor(void* dll) { }

// offset: 0xC | dtor
void SPScarab_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
void SPScarab_obj_Setup(Object* self, SPScarab_Setup* setup, s32 reset) {
    SPScarab_Data* objdata = self->data;

    self->stateFlags |= OBJSTATE_PRINT_DISABLED | OBJSTATE_UPDATE_DISABLED;
    self->srt.yaw = setup->yaw << 8;
    self->velocity.x = -mathSinfInterp(self->srt.yaw);
    self->velocity.z = -mathCosfInterp(self->srt.yaw);
    self->modelInstIdx = setup->modelno;
    objdata->floorY = setup->floorY;
    objdata->speed = ((mathRnd(0, 100) / 100.0f) + 0.4f);
    // HACK: the shop keeper DLL does a dirty trick here and sends the shop level control 
    // object over via the uID field
    objdata->levCtrl = (Object*)setup->base.uID;
    setup->base.uID = -1;
}

// offset: 0x128 | func: 1 | export: 1
void SPScarab_obj_Control(Object* self) {
    SPScarab_Data* objdata;
    TrackLineIntersectResult lineResult;
    Vec3f reflectVec;
    s32 var_a1;
    s32 var_a2;

    objdata = self->data;
    if (objdata->floorY < self->srt.transl.y) {
        self->velocity.y -= 0.1f * gUpdateRateF; // gravity
    }
    objMove(self, self->velocity.x * objdata->speed * gUpdateRateF, self->velocity.y * gUpdateRateF, self->velocity.z * objdata->speed * gUpdateRateF);
    if (self->srt.transl.y < objdata->floorY) {
        self->srt.transl.y = objdata->floorY;
        self->velocity.y = 0.0f;
    }
    if (trackGetLineIntersect(&self->prevLocalPosition, &self->srt.transl, 3.0f, 0, &lineResult, self, 8, -1, 0xFF, 0) != 0) {
        vec3Reflect((Vec3f* ) &lineResult.unk1C, &self->velocity, &reflectVec);
        self->velocity.x = reflectVec.x;
        self->velocity.z = reflectVec.z;
        self->srt.yaw = mathAtan2f(-self->velocity.x, -self->velocity.z);
    }
    if (vec3DistanceXZSquared(&objGetPlayer()->globalPosition, &self->globalPosition) < 100.0f) {
        dll_amSfx->Play(self, SOUND_6CA_Chime, MAX_VOLUME, NULL, NULL, 0, NULL);
        dll_partfx->spawn(self, PARTICLE_51A, NULL, 1, -1, NULL);
        dll_partfx->spawn(self, PARTICLE_51A, NULL, 1, -1, NULL);
        dll_partfx->spawn(self, PARTICLE_51A, NULL, 1, -1, NULL);
        self->stateFlags |= OBJSTATE_CONTROL_DISABLED;
        self->srt.flags |= OBJFLAG_INVISIBLE;
        if (self->modelInstIdx == 0) {
            var_a1 = 0;
        } else {
            var_a1 = 1;
        }
        if (self->modelInstIdx == 0) {
            var_a2 = 1;
        } else {
            var_a2 = 0;
        }
        dll_SPShop(objdata->levCtrl)->UpdateMinigameStats(objdata->levCtrl, var_a1, var_a2);
    }
}

// offset: 0x41C | func: 2 | export: 2
void SPScarab_obj_Update(Object* self) { }

// offset: 0x428 | func: 3 | export: 3
void SPScarab_obj_Print(Object* self, Gfx** gdl, Mtx** mtxs, Vtx** vtxs, DLTri** pols, s8 visibility) { }

// offset: 0x440 | func: 4 | export: 4
void SPScarab_obj_Free(Object* self, s32 onlySelf) { }

// offset: 0x450 | func: 5 | export: 5
u32 SPScarab_obj_GetModelFlags(Object* self) {
    return MODFLAGS_NONE;
}

// offset: 0x460 | func: 6 | export: 6
u32 SPScarab_obj_GetDataSize(Object* self, u32 offsetAddr) {
    return sizeof(SPScarab_Data);
}
