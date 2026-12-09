#include "PR/ultratypes.h"
#include "dlls/engine/6_amsfx.h"
#include "game/objects/object.h"
#include "sys/gfx/animseq.h"
#include "sys/gfx/model.h"
#include "sys/objects.h"
#include "sys/objtype.h"
#include "sys/objprint.h"
#include "sys/lfx.h"
#include "sys/envfx.h"
#include "game/objects/object_id.h"
#include "dll.h"
#include "sys/main.h"
#include "sys/map_enums.h"
#include "sys/dll.h"
#include "sys/gfx/modgfx.h"
#include "dlls/objects/573_SB_Cloudrunner.h"
#include "sys/joypad.h"
#include "sys/rand.h"
#include "game/gamebits.h"
#include "game/gametexts.h"

/** @file official filename: ship.c */

#define HINT_COUNTER_MAX 200
// 80 in map_enums.h is MOBILE_MAP_DIM2ICEFLOE2...
#define SOME_MAP_ID 80

typedef struct {
/*00*/ f32 x1;
/*04*/ f32 y1;
/*08*/ f32 z1;
/*0C*/ f32 cloudrunnerZ;
/*10*/ s8 _unk10[0x1C - 0x10];
/*1C*/ f32 unk1C;
/*20*/ s16 unk20;
/*22*/ s16 unk22;
/*24*/ s16 unk24;
/*26*/ s16 unk26;
/*28*/ s8 unk28;
/*29*/ s8 unk29;
/*2A*/ s8 unk2A;
/*2B*/ s8 unk2B;
/*2C*/ f32 x2;
/*30*/ f32 y2;
/*34*/ f32 z2;
/*38*/ f32 unk38;
/*3C*/ f32 unk3C;
/*40*/ f32 unk40;
/*44*/ f32 unk44;
/*48*/ Object *cloudrunner;
/*4C*/ Object *shiphead;
/*50*/ void *dll;
/*54*/ f32 x3;
/*58*/ f32 y3;
/*5C*/ f32 z3;
/*60*/ f32 x4;
/*64*/ f32 y4;
/*68*/ f32 z4;
/*6C*/ u32 soundHandle;
/*70*/ u32 soundHandle2;
/*74*/ s16 unk74;
/*76*/ s16 unk76;
/*78*/ s16 unk78;
/*7A*/ s16 unk7A;
/*7C*/ s8 state;
/*7D*/ s8 unk7D;
/*7E*/ s16 mapID;
/*80*/ u8  unk80;
/*82*/ s16 unk82;
/*84*/ s8 unk84;
/*85*/ s8 unk85;
/*86*/ s8 unk86;
/*88*/ s16 _unk88;
/*8A*/ u8 unk8A;
/*8B*/ u8 unk8B;
/*8C*/ s16 hintCounter;
/*8E*/ s8 unk8E;
} SB_Galleon_Data;

typedef struct {
/*00*/ Texture *tex1;
/*04*/ Texture *tex2;
/*08*/ s8 fadeoutStarted;
} Data0;

/*0x0*/ static Data0 _data_0 = { NULL, NULL, FALSE };

enum SB_Galleon_State {
    STATE_0, //Galleon battle
    STATE_1, //Fade to landing on Galleon
    STATE_2, //Landed on Galleon?
    STATE_3, //Arriving at Warlock Mountain (prep-work)
    STATE_4  //Docked at Warlock Mountain?
};

static int SB_Galleon_anim_callback(Object *self, Object *animObj, AnimObj_Data *animObjData, s8 arg3);
static void SB_Galleon_func_B5C(Object *self, Object *override, AnimObj_Data *arg2);

// offset: 0x0 | ctor
void SB_Galleon_ctor(void *dll) { }

// offset: 0xC | dtor
void SB_Galleon_dtor(void *dll) { }

// offset: 0x18 | func: 0 | export: 0
void SB_Galleon_setup(Object *self, ObjSetup *setup, s32 arg2) {
    SB_Galleon_Data *objdata;

    objdata = self->data;
    objAddObjectType(self, OBJTYPE_Baddie);
    objSetPriority(self, OBJPRIORITY_MOBILE_MAP);
    self->animCallback = SB_Galleon_anim_callback;
    objdata->x2 = self->srt.transl.x;
    objdata->y2 = self->srt.transl.y;
    objdata->z2 = self->srt.transl.z;
    objdata->unk2A = 1;
    objdata->unk26 = 240;
    objdata->unk7A = 240;
    objdata->unk80 = 0;
    objdata->hintCounter = HINT_COUNTER_MAX;
    objdata->mapID = self->mapID;
    self->srt.yaw = M_90_DEGREES;
    self->srt.pitch = 0;
    self->srt.roll = 0;
    _data_0.tex1 = texLoadTexture(365);
    _data_0.tex2 = texLoadTexture(137);
    if (0) { }
    objdata->soundHandle2 = 0;
    objdata->unk8E = 100;
    gDLL_29_Gplay->vtbl->set_act(self->mapID, 1);
    lfxAction(self, self, 88, 0, 0, 0);
}

