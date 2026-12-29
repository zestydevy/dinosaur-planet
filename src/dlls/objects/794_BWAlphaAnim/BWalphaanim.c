#include "game/objects/setups/77_AlphaAnimator.h"
#include "sys/main.h"
#include "sys/map.h"
#include "sys/rand.h"

/** @file official filename: BWalphaanim.c */

#define MAX_SPEEDS 100

typedef struct {
    s32 animVtxCount;
    u8 _unk4[0x14 - 0x4];
    f32 blockWorldX;
    f32 blockWorldZ;
    u8 _unk1C[0x20 - 0x1C];
    s8 targetAnimatorID;
    u8 _unk21;
    u8 unk22;
    s8 needsInit;
    u8 _unk24;
    s8 speeds[MAX_SPEEDS];
    u8 _unk89[0x8C - 0x89];
} BWAlphaAnim_Data;

static void BWAlphaAnim_animate(Object* self, BWAlphaAnim_Data* objdata, AlphaAnimator_Setup* setup, Block* block, s32 needsInit);

// offset: 0x0 | ctor
void BWAlphaAnim_ctor(void* dll) { }

// offset: 0xC | dtor
void BWAlphaAnim_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
void BWAlphaAnim_obj_Setup(Object* self, AlphaAnimator_Setup* setup, s32 reset) { }

// offset: 0x2C | func: 1 | export: 1
void BWAlphaAnim_obj_Control(Object* self) {
    AlphaAnimator_Setup* setup;
    BWAlphaAnim_Data* objdata;
    Block* block;

    setup = (AlphaAnimator_Setup*)self->setup;
    objdata = self->data;
    block = mapGetBlockByIndex(mapWorldCoordsToBlockIndex(self->srt.transl.x, self->srt.transl.y, self->srt.transl.z));
    if (block == NULL) {
        objdata->unk22 = 0;
        return;
    }
    if (block->vtxFlags & 8) {
        if (objdata->animVtxCount == 0) {
            objdata->needsInit = TRUE;
            objdata->targetAnimatorID = setup->alphaAnim.animatorID;
            objdata->animVtxCount = blockGetAnimatorVertexCount(self, objdata->targetAnimatorID);
            if (objdata->animVtxCount > MAX_SPEEDS) {
                STUBBED_PRINTF("Error: BWalphaanim.c : MAX_SPEEDS exceeded!\n");
                objdata->targetAnimatorID = 0;
            }
            if (objdata->animVtxCount == 0) {
                objdata->targetAnimatorID = 0;
            }
            if (objdata->targetAnimatorID == 0) {
                return;
            }
            mapWorldToBlockWorldCoords(self->srt.transl.x, self->srt.transl.y, self->srt.transl.z, &objdata->blockWorldX, &objdata->blockWorldZ);
        }

        if (objdata->targetAnimatorID != 0) {
            BWAlphaAnim_animate(self, objdata, setup, block, objdata->needsInit);
            objdata->needsInit = FALSE;
        }
    }
}

// offset: 0x178 | func: 2
static void BWAlphaAnim_animate(Object* self, BWAlphaAnim_Data* objdata, AlphaAnimator_Setup* setup, Block* block, s32 needsInit) {
    BlockShape* shapes;
    Vtx_t* vtxs2;
    Vtx_t* vtxs1;
    s32 shapeIdx;
    s32 vtxBufSel;
    s32 speedIdx;
    s32 alpha;
    s32 vtxIdx;

    speedIdx = 0;
    vtxBufSel = block->vtxFlags & 1;
    vtxs1 = block->vertices2[vtxBufSel];
    vtxs2 = block->vertices2[vtxBufSel ^ 1];
    for (shapeIdx = 0, shapes = block->shapes; shapeIdx < block->shapeCount; shapeIdx++) {
        if (objdata->targetAnimatorID == shapes[shapeIdx].animatorID) {
            for (vtxIdx = shapes[shapeIdx].vtxBase; vtxIdx < shapes[shapeIdx + 1].vtxBase; vtxIdx++) {
                if (needsInit) {
                    vtxs1[vtxIdx].cn[3] = mathRnd(180, 255);
                    objdata->speeds[speedIdx] = mathRnd(1, 3);
                    if (mathRnd(0, 1) != 0) {
                        objdata->speeds[speedIdx] = -objdata->speeds[speedIdx];
                    }
                } else {
                    alpha = vtxs2[vtxIdx].cn[3];
                    alpha += (objdata->speeds[speedIdx] * gUpdateRate);
                    if (alpha > 255) {
                        alpha = 510 - alpha;
                        objdata->speeds[speedIdx] = -objdata->speeds[speedIdx];
                    } else if (alpha < 180) {
                        alpha = 360 - alpha;
                        objdata->speeds[speedIdx] = -objdata->speeds[speedIdx];
                    }
                    vtxs1[vtxIdx].cn[3] = alpha;
                }
                speedIdx++;
            }
        }
    }
}

// offset: 0x37C | func: 3 | export: 2
void BWAlphaAnim_obj_Update(Object* self) { }

// offset: 0x388 | func: 4 | export: 3
void BWAlphaAnim_obj_Print(Object* self, Gfx** gdl, Mtx** mtxs, Vtx** vtxs, DLTri** pols, s8 visibility) { }

// offset: 0x3A0 | func: 5 | export: 4
void BWAlphaAnim_obj_Free(Object* self, s32 onlySelf) { }

// offset: 0x3B0 | func: 6 | export: 5
u32 BWAlphaAnim_obj_GetModelFlags(Object* self) {
    return MODFLAGS_NONE;
}

// offset: 0x3C0 | func: 7 | export: 6
u32 BWAlphaAnim_obj_GetDataSize(Object* self, u32 offsetAddr) {
    return sizeof(BWAlphaAnim_Data);
}
