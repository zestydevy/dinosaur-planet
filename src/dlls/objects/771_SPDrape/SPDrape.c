#include "dlls/engine/6_amsfx.h"
#include "game/objects/setups/51_Generic.h"
#include "sys/camera.h"
#include "sys/main.h"
#include "sys/objanim.h"
#include "sys/objects.h"
#include "sys/rand.h"
#include "dll.h"

typedef struct {
    f32 animRate;
    f32 yawSin;
    f32 yawCos;
    f32 unkC;
    u32 unk10;
    u8* anims;
    s16 timer;
    u8 isAnimFinished;
} SPDrape_Data;

/*0x0*/ static u8 data_0[] = {1, 2, 3, 0};
/*0x4*/ static u8 data_4[] = {4, 5, 6, 0};

static void SPDrape_func_6BC(SPDrape_Data* objdata, Generic_Setup* setup);
static void SPDrape_func_7DC(Object* player, SPDrape_Data* objdata);

// offset: 0x0 | ctor
void SPDrape_ctor(void* dll) { }

// offset: 0xC | dtor
void SPDrape_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
void SPDrape_obj_Setup(Object* self, Generic_Setup* setup, s32 reset) {
    SPDrape_Data* objdata = self->data;

    self->stateFlags |= OBJSTATE_UPDATE_DISABLED;
    self->stateFlags |= OBJSTATE_PRINT_DISABLED;
    self->srt.yaw = setup->yaw << 8;
    objdata->animRate = 0.0072f;
    objdata->yawSin = mathSinfInterp(self->srt.yaw);
    objdata->yawCos = mathCosfInterp(self->srt.yaw);
    objdata->unkC = -((objdata->yawSin * self->srt.transl.x) + (objdata->yawCos * self->srt.transl.z));
    objdata->timer = mathRnd(180, 300);
    SPDrape_func_7DC(objGetPlayer(), objdata);
}

// offset: 0x128 | func: 1 | export: 1
void SPDrape_obj_Control(Object* self) {
    SPDrape_Data* objdata = self->data;
    Object* player = objGetPlayer();
    Generic_Setup* setup = (Generic_Setup*)self->setup;

    switch (self->curModAnimId) {
    case 0:
        objdata->timer -= gUpdateRate;
        if (objdata->timer <= 0) {
            dll_amSfx->Play(self, SOUND_89B, MAX_VOLUME, NULL, NULL, 0, NULL);
            objdata->timer = mathRnd(180, 300);
        }
        if (vec3DistanceXZSquared(&self->globalPosition, &player->globalPosition) < 4900.0f) {
            SPDrape_func_7DC(player, objdata);
            objAnimSet(self, objdata->anims[0], 0.0f, 0);
            objdata->animRate = 0.0175f;
            dll_amSfx->Play(self, SOUND_899, MAX_VOLUME, NULL, NULL, 0, NULL);
            SPDrape_func_6BC(objdata, setup);
        }
        break;
    case 1:
    case 4:
        if (objdata->isAnimFinished) {
            if (vec3DistanceXZSquared(&self->globalPosition, &player->globalPosition) > 8100.0f) {
                objAnimSet(self, objdata->anims[2], 0.0f, 0);
                dll_amSfx->Play(self, SOUND_899, MAX_VOLUME, NULL, NULL, 0, NULL);
                objdata->animRate = 0.0165f;
            } else {
                objAnimSet(self, objdata->anims[1], 0.0f, 0);
                objdata->animRate = 0.0144f;
            }
        }
        break;
    case 2:
    case 5:
        if (objdata->unk10 == 0) {
            dll_amSfx->Play(self, SOUND_89A, MAX_VOLUME, &objdata->unk10, NULL, 0, NULL);
        }
        if (vec3DistanceXZSquared(&self->globalPosition, &player->globalPosition) > 8100.0f) {
            objAnimSet(self, objdata->anims[2], 0.0f, 0);
            if (objdata->unk10 != 0) {
                dll_amSfx->Stop(objdata->unk10);
                objdata->unk10 = 0;
            }
            dll_amSfx->Play(self, SOUND_899, MAX_VOLUME, NULL, NULL, 0, NULL);
            objdata->animRate = 0.0165f;
        }
        break;
    case 3:
    case 6:
        if ((self->animProgress > 0.6f) && (vec3DistanceXZSquared(&self->globalPosition, &player->globalPosition) < 4900.0f)) {
            SPDrape_func_7DC(player, objdata);
            objAnimSet(self, objdata->anims[0], 0.0f, 0);
            dll_amSfx->Play(self, SOUND_899, MAX_VOLUME, NULL, NULL, 0, NULL);
            objdata->animRate = 0.0175f;
        } else if (objdata->isAnimFinished) {
            objAnimSet(self, 0, 0.0f, 0);
            objdata->animRate = 0.0072f;
            SPDrape_func_6BC(objdata, setup);
        }
        break;
    }
    objdata->isAnimFinished = objAnimAdvance(self, objdata->animRate, gUpdateRateF, NULL);
}

// offset: 0x60C | func: 2 | export: 2
void SPDrape_obj_Update(Object* self) { }

// offset: 0x618 | func: 3 | export: 3
void SPDrape_obj_Print(Object* self, Gfx** gdl, Mtx** mtxs, Vtx** vtxs, DLTri** pols, s8 visibility) { }

// offset: 0x630 | func: 4 | export: 4
void SPDrape_obj_Free(Object* self, s32 onlySelf) {
    SPDrape_Data* objdata = self->data;

    if (objdata->unk10 != 0) {
        dll_amSfx->Stop(objdata->unk10);
        objdata->unk10 = 0;
    }
}

// offset: 0x698 | func: 5 | export: 5
u32 SPDrape_obj_GetModelFlags(Object* self) {
    return MODFLAGS_NONE;
}

// offset: 0x6A8 | func: 6 | export: 6
u32 SPDrape_obj_GetDataSize(Object* self, u32 offsetAddr) {
    return sizeof(SPDrape_Data);
}

// offset: 0x6BC | func: 7
static void SPDrape_func_6BC(SPDrape_Data* objdata, Generic_Setup* setup) {
    Camera* camera;
    f32 temp;
    u8 value;

    camera = camGetMain();
    temp = (objdata->yawSin * camera->srt.transl.x) + (objdata->yawCos * camera->srt.transl.z) + objdata->unkC;
    if (temp < 0.0f) {
        if (setup->bitA != -1) {
            value = mainGetBits(setup->bitA);
            value ^= setup->genericA;
            mainSetBits(setup->bitA, value);
        }
    } else {
        if (setup->bitB != -1) {
            value = mainGetBits(setup->bitB);
            value ^= setup->genericB;
            mainSetBits(setup->bitB, value);
        }
    }
}

// offset: 0x7DC | func: 8
static void SPDrape_func_7DC(Object* player, SPDrape_Data* objdata) {
    if (player != NULL) {
        f32 temp = (objdata->yawSin * player->srt.transl.x) + (objdata->yawCos * player->srt.transl.z) + objdata->unkC;
        if (temp < 0.0f) {
            objdata->anims = data_0;
        } else {
            objdata->anims = data_4;
        }
    }
}