#ifndef NON_MATCHING
// offset: 0x16C | func: 1 | export: 1
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/572_SB_Galleon/SB_Galleon_control.s")
#else
// matches but needs other functions
void SB_Galleon_func_B88(Object *self);
void SB_Galleon_func_EAC(Object *self);
void SB_Galleon_control(Object *self) {
    SB_Galleon_Data *objdata = self->data;

    self->mapID = objdata->mapID;
    if (!mainGetBits(BIT_SB_Battle_Started)) {
        if (!gDLL_29_Gplay->vtbl->get_obj_group_status(self->mobileMapID, 1)) {
            gDLL_29_Gplay->vtbl->set_obj_group_status(self->mobileMapID, 1, 1);
        }
        if (!gDLL_29_Gplay->vtbl->get_obj_group_status(self->mobileMapID, 3)) {
            gDLL_29_Gplay->vtbl->set_obj_group_status(self->mobileMapID, 3, 1);
        }
        self->unkDC = 0;
        return;
    }
    if ((objdata->unk8A == 0) && (objdata->state > STATE_0)) {
        objdata->unk8A = 1;
    }
    switch (objdata->state) {
    case STATE_0:
        SB_Galleon_func_EAC(self);
        break;
    case STATE_1:
        gDLL_28_ScreenFade->vtbl->fade_reversed(10, SCREEN_FADE_BLACK);
        gDLL_3_Animation->vtbl->start_obj_sequence(3, self, -1);
        objdata->state = STATE_2;
        break;
    case STATE_2:
        SB_Galleon_func_B88(self);
        break;
    case STATE_3:
        gDLL_29_Gplay->vtbl->set_act(MAP_WARLOCK_MOUNTAIN, 1);
        self->mapID = -1;
        gDLL_28_ScreenFade->vtbl->fade_reversed(80, SCREEN_FADE_BLACK);
        gDLL_3_Animation->vtbl->start_obj_sequence(2, self, -1);
        if (gDLL_29_Gplay->vtbl->get_obj_group_status(SOME_MAP_ID, 5)) {
            gDLL_29_Gplay->vtbl->set_obj_group_status(SOME_MAP_ID, 5, 0);
        }
        objdata->state = STATE_4;
        break;
    }
}

#endif

// offset: 0x42C | func: 2 | export: 2
void SB_Galleon_update(Object *self) { }

// offset: 0x438 | func: 3 | export: 3
void SB_Galleon_print(Object *self, Gfx **gdl, Mtx **mtxs, Vtx **vtxs, DLTri **pols, s8 visibility) {
    if (visibility) {
        objprintDrawModel(self, gdl, mtxs, vtxs, pols, 1.0f);
    }
}

// offset: 0x48C | func: 4 | export: 4
void SB_Galleon_free(Object *self, s32 a1) {
    SB_Galleon_Data *objdata;

    objdata = self->data;
    if (_data_0.tex1) {
        texFreeTexture(_data_0.tex1);
        _data_0.tex1 = NULL;
    }
    if (_data_0.tex2) {
        texFreeTexture(_data_0.tex2);
        _data_0.tex2 = NULL;
    }
    if (objdata->soundHandle) {
        dll_amSfx->Stop(objdata->soundHandle);
    }
    if (objdata->soundHandle2) {
        dll_amSfx->Stop(objdata->soundHandle2);
    }
    if (_data_0.tex1) { }
    objFreeObjectType(self, OBJTYPE_Baddie);
    if ((objdata->unk8A != 0) && (a1 == 0)) {
        objdata->unk8A = 0;
    }
}

// offset: 0x5A4 | func: 5 | export: 5
u32 SB_Galleon_get_model_flags(Object *self) {
    return MODFLAGS_NONE;
}

// offset: 0x5B4 | func: 6 | export: 6
u32 SB_Galleon_get_data_size(Object *self, u32 a1) {
    return sizeof(SB_Galleon_Data);
}

// offset: 0x5C8 | func: 7 | export: 7
s32 SB_Galleon_func_5C8(Object *self) {
    SB_Galleon_Data *objdata;

    objdata = self->data;
    if (objdata->unk29 != 1) {
        if (objdata->unk29 >= 2) {
            dll_amSfx->Play(NULL, SOUND_10A_Galleon_Roar, 97, NULL, NULL, 0, NULL);
        }
        objdata->unk2B++;
        return 1;
    }
    if ((objdata->unk84 == 0) || (objdata->unk84 == 1)) {
        objdata->unk86++;
        return 1;
    }
    return 0;
}

// offset: 0x68C | func: 8 | export: 8
s8 SB_Galleon_func_68C(Object *self) {
    SB_Galleon_Data *objdata;

    objdata = self->data;
    return objdata->unk2B;
}

// offset: 0x69C | func: 9 | export: 9
s8 SB_Galleon_func_69C(Object *self) {
    SB_Galleon_Data *objdata;

    objdata = self->data;
    if ((objdata->unk29 == 0) && (objdata->unk26 > 0)) {
        return -2;
    }
    if (objdata->unk29 == 1 && (objdata->unk84 == 2 || objdata->unk84 == 3 || objdata->unk84 == 5)) {
        return -1;
    }
    return objdata->unk29;
}

