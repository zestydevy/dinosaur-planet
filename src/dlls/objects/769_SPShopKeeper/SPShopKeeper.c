#include "dlls/engine/18_objfsa.h"
#include "dlls/engine/53_movelib.h"
#include "dlls/objects/210_player.h"
#include "dlls/objects/768_SPshop.h"
#include "game/objects/object.h"
#include "game/objects/object_id.h"
#include "game/objects/interaction_arrow.h"
#include "game/objects/setups/123_SPShopKeeper.h"
#include "game/objects/setups/51_Generic.h"
#include "sys/generic_stack.h"
#include "sys/joypad.h"
#include "sys/menu.h"
#include "sys/objects.h"
#include "sys/objprint.h"
#include "sys/objtype.h"
#include "dll.h"

/** @file official filename: SPshopkeeper.c */

typedef struct {
/*000*/ ObjFSA_Data fsa;
/*34C*/ MoveLibData moveData;
/*804*/ HeadAnimation headAnim;
/*828*/ GenericStack* stack;
/*82C*/ Object* levCtrl;
/*830*/ f32 unk830;
/*834*/ f32 unk834;
/*838*/ f32 unk838;
/*83C*/ s16 unk83C;
/*83E*/ u16 unk83E;
/*840*/ s16 unk840;
/*842*/ s16 unk842;
/*844*/ s16 unk844;
/*846*/ u8 unk846;
/*847*/ u8 unk847;
/*848*/ u8 unk848;
/*849*/ u8 unk849;
/*84A*/ u8 opacity;
} SPShopKeeper_Data;

/*0x0*/ static s16 data_0[] = {0x0013, 0x0011};
/*0x4*/ static f32 data_4[] = {0.01f, 0.0125f};

/*0x0*/ static ObjFSA_StateCallback sStateFuncs[8];
/*0x20*/ static ObjFSA_StateCallback sAIStateFuncs[1];

