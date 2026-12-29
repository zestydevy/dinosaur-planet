#include "dlls/engine/3_animation.h"
#include "dlls/objects/210_player.h"
#include "game/objects/interaction_arrow.h"
#include "game/objects/setups/88_UseObj.h"
#include "sys/objects.h"
#include "sys/objprint.h"
#include "sys/objtype.h"
#include "dll.h"

typedef struct {
    u8 used;
} DRBarrelPosition_Data;

static int DRBarrelPosition_animCallback(Object* self, Object* animObj, AnimObj_Data* animObjData, s8);

// offset: 0x0 | ctor
void DRBarrelPosition_ctor(void* dll) { }

// offset: 0xC | dtor
void DRBarrelPosition_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
void DRBarrelPosition_obj_Setup(Object* self, UseObj_Setup* setup, s32 reset) {
    DRBarrelPosition_Data* objdata = self->data;

    self->srt.yaw = setup->yaw << 8;
    self->animCallback = DRBarrelPosition_animCallback;
    objdata->used = mainGetBits(setup->gamebitUsed);
    if ((setup->flags & USEOBJ_HideIfAlreadyUsed) && objdata->used) {
        self->opacity = 0;
    }
    objAddObjectType(self, OBJTYPE_DR_BarrelPosition);
}

// offset: 0xCC | func: 1 | export: 1
void DRBarrelPosition_obj_Control(Object* self) {
    DRBarrelPosition_Data* objdata;
    UseObj_Setup* setup;
    Object* player;
    Object* playerHeldObj;

    objdata = self->data;
    setup = (UseObj_Setup*)self->setup;
    objdata->used = mainGetBits(setup->gamebitUsed);
    player = objGetPlayer();
    dll_player(player)->GetHeldObj(player, &playerHeldObj);
    if ((!objdata->used) && (playerHeldObj != NULL)) {
        self->unkAF &= ~ARROW_FLAG_8_No_Targetting;
        if (setup->gamebitEnabled != -1) {
            if (mainGetBits(setup->gamebitEnabled) != 0) {
                self->unkAF &= ~ARROW_FLAG_10_Greyed_Out;
            } else {
                self->unkAF |= ARROW_FLAG_10_Greyed_Out;
                if (setup->flags & USEOBJ_NoTargetingWhenDisabled) {
                    self->unkAF |= ARROW_FLAG_8_No_Targetting;
                }
            }
        } else {
            self->unkAF &= ~ARROW_FLAG_10_Greyed_Out;
        }
        if ((self->unkAF & ARROW_FLAG_1_Interacted) && 
                ((setup->gamebitRequiredItem == -1) || (gDLL_1_cmdmenu->vtbl->was_this_item_used(setup->gamebitRequiredItem) != 0))) {
            if (setup->objectSeqIndex != -1) {
                dll_player(player)->SetHeldObj(player, NULL);
                dll_anim->func32(self, 0);
                dll_anim->start_obj_sequence(setup->objectSeqIndex, self, -1);
            }
            if (!(setup->flags & USEOBJ_SeqControlsUsedBit)) {
                mainSetBits(setup->gamebitUsed, 1);
            }
            if (setup->flags & USEOBJ_DisableAfterUse) {
                mainSetBits(setup->gamebitEnabled, 0);
                return;
            }
            objdata->used = TRUE;
            self->unkDC = 1;
        }
    } else {
        self->unkAF |= ARROW_FLAG_8_No_Targetting;
    }
}

// offset: 0x31C | func: 2 | export: 2
void DRBarrelPosition_obj_Update(Object* self) {
    if ((self->def->flags & OBJDEF_INVISIBLE) && (self->unk74 != NULL)) {
        objprintUpdateLockIconCoords(self);
    }
}

// offset: 0x374 | func: 3 | export: 3
void DRBarrelPosition_obj_Print(Object* self, Gfx** gdl, Mtx** mtxs, Vtx** vtxs, DLTri** pols, s8 visibility) {
    if (visibility != 0) {
        objprintDrawModel(self, gdl, mtxs, vtxs, pols, 1.0f);
    }
}

// offset: 0x3C8 | func: 4 | export: 4
void DRBarrelPosition_obj_Free(Object* self, s32 onlySelf) {
    objFreeObjectType(self, OBJTYPE_DR_BarrelPosition);
}

// offset: 0x408 | func: 5 | export: 5
u32 DRBarrelPosition_obj_GetModelFlags(Object* self) {
    return MODFLAGS_NONE;
}

// offset: 0x418 | func: 6 | export: 6
u32 DRBarrelPosition_obj_GetDataSize(Object* self, u32 offsetAddr) {
    return sizeof(DRBarrelPosition_Data);
}

// offset: 0x42C | func: 7
static int DRBarrelPosition_animCallback(Object* self, Object* animObj, AnimObj_Data* animObjData, s8 arg3) {
    UseObj_Setup* setup = (UseObj_Setup*)self->setup;

    self->unkAF |= ARROW_FLAG_8_No_Targetting;
    if (animObjData->lastMessage != 0) {
        if ((setup->flags & USEOBJ_SeqControlsUsedBit) && (animObjData->lastMessage == 1)) {
            mainSetBits(setup->gamebitUsed, 1);
        }
        if (animObjData->lastMessage == 2) {
            if (setup->replayStartTime != 0) {
                dll_anim->func21(animObjData, setup->replayStartTime);
            }
        }
        animObjData->lastMessage = 0;
    }
    return 0;
}

/*0x0*/ static const char str_0[] = "starting sequence %d\n";