// offset: 0x700 | func: 10 | export: 10
u8 SB_Galleon_func_700(Object *self) {
    SB_Galleon_Data *objdata;

    objdata = self->data;
    return objdata->unk80;
}

// offset: 0x710 | func: 11 | export: 11
s32 SB_Galleon_func_710(Object* self) {
    SB_Galleon_Data *objData;
    s32 temp;

    objData = self->data;
    
    if (objData->unk29 == 1) {
        temp = objData->unk86;
        if (objData->unk86 >= 5) {
            temp = objData->unk86 - 5;
        } else {
            temp = objData->unk86;
        }

        return 540 + 90*(-temp); 
    } else {
        return 1600;
    }
}

// offset: 0x770 | func: 12
int SB_Galleon_anim_callback(Object *self, Object *animObj, AnimObj_Data *animObjData, s8 arg3) {
    s32 i;
    Object **objects;
    SB_Galleon_Data *objdata;
    DLL_IModgfx *tempDll;
    s32 objIndex;
    s32 objCount;

    objdata = self->data;
    self->mapID = -1;
    objdata->unk44 = 0.0f;
    objdata->unk38 = 0.0f;
    objdata->unk3C = 0.0f;
    objdata->unk40 = 0.0f;
    animObjData->unkF4 = SB_Galleon_func_B5C;

    for (i = 0; i < animObjData->messageCount; i++) {
        switch (animObjData->messages[i]) {
        case 1:
            objdata->unk7D = 1-objdata->unk7D;
            break;
        case 2:
            if (objdata->unk80 == 1)
                objdata->unk80 = 0;
            else
                objdata->unk80 = 1;
            break;
        case 3:
            objdata->dll = tempDll = dllLoad(DLL_ID_139, 1);
            objects = objGetObjects(&objIndex, &objCount);
            for (i = objIndex; i < objCount; i++) {
                if (objects[i]->id == OBJ_SB_ShipHead) {
                    objdata->shiphead = objects[i];
                    i = objCount;
                }
            }
            if (objdata->shiphead) {
                tempDll->vtbl->Spawn(objdata->shiphead, 1, 0, 0x10000 | 0x2, -1, NULL);
            }
            objdata->unk82 = 0;
            break;
        case 4:
            dllFree(objdata->dll);
            objdata->dll = NULL;
            break;
        case 5:
            if (objdata->unk80 == 2)
                objdata->unk80 = 0;
            else
                objdata->unk80 = 2;
            break;
        case 6:
            if (objdata->soundHandle == 0)
                objdata->soundHandle = dll_amSfx->Play(self, SOUND_17B_Galleon_Rumble_Loop, MAX_VOLUME, NULL, NULL, 0, NULL);
            break;
            // @fake
            if ((s32)&self) {}
        case 7:
            if (objdata->soundHandle) {
                dll_amSfx->Stop(objdata->soundHandle);
                objdata->soundHandle = 0;
            }
            break;
        case 8:
            if (objdata->unk80 == 8) {
                objdata->unk80 = 1;
            } else {
                objdata->unk80 = 8;
            }
            break;
        }
    }

    if (objdata->unk7D == 0) {
        self->unkDC = 7;
    } else {
        self->unkDC = 8;
    }
    if (self->unkDC == 8) {
        gDLL_12_Minic->vtbl->func9(-25.0f, 0.0f);
        gDLL_12_Minic->vtbl->func7(0);
    }
    
    animObjData->unk7A = -1;
    animObjData->unk62 = 0;
    objdata->unk82 -= gUpdateRate;
    if (objdata->unk82 <= 0 && objdata->dll) {
        objdata->unk82 = 50;
        if (objdata->shiphead) {
            tempDll = objdata->dll;
            tempDll->vtbl->Spawn(objdata->shiphead, 0, 0, 0x10000 | 0x2, -1, NULL);
        }
    }
    return 0;
}

// offset: 0xB5C | func: 13
void SB_Galleon_func_B5C(Object *self, Object *override, AnimObj_Data *arg2) {
    SB_Galleon_Data *objdata;

    objdata = self->data;
    objdata->x2 = self->srt.transl.x;
    objdata->y2 = self->srt.transl.y;
    objdata->z2 = self->srt.transl.z;
}