static s32 SPShopKeeper_state0(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 SPShopKeeper_state1(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 SPShopKeeper_state2(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 SPShopKeeper_state3(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 SPShopKeeper_state4(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 SPShopKeeper_state5(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 SPShopKeeper_state6(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 SPShopKeeper_state7(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 SPShopKeeper_aiState0(Object* self, ObjFSA_Data* fsa, f32 updateRate);

static int SPShopKeeper_animCallback(Object* self, Object* animObj, AnimObj_Data* animObjData, s8);

static void SPShopKeeper_pushState(GenericStack*, s32);
static f32 SPShopKeeper_func_7E4(Object*, Object*, s32);
static void SPShopKeeper_func_954(Object*, SPShopKeeper_Data*);
static void SPShopKeeper_animEndCallback(Object* self, Object* override, AnimObj_Data* arg2);
static s32 SPShopKeeper_animDecisionCallback(Object* self, Object* override, s32 arg2);
static void SPShopKeeper_func_1294(Object* self, s32);

// offset: 0x0 | func: 0
static void SPShopKeeper_fsaSetup(void) {
    sStateFuncs[0] = SPShopKeeper_state0;
    sStateFuncs[1] = SPShopKeeper_state1;
    sStateFuncs[2] = SPShopKeeper_state2;
    sStateFuncs[3] = SPShopKeeper_state3;
    sStateFuncs[4] = SPShopKeeper_state4;
    sStateFuncs[5] = SPShopKeeper_state5;
    sStateFuncs[6] = SPShopKeeper_state6;
    sStateFuncs[7] = SPShopKeeper_state7;
    sAIStateFuncs[0] = SPShopKeeper_aiState0;
}

// offset: 0x8C | ctor
void SPShopKeeper_ctor(void* dll) {
    SPShopKeeper_fsaSetup();
}

// offset: 0xCC | dtor
void SPShopKeeper_dtor(void* dll) { }

// offset: 0xD8 | func: 1 | export: 0
void SPShopKeeper_obj_Setup(Object* self, SPShopKeeper_Setup* setup, s32 reset) {
    SPShopKeeper_Data* objdata = self->data;
    s16 sp38[] = {0};
    s16 sp34[] = {0x19};
    
    self->stateFlags |= OBJSTATE_UPDATE_DISABLED;
    self->animCallback = SPShopKeeper_animCallback;
    self->shadow->flags |= OBJ_SHADOW_FLAG_TOP_DOWN | OBJ_SHADOW_FLAG_CUSTOM_DIR;
    objdata->unk830 = mathRnd(15, 35) * 0.1f;
    objdata->stack = genericStackNew(4, sizeof(s32));
    objdata->opacity = 255;
    mainCreateTempDLL(DLL_ID_MOVELIB);
    dll_movelib->func2(self, &objdata->moveData, -0x1C71, 0x3554, 2);
    objdata->moveData.unk4A9 |= 0x12;
}

// offset: 0x204 | func: 2 | export: 1
void SPShopKeeper_obj_Control(Object* self) {
    Object* player;
    SPShopKeeper_Data* objdata;
    f32 dist;

    player = objGetPlayer();
    objdata = self->data;
    dist = 10000.0f;
    if (objdata->unk848 & 4) {
        SPShopKeeper_func_7E4(self, player, 1);
    }
    self->srt.scale = self->def->scale;
    if (objdata->levCtrl == NULL) {
        objdata->levCtrl = objGetNearestTypeTo(OBJTYPE_LevelControl, self, &dist);
    }
    objdata->unk83C = dll_player(player)->GetScarabs(player);
    dll_objfsa->tick(self, &objdata->fsa, gUpdateRateF, gUpdateRateF, sStateFuncs, sAIStateFuncs);
    dll_movelib->func0(self, &objdata->moveData);
    objExprEyeIdle(self, &objdata->headAnim);
}

// offset: 0x378 | func: 3 | export: 2
void SPShopKeeper_obj_Update(Object* self) { }

// offset: 0x384 | func: 4 | export: 3
void SPShopKeeper_obj_Print(Object* self, Gfx** gdl, Mtx** mtxs, Vtx** vtxs, DLTri** pols, s8 visibility) {
    SPShopKeeper_Data* objdata = self->data;

    self->opacity = objdata->opacity;
    if ((objdata->fsa.animState != 7) && (visibility != 0)) {
        objprintDrawModel(self, gdl, mtxs, vtxs, pols, 1.0f);
        dll_movelib->func3(self, &objdata->moveData, 0);
    }
}

// offset: 0x428 | func: 5 | export: 4
void SPShopKeeper_obj_Free(Object* self, s32 onlySelf) {
    SPShopKeeper_Data* objdata = self->data;
    genericStackFree(objdata->stack);

    // @bug: movelib DLL is never freed
}

// offset: 0x470 | func: 6 | export: 5
u32 SPShopKeeper_obj_GetModelFlags(Object* self) {
    return MODFLAGS_NONE;
}

// offset: 0x480 | func: 7 | export: 6
u32 SPShopKeeper_obj_GetDataSize(Object* self, u32 offsetAddr) {
    return sizeof(SPShopKeeper_Data);
}

// offset: 0x494 | func: 8
static void SPShopKeeper_pushState(GenericStack* stack, s32 state) {
    if (!genericStackIsFull(stack)) {
        genericStackPush(stack, &state);
    } else {
        STUBBED_PRINTF("TREX: state stack overflow\n");
    }
}

// offset: 0x4F4 | func: 9
static s32 SPShopKeeper_popState(GenericStack* stack) {
    s32 state = 0;

    if (!genericStackIsEmpty(stack)) {
        genericStackPop(stack, &state);
    }
    return state;
}

// offset: 0x558 | func: 10
static s32 SPShopKeeper_func_558(void) {
    return 0;
}

// offset: 0x564 | func: 11
static s32 SPShopKeeper_func_564(void) {
    return 0;
}

// offset: 0x570 | func: 12
static void SPShopKeeper_spawnScarabs(Object* self, SPShopKeeper_Data* objdata, s32 arg2) {
    SPScarab_Setup* scarab;
    s32 i;
    f32 height;

    dll_gplay->set_obj_group_status(self->mapID, 6, 1);
    trackGetHeightNearest(self, self->srt.transl.x, self->srt.transl.y, self->srt.transl.z, &height, 0);
    i = 0;
    while (i < arg2) {
        scarab = objAllocSetup(sizeof(SPScarab_Setup), OBJ_SPScarab);
        scarab->base.x = self->srt.transl.x;
        scarab->base.y = self->srt.transl.y;
        scarab->base.z = self->srt.transl.z;
        scarab->yaw = mathRnd(-128, 127);
        scarab->unk1A = self->srt.transl.y - height;
        scarab->base.fadeFlags = OBJSETUP_FADE_MANUAL;
        scarab->base.fadeDistance = 255;
        scarab->base.loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
        scarab->base.mapObjGroup = 6;
        scarab->base.uID = (s32)objdata->levCtrl;
        objSetupObject(&scarab->base, OBJINIT_STANDALONE | OBJINIT_FLAG4, self->mapID, -1, self->parent);
        i++;
    }
    arg2 = (arg2 >> 1) + (arg2 >> 2);
    i = 0;
    while (i < arg2) {
        scarab = objAllocSetup(sizeof(SPScarab_Setup), OBJ_SPScarab);
        scarab->base.x = self->srt.transl.x;
        scarab->base.y = self->srt.transl.y;
        scarab->base.z = self->srt.transl.z;
        scarab->yaw = mathRnd(-128, 127);
        scarab->unk1A = self->srt.transl.y - height;
        scarab->base.fadeFlags = OBJSETUP_FADE_MANUAL;
        scarab->base.fadeDistance = 255;
        scarab->base.loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
        scarab->base.mapObjGroup = 6;
        scarab->unk19 = 1;
        scarab->base.uID = (s32)objdata->levCtrl;
        objSetupObject(&scarab->base, OBJINIT_STANDALONE | OBJINIT_FLAG4, self->mapID, -1, self->parent);
        i++;
    }
}

// offset: 0x7E4 | func: 13
static f32 SPShopKeeper_func_7E4(Object* arg0, Object* arg1, s32 arg2) {
    f32 sp34;
    s32 _pad;
    f32 var_fa1;
    f32 var_fs0;
    s32 var_v1;

    var_fs0 = arg1->srt.transl.x - arg0->srt.transl.x;
    var_fa1 = arg1->srt.transl.z - arg0->srt.transl.z;
    sp34 = sqrtf(SQ(var_fs0) + SQ(var_fa1));
    if (sp34 != 0.0f) {
        var_fs0 /= sp34;
        var_fa1 /= sp34;
    }
    if (sp34 > 10.0f) {
        var_v1 = mathAtan2f(var_fs0, var_fa1);
        if (arg2 != 0) {
            arg0->srt.yaw = var_v1;
        } else {
            var_v1 -= (arg0->srt.yaw & 0xFFFF);
            CIRCLE_WRAP(var_v1);
            if (var_v1 > 0x2000) {
                var_v1 = var_v1 - 0x2000;
            } else if (var_v1 < -0x2000) {
                var_v1 = var_v1 + 0x2000;
            } else {
                var_v1 = 0;
            }
            arg0->srt.yaw += ((var_v1 >> 3) * gUpdateRateF);
        }
    }

    return sp34;
}

// offset: 0x954 | func: 14
static void SPShopKeeper_func_954(Object* arg0, SPShopKeeper_Data* arg1) {
    s32 temp_v1;

    arg0->srt.transl.y = (mathSinfInterp(arg1->unk83E) * arg1->unk830) + arg1->unk834;
    temp_v1 = arg1->unk83E + (gUpdateRate << 8);
    if (temp_v1 >= 0x10000) {
        arg1->unk830 = mathRnd(15, 35) * 0.1f;
    }
    arg1->unk83E = temp_v1;
}

// offset: 0xA1C | func: 15
static int SPShopKeeper_animCallback(Object* self, Object* animObj, AnimObj_Data* animObjData, s8 arg3) {
    SPShopKeeper_Data* objdata;
    ObjFSA_Data* fsa;
    s32 itemIdx;
    s32 i;
    s32 _pad;
    Object* player;

    objdata = self->data;
    fsa = self->data;
    player = objGetPlayer();
    menuSet(MENU_SELECTION);
    if (dll_movelib->func4(self, animObjData, &objdata->moveData, 0, 0) != 0) {
        return 1;
    }
    animObjData->unkF4 = SPShopKeeper_animEndCallback;
    animObjData->unk7A &= ~0x20;
    fsa->unk278 = 0.0f;
    objdata->unk848 |= 4;
    if (arg3 != 0) {
        objAnimAdvance(self, 0.0f, gUpdateRateF, NULL);
    }
    if ((self->seqSlot == -1) && (animObjData->unk62 != 0)) {
        itemIdx = dll_SPShop(objdata->levCtrl)->GetCurrentItemIndex(objdata->levCtrl);
        if (-1 != itemIdx) {
            objdata->unk840 = dll_SPShop(objdata->levCtrl)->GetInitialPrice(objdata->levCtrl, itemIdx);
            objdata->unk842 = dll_SPShop(objdata->levCtrl)->GetMinimumPrice(objdata->levCtrl, itemIdx);
            objdata->unk846 = 0;
            objdata->unk844 = objdata->unk840;
            SPShopKeeper_func_1294(self, objdata->unk840);
        } else {
            objdata->unk849 = 5;
            SPShopKeeper_func_1294(self, objdata->unk849);
        }
        animObjData->unk62 = 0;
        animObjData->decisionCallback = SPShopKeeper_animDecisionCallback;
    }
    for (i = 0; i < animObjData->messageCount; i++) {
        switch (animObjData->messages[i]) {
        case 1:
            SPShopKeeper_spawnScarabs(self, objdata, objdata->unk849);
            objdata->unk848 |= 2;
            break;
        case 2:
            STUBBED_PRINTF("DISAPPEAR\n");
            dll_objfsa->set_anim_state(self, fsa, 3);
            objdata->opacity = 0;
            break;
        case 3:
            STUBBED_PRINTF("APPEAR\n");
            dll_objfsa->set_anim_state(self, fsa, 2);
            objdata->opacity = 255;
            break;
        case 4:
            if (player->id == 0) {
                mapWarpPlayer(0xF, FALSE);
            } else {
                mapWarpPlayer(0xE, FALSE);
            }
            break;
        case 5:
            if (menuGetCurrent() == MENU_SELECTION) {
                ((DLL_Menu16*)menuGetActiveDLL())->vtbl->set_selection_state(0);
            }
            break;
        case 6:
            if (menuGetCurrent() == MENU_SELECTION) {
                ((DLL_Menu16*)menuGetActiveDLL())->vtbl->set_selection_state(2);
            }
            break;
        case 7:
            if (menuGetCurrent() == MENU_SELECTION) {
                ((DLL_Menu16*)menuGetActiveDLL())->vtbl->set_selection_state(4);
            }
            break;
        case 8:
            gDLL_2_Camera->vtbl->change_mode(0, 0x63);
            break;
        default:
            break;
        }
    }
    return 0;
}

// offset: 0xE80 | func: 16
static void SPShopKeeper_animEndCallback(Object* self, Object* override, AnimObj_Data* arg2) {
    SPShopKeeper_Data* objdata = self->data;

    if (objdata->unk848 & 2) {
        menu_func_8000F64C(17, 30);
        menu_func_8000F6CC();
        menuSet(MENU_SCARAB);
        mainSetBits(BIT_626, 1);
        dll_SPShop(objdata->levCtrl)->InitMinigameStats(objdata->levCtrl, floorf(objdata->unk849 * 0.75f));
        gDLL_5_AMSEQ2->vtbl->set(NULL, 0xF5, NULL, 0, NULL);
    } else {
        menuSet(MENU_GAMEPLAY);
    }
    objdata->unk848 = 0;
}

// offset: 0xFC8 | func: 17
static s32 SPShopKeeper_animDecisionCallback(Object* self, Object* override, s32 arg2) {
    s8 xSign;
    s8 ySign;
    u8 var_a0;
    SPShopKeeper_Data* objdata;

    objdata = self->data;
    if (arg2 == 20) {
        joyGetStickMenuXYSign(0, &xSign, &ySign);
        if (ySign < 0) {
            objdata->unk844--;
        } else if (ySign > 0) {
            objdata->unk844++;
        }
        if (objdata->unk83C < objdata->unk844) {
            objdata->unk844 = objdata->unk83C;
        }
        if ((objdata->unk840 * 2) < objdata->unk844) {
            objdata->unk844 = objdata->unk840 * 2;
        } else if (objdata->unk844 < (objdata->unk840 >> 1)) {
            objdata->unk844 = objdata->unk840 >> 1;
        }
        SPShopKeeper_func_1294(self, objdata->unk844);
    } else if (arg2 == 23) {
        joyGetStickMenuXYSign(0, &xSign, &ySign);
        if (ySign < 0) {
            objdata->unk849--;
        } else if (ySign > 0) {
            objdata->unk849++;
        }
        if (objdata->unk83C < objdata->unk849) {
            objdata->unk849 = objdata->unk83C;
        }
        if (objdata->unk849 > 25) {
            objdata->unk849 = 25;
        } else if (objdata->unk849 < 5) {
            objdata->unk849 = 5;
        }
        SPShopKeeper_func_1294(self, objdata->unk849);
    }
    if (!(joyGetPressed(0) & A_BUTTON)) {
        return 0;
    }
    if (objdata->unk844 < objdata->unk842) {
        if (objdata->unk846 < 2) {
            var_a0 = 0;
        } else {
            var_a0 = 2;
        }
    } else {
        var_a0 = 1;
    }
    switch (arg2) {
    case 20:
        if (var_a0 == 0) {
            objdata->unk846++;
        }
        return var_a0 == 0;
    case 21:
        if (var_a0 == 1) {
            dll_SPShop(objdata->levCtrl)->BuyItem(objdata->levCtrl, objdata->unk844);
        }
        return var_a0 == 1;
    case 22:
        return var_a0 == 2;
    default:
        return 0;
    }
}

// offset: 0x1294 | func: 18
static void SPShopKeeper_func_1294(Object* self, s32 arg1) {
    s32 sp2C;
    s32 sp28;
    s32 sp24;

    sp2C = arg1 % 10;
    arg1 = arg1 / 10;
    objExprGetTexAnimator(self, 8, 0)->frame = sp2C << 8;
    sp28 = arg1 % 10;
    arg1 = arg1 / 10;
    objExprGetTexAnimator(self, 7, 0)->frame = sp28 << 8;
    sp24 = arg1;
    if (sp24 >= 0xA) {
        sp24 = 9;
    }
    objExprGetTexAnimator(self, 6, 0)->frame = sp24 << 8;
}

// offset: 0x13BC | func: 19
static s32 SPShopKeeper_state0(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    u8 playSeq;
    s32 seqno;
    SPShopKeeper_Data* objdata;
    SPShopKeeper_Setup* setup;

    objdata = self->data;
    setup = (SPShopKeeper_Setup*)self->setup;
    playSeq = TRUE;
    if (SPShopKeeper_func_558() != 0) {
        seqno = 0;
        if (objdata->unk83C >= setup->unk18) {
            seqno = 2;
        } else {
            playSeq = FALSE;
        }
    } else if (SPShopKeeper_func_564() != 0) {
        seqno = 1;
    } else {
        seqno = 0;
    }
    // play entrance seq
    dll_SPShop(objdata->levCtrl)->PlaySequence(objdata->levCtrl, playSeq, seqno);
    if (playSeq) {
        return FSA_NEXT(1);
    }
    return FSA_NEXT(7);
}

// offset: 0x14A0 | func: 20
static s32 SPShopKeeper_state1(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    f32 var_fa0;
    s32 temp_v0_3;
    Object* player;
    SPShopKeeper_Data* objdata;
    s32 var_v1;
    s32 sp50;
    f32 temp;
    TrackHeightResult** sp48;

    player = objGetPlayer();
    objdata = self->data;
    if (fsa->enteredAnimState) {
        objdata->unk838 = mathRnd(500, 1000);
        objdata->unk848 &= ~8;
    }
    if (objdata->unk848 & 8) {
        if (fsa->unk33A != 0) {
            if ((self->curModAnimId == 0x11) && (fsa->animTickDelta > 0)) {
                objAnimSet(self, 0x12, 0.0f, 0);
            } else {
                objAnimSet(self, 0, 0.0f, 0);
            }
            fsa->animTickDelta = 0.007f;
            objdata->unk848 &= ~8;
            objdata->unk838 = mathRnd(500, 1000);
        }
    } else {
        if ((self->curModAnimId != 0x12) && (self->curModAnimId != 0)) {
            objAnimSet(self, 0, 0.0f, 0);
            fsa->animTickDelta = 0.007f;
        }
    }
    objdata->unk838 -= gUpdateRateF;
    if ((objdata->unk838 <= 0.0f) && !(objdata->unk848 & 8)) {
        if (self->curModAnimId == 0x12) {
            objAnimSet(self, 0x11, 0.99f, 0);
            fsa->animTickDelta = -0.0125f;
        } else {
            sp50 = mathRnd(0, 1);
            objAnimSet(self, data_0[sp50], 0.0f, 0);
            fsa->animTickDelta = data_4[sp50];
        }
        objdata->unk848 |= 8;
    }
    if (mainGetBits(BIT_SP_Entered_Shop) == 0) {
        SPShopKeeper_pushState(objdata->stack, 4);
        return FSA_NEXT(6);
    }
    if (SPShopKeeper_func_7E4(self, player, 0) > 80.0f) {
        var_fa0 = -0.9f;
    } else {
        var_fa0 = 0.0f;
    }
    temp = var_fa0 - fsa->unk278;
    fsa->unk278 += (temp * 0.02f * gUpdateRateF);
    if (fsa->unk278 > -0.002f) {
        fsa->unk278 = 0.0f;
    }
    fsa->unk278 = 0.0f;
    temp_v0_3 = trackGetHeight(self, self->srt.transl.x, self->srt.transl.y, self->srt.transl.z, &sp48, 0, 0);
    for (var_v1 = 0; var_v1 < temp_v0_3; var_v1++) {
        if (sp48[var_v1]->y < self->srt.transl.y) {
            objdata->unk834 = sp48[var_v1]->y + 6.0f;
            break;
        }
    }
    SPShopKeeper_func_954(self, objdata);
    if (self->unkAF & ARROW_FLAG_1_Interacted) {
        gDLL_3_Animation->vtbl->start_obj_sequence(mathRnd(0, 2), self, -1);
        joyDisableButtons(0, A_BUTTON);
    }
    return 0;
}

// offset: 0x1918 | func: 21
static s32 SPShopKeeper_state2(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Object* player;
    SPShopKeeper_Data* objdata;

    player = objGetPlayer();
    objdata = self->data;
    objdata->opacity = 255;
    fsa->animTickDelta = 0.007f;
    if (self->curModAnimId != 0) {
        objAnimSet(self, 0, 0.0f, 0);
    }
    self->unkAF &= ~ARROW_FLAG_8_No_Targetting;
    if (mainGetBits(BIT_SP_Entered_Shop) == 0) {
        SPShopKeeper_pushState(objdata->stack, 1);
        return FSA_NEXT(6);
    }
    SPShopKeeper_func_7E4(self, player, 0);
    SPShopKeeper_func_954(self, objdata);
    if (self->unkAF & ARROW_FLAG_1_Interacted) {
        mainSetBits(BIT_61D, 1);
        joyDisableButtons(0, A_BUTTON);
    }
    return 0;
}

// offset: 0x1A74 | func: 22
static s32 SPShopKeeper_state3(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    SPShopKeeper_Data* objdata;
    s32 sp38;
    s32 sp34;
    s32 sp30;

    objdata = self->data;
    self->unkAF |= ARROW_FLAG_8_No_Targetting;
    objdata->opacity = 0;
    dll_SPShop(objdata->levCtrl)->GetMinigameStats(objdata->levCtrl, &sp38, &sp34, &sp30);
    sp34 -= sp38;
    if ((menu_func_8000FB1C() != 0) || (sp34 >= sp30)) {
        menu_func_8000FA2C();
        menuSet(MENU_GAMEPLAY);
        mainSetBits(BIT_626, 0);
        if (sp34 >= sp30) {
            mainSetBits(BIT_624, 1);
        } else {
            mainSetBits(BIT_625, 1);
        }
        dll_gplay->set_obj_group_status(self->mapID, 6, 0);
        gDLL_5_AMSEQ2->vtbl->set(NULL, 0xF3, NULL, 0, NULL);
    }
    return 0;
}

// offset: 0x1C00 | func: 23
static s32 SPShopKeeper_state4(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    if (mainGetBits(BIT_SP_Entered_Shop) != 0) {
        return FSA_NEXT(5);
    }
    return 0;
}

// offset: 0x1C58 | func: 24
static s32 SPShopKeeper_state5(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    s32 curveTypes[] = {2, 3};
    CurveSetup* curve;
    Object* player;
    SPShopKeeper_Data* objdata;
    s32 opacity;
    s32 curveUID;

    player = objGetPlayer();
    objdata = self->data;
    opacity = objdata->opacity;
    if (fsa->enteredAnimState) {
        if (genericStackIsEmpty(objdata->stack) != 0) {
            curveUID = gDLL_26_Curves->vtbl->func_1E4(
                player->srt.transl.x, 
                player->srt.transl.y, 
                player->srt.transl.z, 
                curveTypes, ARRAYCOUNT(curveTypes), -1);
            if (curveUID != -1) {
                curve = gDLL_26_Curves->vtbl->FindByUID(curveUID);
                self->srt.transl.x = curve->pos.x;
                self->srt.transl.y = curve->pos.y + 6.0f;
                self->srt.transl.z = curve->pos.z;
                self->srt.yaw = curve->unk2C << 8;
                objdata->unk834 = curve->pos.y + 6.0f;
                objdata->unk83E = 0;
                objdata->unk847 = curve->curveType;
            } else {
                STUBBED_PRINTF("SHOP KEEPER: Cannot find valid attach node\n");
            }
            // @bug: curve may be uninitialized here
            if (curve->curveType == 2) {
                SPShopKeeper_pushState(objdata->stack, 1);
            } else {
                SPShopKeeper_pushState(objdata->stack, 2);
                
            }
            fsa->unk278 = 0.0f;
        }
    }
    opacity += (gUpdateRate * 4);
    if (opacity > 255) {
        opacity = 255;
    }
    objdata->opacity = (u8) opacity;
    if (objdata->opacity == 255) {
        return FSA_NEXT(SPShopKeeper_popState(objdata->stack));
    }
    return 0;
}

// offset: 0x1E78 | func: 25
static s32 SPShopKeeper_state6(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    SPShopKeeper_Data* objdata = self->data;
    s32 opacity;
    
    opacity = objdata->opacity;
    opacity -= (gUpdateRate * 4);
    if (opacity < 0) {
        opacity = 0;
    }
    objdata->opacity = opacity;
    fsa->unk278 = 0.0f;
    if (objdata->opacity == 0) {
        return FSA_NEXT(SPShopKeeper_popState(objdata->stack));
    }
    return 0;
}

// offset: 0x1F04 | func: 26
static s32 SPShopKeeper_state7(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    return 0;
}

// offset: 0x1F1C | func: 27
static s32 SPShopKeeper_aiState0(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    return 0;
}