// offset: 0xB88 | func: 14
void SB_Galleon_func_B88(Object *self) {
    s32 _pad[2];
    f32 roll;
    SB_Galleon_Data *objdata;
    Object *player;
    s32 new_var;

    self->unkDC = 7;
    objdata = self->data;

    if (mainGetBits(BIT_SB_Scales_Intro) && (!mainGetBits(BIT_SB_Found_Kyte))) {
        _data_0.fadeoutStarted = TRUE;
        mainSetBits(BIT_SB_Found_Kyte, 1);
        gDLL_28_ScreenFade->vtbl->fade(10, SCREEN_FADE_BLACK);
    }

    if (objdata->unk8E != 0) {
        player = objGetPlayer();
        envfxAction(player, objGetPlayer(), 148, 0);
        objdata->unk8E = 0;
    }

    if ((_data_0.fadeoutStarted) && gDLL_28_ScreenFade->vtbl->is_complete()) {
        gDLL_28_ScreenFade->vtbl->fade_reversed(80, SCREEN_FADE_BLACK);
        gDLL_3_Animation->vtbl->start_obj_sequence(1, self, -1);
        objdata->state = STATE_3;
        _data_0.fadeoutStarted = FALSE;
    }
    
    gDLL_12_Minic->vtbl->func9(-25.0f, 0.0f);
    gDLL_12_Minic->vtbl->func7(0);
    roll = mathSinfInterp(objdata->unk74);
    if (objdata->unk8B == 0) {
        if (roll < -0.9f) {
            dll_amSfx->Play(NULL, SOUND_27A_Wood_Creak_A, MAX_VOLUME, NULL, NULL, 0, NULL);
            objdata->unk8B = 1;
        } else if (roll > 0.9f) {
            dll_amSfx->Play(NULL, SOUND_27B_Wood_Creak_B, MAX_VOLUME, NULL, NULL, 0, NULL);
            objdata->unk8B = 1;
        }
    } else if ((roll > -0.1f) && (roll < 0.1f)) {
        objdata->unk8B = 0;
    }

    self->srt.roll = (s16) ((s32) (roll * 432.0f));
    new_var = ((u16)objdata->unk74) + (gUpdateRate << 7);
    objdata->unk74 = (s16) new_var;
}

#ifndef NON_MATCHING
// offset: 0xEAC | func: 15
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/572_SB_Galleon/SB_Galleon_func_EAC.s")
#else
// - https://decomp.me/scratch/ABRkv
// - https://decomp.me/scratch/4i3ED (default.dol)
void SB_Galleon_func_EAC(Object *self) {
    f32 f30; // spF4
    f32 f28; // spF0
    f32 f31; // spEC
    f32 mag; // spE8
    f32 f27; // spE4
    f32 f26; // spE0
    f32 f29; // spDC
    f32 spD8; // f21
    f32 spD4; // f22
    f32 spD0; // f20
    f32 spCC;
    f32 spC8; // f23
    Object **objects;
    s32 objIndex; // spC0
    s32 objCount; // cpBC
    s32 temp_v1_2; // spB8
    s32 temp_v0_14;
    s32 spB0;
    ObjSetup *setup; // spAC
    SB_Galleon_Data *objdata; // spA8
    Object *cloudrunner; // spA4
    s32 temp_t3_3;
    SRT transform; // sp88
    f32 sp84;
    MtxF mtx; // sp44
    s32 var_a0_3;

    setup = self->setup;
    objdata = self->data;
    sp84 = 120.0f;
    self->mapID = -1;
    if ((objdata->cloudrunner != NULL) && (objdata->cloudrunner->srt.flags & OBJFLAG_UNK_40)) {
        objdata->cloudrunner = NULL;
    }
    if (objdata->cloudrunner == NULL) {
        objects = objGetObjects(&objIndex, &objCount);
        for (var_a0_3 = objIndex; var_a0_3 < objCount; var_a0_3++) {
            if (objects[var_a0_3]->id == OBJ_SB_Cloudrunner) {
                objdata->cloudrunner = objects[var_a0_3];
                var_a0_3 = objCount;
            }
        }
    }
    if (objdata->unk29 >= 2) {
        if (objdata->soundHandle == 0) {
            objdata->soundHandle = dll_amSfx->Play(self, SOUND_17B_Galleon_Rumble_Loop, MAX_VOLUME, NULL, NULL, 0, NULL);
        }
    } else {
        if (objdata->soundHandle != 0) {
            dll_amSfx->Stop(objdata->soundHandle);
            objdata->soundHandle = 0;
        }
    }
    cloudrunner = objdata->cloudrunner;
    if (cloudrunner == 0) {
        return;
    }
    
    if ((cloudrunner != NULL) && (cloudrunner->unkDC == 0)) {
        ((DLL_573_SB_Cloudrunner*)cloudrunner->dll)->vtbl->func7(cloudrunner, &objdata->x3, &objdata->y3, &objdata->z3);
    }
    objdata->unk26 -= gUpdateRate;
    if (objdata->unk26 < 0) {
        objdata->unk26 = 0;
    }
    if (objdata->unk2B == 7) {
        objdata->unk80 = 3;
    } else if (objdata->unk2B == 8) {
        objdata->unk80 = 4;
    } else if (objdata->unk2B == 9) {
        objdata->unk80 = 5;
    }
    switch (objdata->unk29) {
    case 0:                                     /* switch 1 */
        sp84 = 120.0f;
        if (objdata->soundHandle2 != 0) {
            dll_amSfx->Stop(objdata->soundHandle2);
            objdata->soundHandle2 = 0;
        }
        gDLL_2_Camera->vtbl->func22(&sp84, 0);
        self->unkDC = 1;
        
        f27 = objdata->x3 - 1600.0f;
        f29 = (mathCosfInterp(objdata->unk20) * 150.0f) + objdata->z3;
        f26 = 300.0f; // @fake (possibly)
        f26 = (mathSinfInterp(objdata->unk20) * 60.0f) + (objdata->y3 - f26);

        objdata->unk20 += (gUpdateRate * 0xB6);

        f30 = (f27 - self->srt.transl.x); // f14
        f28 = (f26 - self->srt.transl.y); // f12
        f31 = (f29 - self->srt.transl.z); // f18

        objdata->unk1C = 3.0f;

        f30 *= 0.03125f;
        f28 *= 0.03125f;
        f31 *= 0.03125f;

        if (f30 > objdata->unk1C)
            f30 = objdata->unk1C;
        if (f30 < -objdata->unk1C)
            f30 = -objdata->unk1C;
        
        if (f28 > objdata->unk1C)
            f28 = objdata->unk1C;
        if (f28 < -objdata->unk1C)
            f28 = -objdata->unk1C;
        
        if (f31 > objdata->unk1C)
            f31 = objdata->unk1C;
        if (f31 < -objdata->unk1C)
            f31 = -objdata->unk1C;
        
        if (objdata->unk7A < 120) {
            f28 = 0.0f * 1.0f;
        } else if (objdata->unk7A < 180) {
            spD4 = (objdata->unk7A - 120) / 60.0f;
            f28 *= spD4;
        }

        objdata->unk7A += gUpdateRate;

        objdata->x1 += (f30 - objdata->x1) / 16.0f;
        objdata->y1 += (f28 - objdata->y1) / 16.0f;
        objdata->z1 += (f31 - objdata->z1) / 16.0f;
        
        spD8 = 637.0f;
        spD4 = 0.01f;
        spD0 = 10.0f;
        if (joyGetPressed(0) & U_JPAD) {
            objdata->unk2B++;
        }
        if (objdata->unk28 == 0) {
            switch (objdata->unk2B) {
                case 0:
                    if (objdata->hintCounter != 0) {
                        objdata->hintCounter--;
                        if (objdata->hintCounter <= 0) {
                            gDLL_22_Subtitles->vtbl->func_368(GAMETEXT_007_SB_CloudRunner_battle_tips_1);
                            dll_amSfx->Play(NULL, SOUND_25F_SB_CloudRunner_battle_tips_1, MAX_VOLUME, NULL, NULL, 0, NULL);
                            objdata->hintCounter = HINT_COUNTER_MAX;
                        }
                    }
                    break;
                case 1:
                    break;
                default:
                    objdata->unk2B = 2;
                    objdata->hintCounter = HINT_COUNTER_MAX;
                    objdata->unk7A = 0;
                    objdata->unk29 = 1;
                    objdata->unk28 = 1;
                    objdata->unk86 = 0;
                    objdata->unk84 = 0;
                    break;
            }
        } else {
            switch (objdata->unk2B) {
                case 3:
                    if (objdata->hintCounter != 0) {
                        objdata->hintCounter--;
                        if (objdata->hintCounter <= 0) {
                            gDLL_22_Subtitles->vtbl->func_368(GAMETEXT_007_SB_CloudRunner_battle_tips_1);
                            dll_amSfx->Play(NULL, SOUND_25F_SB_CloudRunner_battle_tips_1, MAX_VOLUME, NULL, NULL, 0, NULL);
                            objdata->hintCounter = HINT_COUNTER_MAX;
                        }
                    }
                    break;
                case 4:
                    break;
                default:
                    objdata->unk2B = 5;
                    objdata->unk29 = 1;
                    objdata->unk28 = 2;
                    objdata->hintCounter = HINT_COUNTER_MAX;
                    objdata->unk7A = 0;
                    objdata->unk84 = 0;
                    break;
            }
        }
        break;
    case 1:
        self->unkDC = 2;
        sp84 = 120.0f;
        gDLL_2_Camera->vtbl->func22(&sp84, 0);
        if (objdata->hintCounter != 0) {
            objdata->hintCounter--;
        }
        switch (objdata->unk84) {
        case 0:
            f27 = objdata->x3 - 1700.0f;
            f29 = objdata->z3;
            f26 = cloudrunner->srt.transl.y + 260.0f;
            if ((objdata->hintCounter <= 0) && ((objdata->unk86 == 0) || (objdata->unk86 == 5))) {
                gDLL_22_Subtitles->vtbl->func_368(GAMETEXT_065_SB_CloudRunner_battle_tips_2);
                dll_amSfx->Play(NULL, SOUND_260_SB_CloudRunner_battle_tips_2, MAX_VOLUME, NULL, NULL, 0, NULL);
                objdata->hintCounter = HINT_COUNTER_MAX;
            }
            if (objdata->soundHandle2 == 0) {
                dll_amSfx->Play(NULL, SOUND_140_Galleon_Propeller_Loop, 80, &objdata->soundHandle2, NULL, 0, NULL);
                dll_amSfx->Play(NULL, SOUND_277_Galleon_Creaking, MAX_VOLUME, NULL, NULL, 0, NULL);
            }
            break;
        case 1:
            f27 = objdata->x3 - 800.0f;
            f29 = objdata->z3;
            f26 = cloudrunner->srt.transl.y + 260.0f;
            break;
        case 2:
            f27 = cloudrunner->srt.transl.x - 535.0f;
            f29 = objdata->z3 - 100.0f;
            f26 = cloudrunner->srt.transl.y + 250.0f;
            objdata->unk85 = 0;
            break;
        case 3:
            f27 = cloudrunner->srt.transl.x - 535.0f;
            f29 = objdata->z3 + 220.0f;
            f26 = cloudrunner->srt.transl.y + 250.0f;
            f31 = cloudrunner->srt.transl.z - objdata->z2;
            f29 += f31;
            objdata->unk85 = 0;
            break;
        case 4:
            f27 = cloudrunner->srt.transl.x - 535.0f;
            f29 = objdata->z3 + 100.0f;
            f26 = cloudrunner->srt.transl.y + 250.0f;
            objdata->unk85 = 0;
            break;
        case 5:
            f27 = cloudrunner->srt.transl.x - 535.0f;
            f29 = objdata->z3 - 220.0f;
            f26 = cloudrunner->srt.transl.y + 250.0f;
            f31 = cloudrunner->srt.transl.z - objdata->z2;
            f29 += f31;
            objdata->unk85 = 0;
            break;
        default:
            objdata->unk85 = 0;
            f27 = objdata->x3 - 880.0f;
            f29 = objdata->z3;
            f26 = cloudrunner->srt.transl.y + 260.0f;
            break;
        }

        // @diff
        f30 = f27 - self->srt.transl.x;
        f28 = f26 - self->srt.transl.y;
        f31 = f29 - self->srt.transl.z;
        objdata->unk1C = 3.0f;
        mag = sqrtf(SQ(f30) + SQ(f28) + SQ(f31));
        f30 *= 0.03125f;
        f28 *= 0.03125f;
        f31 *= 0.03125f;
        CLAMP(f30, -4.0f, 4.0f);
        CLAMP(f28, -1.5f, 1.5f);
        CLAMP(f31, -3.5f, 3.5f);
        objdata->unk7A += gUpdateRate;
        objdata->x1 += (f30 - objdata->x1) / 8.0f;
        objdata->y1 += (f28 - objdata->y1) / 14.0f;
        objdata->z1 += (f31 - objdata->z1) / 24.0f;
        spD8 = 637.0f;
        spD4 = 0.005f;
        spD0 = 0;
        switch (objdata->unk84) {
        case 0:
            if (mag < 15.0f) {
                objdata->unk84 = 1;
                objdata->unk7A = 0;
            }
            break;
        case 1:
            if (mag < 10.0f) {
                objdata->unk84 = 2;
                f31 = cloudrunner->srt.transl.z - objdata->z2;
                if (f31 > 0) {
                    objdata->unk84 = 2;
                } else if (f31 < 0) {
                    objdata->unk84 = 4;
                } else {
                    objdata->unk84 = (s8) (mathRnd(1, 2) * 2);
                }
            }
            break;
        case 2:
            if (mag < 10.0f) {
                objdata->unk84 = 3;
                objdata->unk7A = 3;
            }
            break;
        case 3:
            if (mag < 10.0f) {
                objdata->unk84 = 0;
                objdata->unk7A = 0;
            }
            break;
        case 4:
            if (mag < 10.0f) {
                objdata->unk84 = 5;
                objdata->unk7A = 3;
            }
            break;
        case 5:
            if (mag < 10.0f) {
                objdata->unk84 = 0;
                objdata->unk7A = 0;
            }
            break;
        default:
            if (mag < 25.0f) {
                if (objdata->unk2B == 2) {
                    objdata->unk7A = 0;
                    objdata->unk29 = 0;
                    objdata->unk2B = 3;
                } else if (objdata->unk2B == 5) {
                    objdata->unk29 = 2;
                    objdata->unk2B = 6;
                }
            }
            break;
        }
        objdata->unk26 = 300;
        if ((objdata->unk86 >= 5) && (objdata->unk2B < 3)) {
            objdata->unk29 = 0;
            objdata->unk28 = 1;
            objdata->unk2B = 3;
            objdata->unk86 = 5;
            objdata->hintCounter = HINT_COUNTER_MAX;
        } else if (objdata->unk86 >= 5) {
            objdata->unk29 = 2;
            objdata->unk28 = 3;
            objdata->unk2B = 6;
            objdata->hintCounter = HINT_COUNTER_MAX;
            objdata->cloudrunnerZ = cloudrunner->srt.transl.z;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        sp84 = 120.0f;
        // temp_a0_3 = objdata->soundHandle2;
        if (objdata->soundHandle2 != 0) {
            // spA8 = objdata;
            dll_amSfx->Stop(objdata->soundHandle2);
            objdata->soundHandle2 = 0;
        }
        // spA8 = objdata;
        gDLL_2_Camera->vtbl->func22(&sp84, 0);
        self->unkDC = 3;
        // temp_v0_13 = objdata->unk8C;
        if (objdata->hintCounter != 0) {
            objdata->hintCounter--;
        }
        // temp_t3_2 = objdata->unk29;
        switch (objdata->unk29) {
        case 2:
            spC8 = 20.0f;
            f27 = objdata->x3 - 4700.0f;
            f29 = objdata->z3 - (1500.0f * objdata->unk2A);
            f26 = objdata->y3;
            spCC = 1000.0f;
            spB0 = 3;
            break;
        case 3:
            spC8 = 12.0f;
            f27 = objdata->x3 - 5000.0f;
            f29 = objdata->z3 - (1000.0f * objdata->unk2A);
            f26 = objdata->y3 + 100.0f;
            spB0 = 4;
            spCC = 700.0f;
            break;
        case 4:
            spC8 = 12.0f;
            f27 = objdata->x3 - 4700.0f;
            f29 = objdata->z3 - (10.0f * objdata->unk2A);
            f26 = objdata->y3 + 100.0f;
            spB0 = 5;
            spCC = 700.0f;
            break;
        case 5:
            spC8 = 10.0f;
            self->unkDC = 4;
            f27 = objdata->x3 - 1100.0f;
            f29 = objdata->z3;
            f26 = objdata->y3 - 100.0f;
            spB0 = 6;
            spCC = 700.0f;
            if ((objdata->hintCounter <= 0) && (objdata->unk2B == 6)) {
                gDLL_22_Subtitles->vtbl->func_368(GAMETEXT_069_SB_CloudRunner_battle_tips_3);
                dll_amSfx->Play(NULL, SOUND_261_SB_CloudRunner_battle_tips_3, MAX_VOLUME, NULL, NULL, 0, NULL);
                objdata->hintCounter = HINT_COUNTER_MAX;
            }
            break;
        case 6:
            spC8 = 4.0f;
            f27 = objdata->x3 + 200.0f;
            f29 = objdata->z3 - (1500.0f * objdata->unk2A);
            f26 = objdata->y3 + 250.0f;
            spB0 = 7;
            spCC = 100.0f;
            break;
        case 7:
            spC8 = 4.0f;
            f27 = objdata->x3 + 1400.0f;
            f29 = objdata->z3;
            f26 = cloudrunner->srt.transl.y + 280.0f;
            spB0 = 8;
            spCC = 100.0f;
            break;
        case 8:
            spC8 = 8.0f;
            f27 = objdata->x3 - 1200.0f;
            f29 = objdata->z3;
            f26 = cloudrunner->srt.transl.y + 100.0f;
            spB0 = 2;
            spCC = 200.0f;
        }
        // @diff
        f30 = f27 - objdata->x2;
        f28 = f26 - objdata->y2;
        f31 = f29 - objdata->z2;
        objdata->unk1C += (spC8 - objdata->unk1C) / 30.0f; 
        mag = sqrtf(SQ(f30) + SQ(f31));
        if ((objdata->unk29 == 5) && (mag < 3000.0f)) {
            self->unkDC = 5;
        }
        if (mag < spCC) {
            if (objdata->unk29 == 5) {
                objdata->unk2A = -objdata->unk2A;
            }
            objdata->unk29 = spB0;
        }
        // spA8 = objdata;
        temp_v1_2 = mathAtan2f(f30, f31) + M_180_DEGREES;
        // spB8 = temp_v1_2;
        temp_v0_14 = mathAtan2f(f28, mag);
        var_a0_3 = temp_v1_2 - (self->srt.yaw & 0xFFFF);
        CIRCLE_WRAP(var_a0_3);
        objdata->unk24 += ((s32) ((var_a0_3 - objdata->unk24) * gUpdateRate) >> 4);
        if ((objdata->unk29 == 3) || (objdata->unk29 == 4)) {
            self->srt.yaw += (s32) (objdata->unk24 * gUpdateRate) / 60;
        } else if ((objdata->unk29 == 6) || (objdata->unk29 == 2)) {
            self->srt.yaw += (s32) (objdata->unk24 * gUpdateRate) / 120;
        } else {
            self->srt.yaw += (s32) (objdata->unk24 * gUpdateRate) / 60;
        }
        var_a0_3 = temp_v0_14 - (self->srt.pitch & 0xFFFF);
        CIRCLE_WRAP(var_a0_3);
        self->srt.pitch += (var_a0_3 * gUpdateRate) >> 6;
        // @diff
        f30 = objdata->x3 - self->srt.transl.x;
        f31 = objdata->z3 - self->srt.transl.z;
        mag = sqrtf(SQ(f30) + SQ(f31));
        // @diff
        mag -= 1450.0f; // default.dol code
        if (mag > 0.0f){} // default.dol code
        temp_v1_2 = objdata->unk24 * 0.45f;
        temp_t3_3 = (s32) (temp_v1_2 - self->srt.roll) >> 3;
        if (temp_t3_3 > 0x3C) {
            temp_t3_3 = 0x3C;
        }
        if (temp_t3_3 < -0x3C) {
            temp_t3_3 = -0x3C;
        }
        self->srt.roll += temp_t3_3 * gUpdateRateF;
        if (((objdata) && (objdata)) && (objdata)){} // @fake
        transform.transl.x = 0;
        transform.transl.y = 0;
        transform.transl.z = 0;
        transform.scale = 1.0f;
        transform.yaw = self->srt.yaw;
        transform.pitch = self->srt.pitch;
        transform.roll = self->srt.roll;
        mathYprXyzMtx(&mtx, &transform);
        mathMtxXFMF(&mtx, 0, 0, -objdata->unk1C * gUpdateRateF, &objdata->x1, &objdata->y1, &objdata->z1);
        if (objdata->unk29 == 7) {
            objdata->x2 = f27;
            objdata->y2 = f26;
            objdata->z2 = f29;
            objdata->unk38 = 0;
            objdata->unk3C = 0;
            objdata->unk40 = 0;
        } else {
            objdata->x2 += objdata->x1;
            objdata->y2 += objdata->y1;
            objdata->z2 += objdata->z1;
        }
        spD4 = 0.17f;
        self->srt.transl.x = objdata->x2 + objdata->unk38;
        self->srt.transl.y = objdata->y2 + objdata->unk3C;
        self->srt.transl.z = objdata->z2 + objdata->unk40 + (cloudrunner->srt.transl.z - objdata->cloudrunnerZ);
        if (objdata->unk2B >= 7) {
            if (objdata->unk78 == 0) {
                gDLL_28_ScreenFade->vtbl->fade(65, SCREEN_FADE_BLACK);
            }
            objdata->unk78 += gUpdateRate;
            if (objdata->unk78 >= 66) {
                self->srt.yaw = M_90_DEGREES;
                objdata->unk29 = 6;
                gDLL_12_Minic->vtbl->func7(0);\
                gDLL_12_Minic->vtbl->func8(0);\
                gDLL_12_Minic->vtbl->func9(0.0f, 25.0f);
                if (objdata->unk8A == 0) {
                    objdata->unk8A = 1;
                }
                objdata->state = STATE_1;
                gDLL_28_ScreenFade->vtbl->fade_reversed(25, SCREEN_FADE_BLACK);
                self->srt.transl.x = setup->x;
                self->srt.transl.y = setup->y;
                self->srt.transl.z = setup->z;
                if (objdata->soundHandle != 0) {
                    dll_amSfx->Stop(objdata->soundHandle);
                    objdata->soundHandle = 0;
                }
                gDLL_29_Gplay->vtbl->set_obj_group_status(SOME_MAP_ID, 3, 0);
                gDLL_29_Gplay->vtbl->set_obj_group_status(SOME_MAP_ID, 2, 1);
                gDLL_29_Gplay->vtbl->set_obj_group_status(SOME_MAP_ID, 5, 1);
                gDLL_3_Animation->vtbl->start_obj_sequence(0, self, -1);
                dll_task->MarkTaskCompleted(TASK_NUM(GAMETEXT_0F5_Task_001));
                return;
            }
        }
        break;
    default:
        self->unkDC = 7;
        break;
    }
    if (objdata->unk29 < 2) {
        objdata->x2 += ((objdata->x1 * gUpdateRateF * objdata->unk44));
        objdata->y2 += ((objdata->y1 * gUpdateRateF * objdata->unk44));
        objdata->z2 += ((objdata->z1 * gUpdateRateF * objdata->unk44));
        objdata->unk44 += 0.004166667f;
        if (objdata->unk44 > 1.0f) {
            objdata->unk44 = 1.0f;
        }
        objdata->x4 = (objdata->x4 + ((spD8 - objdata->x4) * gUpdateRateF * 0.0625f));
        objdata->y4 = (objdata->y4 + ((spD0 - objdata->y4) * gUpdateRateF * 0.0625f));
        objdata->z4 = (objdata->z4 + ((spD4 - objdata->z4) * gUpdateRateF * 0.0625f));
        if (objdata->unk29 == 0) {
            objdata->unk40 -= cloudrunner->srt.roll / objdata->x4;
            objdata->unk3C -= cloudrunner->srt.pitch / objdata->x4;
            objdata->unk40 -= objdata->unk40 * objdata->z4 * gUpdateRateF;
            objdata->unk3C -= objdata->unk3C * objdata->z4 * gUpdateRateF;
            temp_v1_2 = (s16) (-objdata->unk40 * objdata->y4);
            var_a0_3 = (s16) (-objdata->unk3C * objdata->y4 * 0.5f);
        } else {
            objdata->unk40 -= ((objdata->unk40 * objdata->z4 * gUpdateRateF));
            objdata->unk3C -= ((objdata->unk3C * objdata->z4 * gUpdateRateF));
            temp_v1_2 = 0;
            var_a0_3 = 0;
        }
        self->srt.transl.x = objdata->x2 + (objdata->unk38 * objdata->unk44);
        self->srt.transl.y = objdata->y2 + (objdata->unk3C * objdata->unk44);
        self->srt.transl.z = objdata->z2 + (objdata->unk40 * objdata->unk44);
        objdata->unk22 += ((temp_v1_2 - objdata->unk22) * gUpdateRate) >> 4;
        self->srt.pitch += ((var_a0_3 - self->srt.pitch) * gUpdateRate) >> 4;
        self->srt.yaw = objdata->unk22 + M_90_DEGREES;
        self->srt.roll = self->srt.yaw - M_90_DEGREES;
    }
}
#endif
