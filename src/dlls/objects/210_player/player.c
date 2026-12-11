#include "PR/ultratypes.h"
#include "PR/gbi.h"
#include "PR/os.h"
#include "dlls/engine/29_gplay.h"
#include "dlls/engine/85_attentioncam.h"
#include "dlls/objects/420_DFropenode.h"
#include "game/objects/object.h"
#include "game/objects/object_id.h"
#include "game/gamebits.h"
#include "game/objects/setups/102_LFXEmitter.h"
#include "game/objects/setups/38_Projectile.h"
#include "game/objects/setups/51_Generic.h"
#include "game/objects/setups/55_Riverflow.h"
#include "sys/gfx/animseq.h"
#include "sys/footsteps.h"
#include "sys/gfx/model.h"
#include "sys/gfx/animation.h"
#include "sys/joypad.h"
#include "sys/objects.h"
#include "sys/print.h"
#include "sys/objanim.h"
#include "sys/objhits.h"
#include "sys/objtype.h"
#include "sys/objmsg.h"
#include "sys/objprint.h"
#include "sys/vi.h"
#include "sys/gfx/modgfx.h"
#include "sys/rand.h"
#include "sys/camera.h"
#include "sys/main.h"
#include "sys/menu.h"
#include "sys/math.h"
#include "sys/map.h"
#include "sys/dll.h"
#include "sys/memory.h"
#include "sys/joypad.h"
#include "sys/newshadows.h"
#include "sys/intersect.h"
#include "sys/objlib.h"
#include "dll.h"
#include "dlls/objects/common/vehicle.h"
#include "dlls/objects/common/foodbag.h"
#include "dlls/objects/common/weapon.h"
#include "dlls/objects/common/dinocaller.h"
#include "dlls/objects/210_player.h"
#include "dlls/objects/338_LFXEmitter.h"
#include "dlls/engine/6_amsfx.h"
#include "dlls/engine/18_objfsa.h"
#include "dlls/engine/27.h"
#include "unktypes.h"
#include "sys/objexpr.h"
#include "dongle.h"

typedef void (*ProjectileFireFunc)(Object* obj, ObjFSA_Data* fsa, f32 arg2);

static void player_func_1BC0(Object* player, Player_Data* arg1);
static int player_func_24FC(Object* player, ObjFSA_Data* fsa);
static void player_func_41F4(Object* player, Player_Data* arg1);
static int player_animCallback(Object* player, Object* arg1, AnimObj_Data* arg2, s8 arg3);
static void player_animEndCallback(Object* player, Object* animObj, AnimObj_Data* animData);
static void player_func_618C(Object* player, Player_Data* arg1, s32 arg2, f32 arg3);
static f32 player_func_63F0(Player_Data* player, f32 updateRate);
static void player_func_64B4(Object* player, Player_Data* arg1, f32 arg2);
static void player_func_692C(Object* player, Player_Data* arg1, f32 arg2);
static void player_func_6DD8(Object* player, Player_Data* data, s32 arg2);
static void player_func_7260(Object* player, Player_Data* arg1);
static s32 player_func_7300(Object* player, Player_Data* arg1, TrackLineIntersectResult* arg2, Player_Data490* arg3, Vec3f* arg4, f32 arg5);
static s32 player_func_7AAC(Object* player, Player_Data* arg1, TrackLineIntersectResult* arg2, Vec3f* arg3, Player_Data430* arg4, s32 arg5);
static void player_func_7B98(Object* player, TrackLineIntersectResult* arg1, Vec4f* arg2);
static void player_func_7CF8(ObjFSA_Data* fsa, Vec3f* arg1);
static void player_func_7DA0(Object* player, ObjFSA_Data* fsa, Vec3f* arg2);
static s32 player_func_7E6C(Object* player, Player_Data* arg1, ObjFSA_Data* fsa, Player_Data3B4* arg3, f32 arg4, s32 arg5);
static void player_func_8EA4(Object* player, Player_Data* arg1, Object* vehicle, Gfx** arg3, Mtx** arg4, Vtx** arg5, DLTri** arg6, s32 arg7);
static void player_projectileFireProjball(Object* player, ObjFSA_Data* fsa, f32 arg2);
static void player_projectileFireGrenade(Object* player, ObjFSA_Data* fsa, f32 arg2);
static void player_projectileFireIcebeam(Object* player, ObjFSA_Data* fsa, f32 arg2);
static void player_func_9E00(Object* player);
static void player_func_9F1C(Object* player, s32 arg1);
static void player_func_A024(Object* player, ObjFSA_Data* fsa);
static void player_func_A058(Object* player);
static void player_func_B4C8(Object* player, ObjFSA_Data* fsa);
static void player_func_D510(ObjFSA_Data* fsa, f32 updateRate);
static void player_func_EF8C(Object* player, ObjFSA_Data* fsa);
static void player_func_12514(Object* player, ObjFSA_Data* fsa);
static void player_func_14B70(Object* player, ObjFSA_Data* fsa);
static void player_func_16204(Object* player, ObjFSA_Data* fsa);
static void player_func_1660C(Object* player, ObjFSA_Data* fsa);
static void player_func_18DB0(Object* player, ObjFSA_Data* fsa);
static s32 player_func_1A9D4(Object* player, s32* arg1, s32* arg2, s32* arg3, f32 arg4, f32 arg5);
static void player_func_1AAD8(Object* player, ObjFSA_Data* fsa);
static void player_func_1BAC8(Object* player, ObjFSA_Data* fsa);
static void player_func_1BF8C(Object* player, ObjFSA_Data* fsa);
static void player_func_1D8EC(Object* player, Player_Data* arg1, s32 arg2);
static void player_spawnFireFlyLantern(Object* player);
static void player_func_1DB6C(Object* player, f32 arg1);
static void player_func_1DC48(Object* player);
static Object* player_func_1DD94(Object* player, s32 arg1);
static void player_func_1DE50(Object* player, UNK_TYPE_32* arg1, s32 arg2);
static void player_func_1DE64(UNK_TYPE_32* player);

// FSA callbacks
static s32 player_state0(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateStanding(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateIdleFidget(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateTurningOnSpot(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateWalking(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_statePickingUp(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_statePlacingDown(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateThrow(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state8(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state9(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateHop(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateJump(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateFallReset(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateFalling(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state14(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state15(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateLedgeGrabFromJump(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateLedgeGrabStart(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateLedgeClimbOver(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateLedgeGrabHolding(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateLedgeGrabLetGo(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state21(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state22(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateLadderGetOn(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateLadderClimbing(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateLadderSlideDown(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state26(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateWallClamberingStart(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateWallClambering(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateWallClamberingClimbOver(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateWallClamberingDropDown(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state31(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateSwimTreadingInPlace(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateSwimForward(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateVehicleGettingOn(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state35(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateVehicleRiding(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateLogRiding(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateVehicleGettingOff(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateCrawl(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_statePushBlockAway(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateBlockPushing(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state42(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateCollecting(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateRopeClimbStart(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateRopeClimb(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateRopeEnd(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state47(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateHurtTumbling(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateHurtStunned(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateHurtFlattened(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state51(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateDead(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateTargettingIdle(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateTargettingMoving(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateAttacking(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state56(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state57(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateAimingSpell(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state59(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state60(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state61(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateTargettingDodgeNeutral(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateTargettingDodgeLeft(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateTargettingDodgeRight(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state65(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateTargettingDodgeBackflip(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state67(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state68(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state69(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state70(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state71(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state72(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateFloating(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state74(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state75(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state76(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateHurtKnockedDown(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_state78(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateHurtStagger(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_stateHurtStagger2(Object* self, ObjFSA_Data* fsa, f32 updateRate);
static s32 player_aiStateStub(Object* self, ObjFSA_Data* fsa, f32 updateRate);

// These funcs are partially matched but other funcs requires these are static
/* static */ void player_func_363C(Object* player, Player_Data* arg1, Gfx** arg2, Mtx** arg3, Vtx** arg4);
/* static */ void player_func_3B40(Object* player, Gfx** arg1, Mtx** arg2, Vtx** arg3, DLTri** arg4);
/* static */ void player_func_11A0(Object* player, Player_Data* arg1, f32 arg2);
/* static */ void player_func_47B8(Object* player, Player_Data* arg1);
/* static */ void player_func_2534(Object* player, Player_Data* arg1, ObjFSA_Data* fsa);
/* static */ void player_func_1CA8(Object* player, Player_Data* arg1, ObjFSA_Data* fsa);
/* static */ void player_func_1DDC(Object* player, Player_Data* arg1, ObjFSA_Data* fsa);
/* static */ void player_func_7180(Object* player, Player_Data* objData, f32 updateRate);

// Used before declared / implemented
void player_Func_1D8B8(Object* player);
void player_Func_1D4E0(Object* player, s32 arg1);
s32 player_SetHeldObj(Object* player, Object* arg1);
void player_AddHealth(Object* player, s32 amount);
void player_AddScarabs(Object* player, s32 amount);
void player_AddMagic(Object* player, s32 amount);

/*0x0*/ static const DLTri _rodata_0[] = {
    MASK_TRI(0x40, 0x02, 0x01, 0x00),
    MASK_TRI(0x40, 0x03, 0x01, 0x02),
    MASK_TRI(0x40, 0x04, 0x05, 0x06),
    MASK_TRI(0x40, 0x06, 0x05, 0x07),
    MASK_TRI(0x40, 0x06, 0x03, 0x02),
    MASK_TRI(0x40, 0x03, 0x06, 0x07),
    MASK_TRI(0x40, 0x03, 0x07, 0x01),
    MASK_TRI(0x40, 0x07, 0x05, 0x01),
    MASK_TRI(0x40, 0x04, 0x00, 0x01),
    MASK_TRI(0x40, 0x04, 0x01, 0x05),
    MASK_TRI(0x40, 0x00, 0x04, 0x02),
    MASK_TRI(0x40, 0x02, 0x04, 0x06)
};
/*0xC0*/ static const Vec3f _rodata_C0[] = {
    VEC3F(-14.5f, 20.0f, -14.5f),
    VEC3F(14.5f, 20.0f, -14.5f),
    VEC3F(-14.5f, 20.0f, 14.5f),
    VEC3F(14.5f, 20.0f, 14.5f)
};
/*0xF0*/ static const Vec3f _rodata_F0[] = {
    VEC3F(-14.5f, -7.0f, -14.5f),
    VEC3F(14.5f, -7.0f, -14.5f),
    VEC3F(-14.5f, -7.0f, 14.5f),
    VEC3F(14.5f, -7.0f, 14.5f)
};

/*0x0*/ static s16 _data_0 = 0;
/*0x4*/ static f32 _data_4[] = { 0.4f };
/*0x8*/ static f32 _data_8[] = { 0.6f };
/*0xC*/ static f32 _data_C[] = { 0.0f, 0.0f };
/*0x14*/ static u8 _data_14 = 0;
/*0x18*/ static s16 _data_18 = -1;
/*0x1C*/ static f32 _data_1C = 0.0f;
/*0x20*/ static u8 _data_20[] = {
    0x01, 0x02, 0x00, 0x00
};
/*0x24*/ static s16 _data_24[] = { OBJ_staff, OBJ_sword };
/*0x28*/ static u8 _data_28[] = { 0xc8, 0xaa, 0xa0, 0x78, 0x64, NULL, NULL, NULL };
/*0x30*/ static u8 _data_30[] = { 0x0a, NULL, NULL, NULL,  NULL, NULL, NULL, NULL };
/*0x38*/ static UNK_TYPE_32 _data_38[] = { 0 };
/*0x3C*/ static Vec3f _data_3C[] = {
    VEC3F(0.0f, 0.0f, 0.0f),
    VEC3F(0.0f, 17.0f, 0.0f),
    VEC3F(0.0f, 0.0f, -10.0f),
    VEC3F(0.0f, 0.0f, 0.0f)
};
/*0x6C*/ static f32 _data_6C[] = {
    0.0f
};
/*0x70*/ static f32 _data_70[] = { 8.5f, 0.0f, 0.0f };
/*0x7C*/ static Vec3f _data_7C[] = {
    VEC3F(0.0f, 10.0f, 0.0f)
};
/*0x88*/ static f32 _data_88[] = {
    8.5f, 15.5f
};
/*0x90*/ static s16 _data_90[] = { 0x004c, 0x0000 };
/*0x94*/ static f32 _data_94[] = { 0.0065f };
//Possibly modanim indices? (s8 bank + s8 index as a s16)
/*0x98*/ static s16 _data_98[] = {
    0x0000, 0x0000, 0x0000, 0x0016, 0x0020, 0x001f, 0x0001, 0x0020, 0x001f, 0x0002, 0x0411, 0x0410,
    0x0003, 0x0024, 0x0023, 0x0003, 0x0024, 0x0023, 0x001e, 0x0045, 0x0043, 0x0004, 0x0044, 0x0000
};
//Possibly modanim indices for walking/running with weapon drawn? (s8 bank + s8 index as a s16)
/*0xC8*/ static s16 _data_C8[] = {
    0x0430, 0x0430, 0x0430, 0x0431, 0x0433, 0x0432, 0x0434, 0x0433, 0x0432, 0x0437, 0x0439, 0x0438, 
    0x043a, 0x043c, 0x043b, 0x043a, 0x043c, 0x043b, 0x001e, 0x0045, 0x0043, 0x0004, 0x0044, 0x0000
};
//Possibly modanim indices? (s8 bank + s8 index as a s16)
/*0xF8*/ static s16 _data_F8[] = {
    0x0008, 0x0008, 0x0008, 0x0007, 0x0007, 0x0007, 0x0007, 0x0007, 0x0007, 0x041b, 0x041b, 0x041b, 
    0x041b, 0x041b, 0x041b, 0x041b, 0x041b, 0x041b, 0x0445, 0x0445, 0x0427, 0x0442, 0x0444, 0x0000
};
/*0x128*/ static s16 _data_128[] = { 0x89, 0x89, 0x89, 0x89, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x92, 0x93 };
/*0x140*/ static s16 _data_140[] = { 0x89, 0x89, 0x89, 0x89, 0xf9, 0xfa, 0xfb, 0xfc, 0xfd, 0xfe, 0xff, 0x0400 };
/*0x158*/ static s16 _data_158[] = { 0x17, 0xc6, 0x18, 0x19, 0x1a, 0xbe, 0xc0, 0xbf, 0xca, 0xcb, 0xffff, 0xffff };
/*0x170*/ static s16 _data_170[] = { 0xf5, 0xf5, 0xf5, 0xf5, 0xf5, 0xf5, 0xf3, 0xf4, 0xf6, 0xf7, 0xffff, 0xffff };
/*0x188*/ static s16 _data_188[] = { 0x1b, 0x1d, 0x0453, 0x0454 };
/*0x190*/ static Player_Data3B4 _data_190[] = {
    { 0x99, 0x99, 0xb, 0x01, 0xff, NULL, 0.021f, -1.0f, -1.0f, -1.0f, 0.33f, 0.44f, 0.3f, 0.35f, 0xe6, TRUE, NULL, { NULL, NULL } },
    { 0x9a, 0x9a, 0xb, 0x01, 0x02, NULL, 0.023f, 0.1f, 0.5f, 0.5f, 0.22f, 0.4f, 0.35f, 0.45f, 0xe3, TRUE, NULL, { NULL, NULL } },
    { 0x9b, 0x9b, 0xa, 0x01, 0xff, NULL, 0.02f, -1.0f, -1.0f, -1.0f, 0.18f, 0.4f, 0.26f, 0.36f, 0xe6, TRUE, NULL, { NULL, NULL } },
    { 0x9b, 0x9b, 0xa, 0x01, 0x04, NULL, 0.02f, 0.1f, 0.5f, 0.5f, 0.18f, 0.4f, 0.26f, 0.36f, 0xe6, TRUE, NULL, { NULL, NULL } },
    { 0x9a, 0x9a, 0xb, 0x01, 0xff, NULL, 0.023f, -1.0f, -1.0f, -1.0f, 0.22f, 0.4f, 0.35f, 0.45f, 0xe3, TRUE, NULL, { NULL, NULL } },
    { 0x96, 0x96, 0xa, 0x01, 0xff, NULL, 0.017f, -1.0f, -1.0f, -1.0f, 0.2f, 0.7f, 0.35f, 0.46f, 0xe5, TRUE, NULL, { NULL, NULL } }
};
/*0x2F8*/ static Player_Data3B4 _data_2F8[] = {
    { 0x99, 0x99, 0xb, 0x01, 0xff, NULL, 0.025f, -1.0f, -1.0f, -1.0f, 0.16f, 0.4f, 0.25f, 0.35f, 0x0661, FALSE, NULL, { NULL, NULL } }, // overhead attack
    { 0x9a, 0x9a, 0xc, 0x01, 0x02, NULL, 0.025f, 0.1f, 0.5f, 0.5f, 0.2f, 0.45f, 0.25f, 0.3f, 0x0662, FALSE, NULL, { NULL, NULL } }, // attack left -> right
    { 0x9b, 0x9b, 0xa, 0x01, 0xff, NULL, 0.026f, -1.0f, -1.0f, -1.0f, 0.15f, 0.36f, 0.26f, 0.36f, 0x0663, FALSE, NULL, { NULL, NULL } }, // attack right -> left
    { 0x9b, 0x9b, 0xa, 0x01, 0x04, NULL, 0.026f, 0.1f, 0.5f, 0.5f, 0.15f, 0.36f, 0.26f, 0.36f, 0x0663, FALSE, NULL, { NULL, NULL } }, // attack right -> left
    { 0x9a, 0x9a, 0xc, 0x01, 0xff, NULL, 0.025f, -1.0f, -1.0f, -1.0f, 0.2f, 0.45f, 0.25f, 0.3f, 0x0662, FALSE, NULL, { NULL, NULL } }, // attack left -> right
    { 0x96, 0x96, 0xa, 0x02, 0xff, NULL, 0.016f, -1.0f, -1.0f, -1.0f, 0.4f, 0.6f, 0.35f, 0.46f, 0x0661, FALSE, NULL, { NULL, NULL } } // flip overhead attack
};
/*0x460*/ static u16 _data_460[] = {
    0x00b6, 0x00b7, 0x00b8, 0x0675, 0x0676, 0x0370, 0x00df, 0x00e0,
    0x0b10, 0x0b0f, 0x0a79, 0x0a7a, 0x0a7b, 0x0a7c, 0x0a7d, 0x07aa,
    0x07ab, 0x07ac, 0x07ad, 0x00d9, 0x00da, 0x00db, 0x0b12, 0x0b14
};
/*0x490*/ static u16 _data_490[] = {
    0x067a, 0x067b, 0x067c, 0x0675, 0x0676, 0x0664, 0x0665, 0x0666,
    0x0667, 0x07a9, 0x06a6, 0x06a7, 0x06a8, 0x06a9, 0x06aa, 0x07aa,
    0x07ab, 0x07ac, 0x07ad, 0x066b, 0x066c, 0x066d, 0x0b11, 0x0b13
};

//Sidekick command soundIDs
/*0x4C0*/ static s16 _data_4C0[] = { SOUND_E9_Krystal_Heel, SOUND_EA_Krystal_Find, SOUND_EC_Krystal_Distract, SOUND_ED_Krystal_Guard, SOUND_EB_Krystal_Flame, SOUND_EE_Krystal_Fetch };
/*0x4CC*/ static s16 _data_4CC[] = { SOUND_20_Sabre_Heel, SOUND_21_Sabre_Find, SOUND_23_Sabre_Distract, SOUND_24_Sabre_Guard, SOUND_22_Sabre_Flame, SOUND_25_Sabre_Fetch };

/*0x4D8*/ static u16 _data_4D8[] = { SOUND_B22_Climb_Sound_A, SOUND_B1E_Climb_Sound_B, SOUND_B22_Climb_Sound_A, 0x0000 };
/*0x4E0*/ static s16 _data_4E0[] = { BIT_Spell_Projectile, BIT_Spell_Illusion, BIT_Spell_Forcefield, BIT_Spell_Portal, BIT_Spell_Ice_Blast, BIT_Spell_Mind_Read, BIT_Spell_Grenade, BIT_0 };

// FAKE: Dummy types to fix .bss reorderings
struct Dummy264 { int x; };
struct Dummy265 { int x; };
struct Dummy266 { int x; };
struct Dummy267 { int x; };
struct Dummy268 { int x; };
struct Dummy269 { int x; };
struct Dummy270 { int x; };
struct Dummy271 { int x; };
struct Dummy272 { int x; };
struct Dummy273 { int x; };
struct Dummy274 { int x; };
struct Dummy275 { int x; };
struct Dummy276 { int x; };
struct Dummy277 { int x; };

/*0x58*/ static ObjFSA_StateCallback sStateFuncs[81];
/*0x19C*/ static ObjFSA_StateCallback sAIStateFuncs[1];
/*0x1A0*/ static s16 _bss_1A0;
/*0x1A4*/ static s32 _bss_1A4;
/*0x1A8*/ static s16 _bss_1A8;
/*0x1AA*/ static u8 _bss_1AA;
/*0x1AC*/ static f32 _bss_1AC;
/*0x1B0*/ static f32 _bss_1B0[18]; // should be 16
/*0x1F8*/ static f32 _bss_1F8[2];
/*0x200*/ static s16 _bss_200; //animIdx
/*0x202*/ static s16 _bss_202; //prevAnimIdx?
/*0x204*/ static f32 _bss_204;
/*0x208*/ static f32 _bss_208;
/*0x20C*/ static Camera *_bss_20C;
/*0x210*/ static Object *_bss_210[4];
/*0x220*/ static s16 sProjectileActiveSpell; // game bit of active projectile spell (projectile, grenade, icebeam)
/*0x224*/ static ProjectileFireFunc sProjectileFireFunc; // func to fire the active projectile spell
/*0x228*/ //static u8 _bss_228[0x8]; // probably bss padding

// offset: 0x0 | func: 0
static void player_fsaSetup(void) {
    sStateFuncs[0] = player_state0;
    sStateFuncs[PLAYER_STATE_Standing] = player_stateStanding;
    sStateFuncs[PLAYER_STATE_Idle_Fidget] = player_stateIdleFidget;
    sStateFuncs[PLAYER_STATE_Turning_On_Spot] = player_stateTurningOnSpot;
    sStateFuncs[PLAYER_STATE_Walking] = player_stateWalking;
    sStateFuncs[PLAYER_STATE_Picking_Up] = player_statePickingUp;
    sStateFuncs[PLAYER_STATE_Placing_Down] = player_statePlacingDown;
    sStateFuncs[PLAYER_STATE_Throw] = player_stateThrow;
    sStateFuncs[PLAYER_STATE_8] = player_state8;
    sStateFuncs[PLAYER_STATE_9] = player_state9;
    sStateFuncs[PLAYER_STATE_Hop] = player_stateHop;
    sStateFuncs[PLAYER_STATE_Jump] = player_stateJump;
    sStateFuncs[PLAYER_STATE_Fall_Reset] = player_stateFallReset;
    sStateFuncs[PLAYER_STATE_Falling] = player_stateFalling;
    sStateFuncs[PLAYER_STATE_14] = player_state14;
    sStateFuncs[PLAYER_STATE_15] = player_state15;
    sStateFuncs[PLAYER_STATE_Ledge_Grab_From_Jump] = player_stateLedgeGrabFromJump;
    sStateFuncs[PLAYER_STATE_Ledge_Grab_Start] = player_stateLedgeGrabStart;
    sStateFuncs[PLAYER_STATE_Ledge_Climb_Over] = player_stateLedgeClimbOver;
    sStateFuncs[PLAYER_STATE_Ledge_Grab_Holding] = player_stateLedgeGrabHolding;
    sStateFuncs[PLAYER_STATE_Ledge_Grab_Let_Go] = player_stateLedgeGrabLetGo;
    sStateFuncs[PLAYER_STATE_21] = player_state21;
    sStateFuncs[PLAYER_STATE_22] = player_state22;
    sStateFuncs[PLAYER_STATE_Ladder_Get_On] = player_stateLadderGetOn;
    sStateFuncs[PLAYER_STATE_Ladder_Climbing] = player_stateLadderClimbing;
    sStateFuncs[PLAYER_STATE_Ladder_Slide_Down] = player_stateLadderSlideDown;
    sStateFuncs[PLAYER_STATE_26] = player_state26;
    sStateFuncs[PLAYER_STATE_Wall_Clambering_Start] = player_stateWallClamberingStart;
    sStateFuncs[PLAYER_STATE_Wall_Clambering] = player_stateWallClambering;
    sStateFuncs[PLAYER_STATE_Wall_Clambering_Climb_Over] = player_stateWallClamberingClimbOver;
    sStateFuncs[PLAYER_STATE_Wall_Clambering_Drop_Down] = player_stateWallClamberingDropDown;
    sStateFuncs[PLAYER_STATE_31] = player_state31;
    sStateFuncs[PLAYER_STATE_Swim_Treading_In_Place] = player_stateSwimTreadingInPlace;
    sStateFuncs[PLAYER_STATE_Swim_Forward] = player_stateSwimForward;
    sStateFuncs[PLAYER_STATE_Vehicle_Getting_On] = player_stateVehicleGettingOn;
    sStateFuncs[PLAYER_STATE_35] = player_state35;
    sStateFuncs[PLAYER_STATE_Vehicle_Riding] = player_stateVehicleRiding;
    sStateFuncs[PLAYER_STATE_Log_Riding] = player_stateLogRiding;
    sStateFuncs[PLAYER_STATE_Vehicle_Getting_Off] = player_stateVehicleGettingOff;
    sStateFuncs[PLAYER_STATE_Crawl] = player_stateCrawl;
    sStateFuncs[PLAYER_STATE_Push_Block_Away] = player_statePushBlockAway;
    sStateFuncs[PLAYER_STATE_Block_Pushing] = player_stateBlockPushing;
    sStateFuncs[PLAYER_STATE_42] = player_state42;
    sStateFuncs[PLAYER_STATE_Collecting] = player_stateCollecting;
    sStateFuncs[PLAYER_STATE_Rope_Climb_Start] = player_stateRopeClimbStart;
    sStateFuncs[PLAYER_STATE_Rope_Climb] = player_stateRopeClimb;
    sStateFuncs[PLAYER_STATE_Rope_Climb_End] = player_stateRopeEnd;
    sStateFuncs[PLAYER_STATE_47] = player_state47;
    sStateFuncs[PLAYER_STATE_Hurt_Tumbling] = player_stateHurtTumbling;
    sStateFuncs[PLAYER_STATE_Hurt_Stunned] = player_stateHurtStunned;
    sStateFuncs[PLAYER_STATE_Hurt_Flattened] = player_stateHurtFlattened;
    sStateFuncs[PLAYER_STATE_51] = player_state51;
    sStateFuncs[PLAYER_STATE_Dead] = player_stateDead;
    sStateFuncs[PLAYER_STATE_Targetting_Idle] = player_stateTargettingIdle;
    sStateFuncs[PLAYER_STATE_Targetting_Moving] = player_stateTargettingMoving;
    sStateFuncs[PLAYER_STATE_Attacking] = player_stateAttacking;
    sStateFuncs[PLAYER_STATE_56] = player_state56;
    sStateFuncs[PLAYER_STATE_57] = player_state57;
    sStateFuncs[PLAYER_STATE_Aiming_Spell] = player_stateAimingSpell;
    sStateFuncs[PLAYER_STATE_59] = player_state59;
    sStateFuncs[PLAYER_STATE_60] = player_state60;
    sStateFuncs[PLAYER_STATE_61] = player_state61;
    sStateFuncs[PLAYER_STATE_Targetting_Dodge_Neutral] = player_stateTargettingDodgeNeutral;
    sStateFuncs[PLAYER_STATE_Targetting_Dodge_Left] = player_stateTargettingDodgeLeft;
    sStateFuncs[PLAYER_STATE_Targetting_Dodge_Right] = player_stateTargettingDodgeRight;
    sStateFuncs[PLAYER_STATE_65] = player_state65;
    sStateFuncs[PLAYER_STATE_Targetting_Dodge_Backflip] = player_stateTargettingDodgeBackflip;
    sStateFuncs[PLAYER_STATE_67] = player_state67;
    sStateFuncs[PLAYER_STATE_68] = player_state68;
    sStateFuncs[PLAYER_STATE_69] = player_state69;
    sStateFuncs[PLAYER_STATE_70] = player_state70;
    sStateFuncs[PLAYER_STATE_71] = player_state71;
    sStateFuncs[PLAYER_STATE_72] = player_state72;
    sStateFuncs[PLAYER_STATE_Floating] = player_stateFloating;
    sStateFuncs[PLAYER_STATE_74] = player_state74;
    sStateFuncs[PLAYER_STATE_75] = player_state75;
    sStateFuncs[PLAYER_STATE_76] = player_state76;
    sStateFuncs[PLAYER_STATE_Hurt_Knocked_Down] = player_stateHurtKnockedDown;
    sStateFuncs[PLAYER_STATE_78] = player_state78;
    sStateFuncs[PLAYER_STATE_Hurt_Stagger] = player_stateHurtStagger;
    sStateFuncs[PLAYER_STATE_Hurt_Stagger_2] = player_stateHurtStagger2;
    sAIStateFuncs[0] = player_aiStateStub;
}

// offset: 0x3F8 | ctor
void player_ctor(void* dll) {
    player_fsaSetup();
}

// offset: 0x438 | dtor
void player_dtor(void* dll) { }

// offset: 0x444 | func: 1 | export: 0
void player_obj_Setup(Object* player, ObjSetup* setup) {
    s32 i;
    Player_Data* data;
    DLL27_Data* collider;

    data = player->data;
    collider = &data->fsa.unk4;
    objAddObjectType(player, OBJTYPE_Player);
    objAddObjectType(player, OBJTYPE_39);
    objSetPriority(player, OBJPRIORITY_PLAYER);
    objInitMesgQueue(player, 20);
    player->setup = NULL;
    player->animCallback = player_animCallback;
    _bss_1A4 = 0;
    data->stats = gDLL_29_Gplay->vtbl->get_player_stats();
    player->srt.yaw = gDLL_29_Gplay->vtbl->get_player_saved_location()->rotationY << 8;
    data->currSpell = NO_GAMEBIT;
    data->unk800 = 1.0f;
    data->unk890 = footstepsGetSfxBank(3);
    data->unk894 = footstepsGetSfxBank(4);
    data->unk898 = footstepsGetSfxBank(5);
    data->unk89C = data->unk890;
    if (player->id == OBJ_Krystal) {
        data->unk8B4 = 0;
    } else {
        data->unk8B4 = 1;
    }
    gDLL_18_objfsa->vtbl->func0(player, &data->fsa, 81, 1);
    data->fsa.unk274 = &data->unk774;
    gDLL_27->vtbl->init(collider, 
        DLL27FLAG_2000000, 
        DLL27FLAG_1 | DLL27FLAG_2 | DLL27FLAG_4 | DLL27FLAG_20 | DLL27FLAG_80 | DLL27FLAG_40000, 
        DLL27MODE_1);
    gDLL_27->vtbl->setup_hits_collider(collider, 1, _data_7C, _data_88, 1);
    gDLL_27->vtbl->setup_terrain_collider(collider, 2, _data_3C, _data_6C, _data_20);
    collider->boundsYExtension = 100;
    player_func_7260(player, data);
    player->objhitInfo->unkA1 = 0x29;
    player->opacity = 255;
    _bss_1A0 = 0;
    if (player->shadow != NULL) {
        player->shadow->flags |= (OBJ_SHADOW_FLAG_4000 | OBJ_SHADOW_FLAG_DYNAMIC_TEX | OBJ_SHADOW_FLAG_MAKE_TEX_SLOT(0));
        player->shadow->maxDistScale = player->shadow->scale * 0.5f;
    }
    gDLL_1_cmdmenu->vtbl->request_new_player_stats_snapshot();
    data->foodbag = objSetupObject(objAllocSetup(sizeof(Generic_Setup), OBJ_foodbagGeneral), OBJINIT_STANDALONE | OBJINIT_FLAG4, -1, -1, player->parent);
    data->sidekickFoodbag = objSetupObject(objAllocSetup(sizeof(Generic_Setup), OBJ_sidefoodbagGene), OBJINIT_STANDALONE | OBJINIT_FLAG4, -1, -1, player->parent);
    data->modAnims = _data_98;
    if (player->id == 0) {
        data->unk3B4 = _data_2F8;
        data->unk3B8 = _data_490;
        data->unk3BC = player_func_692C;
        data->unk8A0 = 6;
    } else {
        data->unk3B4 = _data_190;
        data->unk3B8 = _data_460;
        data->unk3BC = player_func_64B4;
        data->unk8A0 = 6;
    }
    for (i = 0; i < data->unk8A0; i++) {
        data->unk3B4[i].unk34.data = mmAlloc(0x320, ALLOC_TAG_TEST_COL, ALLOC_NAME("chara:weapondata"));
        objLoadWeapondata(player, player->id, &data->unk3B4[i].unk34, data->unk3B4[i].unk0, /*yieldLoad=*/FALSE);
    }
    data->spirits = mainGetBits(BIT_Spirit_Bits);
    for (i = 0; i < 7; i++) {
        if (mainGetBits(_data_4E0[i]) != 0) {
            data->unk8BB |= (1 << i);
        }
    }
    player_func_A058(player);
    sProjectileActiveSpell = BIT_Spell_Projectile;
    sProjectileFireFunc = player_projectileFireProjball;
}

// offset: 0x934 | func: 2 | export: 1
#ifndef NON_MATCHING
static const char rodata_120_0[] = "zbuft %f %f\n";
/*0x4F0*/ static s32 _data_4F0[] = { 0, 1, 2, 3, 4, 5 };
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/210_player/player_obj_Control.s")
#else
// Requires these as static:
// player_func_11A0 (matched)
// player_func_1CA8 (matched)
// player_func_1DDC (matched)
// player_func_2534
// player_func_7180 (matched)
// player_func_47B8 (matched)
// player_func_1DE64 (matched)
// stack alloc: https://decomp.me/scratch/gO4st
void player_obj_Control(Object* player) {
    Player_Data* data = player->data;
    s32 sp80;
    s32 i;
    s32 var_v0;
    s16* var_v0_3;
    f32 sp70;
    f32 sp6C;
    Object* tempObj;
    s32 pad;
    s32 pad2;
    s32 sp48[6] = { 0, 1, 2, 3, 4, 5 };

    if (menuGetCurrent() == MENU_TITLE_SCREEN) {
        return;
    }

    if (joyGetButtons(0) & U_JPAD) {
        player_AddScarabs(player, 1);
    }
    _bss_1AC = gUpdateRateF;
    if (_bss_1AC > 4.0f) {
        _bss_1AC = 4.0f;
    }
    sp6C = player_func_63F0(data, gUpdateRateF);
    sp80 = gUpdateRate;
    if (sp80 >= 5) {
        sp80 = 4;
    }
    if ((player->parent == NULL) && (mapWorldCoordsToBlockIndex(player->srt.transl.x, player->srt.transl.y, player->srt.transl.z) < 0)) {
        data->fsa.target = NULL;
        data->unk854 = 0;
        gDLL_2_Camera->vtbl->set_target_object(NULL);
    }
    _bss_20C = camGetMain();
    player_func_1DDC(player, data, &data->fsa);
    player_func_1CA8(player, data, &data->fsa);
    if (player->parent != NULL) {
        var_v0 = (M_180_DEGREES - _bss_20C->srt.yaw);
        var_v0 = (player->parent->srt.yaw & 0xFFFF) - (var_v0 & 0xFFFF);
        CIRCLE_WRAP(var_v0)
        data->fsa.unk324 = var_v0 + M_180_DEGREES;
    } else {
        data->fsa.unk324 = _bss_20C->srt.yaw;
    }

    data->unk8BC = gDLL_2_Camera->vtbl->get_dll_ID();
    if (data->unk8BC == DLL_ID_CAM1STPERSON && data->fsa.animState != PLAYER_STATE_Standing) {
        gDLL_18_objfsa->vtbl->set_anim_state(player, &data->fsa, PLAYER_STATE_Standing);
    }

    data->unk7FC = 100000.0f;
    data->unk8BD = 1;
    data->fsa.unk304 = 0;
    for (i = 0; i < data->unk8AD; i++) { data->fsa.unk304 |= (1 << (data->unk8AE[i] & 0xFF)) & 0xFF; }
    if (data->fsa.unk304 & 1 && data->fsa.animState != PLAYER_STATE_Fall_Reset) {
        gDLL_18_objfsa->vtbl->set_anim_state(player, &data->fsa, PLAYER_STATE_Fall_Reset);
    }
    if (data->vehicle == NULL) {
        sp70 = sp6C / _bss_1AC;
        for (i = 0; i < sp80; i++) {
            _bss_1AA = i;
            player_func_11A0(player, data, sp70);
            camGetObjectChildPosition(player, &player->globalPosition.x, &player->globalPosition.y, &player->globalPosition.z);
            data->unk7EC.x += player->velocity.x;
            data->unk7EC.y += player->velocity.y;
            data->unk7EC.z += player->velocity.z;
        }
    } else {
        _bss_1AA = 0;
        player_func_11A0(player, data, _bss_1AC);
    }
    i = gDLL_1_cmdmenu->vtbl->was_used_item_in_gamebit_array(sp48, 6);
    if (i != -1) {
        dll_amSfx->Play(player, (player->id != PLAYER_SABRE ? _data_4C0 : _data_4CC)[i], MAX_VOLUME, NULL, NULL, 0, NULL);
    }
    player_func_7180(player, data, gUpdateRateF);
    if ((data->currSpell != NO_GAMEBIT) && ((joyGetPressed(0) & B_BUTTON) || (data->stats->magic == 0))) {
        data->currSpell = NO_GAMEBIT;
        data->unk8BF = -1;
        if (*_data_38 != 0) {
            player_func_1DE64(_data_38);
        }
    }
    tempObj = player->linkedObject;
    if (tempObj == NULL) {
        player->linkedObject = objSetupObject(objAllocSetup(sizeof(ObjSetup), _data_24[data->unk8B4]), OBJINIT_FLAG4, -1, -1, player->parent);
    } else {
        tempObj->parent = player->parent;
    }
    data->unk87E -= gUpdateRate;
    if (data->unk87E < 0) {
        data->unk87E = _data_28[data->unk8A5];
        data->unk8A6 = _data_30[data->unk8A5];
        if (gDLL_2_Camera->vtbl->get_dll_ID() == DLL_ID_CAM1STPERSON) {
            data->unk8A6 = 0;
        }
    }
    if (data->unk818 > 0.0f) {
        data->unk818 -= gUpdateRateF;
        data->unk81C += gUpdateRateF * data->unk8B9;
        if (data->unk81C < 0.0f) {
            data->unk8B9 = -data->unk8B9;
            data->unk81C = -data->unk81C;
        } else if (data->unk81C > 120.0f) {
            data->unk8B9 = -data->unk8B9;
            data->unk81C = 120.0f - (data->unk81C - 120.0f);
        }
    }
    if (data->unk8BE == 1) {
        data->unk844 += data->unk840 * gUpdateRateF;
        if (data->unk844 >= 40.0f) {
            data->unk844 = 40.0f;
            data->unk840 = 0;
        } else if (data->unk844 <= 0) {
            data->unk844 = 0;
            data->unk840 = 0.2f;
        }
        diPrintf("zbuft %f %f\n", &data->unk844, &data->unk840);
    }
    gDLL_2_Camera->vtbl->apply_highlight_flags(data->unk8BD);
    data->unk870 = 0;
    data->unk8AD = 0;
    player_func_2534(player, data, &data->fsa);
    gDLL_27->vtbl->func_1E8(player, &data->fsa.unk4, gUpdateRateF);
    gDLL_27->vtbl->func_5A8(player, &data->fsa.unk4);
    gDLL_27->vtbl->func_624(player, &data->fsa.unk4, gUpdateRateF);
    if (data->heldObj != NULL) {
        player_func_47B8(player, data);
    }
}
#endif

static const char rodata_120_1[] = "WOBJ change\n";
static const char rodata_120_2[] = "WOBJ change 2\n";
static const char rodata_120_3[] = " HIDDEN ";
static const char rodata_120_4[] = "UNKNOWN mainGet VALUE %d\n";
static const char rodata_120_5[] = " Fireing Object Mind Read Bit %i ";
static const char rodata_120_6[] = " Mind READ Speell ";
static const char rodata_120_7[] = " Have Lock ";
static const char rodata_120_8[] = " Seting Stuff ";
static const char rodata_120_9[] = " ang %i ";
static const char rodata_120_10[] = " Portal READ Speell ";
static const char rodata_120_11[] = " Have Lock ";
static const char rodata_120_12[] = " Seting Stuff ";
static const char rodata_120_13[] = " ang %i ";
static const char rodata_120_14[] = "power %d\n";
static const char rodata_120_15[] = " Firing Model fx ";
static const char rodata_120_16[] = " hit sometime ";

// offset: 0x11A0 | func: 3
void player_func_11A0(Object* self, Player_Data* objdata, f32 updateRate) {
    f32 spCC;
    f32 spC8;
    f32 spC4;
    Object* tempObj;
    f32 temp_fv0;
    f32 temp_fv1;
    s32 pad;
    SRT sp9C;
    MtxF sp5C;
    s32 temp_v0_6;
    TrackHeightResult** sp54;
    DLL27_Data* collider;
    f32 sp4C;

    sp4C = 0.0f;
    objdata->unk754 = 0;
    objdata->unk758 = 0;
    objdata->unk764 = 0;
    objdata->unk766 = 0;
    objdata->unk768 = 0;
    if (!(objdata->flags & 0x200000)) {
        if (objdata->unk884 != -1) {
            if ((objdata->unk8BC != 0x56) && (objdata->unk8BC != 0x60)) {
                objdata->unk754 = joyGetStickXBuffered(objdata->unk884, _bss_1AA);
                objdata->unk758 = joyGetStickYBuffered(objdata->unk884, _bss_1AA);
                objdata->unk764 = joyGetButtonsBuffered(objdata->unk884, _bss_1AA);
                objdata->unk766 = joyGetPressedBuffered(objdata->unk884, _bss_1AA);
                objdata->unk768 = joyGetReleasedBuffered(objdata->unk884, _bss_1AA);
            }
        }
    }
    objdata->unk760 = objdata->unk754;
    objdata->unk75C = objdata->unk758;
    if (!(objdata->flags & 0x1000)) {
        if (objdata->unk766 & 0x2000) {
            objdata->flags |= 0x1000;
            objdata->unk834 = 0.0f;
        }
    } else {
        if (objdata->unk768 & 0x2000) {
            objdata->flags &= ~0x1000;
            objdata->unk834 = 0.0f;
        }
        objdata->unk834 += updateRate;
        if (objdata->unk834 > 100.0f) {
            objdata->unk834 = 100.0f;
        }
    }
    objdata->flags &= ~0x300;
    player_func_618C(self, objdata, updateRate, updateRate);
    if (!(objdata->fsa.unk340 & 2) && !(objdata->fsa.unk340 & 1)) {
        sp9C.yaw = self->srt.yaw;
        sp9C.pitch = 0;
        sp9C.roll = 0;
        sp9C.transl.x = 0;
        sp9C.transl.y = 0;
        sp9C.transl.z = 0;
        sp9C.scale = 1.0f;
        mathYprXyzMtx(&sp5C, &sp9C);
        mathMtxXFMF(&sp5C, objdata->fsa.unk27C, 0, -objdata->fsa.unk278, &self->velocity.x, &spC8, &self->velocity.z);
    } else {
        spC4 = mathSinfInterp(self->srt.yaw);
        temp_fv0 = mathCosfInterp(self->srt.yaw);
        objdata->fsa.unk27C = (self->velocity.x * temp_fv0) - (self->velocity.z * spC4);
        objdata->fsa.unk278 = (-self->velocity.z * temp_fv0) - (self->velocity.x * spC4);
    }
    collider = &objdata->fsa.unk4;
    if (!(objdata->fsa.flags & 0x200000)) {
        self->velocity.y *= 0.97f;
        self->velocity.y -= objdata->fsa.unk29C * updateRate;
    }
    if (collider->unk25C & 0x10) {
        switch (collider->unk68.unk50[0]) {
        case 6:
            objdata->unk87A -= gUpdateRate;
            if (objdata->unk87A <= 0) {
                objdata->unk87A = 0x3C;
                func_8002635C(self, NULL, Damage_Type_13, 1, 0);
            }
            break;
        case 29:
            spCC = 500.0f;
            tempObj = objGetNearestTypeTo(OBJTYPE_WindLiftable, self, &spCC); // note: looking for DIM2conveyor, the objtype is confusing
            if (tempObj != NULL) {
                ((DLL_Unknown *)tempObj->dll)->vtbl->func[7].withThreeArgsCustom(tempObj, self, 1.0f);
            }
            break;
        case 26:
            objdata->unk87A -= gUpdateRate;
            if (objdata->unk87A <= 0) {
                objdata->unk87A = 0x3C;
                func_8002635C(self, NULL, Damage_Type_13, 1, 0);
            }
            break;
        case 8:
            func_8002635C(self, NULL, Damage_Type_1, 0, 0);
            break;
        case 28:
            if ((mainGetBits(BIT_DF_Toxic_Cave_Destroyed_Gas_Vent) == FALSE) && (objdata->currSpell != BIT_Spell_Forcefield)) {
                objdata->unk88E = objdata->unk88E + updateRate;
                if (objdata->unk88E >= 0x79) {
                    objdata->unk88E -= 0x78;
                    func_8002635C(self, NULL, Damage_Type_Toxic, 2, 0);
                }
            }
            break;
        case 32:
            if (objdata->fsa.unk278 > 0.5f) {
                temp_fv0 = objdata->unk83C + 0.05f;
                if (temp_fv0 < 0.0f) {
                    objdata->unk83C = temp_fv0;
                } else {
                    objdata->unk83C = 0.0f;
                }
            } else {
                objdata->unk83C -= 0.04f;
                if (_data_1C > 0.0f) {
                    _data_1C -= updateRate;
                } else {
                    dll_amSfx->Play(self, (mathRnd(0, 1) + SOUND_883_Footstep_Mud_1), MAX_VOLUME, NULL, NULL, 0, NULL);
                    _data_1C = mathRnd(40, 60);
                }
            }
            temp_v0_6 = trackGetHeight(self, self->srt.transl.x, self->srt.transl.y, self->srt.transl.z, &sp54, 0, 0x20);
            sp4C = -objdata->unk83C;
            if (temp_v0_6 >= 2) {
                sp4C += sp54[0]->y - sp54[temp_v0_6 - 1]->y;
            }
            if (sp4C > 25.0f) {
                player_AddHealth(self, -1);
                if (objdata->stats->health <= 0) {
                    gDLL_18_objfsa->vtbl->set_anim_state(self, &objdata->fsa, PLAYER_STATE_Dead);
                } else {
                    gDLL_29_Gplay->vtbl->savepoint(NULL, 0, GPLAY_SAVEPOINT_SkipMapSave, mapGetLayer());
                    gDLL_29_Gplay->vtbl->start_loaded_game();
                }
            }
            break;
        case 31:
            mainSetBits(BIT_643, 1);
            break;
        default:
            objdata->unk87A = 0x3C;
            if (objdata->unk83C < 0.0f) {
                temp_fv1 = objdata->unk83C + (objdata->fsa.unk278 * 0.1f);
                if (temp_fv1 < 0.0f) {
                    objdata->unk83C = temp_fv1;
                } else {
                    objdata->unk83C = 0.0f;
                }
                sp4C = -objdata->unk83C;
            }
            break;
        }
        if (sp4C != 0.0f) {
            if (1.0f - (sp4C * 0.05f) < 0.2f) {
                sp4C = 0.2f;
            } else {
                sp4C = 1.0f - (sp4C * 0.05f);
            }
            self->velocity.x *= sp4C;
            self->velocity.z *= sp4C;
        }
    }
    if (self->velocity.x < -3.0f) {
        self->velocity.x = -3.0f;
    }
    if (self->velocity.x > 3.0f) {
        self->velocity.x = 3.0f;
    }
    if (self->velocity.y < -4.0f) {
        self->velocity.y = -4.0f;
    }
    if (self->velocity.y > 4.0f) {
        self->velocity.y = 4.0f;
    }
    if (self->velocity.z < -3.0f) {
        self->velocity.z = -3.0f;
    }
    if (self->velocity.z > 3.0f) {
        self->velocity.z = 3.0f;
    }
    temp_fv0 = self->srt.scale / self->def->scale;
    objMove(self, self->velocity.x * updateRate * temp_fv0, self->velocity.y * updateRate * temp_fv0, self->velocity.z * updateRate * temp_fv0);
    player_func_1BC0(self, objdata);
}

// offset: 0x1BC0 | func: 4
void player_func_1BC0(Object* player, Player_Data* arg1) {
    Object* linkedObj;

    player->stateFlags &= ~OBJSTATE_UNK_ATTACH_INDEX_MASK;
    if (arg1->unk8A8 == 2) {
        player->stateFlags |= (3 & OBJSTATE_UNK_ATTACH_INDEX_MASK);
    } else if (arg1->unk8A8 == 0) {
        player->stateFlags |= (1 & OBJSTATE_UNK_ATTACH_INDEX_MASK);
    }
    if (player->id != 0) {
        return;
    }

    linkedObj = player->linkedObject;
    if (linkedObj == NULL) {
        return;
    }

    if ((arg1->unk8A8 != 0) && (linkedObj->modelInstIdx != 0)) {
        objSetModel(linkedObj, 0);
    } else if ((arg1->unk8A8 == 0) && (linkedObj->modelInstIdx != 1)) {
        objSetModel(linkedObj, 1);
    }
}

// offset: 0x1CA8 | func: 5
void player_func_1CA8(Object* player, Player_Data* arg1, ObjFSA_Data* fsa) {
    Object* temp_v0;
    f32 sp28;

    temp_v0 = gDLL_2_Camera->vtbl->get_target_object();
    if (arg1->flags & 0x10) {
        arg1->unk8A9 = 2;
        fsa->unk33D = 1;
        if (temp_v0 != NULL) {
            fsa->target = temp_v0;
            return;
        }
        sp28 = 500.0f;
        fsa->target = objGetNearestTypeTo(OBJTYPE_Baddie, player, &sp28);
        return;
    }
    if (temp_v0 != NULL) {
        if (temp_v0 != fsa->target) {
            fsa->unk33D = 0;
            if ((temp_v0->def->lockdata->flags & 0xF) == 1) {
                arg1->unk8A9 = 2;
                fsa->unk33D = 1;
            }
        }
        fsa->target = temp_v0;
        return;
    }
    if (fsa->target != NULL) {
        objSendMesg(fsa->target, MSG_A, player, NULL);
        arg1->unk8A9 = 0;
    }
    fsa->target = NULL;
    fsa->unk33D = 0;
}

// offset: 0x1DDC | func: 6
void player_func_1DDC(Object* player, Player_Data* arg1, ObjFSA_Data* fsa) {
    Object* sender;
    s32 mesgArg;
    f32 temp_fv0;
    u32 mesgID;
    f32 var_fs0;
    f32 var_fs1;
    s32 camDLLID;

    mesgArg = NULL;
    while (objRecvMesg(player, &mesgID, &sender, (ObjMesg*)&mesgArg)) {
        switch (mesgID) {
        case MSG_Cmdmenu_Spell:
            if (mesgArg == BIT_Spell_Projectile) {
                if (player_func_24FC(player, fsa) != 0) {
                    camDLLID = gDLL_2_Camera->vtbl->get_dll_ID();
                    if ((camDLLID != DLL_ID_CAMSPELLAIM) && (camDLLID != DLL_ID_CAMSEQ)) {
                        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMSPELLAIM, TRUE, 0, 0, NULL, 60, Cam_Ease_All);
                        gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_STATE_Aiming_Spell);
                        arg1->flags |= 0x400000;
                    }
                } else {
                    dll_amSfx->Play(player, SOUND_912_Object_Refused, MAX_VOLUME, NULL, NULL, 0, NULL);
                }
            } else {
                player_func_6DD8(player, arg1, mesgArg);
            }
            break;
        case MSG_Clear_Target:
            if (sender == fsa->target) {
                fsa->target = 0;
                fsa->unk33D = 0;
                gDLL_2_Camera->vtbl->set_target_object(NULL);
            }
            break;
        case MSG_Hurt_Player_Knock_Down:
            var_fs0 = sender->srt.transl.x - player->srt.transl.x;
            var_fs1 = sender->srt.transl.z - player->srt.transl.z;
            temp_fv0 = sqrtf(SQ(var_fs0) + SQ(var_fs1));
            if (temp_fv0 > 1.0f) {
                var_fs0 /= temp_fv0;
                var_fs1 /= temp_fv0;
            }
            player->velocity.y = 2.5f;
            player->velocity.x = var_fs0 * 2.5f;
            player->velocity.z = var_fs1 * 2.5f;
            gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_STATE_Hurt_Knocked_Down);
            player_AddHealth(player, -mesgArg);
            if (arg1->heldObj != NULL) {
                arg1->heldObj->unkE0 = 0;
                arg1->heldObj = NULL;
            }
            break;
        case MSG_Hurt_Player_Knock_Down_Reverse:
            var_fs0 = sender->srt.transl.x - player->srt.transl.x;
            var_fs1 = sender->srt.transl.z - player->srt.transl.z;
            temp_fv0 = sqrtf((var_fs0 * var_fs0) + (var_fs1 * var_fs1));
            if (temp_fv0 > 1.0f) {
                var_fs0 /= temp_fv0;
                var_fs1 /= temp_fv0;
            }
            player->velocity.y = 2.5f;
            player->velocity.x = -var_fs0 * 2.5f;
            player->velocity.z = -var_fs1 * 2.5f;
            gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_STATE_Hurt_Knocked_Down);
            player_AddHealth(player, -mesgArg);
            if (arg1->heldObj != NULL) {
                arg1->heldObj->unkE0 = 0;
                arg1->heldObj = NULL;
            }
            break;
        case MSG_Hurt_Player_DFP_FloorTile_Zap:
            var_fs0 = sender->srt.transl.x - player->srt.transl.x;
            var_fs1 = sender->srt.transl.z - player->srt.transl.z;
            temp_fv0 = sqrtf((var_fs0 * var_fs0) + (var_fs1 * var_fs1));
            if (temp_fv0 > 1.0f) {
                var_fs0 /= temp_fv0;
                var_fs1 /= temp_fv0;
            }
            player->velocity.y = 2.5f;
            player->velocity.x = -var_fs0 * 2.5f;
            player->velocity.z = -var_fs1 * 2.5f;
            dll_amSfx->Play(player, SOUND_DA_Krystal_Hurt_Ough, MAX_VOLUME, NULL, NULL, 0, NULL);
            gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_STATE_Hurt_Knocked_Down);
            objAnimSet(player, 0x450, 0.0f, 0);
            player_AddHealth(player, -mesgArg);
            if (arg1->heldObj != NULL) {
                arg1->heldObj->unkE0 = 0;
                arg1->heldObj = NULL;
            }
            break;
        case MSG_Collect_Item:
            if (mesgArg > 0) {
                if (mainGetBits(mesgArg) != 0) {
                    // Not the first time this item was collected, skip sequence
                    objSendMesg(sender, MSG_Item_Collected, player, OBJMESG_NONE);
                    if (fsa->animState != PLAYER_STATE_Collecting) {
                        gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_STATE_Collecting);
                    }
                } else {
                    mainSetBits(mesgArg, 1);
                    if (fsa->animState != PLAYER_STATE_42) {
                        gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_STATE_42);
                    }
                }
            } else if (fsa->animState != PLAYER_STATE_42) {
                gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_STATE_42);
            }
            arg1->unk708 = sender;
            arg1->unk70C = mesgArg & 0xFFFF;
            if (arg1->unk708->shadow != NULL) {
                arg1->unk708->shadow->flags = OBJ_SHADOW_FLAG_20000;
            }
            arg1->unk8A9 = 1;
            break;
        case MSG_Carrying_Object:
            arg1->unk870 = 1;
            if (arg1->heldObj == NULL) {
                arg1->heldObj = sender;
                arg1->unk86C = (mesgArg >> 0x10) / 10.0f;
                gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_STATE_Picking_Up);
                arg1->unk8A9 = 1;
            }
            break;
        case MSG_Carrying_Basket:
            arg1->unk870 = 1;
            if (arg1->heldObj == NULL) {
                arg1->heldObj = sender;
                arg1->unk86C = mesgArg >> 0x10;
                gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_STATE_Picking_Up);
                arg1->unk8A9 = 1;
            }
            break;
        }
    }
}

// offset: 0x24FC | func: 7
static int player_func_24FC(Object *player, ObjFSA_Data *fsa) {
  return fsa->animState == PLAYER_STATE_Standing || 
         fsa->animState == PLAYER_STATE_Turning_On_Spot || 
         fsa->animState == PLAYER_STATE_Walking;
}

// offset: 0x2534 | func: 8
void player_func_2534(Object* self, Player_Data* objData, ObjFSA_Data* fsa) {
    s32 hitType;
    s32 hitSphereID;
    s32 hitDamage;
    s32 aState;
    Object *hitBy;
    DLL_IModgfx* modGfxDLL = NULL;
    s32 fxColour[4] = { 0x06, 0x69, 0x69, 0xff };
    SRT fxTransform;
    ModelInstance *modelInstance;
    MtxF *mtx;

    hitType = func_80025F40(self, &hitBy, &hitSphereID, &hitDamage);
    if (func_80026724(self) == 0) {
        return;
    }

    if (objData->unk818 > 0.0f) {
        return;
    }

    if (objData->vehicle != NULL && hitType != 0) {
        hitType = Damage_Type_Speeding_Vehicle;
    }

    if (hitType == 0) {
        return;
    }

    if (fsa->unk270 != 0) {
        hitType = Damage_Type_1B;
    }

    if (fsa->unk341 == 3) {
        if (hitType >= fsa->lastHitType) {
            return;
        }
    }

    fsa->lastHitType = hitType;
    self->curModAnimIdLayered = -1;
    aState = -1;

    switch (hitType) {
    // these cases might be incorrect
    case Damage_Type_2:
    case Damage_Type_Fishing_Net:
    case Damage_Type_13:
    case Damage_Type_16:
    case Damage_Type_Flame_Command:
        break;
    case Damage_Type_7:
    case Damage_Type_8:
    case Damage_Type_9:
    case Damage_Type_Sword_Staff_Strike2:
        aState = PLAYER_STATE_Hurt_Stagger;
        break;
    case Damage_Type_Sword_Staff_Strike1:
    case Damage_Type_Sword_Strike_Clockwise:
        aState = PLAYER_STATE_Hurt_Stagger_2;
        break;
    case Damage_Type_4:
        aState = PLAYER_STATE_Hurt_Flattened;
        break;
    case Damage_Type_Explosion:
        aState = PLAYER_STATE_Hurt_Tumbling;
        break;
    case Damage_Type_1:
        hitDamage = objData->stats->health;
        break;
    case Damage_Type_Speeding_Vehicle:
        dll_amSfx->Play(self, SOUND_D9_Krystal_Hurt_Agh, MAX_VOLUME, NULL, NULL, 0, NULL);
        break;
    case Damage_Type_Toxic:
        aState = PLAYER_STATE_Hurt_Stunned;
        break;
    case Damage_Type_17:
        aState = PLAYER_STATE_51;
        break;
    case Damage_Type_18:
        dll_amSfx->Play(self, SOUND_D9_Krystal_Hurt_Agh, MAX_VOLUME, NULL, NULL, 0, NULL);
        camUseShake();
        camSetShakeOffset(1.0f);
        break;
    case Damage_Type_1B:
        aState = fsa->unk270;
        if (aState == PLAYER_STATE_Falling) {
            player_func_A024(self, fsa);
            self->srt.transl.x += mathSinfInterp(self->srt.yaw) * 10.0f;
            self->srt.transl.z += mathCosfInterp(self->srt.yaw) * 10.0f;
            player_func_7260(self, objData);
        }
        break;
    case Damage_Type_Icy_Water:
        switch (hitDamage) {
            case 0x7F:
                dll_amSfx->Play(self, SOUND_184_Sabre_Exit_Icy_Water, MAX_VOLUME, NULL, NULL, 0, NULL);
                hitDamage = 0;
                player_AddHealth(self, 1);
                break;
            case 0:
                if (mathRnd(0, 1) != 0) {
                    dll_amSfx->Play(self, SOUND_183_Sabre_Freezing_A, MAX_VOLUME, NULL, NULL, 0, NULL);
                } else {
                    dll_amSfx->Play(self, SOUND_193_Sabre_Freezing_B, MAX_VOLUME, NULL, NULL, 0, NULL);
                }
                break;
            default:
                dll_amSfx->Play(self, SOUND_B23_Teeth_Chattering, MAX_VOLUME, NULL, NULL, 0, NULL);
                break;
        }
        break;
    case Damage_Type_3:
    case Damage_Type_6:
    case Damage_Type_D:
    case Damage_Type_E:
    case Damage_Type_Projectile:
    case Damage_Type_10:
    case Damage_Type_Bullet:
    case Damage_Type_Ice_Blast:
    default:
        aState = PLAYER_STATE_Hurt_Stagger;
        break;
    }
    
    if (objData->flags & 0x800) {
        hitDamage = 0;

        dll_amSfx->Play(self, SOUND_25B_Magic_Attack_Deflected, MAX_VOLUME, NULL, NULL, 0, NULL);

        modelInstance = self->modelInsts[self->modelInstIdx];
        mtx = (MtxF *)modelInstance->unk24;
        fxTransform.transl.x = mtx->m[hitSphereID][1] + gWorldX;
        fxTransform.transl.y = mtx->m[hitSphereID][2];
        fxTransform.transl.z = mtx->m[hitSphereID][3] + gWorldZ;
        gDLL_17_partfx->vtbl->spawn(self, PARTICLE_328, &fxTransform, PARTFXFLAG_200000 | PARTFXFLAG_1, -1, NULL);

        fxTransform.transl.x -= self->globalPosition.x;
        fxTransform.transl.y -= self->globalPosition.y;
        fxTransform.transl.z -= self->globalPosition.z;
        modGfxDLL = dllLoad(DLL_ID_106, 1);
        fxColour[1] += mathRnd(0, 155);
        fxColour[2] += mathRnd(0, 155);
        fxTransform.yaw = 0;
        fxTransform.pitch = 0;
        fxTransform.roll = 0;
        fxTransform.scale = 1.0f;
        if ((s32)&modGfxDLL) {} // @fake
        modGfxDLL->vtbl->Spawn(self, 0, &fxTransform, 1, -1, &fxColour);

        if (modGfxDLL != NULL) {
            dllFree(modGfxDLL);
        }
    } else if (hitDamage != 0) {
        dll_amSfx->Play(self, objData->unk3B8[mathRnd(19, 21)], MAX_VOLUME, NULL, NULL, 0, NULL);
        objData->unk818 = 90.0f;
        objData->unk81C = 0.0f;
        objData->unk8B9 = 0xC;
        if (aState != -1) {
            objData->heldObj = NULL;
            objData->unk708 = NULL;
            gDLL_18_objfsa->vtbl->set_anim_state(self, fsa, aState);
        }
    }

    player_AddHealth(self, -hitDamage);
    
    if (objData->stats->health <= 0) {
        gDLL_18_objfsa->vtbl->set_anim_state(self, fsa, PLAYER_STATE_Dead);
    }
}

// offset: 0x2C7C | func: 9 | export: 2
void player_obj_Update(Object* player) {
    Object* vehicle;
    Player_Data* objdata;
    f32 temp_fv0;
    s32 pad[2];
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    Object* temp_a1;
    f32 updateRate;

    objdata = player->data;
    updateRate = gUpdateRateF;
    gDLL_18_objfsa->vtbl->func2(player, &objdata->fsa, sStateFuncs);
    if ((objdata->fsa.unk341 == 1) && (player->linkedObject->objhitInfo->unk48 != NULL || player->linkedObject->objhitInfo->unk9D != 0)) {
        player->objhitInfo->unk61 = 1;
    }
    if (objdata->flags & 2) {
        temp_a1 = objdata->fsa.unk4.unkD4;
        if ((temp_a1 != NULL) && (temp_a1->def->flags & OBJDEF_IS_MOBILE_MAP) != 0 && !(temp_a1->def->flags & OBJDEF_MOBILE_MAP_NEVER_PLAYER_PARENT)) {
            trackIntersect_func_8005B5B8(player, temp_a1, 1);
        } else if ((player->parent != NULL) && (temp_a1 == NULL)) {
            trackIntersect_func_8005B5B8(player, NULL, 1);
        }
    }
    vehicle = objdata->vehicle;
    objdata->flags |= 2;
    if ((vehicle != NULL) && ((player->stateFlags & OBJSTATE_IN_SEQ) || objdata->fsa.animState == 0x24 || objdata->fsa.animState == 0x25)) {
        dll_vehicle(vehicle)->GetCameraPosition(vehicle, &sp58, &sp54, &sp50);
        gDLL_2_Camera->vtbl->reposition_player(sp58, sp54, sp50);
        player_func_8EA4(player, objdata, objdata->vehicle, NULL, NULL, NULL, NULL, 0);
    }
    if (objdata->fsa.unk4.mode == 1) {
        if (!(objdata->flags & 0x2000) && (objdata->fsa.unk4.unk25C != 0)) {
            temp_fv0 = (player->globalPosition.y - player->prevGlobalPosition.y) / updateRate;
            player->velocity.y = temp_fv0;
            if (temp_fv0 < -4.0f) {
                player->velocity.y = -4.0f;
            }
            if (player->velocity.y > 0.0f) {
                player->velocity.y = 0.0f;
            }
        }
        if (objdata->fsa.flags & 0x800000) {
            if (player->parent != NULL) {
                player->velocity.x = (player->srt.transl.x - player->prevLocalPosition.x) / updateRate;
                player->velocity.z = (player->srt.transl.z - player->prevLocalPosition.z) / updateRate;
            } else {
                player->velocity.x = (player->globalPosition.x - player->prevGlobalPosition.x) / updateRate;
                player->velocity.z = (player->globalPosition.z - player->prevGlobalPosition.z) / updateRate;
            }
            if (((objdata->fsa.unk4.unk25C & 6) && !(objdata->fsa.unk4.unk25C & 0x60)) || (objdata->fsa.unk4.hitsTouchBits != 0)) {
                sp4C = mathSinfInterp(player->srt.yaw);
                temp_fv0 = mathCosfInterp(player->srt.yaw);
                objdata->fsa.unk278 = (temp_fv0 * -player->velocity.z) - (player->velocity.x * sp4C);
                if (objdata->fsa.unk278 > 1.65f) {
                    objdata->fsa.unk278 = 1.65f;
                }
                objdata->fsa.speed = objdata->fsa.unk278;
            }
            objdata->fsa.flags &= ~0x800000;
        }
    }
    if (objdata->unk8BE == 1) {
        objdata->unk844 += objdata->unk840 * gUpdateRateF;
        temp_fv0 = objdata->unk844;
        if (temp_fv0 >= 40.0f) {
            objdata->unk844 = 40.0f;
            objdata->unk840 = 0.0f;
            return;
        }
        if (temp_fv0 <= 0.0f) {
            objdata->unk844 = 0.0f;
            objdata->unk840 = 0.2f;
        }
    }
}

// offset: 0x307C | func: 10 | export: 3
#ifndef NON_MATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/210_player/player_obj_Print.s")
#else
// https://decomp.me/scratch/cPQdS
void player_obj_Print(Object* player, Gfx** arg1, Mtx** arg2, Vtx** arg3, DLTri** arg4, s8 arg5) {
    Object* sp8C;
    s32 pad;
    Player_Data* data;
    ModelInstance* sp80;
    f32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    s32 pad2;
    s32 pad3;

    data = player->data;
    sp80 = player->modelInsts[player->modelInstIdx];
    if (arg5 == -1 || !(data->flags & 0x4001)) {
        if ((data->vehicle != NULL) && ((player->stateFlags & OBJSTATE_IN_SEQ) || data->fsa.animState == PLAYER_STATE_Vehicle_Riding || data->fsa.animState == PLAYER_STATE_Log_Riding)) {
            player_func_8EA4(player, data, data->vehicle, arg1, arg2, arg3, arg4, 1);
        }
        if (data->unk8BE == 1) {
            player_func_3B40(player, arg1, arg2, arg3, arg4);
        }
        gDLL_16->vtbl->func1(player);
        if (data->vehicle != NULL && ((player->stateFlags & OBJSTATE_IN_SEQ) || data->fsa.animState == PLAYER_STATE_Vehicle_Riding || data->fsa.animState == PLAYER_STATE_Log_Riding)) {
            dll_vehicle(data->vehicle)->HandleRiderScale(data->vehicle, player->def->scale);
        }
        if (data->unk818 > 0.0f) {
            objprintSetBlendColor(0xC8U, 0U, 0U, data->unk81C);
        }
        player->srt.transl.y += data->unk83C;
        objprintDrawModel(player, arg1, arg2, arg3, arg4, 1.0f);
        player->srt.transl.y -= data->unk83C;
        if (data->vehicle != NULL && ((player->stateFlags & OBJSTATE_IN_SEQ) || data->fsa.animState == PLAYER_STATE_Vehicle_Riding || data->fsa.animState == PLAYER_STATE_Log_Riding)) {
            objprintSetModelMatrixOverride(NULL);
        }
        if (arg5 != 0) {
            player_func_363C(player, data, arg1, arg2, arg3);
        }
        objGetAttachPointBoneWorldPositions(player, 4, 2, &data->unk39C);
        objGetAttachPointWorldSpace(player, 9, &data->unk7EC.x, &data->unk7EC.y, &data->unk7EC.z, 0);
        if (sp80->unk34 & 8) {
            sp8C = data->unk850;
            if (sp8C != NULL && (data->flags & 4)) {
                sp64 = sp8C->srt.scale;
                sp8C->srt.scale /= player->srt.scale;
                pad = player->opacityWithFade;
                if (pad > 0xFF) {
                    pad = 0xFF;
                }
                objprintDrawChildModel(arg1, arg2, arg3, arg4, player, sp80, 0, 0, sp8C, 6, player->opacityWithFade > 0xFF ? 0xFF : player->opacityWithFade);
                sp8C->srt.scale = sp64;
            }
        }
        if (data->fsa.animState == PLAYER_STATE_Block_Pushing) {
            objGetAttachPointWorldSpace(player, 7, &data->unk680.unk1C, &data->unk680.unk20, &data->unk680.unk24, 0);
        }
        if (data->heldObj != NULL && data->heldObj->unkE0 == 1) {
            objGetAttachPointWorldSpace(player, 6, &sp7C, &sp78, &sp74, 0);
            objGetAttachPointWorldSpace(player, 7, &sp70, &sp6C, &sp68, 0);
            sp7C = (sp7C + sp70) * 0.5f;
            sp78 = (sp78 + sp6C) * 0.5f;
            sp74 = (sp74 + sp68) * 0.5f;
            sp7C -= mathSinfInterp(player->srt.yaw) * data->unk86C;
            sp74 -= mathCosfInterp(player->srt.yaw) * data->unk86C;
            data->heldObj->srt.transl.x = sp7C;
            data->heldObj->srt.transl.y = sp78;
            data->heldObj->srt.transl.z = sp74;
            data->heldObj->srt.yaw = player->srt.yaw;
            data->heldObj->dll->vtbl->Print(data->heldObj, arg1, arg2, arg3, arg4, -1);
        }
        shadowsUpdateDynamicTex(player, arg1, arg2, arg3, arg4);
    }
}
#endif

// FAKE: Dummy types to fix .bss reorderings
struct Dummy464 { int x; };
struct Dummy465 { int x; };
struct Dummy466 { int x; };
struct Dummy467 { int x; };
struct Dummy468 { int x; };
struct Dummy469 { int x; };
struct Dummy470 { int x; };
struct Dummy471 { int x; };
struct Dummy472 { int x; };
struct Dummy473 { int x; };
struct Dummy474 { int x; };
struct Dummy475 { int x; };
struct Dummy476 { int x; };
struct Dummy477 { int x; };
struct Dummy478 { int x; };
struct Dummy479 { int x; };
struct Dummy480 { int x; };
struct Dummy481 { int x; };
struct Dummy482 { int x; };
struct Dummy483 { int x; };
struct Dummy484 { int x; };
struct Dummy485 { int x; };
struct Dummy486 { int x; };
struct Dummy487 { int x; };
struct Dummy488 { int x; };
struct Dummy489 { int x; };
struct Dummy490 { int x; };
struct Dummy491 { int x; };
struct Dummy492 { int x; };
struct Dummy493 { int x; };
struct Dummy494 { int x; };
struct Dummy495 { int x; };

// offset: 0x363C | func: 11
void player_func_363C(Object* player, Player_Data* arg1, Gfx** arg2, Mtx** arg3, Vtx** arg4) {
    static SRT _bss_40;
    s32 i;

    dll_modgfx->Func6(arg2, arg3, arg4, 1, player->linkedObject);
    if (arg1->currSpell == BIT_Spell_Illusion) {
        _data_0 += gUpdateRate;
        if ((_data_0 >= 0x65) && !(player->stateFlags & OBJSTATE_IN_SEQ)) {
            player_AddMagic(player, -1);
            _data_0 = 0;
        }
    }
    if (((arg1->unk8BF == 1U) || (arg1->unk8BF == -1)) && (player->modelInstIdx == 2) && ((arg1->unk8BF == 1) || (arg1->unk8BF == -1))) {
        player_func_1D8EC(player, arg1, gUpdateRate);
    }
    if (arg1->currSpell == BIT_Spell_Forcefield) {
        gDLL_32_modelfx->vtbl->func4(arg2, arg3, player);
        _data_0 += gUpdateRate;
        if ((_data_0 >= 0x65) && !(player->stateFlags & OBJSTATE_IN_SEQ)) {
            player_AddMagic(player, -1);
            _data_0 = 0;
        }
    }
    if (arg1->unk886 != 0) {
        gDLL_32_modelfx->vtbl->func2(player, arg1->unk886, 0);
    }
    arg1->unk886 = 0;
    if (arg1->unk8BE == 1) {
        player_func_9E00(player);
    }
    if (arg1->spirits != 0) {
        gDLL_32_modelfx->vtbl->func5(arg2, arg3, player);
    }
    if (gDLL_7_Newday->vtbl->func12() != 0) {
        player_func_41F4(player, arg1);
    }
    if (arg1->flags & 0x60000) {
        _bss_40.transl.x = player->srt.transl.x;
        _bss_40.transl.y = player->srt.transl.y;
        _bss_40.transl.z = player->srt.transl.z;
        if (arg1->flags & 0x40000) {
            gDLL_17_partfx->vtbl->spawn(player, PARTICLE_427, &_bss_40, PARTFXFLAG_200000 | PARTFXFLAG_1, -1, NULL);
            gDLL_17_partfx->vtbl->spawn(player, PARTICLE_427, &_bss_40, PARTFXFLAG_200000 | PARTFXFLAG_1, -1, NULL);
            gDLL_17_partfx->vtbl->spawn(player, PARTICLE_427, &_bss_40, PARTFXFLAG_200000 | PARTFXFLAG_1, -1, NULL);
        }
        if (arg1->flags & 0x20000) {
            for (i = 0; i < 0x14; i++) {
                gDLL_17_partfx->vtbl->spawn(player, PARTICLE_427, &_bss_40, PARTFXFLAG_200000 | PARTFXFLAG_1, -1, NULL);
            }
            for (i = 0; i < 7; i++) {
                _bss_40.transl.x += mathRnd(-0x32, 0x32) / 10.0f;
                _bss_40.transl.z += mathRnd(-0x32, 0x32) / 10.0f;
                gDLL_24_Waterfx->vtbl->spawn_splash(_bss_40.transl.x, player->srt.transl.y, _bss_40.transl.z, 4.0f);
                gDLL_24_Waterfx->vtbl->spawn_circular_ripple(_bss_40.transl.x, player->srt.transl.y, _bss_40.transl.z, 0, 0.0f, 3);
            }
            arg1->flags &= 0xFFFDFFFF;
        }
    }
}

// offset: 0x3B40 | func: 12
#ifndef NON_MATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/210_player/player_func_3B40.s")
#else
// https://decomp.me/scratch/oPG0g
void player_func_3B40(Object* player, Gfx** arg1, Mtx** arg2, Vtx** arg3, DLTri **arg4) {
    Vtx* sp74;
    Vtx *curVtx;
    Vtx* sp70;
    s32 var_v0_2;
    f32 sp64;
    s32 i;
    SRT sp48;
    Player_Data* sp44;
    Gfx* temp_v0_4;

    sp44 = player->data;
    sp64 = sp44->unk844;
    sp74 = *arg3;
    curVtx = sp74;
    if (sp64 < 0.0f) {
        if (i) {}
    } else {
        curVtx = sp74;
    }
    dlSetPrimColor(arg1, 0xFFU, 0xFFU, 0xFFU, 0x80U);
    gSPGeometryMode(*arg1, 0xFFFFFF, G_FOG| G_CULL_BACK | G_SHADE | G_SHADING_SMOOTH | G_ZBUFFER);
    dlApplyGeometryMode(arg1);
    gDPSetCombineLERP(*arg1, TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0, COMBINED, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED);
    dlApplyCombine(arg1);

    for (i = 0; i < 8; i++) {
        if (i < 4) {
            curVtx->v.ob[1] = 800;
        } else {
            curVtx->v.ob[1] = ((40.0f - sp64) * 20.0f);
        }
        if (i < 4) {
            curVtx->v.ob[0] = _rodata_C0[i].x * 20.0f;
            curVtx->v.ob[2] = _rodata_C0[i].z * 20.0f;
        } else {
            curVtx->v.ob[0] = _rodata_C0[i].x * 20.0f;
            curVtx->v.ob[2] = _rodata_C0[i].z * 20.0f;
        }
        curVtx->v.cn[0] = 0xFF;
        curVtx->v.cn[1] = 0;
        curVtx->v.cn[2] = 0;
        curVtx->v.cn[3] = 0x40;
        curVtx++;
    }
    if (curVtx) {}
    gDPSetOtherMode(
        *arg1,
        G_AD_PATTERN | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE | G_TL_TILE | G_TD_CLAMP | G_TP_PERSP | G_CYC_2CYCLE | G_PM_NPRIMITIVE,
        G_AC_NONE | G_ZS_PIXEL | Z_CMP | Z_UPD | IM_RD | CVG_DST_SAVE | ZMODE_XLU | FORCE_BL | G_RM_FOG_SHADE_A | GBL_c2(
            G_BL_CLR_IN,
            G_BL_0,
            G_BL_CLR_MEM,
            G_BL_1MA
        )
    )
    dlApplyOtherMode(arg1);
    sp48.transl.x = player->srt.transl.x;
    sp48.transl.y = player->srt.transl.y;
    sp48.transl.z = player->srt.transl.z;
    sp48.yaw = player->srt.yaw;
    sp48.scale = 0.05f;
    sp48.pitch = 0;
    sp48.roll = 0;
    camSetupObjectSRTMatrix(arg1, arg2, &sp48, 1.0f, 0.0f, NULL);
    gSPVertex((*arg1)++, OS_PHYSICAL_TO_K0(sp74), 8, 0);
    dlTriangles(arg1, _rodata_0, 0xC);
    if (sp44->unk844 >= 68.0f) {
        var_v0_2 = player->opacity - (gUpdateRate * 4);
        if (var_v0_2 < 0) {
            var_v0_2 = 0;
        }
        player->opacity = var_v0_2;
    }
    *arg3 = curVtx;
}
#endif

// offset: 0x3E50 | func: 13 | export: 4
void player_obj_Free(Object* player, UNK_TYPE_32 arg1) {
    s32 i;
    Player_Data* data;

    data = player->data;
    if (player->linkedObject != NULL) {
        objFreeObject(player->linkedObject);
    }

    player->linkedObject = NULL;
    for (i = 0; i < data->unk8A0; i++) {
        if (data->unk3B4[i].unk34.data != NULL) {
            mmFree(data->unk3B4[i].unk34.data);
        }
    }

    objFreeObjectType(player, OBJTYPE_Player);
    objFreeObjectType(player, OBJTYPE_39);
}

// offset: 0x3F40 | func: 14 | export: 5
u32 player_obj_GetModelFlags(Object *player) {
    return MODFLAGS_1 | MODFLAGS_SHADOW | MODFLAGS_8 | MODFLAGS_EVENTS | MODFLAGS_80 | MODFLAGS_100;
}

// offset: 0x3F50 | func: 15 | export: 6
u32 player_obj_GetDataSize(Object *player, s32 arg1) {
    return sizeof(Player_Data);
}

// offset: 0x3F64 | func: 16 | export: 63
s32 player_Func_3F64(Object* player) {
    Player_Data *data = player->data;

    if (player->linkedObject == NULL) {
        player->linkedObject = objSetupObject(objAllocSetup(sizeof(ObjSetup), _data_24[data->unk8B4]), OBJINIT_FLAG4, -1, -1, player->parent);
        player->stateFlags &= ~OBJSTATE_UNK_ATTACH_INDEX_MASK;
        player->stateFlags |= (3 & OBJSTATE_UNK_ATTACH_INDEX_MASK);
        objAnimSet(player->linkedObject, 0, 1.0f, 0U);
        return 1;
    }

    return 0;
}

// offset: 0x4038 | func: 17 | export: 64
void player_Func_4038(Object* player, Object *arg1, s32 arg2) {
    Player_Data* objdata = player->data;
    u16 temp;
    s16 sp28[8] = {
        OBJ_Tricky, OBJ_Kyte, OBJ_396, OBJ_Tricky, OBJ_Tricky, OBJ_Tricky, OBJ_Tricky, OBJ_Tricky
    };

    if (arg2 != 1) {
        objLoadSidekick(arg1, sp28[arg2]);
        objdata->unk872 |= 1 << arg2;
        temp = mainGetBits(BIT_2DA);
        temp |= 1 << arg2;;
        mainSetBits(BIT_2DA, temp);
    }
}

// offset: 0x4114 | func: 18 | export: 45
Object *player_Func_4114(Object* player) {
    Player_Data* objdata = player->data;

    if (objdata->unk8B5 == 7) {
        return objdata->unk6B0.unk38;
    }
    return 0;
}

// offset: 0x413C | func: 19 | export: 46
u8 player_Func_413C(Object* player) {
    Player_Data *objdata = player->data;

    return objdata->unk8B5 != 5 && objdata->unk8B5 != 4 && objdata->unk8B5 != 9 && objdata->unk8B5 != 0xA && objdata->unk8B5 != 0x11;
}

// offset: 0x4198 | func: 20 | export: 48
s16 player_Func_4198(Object* player) {
    Player_Data* objdata = player->data;
    Object* heldObject;

    if (objdata->flags & 0x10000) {
        heldObject = objdata->heldObj;
        if (heldObject != NULL) {
            return heldObject->id;
        }
    }
    return 0;
}

// offset: 0x41CC | func: 21 | export: 49
s16 player_Func_41CC(Object* player) {
    Player_Data* objdata = player->data;
    return !(objdata->flags & 0x100000);
}

// offset: 0x41F4 | func: 22
static void player_func_41F4(Object* player, Player_Data* arg1) {
    SRT sp48;
    Vec3f sp3C;
    MtxF* temp_v0;

    if (arg1->unk8A6 == 0) {
        return;
    }

    if (arg1->unk8A6 & 1) {
        temp_v0 = objGetAttachPointBoneMatrix(player, 2);
        sp3C.x = temp_v0->m[3][0];
        sp3C.y = temp_v0->m[3][1];
        sp3C.z = temp_v0->m[3][2];
        temp_v0->m[3][0] = 0.0f;
        temp_v0->m[3][1] = 0.0f;
        temp_v0->m[3][2] = 0.0f;
        sp48.transl.x = 0.0f;
        sp48.transl.y = mathRnd(4, 10) * -0.05f;
        sp48.transl.z = mathRnd(4, 8) * -0.25f;
        mathMtxXFMF(temp_v0, sp48.transl.x, sp48.transl.y, sp48.transl.z, &sp48.transl.x, &sp48.transl.y, &sp48.transl.z);
        temp_v0->m[3][0] = sp3C.x;
        temp_v0->m[3][1] = sp3C.y;
        temp_v0->m[3][2] = sp3C.z;
        sp3C.x = sp48.transl.x;
        sp3C.y = sp48.transl.y;
        sp3C.z = sp48.transl.z;
        sp48.transl.x = 0.0f;
        sp48.transl.y = -3.0f;
        sp48.transl.z = -50.0f;
        objGetAttachPointWorldSpace(player, 8, &sp48.transl.x, &sp48.transl.y, &sp48.transl.z, 1);
        gDLL_17_partfx->vtbl->spawn(player, PARTICLE_C9, &sp48, PARTFXFLAG_200000 | PARTFXFLAG_1, -1, &sp3C);
    }
    arg1->unk8A6--;
}

// offset: 0x43EC | func: 23 | export: 65
void player_Func_43EC(Object* player, f32 x, f32 y, f32 z) {
    Player_Data* objdata;

    player->prevGlobalPosition.x = x;
    player->prevLocalPosition.x = x;
    player->globalPosition.x = x;
    player->srt.transl.x = x;

    player->prevGlobalPosition.y = y;
    player->prevLocalPosition.y = y;
    player->globalPosition.y = y;
    player->srt.transl.y = y;

    player->prevGlobalPosition.z = z;
    player->prevLocalPosition.z = z;
    player->globalPosition.z = z;
    player->srt.transl.z = z;

    objdata = player->data;
    player_func_7260(player, objdata);
    gDLL_18_objfsa->vtbl->set_anim_state(player, &objdata->fsa, PLAYER_STATE_Standing);
}

// offset: 0x44A4 | func: 24 | export: 66
void* player_Func_44A4(Object* player, s32 arg1) {
    s32 i;
    Player_Data* objdata2;
    ObjFSA_Data* fsa;
    s32 temp;

    fsa = &((Player_Data*)player->data)->fsa;
    objdata2 = player->data;
    switch (arg1) {
    case 1:
        if (fsa->unk304 & 0x1000) { //In stealth region, can't be seen by robots in CRF
            return (void*)0;
        }
        if (player->stateFlags & OBJSTATE_IN_SEQ) {
            return (void*)0;
        }
        return (void*)1;
    case 2:
        switch (fsa->animState) {
            case PLAYER_STATE_Standing:
                temp = 0;
                break;
            case PLAYER_STATE_Walking:
                i = 0;
                while (player->curModAnimId != objdata2->modAnims[i] && i < 15) {
                    i += 3;
                }
                temp = i / 3;
                break;
            default:
                temp = 5;
                break;
        }
        return (void*)temp;
    case 8:
        return (void*)(_bss_1A8 > 0);
    case 9:
        return (void*)(fsa->unk341 == 3);
    case 10:
        return (void*)(objdata2->flags & 0x200);
    case 11:
        return (void*)(objdata2->flags & 0x100);
    case 13:
        return (void*)(fsa->unk33D == 1);
    case 14:
        return (void*)(s32)objdata2->currSpell;
    case 15:
        return (void*)objdata2->foodbag;
    case 16:
        return (void*)objdata2->sidekickFoodbag;
    case 18:
        return (void*)(s32)objdata2->unk872;
    case 19:
        if (objdata2->vehicle != NULL) {
            return (void*)(s32)objdata2->vehicle->id;
        }
        return 0;
    default:
        return 0;
    }
}

// offset: 0x4634 | func: 25 | export: 67
void player_Func_4634(Object* player, s32 arg1, f32 effectIdx) { //@bug: effect seems to be an index, but it's passed as a float?
    Player_Data* objdata1;
    ObjFSA_Data* fsa;

    fsa = &((Player_Data*)player->data)->fsa;
    objdata1 = player->data;
    switch (arg1) {
    case 1:
        if (objdata1->unk8AD < 4) {
            objdata1->unk8AE[objdata1->unk8AD] = effectIdx;
            objdata1->unk8AD++;
            return;
        }
    default:
        return;
    case 6:
        gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_STATE_71);
        return;
    case 3:
        if (fsa->animState != PLAYER_STATE_70) {
            gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_STATE_70);
        }
        break;
    case 5:
        gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_STATE_Standing);
        return;
    case 9:
        if (_bss_1A0 == 0) {
            gDLL_28_ScreenFade->vtbl->fade(30, 1);
            _bss_1A0 = 100;
        }
        break;
    case 10:
        objdata1->flags |= 0x80000;
        return;
    case 11:
        objdata1->flags &= ~0x80000;
        break;
    }
}

// offset: 0x47B8 | func: 26
void player_func_47B8(Object* self, Player_Data* objdata) {
    AABBs32 spB0;
    s32 pad2;
    s32 pad;
    f32 spA4;
    Vec3f sp98;
    TrackIntersectResult sp2C;

    spA4 = 0.0f;
    sp2C.unk40[0] = 0.0f;
    sp2C.unk50[0] = -1;
    sp2C.unk54[0] = 3;
    sp98.x = self->srt.transl.x - (mathSinfInterp(self->srt.yaw) * 15.0f);
    sp98.y = self->srt.transl.y + 5.0f;
    sp98.z = self->srt.transl.z - (mathCosfInterp(self->srt.yaw) * 15.0f);
    trackIntersectBuildAABB(&spB0, &self->srt.transl, &sp98, &spA4, 1);
    trackIntersectBroadphase(self, &spB0, 8);
    if (trackGetIntersect(self, &self->srt.transl.x, sp98.f, 1, &sp2C, 0) != 0) {
        objdata->flags |= 0x100000;
    } else {
        objdata->flags &= ~0x100000;
    }
}

// offset: 0x4910 | func: 27
static int player_animCallback(Object* self, Object* animObj, AnimObj_Data* animObjData, s8 arg3) {
    static s8 _bss_0;
    static s16 _bss_2;
    static f32 _data_528 = 0.0f;
    static s8 _data_52C = 0;
    AnimObj_Setup* animSetup;
    Object* temp_a0_4;
    s32 var_v0;
    s32 spC8;
    Object** objects;
    s32 spC0;
    f32 temp_fa1;
    f32 temp_fv0_2;
    f32 spB4;
    f32 spB0;
    f32 spAC;
    f32 spA8;
    f32 spA4;
    f32 temp_fv0_4;
    f32 sp9C;
    SeqJoint* seqJoint;
    s32 temp_t1;
    s32 temp_v1_8;
    Object* vehicle;
    s32 var_s1;
    Player_Data* objdata;
    Vec3f* temp_s0;
    Object* temp_v0_6;
    s32 _pad;
    f32 sp6C[3];
    s16 sp6A;
    Object *tempObj;
    f32 sp60;

    objdata = self->data;
    animSetup = (AnimObj_Setup*)animObj->setup;
    spC8 = 0;
    animObjData->unkF4 = player_animEndCallback;
    objdata->unk818 = 0.0f;
    _bss_1AC = player_func_63F0(objdata, gUpdateRateF);
    if (_bss_1AC > 4.0f) {
        _bss_1AC = 4.0f;
    }
    if (objdata->flags & 0x8000) {
        if (objdata->stats->health > 0) {
            gDLL_18_objfsa->vtbl->set_anim_state(self, &objdata->fsa, PLAYER_STATE_Standing);
            objdata->flags &= ~0x8000;
            return 0;
        }
        return 1;
    }
    if (self->linkedObject == NULL) {
        self->linkedObject = objSetupObject(objAllocSetup(sizeof(ObjSetup), _data_24[objdata->unk8B4]), OBJINIT_FLAG4, -1, -1, self->parent);
    } else {
        self->linkedObject->parent = self->parent;
    }
    func_800267A4(self);
    objdata->flags &= ~2;
    if (animObj->id == OBJ_DIMSnowHorn1) {} // 0x18F // @fake
    if (animObj->id == OBJ_DR_CloudRunner) {} // 0x419 // @fake
    if (animObj->id == OBJ_DR_EarthWarrior) {} // 0x416 // @fake
    if (animObjData->unk62 != 0) {
        objdata->unk8A9 = 1;
        objdata->flags &= ~0x400;
        if ((animSetup->unk20 == 0) || animObjData->unk62 == 3 || animObjData->unk62 == 2) {
            animObjData->unk7A = animObjData->unk7C;
            if (animObjData->unk62 != 2) {
                animObjData->unk58 = 1.0f;
                VECTOR_SUBTRACT(self->srt.transl, animObj->srt.transl, animObjData->unk4C);
                animObjData->yawDiff = self->srt.yaw - (animObj->srt.yaw & 0xFFFF);
                CIRCLE_WRAP(animObjData->yawDiff)
                animObjData->pitchDiff = self->srt.pitch - (animObj->srt.pitch & 0xFFFF);
                CIRCLE_WRAP(animObjData->pitchDiff)
                animObjData->rollDiff = (animObj->srt.roll  & 0xFFFF) - (self->srt.roll & 0xFFFF);
                CIRCLE_WRAP(animObjData->rollDiff)
                animObjData->unk62 = 2;
            }
            animObjData->unk58 -= animObjData->unk24 * gUpdateRateF;
            if (animObjData->unk58 <= 0.0f) {
                animObjData->unk62 = 0;
            }
            self->curModAnimIdLayered = -1;
        } else if (animObjData->unk62 == 4) {
            animObjData->unk7A &= ~0xC;
            animObjData->unk7C &= ~0x8;
            temp_v0_6 = gDLL_2_Camera->vtbl->get_highlighted_object();
            if (temp_v0_6 == NULL || temp_v0_6->unk74 == NULL) {
                return 0;
            }
            temp_s0 = &temp_v0_6->unk74->drawPoint;
            spB4 = self->srt.transl.x - temp_s0->x;
            spB0 = self->srt.transl.z - temp_s0->z;
            spA4 = (self->srt.transl.y + 30.0f) - temp_s0->y;
            _bss_2 = mathAtan2f(spB4, spB0);
            temp_fv0_4 = sqrtf(SQ(spB4) + SQ(spB0));
            animObjData->yawDiff = _bss_2 - (self->srt.yaw & 0xFFFF);
            CIRCLE_WRAP(animObjData->yawDiff)
            animObjData->pitchDiff = -mathAtan2f(spA4, temp_fv0_4);
            animObjData->rollDiff = 0;
            animObjData->unk58 = 0.0f;
            animObjData->unk24 = 0.083333336f;
            animObjData->unk62 = 5;
            objdata->unk354.headStartAngle = objExpr_func_80034804(self, 0)->yaw;
            objdata->unk354.headGoalAngle = animObjData->yawDiff;
            objdata->unk378.headStartAngle = 0;
            objdata->unk378.headGoalAngle = animObjData->pitchDiff;
            _bss_0 = 0;
            sp6C[0] = temp_s0->x;
            sp6C[1] = temp_s0->y;
            sp6C[2] = temp_s0->z;
            if (self->curModAnimId != 0) {
                objAnimSet(self, 0, 0.0f, 0U);
            }
            return 1;
        } else if (animObjData->unk62 == 5) {
            animObjData->unk7A &= ~0x4;
            func_8002674C(self);
            seqJoint = objExpr_func_80034804(self, 0);
            if (_bss_0 == 3) {
                if ((animObjData->unk58 >= 1.0f) && (gDLL_2_Camera->vtbl->has_interpolation_finished() == FALSE)) {
                    if (arg3 == 0) {
                        animObjData->unk62 = 0;
                    } else {
                        animObjData->unk62 = 6;
                    }
                    if (objdata->vehicle != NULL) {
                        gDLL_18_objfsa->vtbl->set_anim_state(self, &objdata->fsa, PLAYER_STATE_Vehicle_Riding);
                        return 1;
                    }
                    gDLL_18_objfsa->vtbl->set_anim_state(self, &objdata->fsa, PLAYER_STATE_Standing);
                    return 1;
                }
                temp_fv0_2 = animObjData->unk58;
                animObjData->unk58 += (animObjData->unk24 * gUpdateRateF);
                if (animObjData->unk58 > 1.0f) {
                    animObjData->unk58 = 1.0f;
                }
                temp_fv0_2 = animObjData->unk58 - temp_fv0_2;
                self->srt.yaw += (s16) (temp_fv0_2 * animObjData->yawDiff);
                seqJoint->yaw = _bss_2 - (self->srt.yaw & 0xFFFF);
                CIRCLE_WRAP(seqJoint->yaw)
            } else {
                _bss_0 |= objExpr_func_800343B8(&objdata->unk354, seqJoint, 100.0f, 2000.0f);
                _bss_0 |= objExpr_func_80034518(&objdata->unk378, seqJoint, 100.0f, 2000.0f) * 2;
            }
            return 1;
        } else if (animObjData->unk62 == 6) {
            if (arg3 == 0) {
                animObjData->unk62 = 0;
                return 0;
            }
            func_8002674C(self);
            return 0;
        } else {
            if (animObjData->unk62 != 1) {
                animObjData->unk4C.x = self->srt.transl.x;
                animObjData->unk4C.y = self->srt.transl.y;
                animObjData->unk4C.z = self->srt.transl.z;
                _data_528 = 10000.0f;
                _data_52C = 0;
            }
            spC8 = 1;
            animObjData->unk7A = 0;
            animObjData->unk62 = 1;
            spB4 = animObjData->unk4C.x - self->srt.transl.x;
            spB0 = animObjData->unk4C.z - self->srt.transl.z;
            sp9C = sqrtf(SQ(spB4) + SQ(spB0));
            spAC = animObj->srt.transl.x - animObjData->unk4C.x;
            spA8 = animObj->srt.transl.z - animObjData->unk4C.z;
            temp_fv0_4 = sqrtf(SQ(spAC) + SQ(spA8));
            if (sp9C <= _data_528) {
                _data_52C += 1;
            }
            if ((temp_fv0_4 <= sp9C) || (_data_52C >= 6)) {
                var_v0 = self->srt.yaw - (animObj->srt.yaw & 0xFFFF);
                CIRCLE_WRAP(var_v0)
                CLAMP(var_v0, -0x4000, 0x4000);

                self->srt.yaw -= (var_v0 * gUpdateRate) >> 3;
                if (_data_52C >= 7) {
                    var_v0 = 0;
                }
                if ((var_v0 < 0x100) && (var_v0 >= -0xFF)) {
                    animObjData->unk7A = animObjData->unk7C;
                    animObjData->unk62 = 0;
                    // @fake
                    if (1) { }
                    if (1) { }
                    animObjData->prevTime = animObjData->time - 1;
                    self->curModAnimIdLayered = -1;
                    spC8 = 0;
                } else {
                    objdata->fsa.xAnalogInput = 0.0f;
                    objdata->fsa.yAnalogInput = 0.0f;
                    gDLL_18_objfsa->vtbl->func3(&animObj->srt);
                    objdata->fsa.unk310 = 0;
                    objdata->fsa.unk30C = 0;
                    self->unkDC = 0;
                    objdata->fsa.unk324 = 0;
                    objdata->fsa.unk4.mode = 1;
                    objdata->airState = PLAYER_AIR_STATE_Grounded;
                    gDLL_18_objfsa->vtbl->tick(self, &objdata->fsa, gUpdateRateF, gUpdateRateF, sStateFuncs, sAIStateFuncs);
                }
            } else {
                spAC /= temp_fv0_4;
                spA8 /= temp_fv0_4;
                objdata->fsa.xAnalogInput = -spAC * 40.0f;
                objdata->fsa.yAnalogInput = spA8 * 40.0f;
                self->srt.transl.x = animObjData->unk4C.x + (sp9C * spAC);
                self->srt.transl.z = animObjData->unk4C.z + (sp9C * spA8);
                gDLL_18_objfsa->vtbl->func3(&animObj->srt);
                objdata->fsa.unk310 = 0;
                objdata->fsa.unk30C = 0;
                self->unkDC = 0;
                objdata->fsa.unk324 = 0;
                objdata->fsa.unk4.mode = 1;
                objdata->airState = PLAYER_AIR_STATE_Grounded;
                gDLL_18_objfsa->vtbl->tick(self, &objdata->fsa, gUpdateRateF, gUpdateRateF, sStateFuncs, sAIStateFuncs);
            }
            _data_528 = sp9C;
        }
        if (animObjData->unk62 == 0) {
            gDLL_18_objfsa->vtbl->set_anim_state(self, &objdata->fsa, PLAYER_STATE_Standing);
        }
    } else {
        animObjData->unk7A |= animObjData->unk7C & ~0x400;
        objdata->fsa.unk340 = 0;
        objdata->fsa.unk324 = 0;
        objdata->fsa.unk310 = 0;
        objdata->fsa.unk30C = 0;
        objdata->fsa.unk4.mode = 0;
        objdata->fsa.xAnalogInput = 0.0f;
        objdata->fsa.yAnalogInput = 0.0f;
        for (var_s1 = 0; var_s1 < animObjData->messageCount; var_s1++) {
            switch (animObjData->messages[var_s1]) {
            case 3:
                objects = objGetAllOfType(OBJTYPE_Vehicle, &spC0);
                for (var_s1 = 0; var_s1 < spC0; var_s1++) {
                    // @fake
                    if (var_s1) {}
                    vehicle = objects[var_s1];
                    if (
                        vehicle->id == OBJ_IMSnowBike
                        || vehicle->id == OBJ_CRSnowBike
                        || vehicle->id == OBJ_BWLog
                        || vehicle->id == OBJ_DIMSnowHorn1
                        || vehicle->id == OBJ_DR_EarthWarrior
                        || vehicle->id == OBJ_DR_CloudRunner
                    ) {
                        objdata->vehicle = vehicle;
                    }
                }
                if (vehicle != NULL) {
                    vehicle = objdata->vehicle;
                    objdata->unk728 = 1.0f;
                    objdata->unk72C.x = objdata->unk7EC.x;
                    objdata->unk72C.y = objdata->unk7EC.y;
                    objdata->unk72C.z = objdata->unk7EC.z;
                    dll_vehicle(vehicle)->SetMountState(vehicle, VEHICLE_Mounted);
                    self->srt.flags |= OBJFLAG_MANUAL_PREV_POSITIONS;
                    self->shadow->flags |= OBJ_SHADOW_FLAG_FADE_OUT;
                    animObjData->unk7A &= ~0x4;
                    switch (vehicle->id) {
                        case OBJ_IMSnowBike:
                        case OBJ_CRSnowBike:
                            objdata->unk76C = _data_158;
                            objdata->unk770 = 3;
                            objAnimSet(self, 0x17, 0.0f, 1);
                            break;
                        case OBJ_BWLog:
                            objdata->unk76C = _data_188;
                            objdata->unk770 = 3;
                            break;
                        default:
                            objdata->unk76C = _data_170;
                            objdata->unk770 = 4;
                            objAnimSet(self, 0xF5, 0.0f, 1);
                            break;
                    }
                    gDLL_18_objfsa->vtbl->set_anim_state(self, &objdata->fsa, PLAYER_STATE_Vehicle_Riding);
                }
                break;
            case 2:
                gDLL_2_Camera->vtbl->change_mode(0, 1);
                gDLL_3_Animation->vtbl->set_camera_module(DLL_ID_CAMNORMAL, 4, 0, 0);
                vehicle = objdata->vehicle;
                if (vehicle != NULL) {
                    dll_vehicle(vehicle)->SetMountState(vehicle, VEHICLE_NoRider);
                    self->srt.flags &= ~OBJFLAG_MANUAL_PREV_POSITIONS;
                    self->shadow->flags &= ~OBJ_SHADOW_FLAG_FADE_OUT;
                    vehicle = NULL;
                    animObjData->unk7A |= 4;
                    objdata->vehicle = NULL;
                    self->curModAnimIdLayered = -1;
                    gDLL_18_objfsa->vtbl->set_anim_state(self, &objdata->fsa, PLAYER_STATE_Standing);
                }
                break;
            case 4:
                vehicle = objdata->vehicle;
                gDLL_3_Animation->vtbl->set_camera_module(DLL_ID_CAMSLIDE, 0, 0, 0);
                objdata->unk76C = NULL;
                if ((vehicle != NULL) && (vehicle->id == OBJ_BWLog)) {
                    gDLL_18_objfsa->vtbl->set_anim_state(self, &objdata->fsa, PLAYER_STATE_Vehicle_Getting_On);
                } else {
                    gDLL_18_objfsa->vtbl->set_anim_state(self, &objdata->fsa, PLAYER_STATE_Vehicle_Riding);
                }
                break;
            case 11:
                vehicle = objdata->vehicle;
                if ((vehicle != NULL) && (vehicle->id == OBJ_DR_EarthWarrior)) {
                    gDLL_2_Camera->vtbl->change_mode(0, 0x69);
                    gDLL_3_Animation->vtbl->set_camera_module(DLL_ID_CAMNORMAL, 4, 0, 0);
                } else if ((vehicle != NULL) && (vehicle->id == OBJ_DR_CloudRunner)) {
                    gDLL_3_Animation->vtbl->set_camera_module(DLL_ID_CAMCLOUDRUNNER, 0, 0, 0);
                } else {
                    gDLL_2_Camera->vtbl->change_mode(0, 0x1D);
                    gDLL_3_Animation->vtbl->set_camera_module(DLL_ID_CAMNORMAL, 4, 0, 0);
                }
                break;
            case 6:
                gDLL_3_Animation->vtbl->set_camera_module(DLL_ID_CAM1STPERSON, 0, 0, 0);
                gDLL_18_objfsa->vtbl->set_anim_state(self, &objdata->fsa, PLAYER_STATE_35);
                break;
            case 7:
                animObjData->unk7A &= ~0x3;
                player_Func_1D4E0(self, 1);
                self->srt.flags |= OBJFLAG_MANUAL_PREV_POSITIONS;
                break;
            case 8:
                animObjData->unk7A = animObjData->unk7C;
                player_Func_1D4E0(self, 0);
                self->srt.flags &= ~OBJFLAG_MANUAL_PREV_POSITIONS;
                break;
            case 10:
                objdata->unk878 = 2;
                objdata->unk8A9 = 2;
                objdata->unk8A8 = 1;
                break;
            case 12:
                sp6A = gDLL_22_Subtitles->vtbl->func_214C(self->unkC4->id);
                gDLL_22_Subtitles->vtbl->func_2248(1);
                gDLL_22_Subtitles->vtbl->func_368(sp6A);
                self->unkC4 = NULL;
                break;
            case 13:
                gDLL_3_Animation->vtbl->set_variable_obj(self->unkC4->id, self->unkC4, 0);
                player_func_1DB6C(self->unkC4, 29.0f);
                gDLL_3_Animation->vtbl->start_obj_sequence(self->unkDC, self, -1);
                break;
            case 14:
                if (_data_14 == 1) {
                    _data_18 = -1;
                    ((DLL_IFoodbag*)objdata->foodbag->dll)->vtbl->delete_food_by_gamebit(objdata->foodbag, self->unkE0);
                    animObjData->unk9D |= 4;
                    self->unkC4 = NULL;
                    return 4;
                }
                if (_data_14 != 0 || self->unkDC < 0) {
                    animObjData->unk9D |= 4;
                    self->unkC4 = NULL;
                } else {
                    _data_18 = self->unkE0;
                }
                self->unkDC -= 1;
                break;
            case 17:
                player_Func_1D8B8(self);
                break;
            case 15:
                trackIntersect_func_8005B5B8(self, NULL, 1);
                break;
            case 16:
                sp60 = 400.0f;
                tempObj = objGetNearestTypeTo(OBJTYPE_MobileMap, self, &sp60);
                if (tempObj != NULL) {
                    trackIntersect_func_8005B5B8(self, tempObj, 1);
                }
                break;
            case 23:
                player_SetHeldObj(self, NULL);
                break;
            case 20:
                objdata->flags |= 0x40000;
                break;
            case 21:
                objdata->flags &= ~0x40000;
                break;
            case 22:
                objdata->flags |= 0x20000;
                break;
            case 18:
                objdata->flags |= 0x8000;
                break;
            case 19:
                menuSet(1);
                break;
            case 25:
                player_func_9F1C(self, 1);
                break;
            }
        }

        if (objdata->unk708 != NULL) {
            if (objdata->unk708->def->unkAA >= 0) {
                if (animObjData->lastMessage == 0x1A) {
                    gDLL_1_cmdmenu->vtbl->open_tutorial_textbox(objdata->unk708->def->unkAA, 160, 140);
                }
            } else {
                gDLL_1_cmdmenu->vtbl->auto_show_info_scroll(objdata->unk708->def->gametextIndex[0], 160, 140);
            }
            if (animObjData->lastMessage == 1) {
                gDLL_3_Animation->vtbl->set_camera_module(DLL_ID_CAMNORMAL, 3, 0, 0);
                objSendMesg(objdata->unk708, MSG_Item_Collected, self, OBJMESG_NONE);
                objdata->unk708 = NULL;
            }
        }
    }
    if ((objdata->vehicle != NULL) &&
        (dll_vehicle(objdata->vehicle)->GetMountState(objdata->vehicle) == VEHICLE_Mounted)) {
        animObjData->unk7A &= ~0x3;
    }
    objdata->unk3BC(self, objdata, gUpdateRateF);
    player_func_1BC0(self, objdata);
    return spC8;
}

// offset: 0x60A8 | func: 28
static void player_animEndCallback(Object* self, Object* animObj, AnimObj_Data* animObjData) {
    Player_Data* objData = self->data;

    self->stateFlags &= ~OBJSTATE_IN_SEQ;
    func_8002674C(self);
    self->velocity.y = 0.0f;
    player_func_7260(self, objData);
    objData->unk8B7 = 2;
    objData->unk834 = 0.0f;
    gDLL_22_Subtitles->vtbl->func_2248(0);
    if (self->modelInstIdx == 1) {
        objSetModel(self, 0);
    }
}

// offset: 0x618C | func: 29
static void player_func_618C(Object* self, Player_Data* objdata, s32 arg2, f32 arg3) {
    Player_Data3B4 sp34;

    objdata->fsa.unk29C = 0.14f;
    objdata->fsa.xAnalogInput = objdata->unk760;
    objdata->fsa.yAnalogInput = objdata->unk75C;
    objdata->fsa.unk310 = objdata->unk766;
    objdata->fsa.unk30C = objdata->unk764;
    if (objdata->fsa.unk304 & 0x100) {
        objdata->fsa.unk29C = -0.17f;
    }
    if (_bss_1A0 > 0) {
        _bss_1A0 -= arg2;
        if (_bss_1A0 <= 0) {
            _bss_1A0 = -1;
            if (gDLL_29_Gplay->vtbl->restart_is_set() != 0) {
                gDLL_29_Gplay->vtbl->restart_goto();
            } else {
                gDLL_29_Gplay->vtbl->start_loaded_game();
            }
            objSendMesgMany(0, OBJMSG_SEND_IGNORE_SENDER | OBJMSG_SEND_ALL, self, MSG_Clear_Target, self);
        }
    }
    self->objhitInfo->unk5F = 0;
    self->objhitInfo->unk60 = 0;
    self->objhitInfo->unk5D = 0;
    self->objhitInfo->unk5E = 0;
    objdata->fsa.unk4.mode = 1;
    shadowsClearCustomObjPos(self);
    objdata->airState = PLAYER_AIR_STATE_Grounded;
    objdata->flags &= ~0x2000;
    objdata->fsa.flags |= 0x01000000;
    if ((s8)player_func_7E6C(self, objdata, &objdata->fsa, &sp34, arg3, 0xC0) == 0xA) {
        gDLL_18_objfsa->vtbl->set_anim_state(self, &objdata->fsa, PLAYER_STATE_Ledge_Grab_Start);
    }
    gDLL_18_objfsa->vtbl->tick(self, &objdata->fsa, arg3, _bss_1AC, sStateFuncs, sAIStateFuncs);
    objdata->fsa.flags &= ~0x01000000;
    objdata->unk3BC(self, objdata, gUpdateRateF);
}

// offset: 0x63F0 | func: 30
static f32 player_func_63F0(Player_Data* objdata, f32 updateRate) {
    switch (objdata->unk8B7) {
    case 1:
        objdata->unk800 *= 0.85f;
        if (objdata->unk800 < objdata->unk804) {
            objdata->unk800 = objdata->unk804;
        }
        updateRate *= objdata->unk800;
        break;
    case 2:
        objdata->unk800 += 0.02f;
        if (objdata->unk800 >= 1.0f) {
            objdata->unk800 = 1.0f;
            objdata->unk8B7 = 0;
        }
        updateRate *= objdata->unk800;
        break;
    }
    return updateRate;
}

// offset: 0x64B4 | func: 31
static void player_func_64B4(Object* self, Player_Data* objdata, f32 updateRate) {
    Object* temp_s2;
    s32 temp_s3;
    s32 var_s4;
    s32 var_v0;
    f32 f20;
    ModelInstance *modelInstance;
    AnimState *animState;

    temp_s2 = self->linkedObject;
    var_v0 = 0;
    f20 = 0.01f;
    do {
        var_s4 = 0;
        switch (objdata->unk878) {
        case 2:
            if (var_v0 != 0) {
                objAnimSetLayered(self, self->curModAnimId, self->animProgress, 0);
                objAnimSetLayered(self, 0x8A, 0.0f, 0);
            }
            temp_s3 = objAnimAdvanceLayered(self, f20, updateRate, 0);
            if (self->animProgressLayered > 0.24f) {
                objdata->unk8A8 = 1;
            }
            if (self->animProgressLayered > 0.59f) {
                objdata->unk8A8 = 2;
            }
            if ((temp_s2 != NULL) && (self->animProgressLayered > 0.7f) && (temp_s2->controlNo == OBJCONTROL_Weapon)) {
                ((DLL_IWeapon*)temp_s2->dll)->vtbl->func7(temp_s2, 0.15f);
            }
            if (temp_s3 != 0) {
                objdata->unk878 = 3;
                var_s4 = 1;
            }
            break;
        case 13:
            if ((temp_s2 != NULL) && (temp_s2->controlNo == OBJCONTROL_Weapon)) {
                ((DLL_IWeapon*)temp_s2->dll)->vtbl->func7(temp_s2, 1.0f);
            }
            objdata->unk8A8 = 2;
            objdata->unk878 = 0;
            break;
        case 1:
            if (var_v0 != 0) {
                objAnimSetLayered(self, self->curModAnimId, self->animProgress, 0);
                objAnimSetLayered(self, 0x8A, 0.99f, 0);
            }
            temp_s3 = objAnimAdvanceLayered(self, -f20, updateRate, 0);
            if (self->animProgressLayered < 0.59f) {
                objdata->unk8A8 = 1;
            }
            if (self->animProgressLayered < 0.24f) {
                objdata->unk8A8 = 0;
            }
            if ((temp_s2 != NULL) && (self->animProgressLayered < 0.7f) && (temp_s2->controlNo == OBJCONTROL_Weapon)) {
                ((DLL_IWeapon*)temp_s2->dll)->vtbl->func8(temp_s2);
            }
            if (temp_s3 != 0) {
                objdata->currSpell = NO_GAMEBIT;
                objdata->unk878 = 3;
                var_s4 = 1;
            }
            break;
        case 14:
            if (temp_s2->controlNo == OBJCONTROL_Weapon) {
                ((DLL_IWeapon*)temp_s2->dll)->vtbl->func8(temp_s2);
            }
            objdata->currSpell = NO_GAMEBIT;
            objdata->unk8A8 = 0;
            objdata->unk878 = 0;
            break;
        case 3:
            if (var_v0 != 0) {
                objAnimSetLayered(self, self->curModAnimId, self->animProgress, 0);
            } else {
                objAnimAdvanceLayered(self, self->animProgress - self->animProgressLayered, 1.0f, 0);
            }
            modelInstance = self->modelInsts[self->modelInstIdx];
            animState = modelInstance->animState1;
            if (animState->unk58[0] == 0) {
                self->curModAnimIdLayered = -1;
                objdata->unk878 = 0;
            }
            break;
        default:
            if (self->linkedObject != NULL) {
                var_v0 = objdata->unk8A9;
                if (objdata->unk8A8 != 0) {
                    if (var_v0 == 0) {
                        objdata->unk878 = 1;
                        var_s4 = 1;
                        break;
                    }
                    if (var_v0 == 1) {
                        objdata->unk878 = 0xE;
                        var_s4 = 1;
                    }
                    break;
                }

                if (var_v0 == 2) {
                    objdata->unk878 = 2;
                    var_s4 = 1;
                    break;
                }
                if (var_v0 == 4) {
                    objdata->unk878 = 0xD;
                    var_s4 = 1;
                }
            }
            break;
        }
        var_v0 = var_s4;
    } while (var_s4 != 0);
}

// offset: 0x692C | func: 32
static void player_func_692C(Object* player, Player_Data* objdata, f32 updateRate) {
    /*0x530*/ static u8 _data_530 = 1;
    s32 var_s2;
    s32 var_v0;
    ModelInstance *modelInstance;
    AnimState *animState;
    Object *linkedObject = player->linkedObject;
    u8 new_var;
    u8 new_var2;

    if (linkedObject == NULL) {
        return;
    }

    var_v0 = 0;
    do {
        new_var = 1;
        var_s2 = 0;
        switch (objdata->unk878) {
        case 2:
            if (var_v0 != 0) {
                objAnimSetLayered(player, player->curModAnimId, player->animProgress, 0);
                objAnimSetLayered(player, 0x8A, 0.0f, 0);
            }
            if ((player->animProgressLayered > 0.2f) && !_data_530) {
                dll_amSfx->Play(player, objdata->unk3B8[4], MAX_VOLUME, NULL, NULL, 0, NULL);
                _data_530 = new_var;
            }
            if (player->animProgressLayered > 0.4f) {
                objdata->unk8A8 = 2;
            }
            if (objAnimAdvanceLayered(player, 0.015f, updateRate, 0) != 0) {
                objdata->unk878 = 3;
                var_s2 = new_var;
            }
            break;
        case 13:
            if (!_data_530) {
                dll_amSfx->Play(player, objdata->unk3B8[4], MAX_VOLUME, NULL, NULL, 0, NULL);
                _data_530 = new_var;
            }
            objdata->unk8A8 = 2;
            objdata->unk878 = 0;
            break;
        case 1:
            if (var_v0 != 0) {
                objAnimSetLayered(player, player->curModAnimId, player->animProgress, 0);
                objAnimSetLayered(player, 0x8A, 0.99f, 0);
            }
            if ((player->animProgressLayered < 0.8f) && !_data_530) {
                dll_amSfx->Play(player, objdata->unk3B8[3], MAX_VOLUME, NULL, NULL, 0, NULL);
                _data_530 = new_var;
            }
            if (player->animProgressLayered < 0.4f) {
                objdata->unk8A8 = 0;
            }
            if (objAnimAdvanceLayered(player, -0.015f, updateRate, 0) != 0) {
                objdata->currSpell = NO_GAMEBIT;
                objdata->unk878 = 3;
                var_s2 = new_var;
            }
            break;
        case 14:
            if (!_data_530) {
                dll_amSfx->Play(player, objdata->unk3B8[3], MAX_VOLUME, NULL, NULL, 0, NULL);
                _data_530 = new_var;
            }
            objdata->currSpell = NO_GAMEBIT;
            objdata->unk8A8 = 0;
            objdata->unk878 = 0;
            break;
        case 3:
            if (var_v0 != 0) {
                objAnimSetLayered(player, player->curModAnimId, player->animProgress, 0);
            } else {
                objAnimAdvanceLayered(player, player->animProgress - player->animProgressLayered, 1.0f, 0);
            }
            modelInstance = player->modelInsts[player->modelInstIdx];
            animState = modelInstance->animState1;
            if (animState->unk58[0] == 0) {
                player->curModAnimIdLayered = -1;
                objdata->unk878 = 0;
            }
            break;
        default:
            if (player->linkedObject != NULL) {
                new_var2 = 0;
                if (objdata->unk8A8 != 0) {
                    if (objdata->unk8A9 == 0) {
                        objdata->unk878 = new_var;
                        var_s2 = new_var;
                        _data_530 = new_var2;
                        break;
                    }
                    if (objdata->unk8A9 == 1) {
                        objdata->unk878 = 0xE;
                        var_s2 = new_var;
                        _data_530 = new_var2;
                    }
                    break;
                }
                if (objdata->unk8A9 == 2) {
                    objdata->unk878 = 2;
                    var_s2 = new_var;
                    _data_530 = new_var2;
                    break;
                }
                if (objdata->unk8A9 == 4) {
                    objdata->unk878 = 0xD;
                    var_s2 = new_var;
                    _data_530 = new_var2;
                }
            }
            break;
        }
        var_v0 = var_s2;
    } while (var_s2 != 0);
}

// offset: 0x6DD8 | func: 33
static void player_func_6DD8(Object* self, Player_Data* objdata, s32 spellBit) {
    Object* lockobj;
    ObjDefLockData* lockdata;
    s16 temp;

    if (objdata->stats->magic == 0) {
        return;
    }

    switch (spellBit) {
        case BIT_Spell_Grenade:
            sProjectileActiveSpell = BIT_Spell_Grenade;
            sProjectileFireFunc = player_projectileFireGrenade;
            break;
        case BIT_Spell_Projectile:
            sProjectileActiveSpell = BIT_Spell_Projectile;
            sProjectileFireFunc = player_projectileFireProjball;
            break;
        case BIT_Spell_Illusion:
            if (objdata->currSpell == BIT_Spell_Illusion) {
                objdata->unk8BF = -1;
                spellBit = -1;
                player_func_1DE64(_data_38);
            } else {
                objdata->unk8BF = 1;
                player_func_1DE50(self, _data_38, 1);
                objSetModel(self, 2);
                _data_0 = 0;
                gDLL_18_objfsa->vtbl->set_anim_state(self, &objdata->fsa, PLAYER_STATE_Standing);
            }
            dll_amSfx->Play(self, SOUND_5B4, MAX_VOLUME, NULL, NULL, 0, NULL);
            break;
        case BIT_Spell_Forcefield:
            if (objdata->currSpell == BIT_Spell_Forcefield) {
                spellBit = -1;
                break;
            }
            _data_0 = 0;
            break;
        case BIT_Spell_Ice_Blast:
            sProjectileActiveSpell = BIT_Spell_Ice_Blast;
            sProjectileFireFunc = player_projectileFireIcebeam;
            break;
        case BIT_Spell_Mind_Read:
            spellBit = -1;
            lockobj = gDLL_2_Camera->vtbl->get_highlighted_object();
            if (lockobj == NULL) {
                break;
            }
            lockdata = lockobj->def->lockdata;
            if ((lockdata->flags & 0xF) == 3) {
                self->unkDC = 4;
                gDLL_3_Animation->vtbl->start_obj_sequence(3, self, -1);
                if (lockobj->unk74 != NULL) {
                    temp = mathAtan2f(lockobj->unk74->drawPoint.x - self->srt.transl.x, lockobj->unk74->drawPoint.z - self->srt.transl.z) + 0x8000;
                    gDLL_3_Animation->vtbl->func28(self->seqSlot, temp);
                }
                self->unkC4 = lockobj;
            }
        case BIT_Spell_Portal:
            spellBit = -1;
            lockobj = (Object *)gDLL_2_Camera->vtbl->get_highlighted_object();
            if ((lockobj != NULL) && (lockobj->id == OBJ_PortalSpellDoor || lockobj->id == OBJ_DR_SupPortal)) {
                gDLL_3_Animation->vtbl->start_obj_sequence(5, self, -1);
                spellBit = BIT_Spell_Portal;
                temp = mathAtan2f(lockobj->unk74->drawPoint.x - self->srt.transl.x, lockobj->unk74->drawPoint.z - self->srt.transl.z) + 0x8000;
                gDLL_3_Animation->vtbl->func28(self->seqSlot, temp);
            }
            break;
    }
    objdata->currSpell = spellBit;
}

// offset: 0x7180 | func: 34
void player_func_7180(Object* player, Player_Data* objData, f32 updateRate) {
    TextureAnimator* eyelidR;
    TextureAnimator* eyelidL;

    objExpr_func_800328F0(player, &objData->unk354, objData->fsa.unk278);
    if (objData->stats->health > 0) {
        objExprEyeIdle(player, &objData->unk354);
    } else {
        //Close eyelids when dead
        eyelidR = objExprGetTexAnimator(player, HEAD_ANIMATION_TAG_Eyelid_R, 0);
        eyelidL = objExprGetTexAnimator(player, HEAD_ANIMATION_TAG_Eyelid_L, 0);
        if (eyelidR != NULL) {
            eyelidR->frame = 0x200;
        }
        if (eyelidL != NULL) {
            eyelidL->frame = 0x200;
        }
    }
}

// offset: 0x7260 | func: 35
static void player_func_7260(Object* player, Player_Data* objdata) {
    objdata->unk874 = player->srt.yaw;
    gDLL_27->vtbl->reset(player, &objdata->fsa.unk4);
    player->objhitInfo->unk10.x = player->srt.transl.x;
    player->objhitInfo->unk10.y = player->srt.transl.y;
    player->objhitInfo->unk10.z = player->srt.transl.z;
    player->objhitInfo->unk20.x = player->globalPosition.x;
    player->objhitInfo->unk20.y = player->globalPosition.y;
    player->objhitInfo->unk20.z = player->globalPosition.z;
}

// offset: 0x7300 | func: 36
static s32 player_func_7300(Object* player, Player_Data* arg1, TrackLineIntersectResult* arg2, Player_Data490* arg3, Vec3f* arg4, f32 distanceToLine) {
    Player_Data *data = player->data;
    f32 f12;
    f32 f0;
    f32 spC[4];

    arg3->unk1C.x = arg2->unk1C.x;
    arg3->unk1C.y = arg2->unk1C.y;
    arg3->unk1C.z = arg2->unk1C.z;
    arg3->unk1C.w = arg2->unk1C.w;
    spC[0] = -arg3->unk1C.z;
    spC[1] = 0.0f;
    spC[2] = arg3->unk1C.x;
    spC[3] = -((spC[0] * arg2->unk4) + (spC[2] * (0, arg2)->unk14));
    f0 = (arg4->z * spC[2]) + ((spC[0] * arg4->x) + (spC[1] * arg4->y)) + spC[3];
    if (f0 < (*_data_70 + 0.5f)) {
        return 0;
    }
    spC[0] = -spC[0];
    spC[1] = 0.0f;
    spC[2] = -spC[2];
    spC[3] = -((spC[0] * arg2->unk8) + (spC[2] * (0, arg2)->unk18));
    f12 = ((arg4->z * spC[2]) + ((spC[0] * arg4->x) + (spC[1] * arg4->y)) + spC[3]);
    if (f12 < (*_data_70 + 0.5f)) {
        return 0;
    }
    arg3->unk2C.x = arg4->x;
    arg3->unk2C.y = arg4->y;
    arg3->unk2C.z = arg4->z;
    arg3->unk38.x = arg1->unk7EC.x;
    arg3->unk38.y = 0.0f;
    arg3->unk38.z = arg1->unk7EC.z;
    arg3->unk4 = ((arg2->unk38.z - arg2->unk38.y) * arg2->unk48) + arg2->unk38.y;
    arg3->unk8 = player->prevLocalPosition.y;
    arg3->unk0 = arg3->unk4 - arg3->unk8;
    arg3->unk46 =  arg2->unk50;
    if (arg2->unk50 == 6) {
        if (data->fsa.unk4.unk25C & 0x10) {
            if (distanceToLine < 9.0f) {
                if (arg3->unk0 <= 64.0f && arg3->unk0 > 32.0f) {
                    return 2;
                }

                if (arg3->unk0 <= 32.0f && _bss_1B0[6] <= arg3->unk0) {
                    return 3;
                }
            }
        } else {
            return 6;
        }
    } else {
        if (_bss_1B0[11] < arg3->unk0) {
            arg3->unk0 = _bss_1B0[11];
        }
        return 3;
    }
    
    return 0;
}

// offset: 0x75B0 | func: 37
static s32 player_func_75B0(Object* player, TrackLineIntersectResult* arg1, Player_Data490* arg2, Vec3f* arg3, f32 arg4, f32 arg5) {
    Player_Data *objdata = player->data;
    f32 sp4[4];
    f32 temp_fv1;
    f32 temp;
    f32 f0;

    arg2->unk1C.x = arg1->unk1C.x;
    arg2->unk1C.y = arg1->unk1C.y;
    arg2->unk1C.z = arg1->unk1C.z;

    arg2->unk1C.x = -arg2->unk1C.x;
    arg2->unk1C.y = -arg2->unk1C.y;
    arg2->unk1C.z = -arg2->unk1C.z;
    arg2->unk1C.w = -arg1->unk1C.w;

    arg2->unk2C.x = arg3->x;
    arg2->unk2C.y = arg3->y;
    arg2->unk2C.z = arg3->z;

    arg2->unk4 = ((arg1->unk10 - arg1->unkC) * arg1->unk48) + arg1->unkC;
    arg2->unk8 = arg1->unkC;
    arg2->unk0 = arg2->unk4 - arg2->unk8;

    arg2->unk46 = arg1->unk50;

    sp4[0] = -arg2->unk1C.z;
    sp4[1] = 0.0f;
    sp4[2] = arg2->unk1C.x;
    sp4[3] = -((sp4[0] * arg1->unk4) + (sp4[2] * (0, arg1)->unk14));
    temp_fv1 = ((arg3->z * sp4[2]) + ((sp4[0] * arg3->x) + (sp4[1] * arg3->y))) + sp4[3];
    // @fake
    temp = temp_fv1;
    sp4[0] = -sp4[0];
    sp4[1] = 0.0f;
    sp4[2] = -sp4[2];
    sp4[3] = -((sp4[0] * arg1->unk8) + (sp4[2] * (0, arg1)->unk18));
    f0 = ((arg3->z * sp4[2]) + ((sp4[0] * arg3->x) + (sp4[1] * arg3->y))) + sp4[3];
    if (temp_fv1 < f0) {
        arg2->unk47 = 0;
    } else {
        arg2->unk47 = 1;
    }
    if (arg4 <= (objdata->fsa.unk278 * arg5) || arg4 <= 3.5f) {
        if (arg1->unk50 == 2 || arg1->unk50 == 0x11) {
            return 4;
        }
        if (objdata->fsa.unk278 >= 0.94f) {
            return 5;
        }
        if (arg1->unk50 != 4) {
            return 4;
        }
        return 5;
    }
    return 0;
}

// offset: 0x77DC | func: 38
static s32 player_func_77DC(Object *player, TrackLineIntersectResult* arg1, UnkArg2* arg2, Vec3f* arg3) {
    arg2->unk0.x = arg1->unk1C.x;
    arg2->unk0.y = arg1->unk1C.y;
    arg2->unk0.z = arg1->unk1C.z;
    arg2->unk0.w = arg1->unk38.x;
    arg2->unk2D = 0;
    if (player != 0) {
        camInverseTransformPointByObject(arg3->x, arg3->y, arg3->z, &arg2->unk10.x, &arg2->unk10.y, &arg2->unk10.z, arg1->unk0);
        arg2->unk28 = arg1->unk0;
    } else {
        arg2->unk10.x = arg3->x;
        arg2->unk10.y = arg3->y;
        arg2->unk10.z = arg3->z;
        arg2->unk28 = 0;
    }
    return 1;
}

// offset: 0x78A8 | func: 39
static s32 player_func_78A8(Object* player, Player_Data* arg1, TrackLineIntersectResult* arg2, UnkArg3* arg3, s32 arg4) {
    arg3->unk3 = 0;
    arg3->unk48.x = ((arg2->unk8 - arg2->unk4) * 0.5f) + arg2->unk4;
    arg3->unk48.y = arg2->unkC;
    arg3->unk48.z = ((arg2->unk18 - arg2->unk14) * 0.5f) + arg2->unk14;
    if (arg4 != 0) {
        arg3->unk28.x = -arg2->unk1C.x;
        arg3->unk28.y = -arg2->unk1C.y;
        arg3->unk28.z = -arg2->unk1C.z;
        arg3->unk28.w = -arg2->unk1C.w;
    } else {
        arg3->unk28.x = arg2->unk1C.x;
        arg3->unk28.y = arg2->unk1C.y;
        arg3->unk28.z = arg2->unk1C.z;
        arg3->unk28.w = arg2->unk1C.w;
    }
    arg3->unk38.x = -arg2->unk1C.z;
    arg3->unk38.y = 0.0f;
    arg3->unk38.z = arg2->unk1C.x;
    arg3->unk38.w = -((arg3->unk38.z * arg3->unk48.z) + (arg3->unk48.x * arg3->unk38.x));

    arg3->unk54.x = arg1->unk7EC.x;
    arg3->unk54.y = 0.0f;
    arg3->unk54.z = arg1->unk7EC.z;

    arg3->unk18 = (arg3->unk38.z * arg3->unk54.z) + (arg3->unk54.x * arg3->unk38.x) + arg3->unk38.w;
    if ((arg3->unk18 > -9.0f) && (arg3->unk18 < 9.0f)) {
        arg3->unk8 = arg2->unkC;
        arg3->unk4 = arg2->unk38.y;
        arg3->unk1 = ((arg3->unk4 - arg3->unk8) + 2.2f) / 8.8f;
        arg3->unkC = (arg3->unk4 - arg3->unk8) / arg3->unk1;
        if ((arg3->unk4 - 10.0f) < player->srt.transl.y) {
            arg3->unk0 = arg3->unk1 - 3;
        } else {
            arg3->unk0 = 1;
        }
        return 1;
    }
    return 0;
}

// offset: 0x7AAC | func: 40
static s32 player_func_7AAC(Object* player, Player_Data* arg1, TrackLineIntersectResult* arg2, Vec3f* arg3, Player_Data430* arg4, s32 arg5) {
    arg4->unk44.x = arg3->x;
    arg4->unk44.y = arg2->unkC;
    arg4->unk44.z = arg3->z;

    arg4->unk50.x = arg1->unk7EC.x;
    arg4->unk50.y = 0.0f;
    arg4->unk50.z = arg1->unk7EC.z;

    if (arg5 != 0) {
        arg4->unk1 = 1;
    } else {
        arg4->unk1 = 0;
    }

    arg4->unk24.x = arg2->unk1C.x;
    arg4->unk24.y = arg2->unk1C.y;
    arg4->unk24.z = arg2->unk1C.z;
    arg4->unk24.w = arg2->unk1C.w;

    arg4->unk34.x = -arg2->unk1C.z;
    arg4->unk34.y = 0.0f;
    arg4->unk34.z = arg2->unk1C.x;
    arg4->unk34.w = -((arg4->unk34.z * arg4->unk44.z) + (arg4->unk44.x * arg4->unk34.x));

    arg4->unk8 = arg2->unkC;
    arg4->unk4 = arg2->unk38.y;
    arg4->unk2 = (arg2->unk52 & 0x70) >> 4;
    return 1;
}

// offset: 0x7B98 | func: 41
static void player_func_7B98(Object* player, TrackLineIntersectResult* arg1, Vec4f* arg2) {
    arg2->x = arg1->unk1C.x;
    arg2->y = arg1->unk1C.y;
    arg2->z = arg1->unk1C.z;
    arg2->w = arg1->unk1C.w;
}

// offset: 0x7BC4 | func: 42
static s32 player_func_7BC4(Object* player, Player_Data* arg1, UNUSED Player_Data3B4* arg2, UnkArg4* arg3) {
    Object* temp_a0;
    s32 var_v1;
    s32 temp;

    temp_a0 = arg3->unk38;
    ((DLL_Unknown*)temp_a0->dll)->vtbl->func[7].withTwoArgs((s32)temp_a0, (s32)arg3->unkC.f);
    temp_a0 = arg3->unk38;
    ((DLL_Unknown*)temp_a0->dll)->vtbl->func[8].withFiveArgsCustom(temp_a0, arg3->unk48, &arg3->unk1C.x, &arg3->unk1C.y, &arg3->unk1C.z);
    temp_a0 = arg3->unk38;
    arg3->unk54 = ((DLL_Unknown*)temp_a0->dll)->vtbl->func[12].withOneArgS32((s32)temp_a0);
    arg3->unk46 = 0;
    arg3->unk4C = arg3->unk48;
    arg3->unk0.y = arg3->unk1C.y;
    arg3->unk0.z = player->srt.transl.y;
    arg3->unk0.x = arg3->unk1C.y - arg3->unk0.z;
    var_v1 = player->srt.yaw - (arg3->unk54 & 0xFFFF);
    CIRCLE_WRAP(var_v1)
    arg3->unk45 = !(var_v1 >= 0x3FFD) && !(var_v1 < -0x3FFC);
    return 1;
}

// offset: 0x7CF8 | func: 43
static void player_func_7CF8(ObjFSA_Data* fsa, Vec3f* arg1) {
    s32 sp20;

    sp20 = mathAtan2f(fsa->xAnalogInput, -fsa->yAnalogInput) - fsa->unk324;
    arg1->x = -mathSinfInterp(sp20);
    arg1->y = 0.0f;
    arg1->z = -mathCosfInterp(sp20);
}

// offset: 0x7DA0 | func: 44
static void player_func_7DA0(Object* player, ObjFSA_Data* fsa, Vec3f* arg2) {
    f32 f0;

    f0 = sqrtf(SQ(player->velocity.x) + SQ(player->velocity.z));
    arg2->y = 0.0f;
    if (f0 > 0.01f) {
        arg2->x = player->velocity.x;
        arg2->z = player->velocity.z;
        arg2->x /= f0;
        arg2->z /= f0;
        return;
    }
    arg2->x = -fsa->unk274->x;
    arg2->z = -fsa->unk274->z;
}

// offset: 0x7E6C | func: 45
static s32 player_func_7E6C(Object* player, Player_Data* objData, ObjFSA_Data* fsa, Player_Data3B4* arg3, f32 updateRate, s32 mask) {
    Vec3f sp164;
    Vec3f sp158;
    Vec3f sp14C;
    Vec3f sp140;
    Vec3f sp134;
    Vec3f sp128;
    s32 var_s0_2;
    TrackLineIntersectResult trackLineIntersect;
    f32 distanceToLine;
    f32 dotProduct;
    u8 var_v1;
    u8 spB8[15] = {
        0x0b, 0x04, 0x06, 0x0a, 0x0a, 0x03, 0x03, 0x0c,
        0x05, 0x02, 0x0e, 0x0f, 0x10, 0x11, 0x12
    };
    u16 sp98[15] = {
        0x0001, 0x0002, 0x0004, 0x0008, 0x0008, 0x0010, 0x0010, 0x0020,
        0x0040, 0x0080, 0x0100, 0x0200, 0x0400, 0x0080, 0x0001
    };
    u8 pad_sp97;
    u8 count;
    u8 sp95;
    s32 pad;
    Vec3f* var_s0;
    Object* obj;
    Object** objects;
    s32 objCount;
    u8 someFlag;
    s8 sp7E;
    s8 sp7D;
    s8 sp7C;
    s32 i;
    f32 sp74;
    f32 sp70;
    f32 objDistance;

    player_func_7CF8(fsa, &sp164);
    player_func_7DA0(player, fsa, &sp158);
    sp134.x = sp164.x * 50.0f;
    sp134.y = sp164.y * 50.0f;
    sp134.z = sp164.z * 50.0f;
    sp128.x = sp158.x * 50.0f;
    sp128.y = sp158.y * 50.0f;
    sp128.z = sp158.z * 50.0f;
    objData->flags &= ~0x100;

    count = ARRAYCOUNT(sp98);
    for (i = 0; i < count; i++) {
        someFlag = FALSE;
        sp95 = FALSE;
        sp7E = TRUE;
        sp7D = FALSE;
        if (sp98[i] & mask) {
            switch (i) {
            case 1:
            case 8:
            case 9:
            case 13:
                sp7E = FALSE;
                sp7D = TRUE;
                /* fallthrough */
            case 0:
            case 7:
            case 14:
                someFlag = TRUE;
                if (!(fsa->unk4.unk25C & 0x10)) {
                    continue;
                }
                break;
            case 3:
            case 5:
                someFlag = TRUE;
                sp95 = TRUE;
                if (!(fsa->unk4.unk25C & 0x10)) {
                    continue;
                }
                break;
            case 2:
                if (!(fsa->unk4.unk25C & 0x10)) {
                    someFlag = TRUE;
                }
                break;
            case 4:
            case 6:
                break;
            default:
                break;
            }

            if (sp95 == 0) {
                if (someFlag == 0) {
                    var_s0 = &sp164;
                    sp140.x = (0, sp134).x + player->srt.transl.x;
                    sp140.y = (0, sp134).y + player->srt.transl.y;
                    sp140.z = (0, sp134).z + player->srt.transl.z;
                } else {
                    var_s0 = &sp158;
                    sp140.x = (0, sp128).x + player->srt.transl.x;
                    sp140.y = (0, sp128).y + player->srt.transl.y;
                    sp140.z = (0, sp128).z + player->srt.transl.z;
                }
                sp14C.x = player->srt.transl.x;
                sp14C.y = player->srt.transl.y;
                sp14C.z = player->srt.transl.z;
            } else {
                if (someFlag == 0) {
                    var_s0 = &sp164;
                    sp14C.x = (0, sp134).x + player->srt.transl.x;
                    sp14C.y = (0, sp134).y + player->srt.transl.y;
                    sp14C.z = (0, sp134).z + player->srt.transl.z;
                } else {
                    var_s0 = &sp158;
                    sp14C.x = (0, sp128).x + player->srt.transl.x;
                    sp14C.y = (0, sp128).y + player->srt.transl.y;
                    sp14C.z = (0, sp128).z + player->srt.transl.z;
                }
                sp140.x = player->srt.transl.x;
                sp140.y = player->srt.transl.y;
                sp140.z = player->srt.transl.z;
            }

            var_v1 = trackGetLineIntersect(&sp14C, &sp140, 0.0f, 3, &trackLineIntersect, player, fsa->unk4.unk259, spB8[i], 0xFF, 0xA);
            if (sp7D != 0 && var_v1 != 0) {
                objData->unk7FC = trackLineIntersect.unk44;
            }

            if (sp7E != 0 && var_v1 != 0) {
                dotProduct = (var_s0->z * trackLineIntersect.unk1C.z) + ((trackLineIntersect.unk1C.x * var_s0->x) + (trackLineIntersect.unk1C.y * var_s0->y));
                switch (i) {
                case 3:
                case 5:
                    if (player->srt.transl.y < (trackLineIntersect.unkC + 5.0f)) {
                        var_v1 = FALSE;
                    }
                    break;
                case 4:
                case 6:
                case 11:
                    if ((fsa->unk4.unk25C & 0x10) && ((fsa->analogInputPower < 0.1f) || (dotProduct > -0.8f) || ((trackLineIntersect.unk38.y - 10.0f) < player->srt.transl.y))) {
                        var_v1 = FALSE;
                    }
                    break;
                case 2:
                    if ((fsa->unk4.unk25C & 0x10) && ((fsa->analogInputPower < 0.1f) || (dotProduct > -0.8f) || ((trackLineIntersect.unk38.y - 10.0f) < player->srt.transl.y))) {
                        var_v1 = FALSE;
                    }
                    break;
                case 0:
                case 14:
                    if (dotProduct > -0.8f) {
                        var_v1 = FALSE;
                    }
                    break;
                default:
                    if (dotProduct > -0.8f) {
                        var_v1 = FALSE;
                    }
                    break;
                }
            }

            if (sp7E != 0 && var_v1 != 0) {
                if (!sp95) {
                    sp14C.x = player->srt.transl.x;
                    sp14C.y = player->srt.transl.y;

                    sp140.x = player->srt.transl.x - (trackLineIntersect.unk1C.x * 50.0f);
                    sp140.y = player->srt.transl.y;
                    sp140.z = player->srt.transl.z - (trackLineIntersect.unk1C.z * 50.0f);
                } else {
                    sp14C.x = player->srt.transl.x + (trackLineIntersect.unk1C.x * 50.0f);
                    sp14C.y = player->srt.transl.y;
                    sp14C.z = player->srt.transl.z + (trackLineIntersect.unk1C.z * 50.0f);

                    sp140.x = player->srt.transl.x;
                    sp140.y = player->srt.transl.y;
                    sp140.z = player->srt.transl.z;
                }
                var_v1 = trackGetLineIntersect(&sp14C, &sp140, 0.0f, 3, &trackLineIntersect, player, fsa->unk4.unk259, spB8[i], 0xFF, 0xA);
            }

            if (var_v1 != 0) {
                distanceToLine = trackLineIntersect.unk44;
                if (sp95) {
                    distanceToLine = 50.0f - trackLineIntersect.unk44;
                }
                
                switch (i) {
                case 0:
                    obj = trackLineIntersect.unk0;
                    if (obj == NULL) {
                        break;
                    }

                    if ((((DLL_Unknown*)obj->dll)->vtbl->func[10].withOneArgS32((s32)obj) != 0) && (fsa->analogInputPower >= 0.1f) && (distanceToLine < 10.5f)) {
                        switch (player_func_7300(player, objData, &trackLineIntersect, &objData->unk490, &sp140, distanceToLine)) {
                        case 2:
                            return 4;
                        case 3:
                            return 5;
                        }
                        // @fake
                        do { break; } while (0);
                    }

                    if (distanceToLine < 15.0f) {
                        objData->flags |= 0x100;
                        if ((fsa->unk310 & A_BUTTON) && (player_func_77DC(player, &trackLineIntersect, &objData->unk680, &sp140) != 0)) {
                            return 8;
                        }
                    }
                    break;
                case 14:
                    if ((distanceToLine < 18.0f) && (fsa->unk310 & A_BUTTON)) {
                        player_func_77DC(player, &trackLineIntersect, &objData->unk680, &sp140);
                        return 18;
                    }
                    break;
                case 3:
                case 4:
                    if ((distanceToLine < 14.0f) && (player_func_78A8(player, objData, &trackLineIntersect, &objData->unk3CC, i == 3))) {
                        return 0;
                    }
                    break;
                case 5:
                case 6:
                    if ((distanceToLine < 14.0f) && (player_func_7AAC(player, objData, &trackLineIntersect, &sp140, &objData->unk430, i == 5))) {
                        return 12;
                    }
                    break;
                case 1:
                case 8:
                case 9:
                case 13:
                    if (distanceToLine < 15.0f) {
                        switch (player_func_75B0(player, &trackLineIntersect, &objData->unk490, &sp140, distanceToLine, updateRate)) {
                        case 4:
                            return 10;
                        case 5:
                            return 9;
                        }
                    }
                    break;
                case 2:
                case 12:
                    if (distanceToLine < 20.0f) {
                        switch (player_func_7300(player, objData, &trackLineIntersect, &objData->unk490, &sp140, distanceToLine)) {
                        case 2:
                            return 4;
                        case 3:
                            return 5;
                        case 6:
                            return 17; //Grab from jump
                        }
                    }
                    break;
                case 10:
                    if (distanceToLine < 14.0f) {
                        objDistance = 50.0f;
                        obj = objGetNearestTypeTo(OBJTYPE_WallAnimator, player, &objDistance);
                        var_s0_2 = TRUE;
                        if ((obj != NULL) && (((DLL_Unknown*)obj->dll)->vtbl->func[8].withOneArgS32((s32)obj) == 0)) {
                            var_s0_2 = FALSE;
                        }
                        if (var_s0_2) {
                            player_func_7B98(player, &trackLineIntersect, &objData->unk4D8);
                            return 14;
                        }
                        break;
                    }
                    break;
                case 11:
                    if (distanceToLine < 14.0f) {
                        return 15;
                    }
                    break;
                }
            }
        }
    }

    if (fsa->unk310 & A_BUTTON) {
        if (mask & 0x800) {
            objects = objGetAllOfType(OBJTYPE_Vehicle, &objCount);
            for (i = 0; i < objCount; i++) {
                obj = objects[i];
                if (dll_vehicle(obj)->CanMount(obj, player)) {
                    objData->vehicle = obj;
                    return 13;
                }
            }
        }

        if ((mask & 0x1000) && mainGetBits(BIT_880)) {
            objects = objGetAllOfType(OBJTYPE_RopeNode, &objCount);
            objData->unk6B0.unk34 = NULL;
            objData->unk6B0.unk3C = 200.0f;
            for (i = 0; i < objCount; i++) {
                obj = objects[i];
                if (((DLL_Unknown*)obj->dll)->vtbl->func[14].withOneArgS32((s32)obj) != 0) {
                    obj = objects[i];
                    if ((((DLL_Unknown*)obj->dll)->vtbl->func[11].withSevenArgsCustom(obj, player->srt.transl.x, player->srt.transl.y, player->srt.transl.z, &sp74, &sp70, &sp7C) != 0) && (sp74 < objData->unk6B0.unk3C)) {
                        objData->unk6B0.unk34 = objects[i];
                        objData->unk6B0.unk3C = sp74;
                        objData->unk6B0.unk40 = sp70;
                    }
                }
            }

            if (objData->unk6B0.unk34 != NULL) {
                objData->unk6B0.unk38 = objData->unk6B0.unk34;
                objData->unk6B0.unk48 = objData->unk6B0.unk40;
                return 7;
            }
        }
    }
    return -1;
}

// TODO: _data_564 and _data_5A0 should be one array?
/*0x564*/ static s16 _data_564[] = { 
    0x0e, 0x51, 0x0f, 0x10, 0x46, 0x46, 0x47, 0x14, 0x15, 0x21, 0x0d, 0x22,
    0x004f, 0x0050, 0x0052, 0x00eb, 0x0053, 0x00ec, 0x0055, 0x00e7, 0x0056,
    0x00e8, 0x0058, 0x00e9,0x0059, 0x00ea, 0x0414, 0x0414, 0x0415, 0x0415
};
/*0x5A0*/ static s16 _data_5A0[] = { 0x2d, 0x2e, 0x38, 0x39, 0x2f, 0x30, 0x31, 0x32 };
/*0x5B0*/ static s16 _data_5B0[] = { 0x25, 0x29, 0x33, 0x34 };
/*0x5B8*/ static s16 _data_5B8[] = { 0x3a, 0x3e };
/*0x5BC*/ static s16 _data_5BC[] = {
    0x6e, 0xb6, 0xba, 0xb8, 0x6f, 0xb7, 0xb9, 0xb5,
    0xbb, 0x68, 0x6c, 0x6a, 0xbc, 0x6b, 0x6d, 0x69
};
/*0x5DC*/ static s16 _data_5DC[] = { 0x0066, 0x0071 };
/*0x5E0*/ static s16 _data_5E0[] = { 0x0072, 0x0403 };
/*0x5E4*/ static s16 _data_5E4[] = { 0x0404, 0x0070 };
/*0x5E8*/ static s16 _data_5E8[] = {
    0x00bd, 0x0000, 0x0077, 0x00e4, 0x0075, 0x00e3, 0x00d1, 0x00e6, 0x00cc, 0x00e5, 0x0077, 0x0075, 0x0078, 0x007e, 0x0076, 0x007d,
    0x007b, 0x007c, 0x0079, 0x007a, 0x007f, 0x0080, 0x0084, 0x0085, 0x0081, 0x0082, 0x0086, 0x0087, 0x0083, 0x007f, 0x0080, 0x00e4,
    0x00e3, 0x0000, 0x00d1, 0x00cc, 0x00d2, 0x00d3, 0x00cd, 0x00ce, 0x00d8, 0x00d9, 0x00d6, 0x00d7, 0x00da, 0x00db, 0x00df, 0x00e0,
    0x00dc, 0x00dd, 0x00e1, 0x00e2, 0x00de, 0x00da, 0x00db, 0x00e6, 0x00e5, 0x00d4, 0x00d4, 0x0000, 0x3f80, 0x0000, 0x3f80, 0x0000,
    0x3f80, 0x0000, 0x3f80, 0x0000, 0x3f80, 0x0000, 0x3f80, 0x0000, 0x3f80, 0x0000, 0x3f80, 0x0000, 0x3f80, 0x0000, 0x3f80, 0x0000,
    0x3f80, 0x0000, 0x4040, 0x0000, 0x3f80, 0x0000, 0x4040, 0x0000, 0xbf80, 0x0000
};
/*0x69C*/ static s16 _data_69C[] = { 0x0e, 0x10, 0x5c, 0x47, 0x14, 0x15, 0x21, 0x5c, 0x5d, 0x00 };
/*0x6B0*/ static s16 _data_6B0[] = { 0x5a, 0x5b, 0x5a, 0x5b, 0x5c, 0x5d, 0x14, 0x14 };
/*0x6C0*/ static s16 _data_6C0[] = { 0x5a, 0x5b, 0x14, 0x14 };
/*0x6C8*/ static s16 _data_6C8[] = { 0x5a, 0x5b, 0x1c, 0x1d };
/*0x6D0*/ static s16 _data_6D0[] = { 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c };
/*0x6E0*/ static s16 _data_6E0[] = { 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f, 0x40, 0x41 };
/*0x6F0*/ static s16 _data_6F0[] = { 0x66, 0x67 };
/*0x6F4*/ static s16 _data_6F4[] = { 0xed, 0xee };
/*0x6F8*/ static f32 _data_6F8 = 0.005f;
/*0x6FC*/ static f32 _data_6FC[] = { 0.05f, 0.03f, 0.54f, 0.52f, 0.94f, 0.92f, 1.32, 1.3f, 1.65f, 0.005f };
/*0x724*/ static f32 _data_724[] = { 0.05f };
/*0x728*/ static f32 _data_728[] = { 0.03f, 0.54f, 0.52f, 0.94f, 0.92f, 1.32, 1.3f, 1.65f };
/*0x748*/ static f32 _data_748[] = { 0.005f, 0.05f, 0.03f, 0.55f, 0.53f, 1.65f };
/*0x760*/ static f32 _data_760[] = { 0.005f, 0.05f, 0.03f, 0.55f, 0.53f, 1.65f };

// offset: 0x8AE0 | func: 46
static s32 player_func_8AE0(Object* player, s32 arg1, s32 arg2, Vec3f* arg3, Vec4f* arg4, f32 arg5, f32 arg6, u8 arg7, u8 arg8) {
    ModelInstance* sp64;
    f32 sp58[3];
    f32 sp54;
    f32 var_fv0;
    f32 var_fv1;
    s16 pad;
    u8 sp49;
    s32 temp;
    s16 pad2;
    s16 sp40;

    sp64 = player->modelInsts[player->modelInstIdx];
    sp49 = 0;
    if (arg8 & 2) {
        sp49 = 2;
    }
    if (arg8 & 0x40) {
        sp49 |= 4;
    }
    if (arg8 & 0x10) {
        sp49 |= 8;
    }
    if (arg8 & 0x20) {
        sp49 |= 1;
    }
    if (arg8 & 4) {
        objAnimSet(player, arg1, 0.0f, sp49);
        objAnimAdvance(player, arg6, 0.0f, NULL);
        mod_func_8001A3FC(sp64, 0U, 0, arg5, player->srt.scale, (Vec3f*)sp58, &sp40);
    } else {
        objAnimSetLayered(player, arg1, 0.0f, sp49);
        objAnimAdvanceLayered(player, arg6, 0.0f, 0);
        mod_func_8001A3FC(sp64, 1U, 0, arg5, player->srt.scale, (Vec3f*)sp58, &sp40);
    }
    sp54 = sp58[arg7];
    if (sp54 < 0.0f) {
        sp54 = -sp54;
    }
    if (arg8 & 4) {
        objAnimSetBlend(player, arg2, 0);
        mod_func_8001A3FC(sp64, 0U, 2, arg5, player->srt.scale, (Vec3f*)sp58, &sp40);
    } else {
        objAnimSetBlendLayered(player, arg2, 0);
        mod_func_8001A3FC(sp64, 1U, 2, arg5, player->srt.scale, (Vec3f*)sp58, &sp40);
    }
    var_fv0 = sp58[arg7];
    if (var_fv0 < 0.0f) {
        var_fv0 = -var_fv0;
    }
    var_fv1 = (arg3->x * arg4->x) + (arg3->z * arg4->z) + arg4->w;
    if (var_fv1 < 0.0f) {
        var_fv1 = -var_fv1;
    }
    sp54 = (var_fv1 - sp54) / (var_fv0 - sp54);
    if (arg8 & 1) {
        if (sp54 < 0.0f) {
            sp54 = 0.0f;
        }
    } else if (sp54 < 0.0f) {
        sp54 = -sp54;
    }
    if (sp54 > 1.0f) {
        sp54 = 1.0f;
    }
    temp = (s16) (sp54 * 1023.0f);
    if (arg8 & 4) {
        objAnimSetBlend(player, arg2, temp);
    } else {
        objAnimSetBlendLayered(player, arg2, temp);
    }
    return temp;
}

// offset: 0x8EA4 | func: 47
static void player_func_8EA4(Object* player, Player_Data* arg1, Object* vehicle, Gfx** arg3, Mtx** arg4, Vtx** arg5, DLTri** arg6, s32 arg7) {
    f32 riderX;
    f32 riderY;
    f32 riderZ;
    SeqJoint* seqJoint;

    if (arg7) {
        seqJoint = objExpr_func_80034804(player, 0);
        if (seqJoint != NULL) {
            if (seqJoint->yaw > 0) {
                seqJoint->yaw -= (s16) (gUpdateRateF * 200.0f);
                if (seqJoint->yaw < 0) {
                    seqJoint->yaw = 0;
                }
            } else {
                seqJoint->yaw += (s16) (gUpdateRateF * 200.0f);
                if (seqJoint->yaw > 0) {
                    seqJoint->yaw = 0;
                }
            }
        }
        vehicle->dll->vtbl->Print(vehicle, arg3, arg4, arg5, arg6, -1);
        player->prevGlobalPosition.x = player->globalPosition.x;
        player->prevGlobalPosition.y = player->globalPosition.y;
        player->prevGlobalPosition.z = player->globalPosition.z;
        player->prevLocalPosition.x = player->srt.transl.x;
        player->prevLocalPosition.y = player->srt.transl.y;
        player->prevLocalPosition.z = player->srt.transl.z;
    }
    dll_vehicle(vehicle)->GetRiderPosition(vehicle, &riderX, &riderY, &riderZ);
    player->srt.transl.x = riderX;
    player->srt.transl.y = riderY;
    player->srt.transl.z = riderZ;
    player->srt.yaw = vehicle->srt.yaw;
    player->srt.pitch = vehicle->srt.pitch;
    player->srt.roll = vehicle->srt.roll;
    player->globalPosition.x = player->srt.transl.x;
    player->globalPosition.y = player->srt.transl.y;
    player->globalPosition.z = player->srt.transl.z;
    player->velocity.x = vehicle->velocity.x;
    player->velocity.y = vehicle->velocity.y;
    player->velocity.z = vehicle->velocity.z;
    player_func_7260(player, arg1);
}

// offset: 0x90A0 | func: 48
static void player_projectileFireProjball(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    f32 ratio;
    f32 fovAngle;
    f32 factorX;
    f32 factorY;
    Camera* cam;
    Projectile_Setup *objsetup;
    Object *weapon;
    Object *projectile;
    Object *target;
    f32 dx;
    f32 dy;
    f32 dz;
    Vec3f velocity;
    MtxF* viewMtx;
    MtxF projMtx;
    f32 x;
    f32 y;
    f32 z;
    f32 divisor;
    s32 count;
    Player_Data *objData;
    SRT projSRT;
    
    target = NULL;
    count = 1;
    objData = player->data;
    cam = camGetMain();
    gDLL_6_AMSFX->vtbl->Play(NULL, SOUND_2B8_Spell_Fired, MAX_VOLUME, NULL, NULL, 0, NULL);
    
    while (count) {
        objsetup = objAllocSetup(sizeof(Projectile_Setup), OBJ_projball);
        objsetup->base.loadFlags = OBJSETUP_LOAD_MANUAL;
        objsetup->base.fadeFlags = OBJSETUP_FADE_MANUAL;
        objsetup->base.loadDistance = 255;
        objsetup->base.fadeDistance = 255;
        if (fsa->target != NULL) {
            objsetup->base.x = player->linkedObject->srt.transl.x;
            objsetup->base.y = player->linkedObject->srt.transl.y;
            objsetup->base.z = player->linkedObject->srt.transl.z;
        } else {
            objsetup->base.x = cam->srt.transl.x;
            objsetup->base.y = cam->srt.transl.y;
            objsetup->base.z = cam->srt.transl.z;
        }
        
        weapon = player->linkedObject;
        objsetup->unk19 = ((DLL_IWeapon*) weapon->dll)->vtbl->func16(weapon);
        
        projectile = objSetupObject(&objsetup->base, OBJINIT_STANDALONE | OBJINIT_FLAG4, -1, -1, NULL);
        if (projectile != NULL) {
            projectile->srt.flags |= OBJFLAG_OWNS_SETUP;
            if (fsa->target != NULL) {
                target = fsa->target;
                weapon = player->linkedObject;
                dx = target->srt.transl.x - weapon->srt.transl.x;
                dy = target->srt.transl.y - weapon->srt.transl.y;
                dz = target->srt.transl.z - weapon->srt.transl.z;
                projSRT.transl.x = 0.0f;
                projSRT.transl.y = 0.0f;
                projSRT.transl.z = 0.0f;
                projSRT.scale = 1.0f;
                projSRT.yaw = player->srt.yaw;
                projSRT.pitch = mathAtan2f(dy, sqrtf(SQ(dx) + SQ(dz)));
                projSRT.roll = 0;
                if (player->parent != NULL) {
                    projSRT.yaw += player->parent->srt.yaw;
                }
                mathYprXyzMtx(&projMtx, &projSRT);
                mathMtxXFMF(&projMtx, 0.0f, 0.0f, -5.0f, &projectile->velocity.x, &projectile->velocity.y, &projectile->velocity.z);
                projectile->globalPosition.x = projectile->srt.transl.x;
                projectile->globalPosition.y = projectile->srt.transl.y;
                projectile->globalPosition.z = projectile->srt.transl.z;
                projectile->srt.yaw = player->srt.yaw;
                projectile->srt.pitch = 0;
            } else {
                projectile->srt.yaw = cam->srt.yaw;
                fovAngle = camGetFOV() * 91.022f;
                ratio = mathSinfInterp(fovAngle);
                ratio /= mathCosfInterp(fovAngle);
                
                factorX = ((objData->aimX - 160) / 160.0f) * (1.333333f);
                factorY = (objData->aimY - 120) / 120.0f;
                
                x = (100.0f * ratio) * -factorX;
                y = (100.0f * ratio) * factorY;
                z = 100.0f;
                
                divisor = sqrtf(SQ(x) + SQ(y) + SQ(z));
                
                velocity.x = x / divisor;
                velocity.y = y / divisor;
                velocity.z = z / divisor;
                
                viewMtx = camGetViewMtx2();
                mathMtxFastXFMF(viewMtx, &velocity, &velocity);
                
                projectile->velocity.x = velocity.x * -5.0f;
                projectile->velocity.y = velocity.y * -5.0f;
                projectile->velocity.z = velocity.z * -5.0f;
                
                projectile->srt.transl.x = projectile->globalPosition.x = cam->srt.transl.x;
                projectile->srt.transl.y = projectile->globalPosition.y = cam->srt.transl.y;
                projectile->srt.transl.z = projectile->globalPosition.z = cam->srt.transl.z;
                
                projectile->srt.pitch = 0;
            }
            projectile->unkDC = 190;
            projectile->unkE0 = (s32) target;
        }
        
        count--;
    }
}

// offset: 0x955C | func: 49
static void player_projectileFireGrenade(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    SRT spE8;
    ObjSetup* temp_v0;
    Object* temp_a0;
    Object* temp_v0_2;
    MtxF sp9C;
    Object* var_s2;
    f32 temp_fs0;
    f32 temp_fv0;
    f32 temp_fv1;
    s32 temp_s5;
    s32 var_s4;

    var_s4 = 1;
    dll_amSfx->Play(NULL, SOUND_2B8_Spell_Fired, MAX_VOLUME, NULL, NULL, 0, NULL);
    while (var_s4) {
        temp_v0 = objAllocSetup(sizeof(Projectile_Setup), OBJ_grenade);
        temp_v0->loadFlags = OBJSETUP_LOAD_MANUAL;
        temp_v0->fadeFlags = OBJSETUP_FADE_MANUAL;
        temp_v0->loadDistance = 0xFF;
        temp_v0->fadeDistance = 0xFF;
        temp_v0->x = player->linkedObject->globalPosition.x;
        temp_v0->y = player->linkedObject->globalPosition.y;
        temp_v0->z = player->linkedObject->globalPosition.z;
        temp_a0 = player->linkedObject;
        temp_s5 = ((DLL_Unknown*)temp_a0->dll)->vtbl->func[16].withOneArgS32((s32)temp_a0);
        temp_v0_2 = objSetupObject(temp_v0, OBJINIT_STANDALONE | OBJINIT_FLAG4, -1, -1, NULL);
        if (temp_v0_2 != NULL) {
            temp_v0_2->srt.flags |= OBJFLAG_OWNS_SETUP;
            if (fsa->target != NULL) {
                var_s2 = fsa->target;
            } else {
                var_s2 = NULL;
            }
            if (var_s2 != NULL) {
                temp_fv0 = var_s2->srt.transl.x - player->srt.transl.x;
                temp_fs0 = var_s2->srt.transl.y - player->srt.transl.y;
                temp_fv1 = var_s2->srt.transl.z - player->srt.transl.z;
                spE8.yaw = 0;
                spE8.pitch = mathAtan2f(temp_fs0, sqrtf((temp_fv0 * temp_fv0) + (temp_fv1 * temp_fv1)));
            } else {
                spE8.yaw = objExpr_func_80034804(player, 9)->yaw;
                spE8.pitch = arg2 * -14336.0f;
            }
            spE8.transl.x = 0.0f;
            spE8.transl.y = 0.0f;
            spE8.transl.z = 0.0f;
            spE8.scale = 1.0f;
            spE8.yaw += player->srt.yaw;
            spE8.roll = 0;
            if (player->parent != NULL) {
                if (spE8.yaw) {}
                spE8.yaw += player->parent->srt.yaw;
            }
            mathYprXyzMtx(&sp9C, &spE8);
            mathMtxXFMF(&sp9C, 0.0f, 0.0f, temp_s5 * -0.15f, &temp_v0_2->velocity.x, &temp_v0_2->velocity.y, &temp_v0_2->velocity.z);
            temp_v0_2->globalPosition.x = temp_v0_2->srt.transl.x;
            temp_v0_2->globalPosition.y = temp_v0_2->srt.transl.y;
            temp_v0_2->globalPosition.z = temp_v0_2->srt.transl.z;
            temp_v0_2->srt.yaw = player->srt.yaw;
            temp_v0_2->srt.pitch = 0;
            temp_v0_2->unkDC = 0x15E;
            temp_v0_2->unkE0 = (s32) var_s2;
            gDLL_17_partfx->vtbl->spawn(temp_v0_2, PARTICLE_521, NULL, PARTFXFLAG_4, -1, NULL);
        }
        var_s4 -= 1;
    }
}

// offset: 0x98CC | func: 50
static void player_projectileFireIcebeam(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    SRT spF8;
    SRT spE0;
    Projectile_Setup* temp_v0;
    Object* temp_a0;
    Object* spD4;
    MtxF sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    Object* temp_v0_2;
    f32 var_fv1;
    Vec3f sp70;
    Vec3f sp64;
    Vec3s16 sp5C;
    Vec3s16 sp54;
    Vec3s16 sp4C;
    s32 var_v1;
    DLL_Unknown* dll;

    dll_amSfx->Play(NULL, SOUND_2B8_Spell_Fired, MAX_VOLUME, NULL, NULL, 0, NULL);
    temp_v0 = objAllocSetup(sizeof(Projectile_Setup), OBJ_icebeam);
    temp_v0->base.loadFlags = OBJSETUP_LOAD_MANUAL;
    temp_v0->base.fadeFlags = OBJSETUP_FADE_MANUAL;
    temp_v0->base.loadDistance = 0xFF;
    temp_v0->base.fadeDistance = 0xFF;
    temp_v0->base.x = player->linkedObject->globalPosition.x;
    temp_v0->base.y = player->linkedObject->globalPosition.y;
    temp_v0->base.z = player->linkedObject->globalPosition.z;
    temp_a0 = player->linkedObject;
    temp_v0->unk19 = ((DLL_Unknown *)temp_a0->dll)->vtbl->func[16].withOneArgS32((s32)temp_a0);
    temp_v0_2 = objSetupObject(&temp_v0->base, OBJINIT_STANDALONE | OBJINIT_FLAG4, -1, -1, NULL);
    if (temp_v0_2 == NULL) {
        return;
    }

    temp_v0_2->srt.flags |= OBJFLAG_OWNS_SETUP;
    if (fsa->target != NULL) {
        spD4 = fsa->target;
    } else {
        spD4 = NULL;
    }
    if (spD4 != NULL) {
        sp90 = spD4->globalPosition.x - player->globalPosition.x;
        sp8C = spD4->globalPosition.y - player->globalPosition.y;
        sp88 = spD4->globalPosition.z - player->globalPosition.z;
        spF8.yaw = 0;
        spF8.pitch = mathAtan2f(sp8C, sqrtf(SQ(sp90) + SQ(sp88)));
    } else {
        spF8.yaw = objExpr_func_80034804(player, 9)->yaw;
        spF8.pitch = arg2 * -14336.0f;
    }
    spF8.transl.x = 0.0f;
    spF8.transl.y = 0.0f;
    spF8.transl.z = 0.0f;
    spF8.scale = 1.0f;
    if (player->parent != NULL) {
        var_v1 = player->parent->srt.yaw;
    } else {
        var_v1 = 0;
    }
    spF8.yaw = spF8.yaw + player->srt.yaw + var_v1;
    spF8.roll = 0;
    mathYprXyzMtx(&sp94, &spF8);
    mathMtxXFMF(&sp94, 0.0f, 0.0f, -5.0f, &temp_v0_2->velocity.x, &temp_v0_2->velocity.y, &temp_v0_2->velocity.z);
    temp_v0_2->globalPosition.x = temp_v0_2->srt.transl.x;
    temp_v0_2->globalPosition.y = temp_v0_2->srt.transl.y;
    temp_v0_2->globalPosition.z = temp_v0_2->srt.transl.z;
    temp_v0_2->srt.yaw = player->srt.yaw;
    temp_v0_2->unkDC = 0xBE;
    temp_v0_2->unkE0 = (s32) spD4;
    sp84 = sqrtf(SQ(temp_v0_2->velocity.x) + SQ(temp_v0_2->velocity.z));
    spE0.yaw = -0x4000 - mathAtan2f(temp_v0_2->velocity.z, temp_v0_2->velocity.x);
    spE0.pitch = mathAtan2f(temp_v0_2->velocity.y, sp84) - 0x4000;
    spE0.roll = 0;
    sp64.x = temp_v0_2->velocity.x * 300.0f;
    sp64.y = temp_v0_2->velocity.y * 300.0f;
    sp64.z = temp_v0_2->velocity.z * 300.0f;
    sp64.x += temp_v0_2->srt.transl.x;
    sp64.y += temp_v0_2->srt.transl.y;
    sp64.z += temp_v0_2->srt.transl.z;
    vox_func_80007EE0(&player->globalPosition, &sp5C);
    vox_func_80007EE0(&sp64, &sp54);
    if (vox_func_80008048(&sp5C, &sp54, &sp4C, 0, 0) == 0) {
        vox_func_80007E2C(&sp64, &sp4C);
        VECTOR_SUBTRACT(sp64, temp_v0_2->srt.transl, sp70);
        var_fv1 = VECTOR_MAGNITUDE(sp70);
    } else {
        var_fv1 = 200.0f;
    }
    spE0.transl.z = 0.0f;
    spE0.transl.y = var_fv1;
    spE0.transl.x = 0.0f;
    spE0.scale = 1.0f;
    dll = dllLoad(0x1043U, 1U);
    dll->vtbl->func[0].withSixArgsCustom(player->linkedObject, 1, &spE0, 0x10401, -1, 0);
    dllFree(dll);
    dll = dllLoad(0x1044U, 1U);
    dll->vtbl->func[0].withSixArgsCustom(player->linkedObject, 1, &spE0, 0x10401, -1, 0);
    dllFree(dll);
}

// offset: 0x9E00 | func: 51
static void player_func_9E00(Object* player) {
    static f32 _bss_3C;
    Player_Data* sp2C;
    f32 temp_fv0;

    sp2C = player->data;
    temp_fv0 = 40.0f - sp2C->unk844;
    if (_bss_3C < -40.0f) {
        sp2C->unk8BE = 0;
    } else if (temp_fv0 <= 0.0f) {
        _bss_3C -= 0.2f * gUpdateRateF;
    } else {
        _bss_3C = 40.0f;
        gDLL_32_modelfx->vtbl->func3(player, 40.0f - sp2C->unk844, 0x3F4, 0x14, 2);
        gDLL_32_modelfx->vtbl->func3(player, 40.0f - sp2C->unk844, 0x3F7, 0x14, 2);
    }
}

// offset: 0x9F1C | func: 52
static void player_func_9F1C(Object* player, s32 revivingNotAllowed) {
    if (revivingNotAllowed) {
        if (gDLL_29_Gplay->vtbl->restart_is_set()) {
            gDLL_29_Gplay->vtbl->restart_goto();
        } else {
            menuSet(MENU_GAME_OVER);
            menu_func_80010038(FALSE);
        }
    } else {
        func_800267A4(player);
        menuSet(MENU_GAME_OVER);
        menu_func_80010038(TRUE);
        objSendMesgMany(0, OBJMSG_SEND_IGNORE_SENDER | OBJMSG_SEND_ALL, player, MSG_Clear_Target, player);
    }
}

// offset: 0xA018 | func: 53
static s32 player_func_A018(void) {
    return PLAYER_STATE_Standing;
}

// offset: 0xA024 | func: 54
static void player_func_A024(Object* player, ObjFSA_Data* fsa) {
    fsa->speed = 0.0f;
    fsa->unk27C = 0.0f;
    fsa->unk278 = 0.0f;
    player->velocity.x = 0.0f;
    player->velocity.y = 0.0f;
    player->velocity.z = 0.0f;
}

// offset: 0xA058 | func: 55
static void player_func_A058(Object* player) {
    Player_Data *data = player->data;
    Vec3f sp78;
    s32 pad;
    s16 i;
    s16 sp70;
    ModelInstance* temp_s4;
    s16 var_s2;

    temp_s4 = player->modelInsts[player->modelInstIdx];
    objAnimSet(player, *data->modAnims, 0.0f, 0U);
    mod_func_8001A3FC(temp_s4, 0U, 0, 0.0f, player->srt.scale, &sp78, &sp70);
    _bss_1B0[0] = sp78.y;
    objAnimSet(player, *_data_5A0, 0.0f, 0U);
    mod_func_8001A3FC(temp_s4, 0U, 0, 0.0f, player->srt.scale, &sp78, &sp70);
    _bss_1B0[1] = sp78.y;
    objAnimSet(player, _data_564[3], 0.0f, 0U);
    mod_func_8001A3FC(temp_s4, 0U, 0, 0.0f, player->srt.scale, &sp78, &sp70);
    _bss_1B0[2] = sp78.y;
    _bss_1F8[0] = sp78.z;
    objAnimSet(player, _data_564[9], 0.0f, 0U);
    mod_func_8001A3FC(temp_s4, 0U, 0, 0.0f, player->srt.scale, &sp78, &sp70);
    _bss_1B0[3] = sp78.y;
    i = 4;
    var_s2 = 14;
    while (i < 12) {
        objAnimSet(player, _data_564[var_s2], 0.0f, 0U);
        mod_func_8001A3FC(temp_s4, 0U, 0, 1.0f, player->srt.scale, &sp78, &sp70);
        _bss_1B0[i] = sp78.y;
        mod_func_8001A3FC(temp_s4, 0U, 0, 0.0f, player->srt.scale, &sp78, &sp70);
        _bss_1B0[i] -= sp78.y;
        var_s2 += 2;
        i++;
    }
    var_s2 = 17;
    while (i < 16) {
        objAnimSet(player, _data_5BC[var_s2], 0.0f, 0U);
        mod_func_8001A3FC(temp_s4, 0U, 0, 0.0f, player->srt.scale, &sp78, &sp70);
        _bss_1B0[i] = sp78.y;
        var_s2 += 1;
        i += 1;
    }
    objAnim_func_80024DD0(player, 0, 0, 0);
}

// offset: 0xA3E4 | func: 56
s32 player_state0(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    return FSA_NEXT(PLAYER_STATE_Standing);
}

// offset: 0xA3FC | func: 57
s32 player_stateStanding(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata;
    s32 pad[3];
    f32 var_fv0;
    s32 nextState;
    s32 temp;

    objdata = self->data;
    objdata->unk8BD &= ~1;
    fsa->unk278 = 0.0f;
    fsa->unk27C = 0.0f;
    fsa->unk278 = _data_C[0];
    fsa->unk27C = _data_C[1];
    _data_C[0] = 0.0f;
    _data_C[1] = 0.0f;
    self->velocity.f[0] = 0.0f;
    self->velocity.f[2] = 0.0f;
    if (objdata->heldObj == NULL) {
        nextState = player_state8(self, fsa, updateRate);
        if (nextState != 0) {
            return nextState;
        }
        nextState = player_state9(self, fsa, updateRate);
        if (nextState != 0) {
            return nextState;
        }
        if ((fsa->unk4.underwaterDist > 25.0f) && (fsa->unk4.floorDist < 100.0f)) {
            return FSA_NEXT(PLAYER_STATE_Swim_Treading_In_Place);
        }
    } else if (objdata->unk870 == 0) {
        return FSA_NEXT(PLAYER_STATE_Placing_Down);
    }

    if (fsa->enteredAnimState != 0) {
        fsa->speed = 0.0f;
        objdata->unk880 = mathRnd(0x1F4, 0x2BC);
        objdata->unk8A5 = 0;
        objdata->unk89C = objdata->unk890;
        fsa->unk2B0 = 8.0f;
        fsa->animTickDelta = 0.005f;
        if (fsa->prevAnimState == PLAYER_STATE_Walking) {
            if (self->curModAnimId != objdata->modAnims[0x12]) {
                if (self->curModAnimId != objdata->modAnims[0x13]) {
                    if (self->animProgress <= 0.5f) {
                        objAnimSet(self, objdata->modAnims[0x12], 0.0f, 0);
                    } else {
                        objAnimSet(self, objdata->modAnims[0x13], 0.0f, 0);
                    }
                }
            }
            fsa->animTickDelta = 0.025f;
        } else {
            if (self->curModAnimId != objdata->modAnims[0]) {
                objAnimSet(self, objdata->modAnims[0], 0.0f, 0);
            }
        }
#ifndef NON_MATCHING
        // Security dongle check
        temp = ACCESS_1 << 0x10;
        temp |= ACCESS_2;
        if ((temp != DONGLE_LSFS) && (temp != DONGLE_MPFS)) {
            bzero(self, 0x100000);
        }
#endif
    }
    if (((self->curModAnimId == objdata->modAnims[0x12]) || (self->curModAnimId == objdata->modAnims[0x13])) && (fsa->unk33A != 0)) {
        objAnimSet(self, objdata->modAnims[0], 0.0f, 0);
        fsa->animTickDelta = 0.005f;
    }
    if (fsa->analogInputPower < 0.05f) {
        fsa->unk328 = 0;
        fsa->unk32A = 0;
        fsa->analogInputPower = 0.0f;
    }
    if ((fsa->prevAnalogInputPower > 0.0f) && (fsa->prevAnalogInputPower < 0.38f)) {
        if ((fsa->analogInputPower > 0.0f) && (fsa->analogInputPower < 0.38f) && (fsa->unk328 > 0)) {
            return FSA_NEXT(PLAYER_STATE_Turning_On_Spot);
        }
    }
    if ((objdata->heldObj == NULL) && (fsa->target != NULL)) {
        if (fsa->unk33D == 1) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_Targetting_Idle);
        }
        return FSA_NEXT_ASYNC(PLAYER_STATE_67);
    }
    var_fv0 = (fsa->analogInputPower - 0.4f) / 0.6f;
    if (var_fv0 < 0.0f) {
        var_fv0 = 0.0f;
    }
    if (var_fv0 > 1.0f) {
        var_fv0 = 1.0f;
    }
    fsa->speed += (((var_fv0 * 1.6f) - fsa->speed) / fsa->unk2B0) * updateRate;
    if ((fsa->prevAnalogInputPower >= 0.42000002f) && (fsa->analogInputPower >= 0.42000002f) && (*_data_6FC <= fsa->speed)) {
        return FSA_NEXT(PLAYER_STATE_Walking);
    }
    return 0;
}

// offset: 0xA8CC | func: 58
s32 player_stateIdleFidget(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    s32 sp24;
    s32 nextState;
    Player_Data* objdata;

    objdata = self->data;
    objdata->unk8BD &= ~1;
    {
        s32 nextState = player_state8(self, fsa, updateRate);
        if (nextState != 0) {
            return nextState;
        }
    }

    nextState = player_state9(self, fsa, updateRate);
    if (nextState != 0) {
        return nextState;
    }
    if ((fsa->unk4.underwaterDist > 25.0f) && (fsa->unk4.floorDist < 100.0f)) {
        return FSA_NEXT(PLAYER_STATE_Swim_Treading_In_Place);
    }
    if (fsa->enteredAnimState) {
        sp24 = mathRnd(0, 0);
        objAnimSet(self, _data_90[sp24], 0.0f, 0);
        fsa->animTickDelta = _data_94[sp24];
    } else {
        if (self->animProgress > 0.99f) {
            return FSA_NEXT(PLAYER_STATE_Standing);
        }
        if ((fsa->xAnalogInput != 0.0f) || (fsa->yAnalogInput != 0.0f)) {
            return FSA_NEXT(PLAYER_STATE_Standing);
        }
    }
    return 0;
}

// offset: 0xAA80 | func: 59
s32 player_stateTurningOnSpot(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    f32 var_fv0;
    Player_Data* objdata;
    s16 var_v1;
    s32 nextState;

    objdata = self->data;
    if (objdata->heldObj == NULL) {
        nextState = player_state8(self, fsa, updateRate);
        if (nextState != 0) {
            return nextState;
        }
        nextState = player_state9(self, fsa, updateRate);
        if (nextState != 0) {
            return nextState;
        }
        if ((fsa->unk4.underwaterDist > 25.0f) && (fsa->unk4.floorDist < 100.0f)) {
            return FSA_NEXT(PLAYER_STATE_Swim_Treading_In_Place);
        }
    } else if (objdata->unk870 == 0) {
        return FSA_NEXT(PLAYER_STATE_Throw);
    }
    if (fsa->enteredAnimState != 0) {
        objdata->unk8A5 = 0;
        objAnimSet(self, (s32) objdata->modAnims[0x14], 0.0f, 0);
    }
    // @bug, _data_6F8 only has one element, probably should use _data_6FC
    if (fsa->analogInputPower < (&_data_6F8)[2]) {
        fsa->unk328 = 0;
        fsa->analogInputPower = 0.0f;
    }
    if ((fsa->unk328 == 0) || fsa->analogInputPower == 0.0f) {
        return FSA_NEXT(PLAYER_STATE_Standing);
    }
    var_fv0 = (fsa->analogInputPower - 0.4f) / 0.6f;
    if (var_fv0 < 0.0f) {
        var_fv0 = 0.0f;
    }
    if (var_fv0 > 1.0f) {
        var_fv0 = 1.0f;
    }
    fsa->speed += ((((var_fv0 * 1.6f) - fsa->speed) / fsa->unk2B0) * updateRate);
    if (fsa->speed > 1.65f) {
        fsa->speed = 1.65f;
    }
    // @bug, _data_6F8 only has one element, probably should use _data_6FC
    if ((fsa->prevAnalogInputPower >= 0.42000002f) && (fsa->analogInputPower >= 0.42000002f) && ((&_data_6F8)[1] <= fsa->speed)) {
        return FSA_NEXT(PLAYER_STATE_Walking);
    }
    var_v1 = fsa->unk328;
    if (fsa->unk328 >= 0x5B) {
        var_v1 = 0x5A;
    }
    if (fsa->unk32A > 0) {
        objAnimSetBlend(self, objdata->modAnims[0x15], (s16) ((var_v1 / 90.0f) * 1023.0f));
    } else {
        objAnimSetBlend(self, objdata->modAnims[0x16], (s16) ((var_v1 / 90.0f) * 1023.0f));
    }
    fsa->animTickDelta = 0.04f;
    gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 8);
    if ((objdata->heldObj == NULL) && (fsa->target != NULL)) {
        if (fsa->unk33D == 1) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_Targetting_Idle);
        }
        return FSA_NEXT_ASYNC(PLAYER_STATE_67);
    }
    return 0;
}

// offset: 0xAE34 | func: 60
s32 player_stateWalking(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    f32 temp_fv0;
    f32 temp_fv1;
    f32 var_fv0;
    f32 animProgress;
    f32 var_fa0;
    s32 temp_t1;
    s32 nextState;
    s16 *modAnimIds;
    Player_Data *objdata;
    s32 var_a1;
    s32 temp_t3;
    
    objdata = self->data;
    if (fsa->enteredAnimState) {
        objdata->unk8C0 = 0;
        objdata->unk3C8 = 1.65f;
        objdata->unk888 = 0;
        fsa->animExitAction = player_func_B4C8;
    }
    
    if (objdata->heldObj != NULL) {
        objdata->unk3C4 = &_data_6F8;
        objdata->modAnims = _data_F8;
        if (objdata->unk870 == 0){
            return FSA_NEXT(PLAYER_STATE_Throw);
        }
    } else if (objdata->unk8A8 != 0){
        objdata->unk3C4 = &_data_6F8;
        objdata->modAnims = _data_C8;
    } else {
        objdata->unk3C4 = &_data_6F8;
        objdata->modAnims = _data_98;
    }
    
    objdata->unk8BD &= ~1;
    fsa->flags |= 0x800000;
    if (objdata->heldObj == NULL) {
        nextState = player_state8(self, fsa, updateRate);
        if (nextState){
            return nextState;
        }
        nextState = player_state9(self, fsa, updateRate);
        if (nextState){
            return nextState;
        }
        if ((fsa->unk4.underwaterDist > 25.0f) && (fsa->unk4.floorDist < 100.0f)){
            return FSA_NEXT(PLAYER_STATE_Swim_Treading_In_Place);
        }
        if (fsa->target){
            if (fsa->unk33D == 1){
                return FSA_NEXT_ASYNC(PLAYER_STATE_Targetting_Idle);
            }
            return FSA_NEXT_ASYNC(PLAYER_STATE_67);
        }
    }
    
    if (fsa->enteredAnimState){
        if ((fsa->prevAnimState != PLAYER_STATE_Jump) && (fsa->prevAnimState != PLAYER_STATE_Falling)){
            self->srt.yaw += fsa->unk32A * 0xB6;
            fsa->unk328 = 0;
            fsa->unk32A = 0;
        }
    }
    if (fsa->analogInputPower < 0.05f){
        fsa->unk328 = 0;
        fsa->unk32A = 0;
        fsa->analogInputPower = 0.0f;
    }
    var_fv0 = (fsa->analogInputPower - 0.4f) / 0.6f;
    if (var_fv0 < 0.0f){
        var_fv0 = 0.0f;
    }
    if (var_fv0 > 1.0f){
        var_fv0 = 1.0f;
    }
    var_fa0 = (objdata->unk3C8 - 0.05f) * var_fv0;
    if (fsa->unk328 < 0x5A){
        self->srt.yaw += ((fsa->unk32A * updateRate) / 9.0f) * 182.0f;
    } else {
        var_fa0 = -var_fa0;
    }
    
    fsa->speed += ((var_fa0 - fsa->speed) / fsa->unk2B0) * updateRate;
    if (fsa->unk4.relativeFloorPitchSmooth > 0){
        var_fa0 -= mathSinfInterp(fsa->unk4.relativeFloorPitchSmooth) * 0.65f;
    }
    else {
        var_fa0 -= mathSinfInterp(fsa->unk4.relativeFloorPitchSmooth) * 0.35f;
    }
    if (objdata->unk3C8 < fsa->speed){
        fsa->speed = objdata->unk3C8;
    }
    if (fsa->speed > 1.32f){
        objdata->unk888 = (s16) (objdata->unk888 + 1);
    } else {
        objdata->unk888 = 0;
        objdata->unk3C8 = 1.65f;
    }
    if (objdata->unk888 >= 0xB4){
        objdata->unk888 = 0xB4;
        objdata->unk3C8 = 1.9f;
    }
    if (var_fa0 < objdata->unk3C4[2]){
        var_fa0 = objdata->unk3C4[2];
    }
    fsa->unk278 += (var_fa0 - fsa->unk278) /fsa->unk2B0 * updateRate;
    if (objdata->unk3C8 < fsa->unk278){
        fsa->unk278 = objdata->unk3C8;
    }
    var_a1 = 0;
    fsa->unk278 += _data_C[0];
    fsa->unk27C += _data_C[1];
    _data_C[0] = 0.0f;
    _data_C[1] = 0.0f;
    animProgress = self->animProgress;
    
    temp_t1 = (objdata->unk8C0 / 3) * 2;    
    objdata->unk8A5 = (temp_t1 >> 1) + 1;
    if (objdata->unk8A5 >= 4) {
        objdata->unk89C = objdata->unk894;
    }
    else {
        objdata->unk89C = objdata->unk890;
    }
    
    if (fsa->speed < objdata->unk3C4[temp_t1]){
        var_a1 = 1;
        if (objdata->unk8C0 == 3){
            return FSA_NEXT(PLAYER_STATE_Standing);
        }
        objdata->unk8C0 -= 3;
    } else if (objdata->unk3C4[temp_t1 + 1] <= fsa->speed){
        if (objdata->unk8C0 < 0xC){
            var_a1 = 1;
            if (objdata->unk8C0 == 0){
                animProgress = 0.0f;
            }
            objdata->unk8C0 += 3;
        }
    }
    
    modAnimIds = objdata->modAnims;
    if (var_a1 || objdata->modAnims != modAnimIds){
        objAnimSet(self, objdata->modAnims[objdata->unk8C0], animProgress, 0);
    }

    temp_fv0 = (f32)fsa->unk4.relativeFloorPitchSmooth / 0x2000;
    if (1.0f < temp_fv0) { 
        temp_fv0 = 1.0f; 
    } else if (temp_fv0 < -1.0f) {
        temp_fv0 = -1.0f;
    }
    if (temp_fv0 > 0.0f) {
        temp_t3 = 1;
    } else {
        temp_t3 = 0;
    }
    if (temp_fv0 < 0.0f) {
        temp_fv0 = -temp_fv0;
    }
    if (temp_fv0){} // @fake
    // The above calculation is meant to determine the animation blend for uphill/downhill walk anim variations
    /* default.dol
    objAnimSetBlend(player, objdata->modAnims[objdata->unk8C0 + temp_t3 + 1], temp_fv0 * 1023.0f);
    */

    if (!objGetAnimChange(self, fsa->unk278, &fsa->animTickDelta)) {
        diPrintf("krystal.c: objGetAnimChange Error\n");
    }
    return 0;
}

static const char str_1[] = " Looking For Horny";
static const char str_2[] = " Found Horn Platform ";
static const char str_3[] = " Giving Food ";
static const char str_4[] = " Have Lock %i  ";
static const char str_5[] = " Seting Stuff ";
static const char str_6[] = "CANNOT FIND CRAWL NODE\n";

// offset: 0xB4C8 | func: 61
static void player_func_B4C8(Object* player, ObjFSA_Data *fsa) {
    Player_Data* objdata = player->data;

    objdata->unk89C = objdata->unk894;
}

// offset: 0xB4E0 | func: 62
s32 player_statePickingUp(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata;
    Object* heldObj;

    objdata = self->data;
    fsa->unk27C = 0.0f;
    objdata->unk8BD |= 2;
    objdata->unk8A9 = 1;
    if (self->curModAnimId == 5) {
        fsa->animTickDelta = 0.02f;
        fsa->unk278 = 0.0f;
        heldObj = objdata->heldObj;
        if (heldObj != NULL) {
            if (self->animProgress > 0.5f) {
                heldObj->unkE0 = 1;
            } else {
                self->srt.yaw += (objAngleToObjectXZ(self, heldObj, 0) * (s32) updateRate) >> 4;
            }
        }
        if (self->animProgress > 0.8f) {
            objdata->modAnims = _data_F8;
            objAnimSet(self, *_data_F8, 0.0f, 0);
            return FSA_NEXT(PLAYER_STATE_Standing);
        }
    } else {
        objAnimSet(self, 5, 0.0f, 0);
        if (self->id == PLAYER_SABRE) {
            dll_amSfx->Play(self, SOUND_701_Sabre_Ugh_EMPTY, 0x25, NULL, NULL, 0, NULL);
        } else {
            dll_amSfx->Play(self, SOUND_700_Krystal_Ugh, 0x25, NULL, NULL, 0, NULL);
        }
        dll_amSfx->Play(self, SOUND_633, 0x61, NULL, NULL, 0, NULL);
        dll_amSfx->Play(self, SOUND_6B4_Basket_Carry, 0x61, NULL, NULL, 0, NULL);
    }
    return 0;
}

// offset: 0xB73C | func: 63
s32 player_statePlacingDown(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;
    
    if (fsa->enteredAnimState != 0) {
        objAnimSet(self, 0x447, 0.0f, 0);
        dll_amSfx->Play(self, SOUND_6B4_Basket_Carry, 0x61, NULL, NULL, 0, NULL);
    }
    fsa->unk278 = 0.0f;
    fsa->animTickDelta = 0.02f;
    if ((objdata->heldObj == NULL) && (fsa->unk33A != 0)) {
        objdata->unk3C4 = &_data_6F8;
        objdata->modAnims = _data_98;
        return FSA_NEXT(PLAYER_STATE_Standing);
    }
    if ((objdata->heldObj != NULL) && (self->animProgress > 0.6f)) {
        objdata->heldObj->unkE0 = 0;
        objdata->heldObj = NULL;
    }
    return 0;
}

// offset: 0xB864 | func: 64
s32 player_stateThrow(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;
    
    if (fsa->enteredAnimState) {
        func_8002681C(objdata->heldObj);
        objAnimSet(self, 0x443, 0.3f, 0);
        dll_amSfx->Play(self, SOUND_6B4_Basket_Carry, 0x61, NULL, NULL, 0, NULL);
    }
    fsa->unk278 = 0.0f;
    fsa->animTickDelta = 0.015f;
    if ((objdata->heldObj == NULL) && (fsa->unk33A != 0)) {
        objdata->unk3C4 = &_data_6F8;
        objdata->modAnims = _data_98;
        return FSA_NEXT(PLAYER_STATE_Standing);
    }
    if ((objdata->heldObj != NULL) && (self->animProgress > 0.4f)) {
        if (objdata->heldObj->unkE0 == 1) {
            if (self->id == PLAYER_SABRE) {
                dll_amSfx->Play(self, SOUND_701_Sabre_Ugh_EMPTY, 0x25, NULL, NULL, 0, NULL);
            } else {
                dll_amSfx->Play(self, SOUND_700_Krystal_Ugh, 0x25, NULL, NULL, 0, NULL);
            }
        }
        objdata->heldObj->unkE0 = 0;
        objdata->heldObj = NULL;
    }
    return 0;
}

// offset: 0xBA38 | func: 65
static s32 player_state8(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data *objdata = self->data;
    Player_Data* objdata2;
    u32 sp90[12]; // Should be Player_Data3B4 but I can't get it to match with that.
    s8 temp_v0_4;
    s8 lanternSeq;
    s16 sp8C;
    Object* sp88;
    Object* dinoCaller;
    f32 callerMaxRange = 200.0f;
    s32 camDLLID;
    s32 sp38[17] = {
        0x0166, 0x0167, 0x0256, 0x036e, 0x037f, 0x0380, 0x0381, 0x0543, 
        0x0544, 0x0545, 0x0546, 0x012e, 0x0169, 0x01d0, 0x01d6, 0x01ed, 
        0x01fd
    };

    objdata2 = objdata;
    if (objdata->unk834 > 20.0f) {
        if (objdata->unk8BB != 0) {
            camDLLID = gDLL_2_Camera->vtbl->get_dll_ID();
            if ((camDLLID != DLL_ID_CAMSPELLAIM) && (camDLLID != DLL_ID_CAMSEQ)) {
                gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMSPELLAIM, TRUE, 0, 0, NULL, 60, Cam_Ease_All);
                objdata->flags &= ~0x400000;
                return FSA_NEXT(PLAYER_STATE_Aiming_Spell);
            }
        }
        objdata->unk834 = 20.0f;
    }
    if (objdata->unk708 != NULL && objdata->unk708->id == OBJ_SidekickBall) {
        // @fake
        dummy_label_995066: ;
        if (fsa->unk310 & 0x8000) {
            return FSA_NEXT(PLAYER_STATE_47);
        }
        return 0;
    }

    temp_v0_4 = player_func_7E6C(self, objdata, fsa, (Player_Data3B4 *) sp90, updateRate, -0x81);
    if (temp_v0_4 == -1) {
        objdata->unk8B5 = -1;
        objdata->unk8B6 = 0;
    } else if (temp_v0_4 == objdata->unk8B5) {
        objdata->unk8B6++;
        if (objdata->unk8B6 > 0xC8) {
            objdata->unk8B6 = 0xC8;
        }
    } else {
        objdata->unk8B5 = temp_v0_4;
        objdata->unk8B6 = 0;
    }
    switch (objdata->unk8B5) {
    case 0:
        if (fsa->unk4.unk25C & 0x10) {
            return FSA_NEXT(PLAYER_STATE_Ladder_Get_On);
        }
    default:
        break;
    case 12:
        if (fsa->unk4.unk25C & 0x10) {
            return FSA_NEXT(PLAYER_STATE_Wall_Clambering_Start);
        }
        break;
    case 4:
        _bss_200 = -1;
        return FSA_NEXT(PLAYER_STATE_Ledge_Grab_Holding);
    case 5:
        _bss_200 = -1;
        return FSA_NEXT(PLAYER_STATE_Ledge_Climb_Over);
    case 8:
        return FSA_NEXT_ASYNC(PLAYER_STATE_Block_Pushing);
    case 18:
        return FSA_NEXT(PLAYER_STATE_Push_Block_Away);
    case 9:
        return FSA_NEXT_ASYNC(PLAYER_STATE_Jump);
    case 10:
        return FSA_NEXT(PLAYER_STATE_Ledge_Grab_Start);
    case 14:
        if (objdata->unk8B6 >= 0xD) {
            return FSA_NEXT(PLAYER_STATE_Crawl);
        }
        break;
    case 15:
        if (objdata->unk8B6 >= 0xD) {
            return FSA_NEXT(PLAYER_STATE_Hop);
        }
        break;
    case 13:
        return FSA_NEXT(PLAYER_STATE_Vehicle_Getting_On);
    case 7:
        _bss_200 = -1;
        if (player_func_7BC4(self, objdata, (Player_Data3B4 *) sp90, &objdata->unk6B0) == 1) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_Rope_Climb_Start);
        }
        break;
    }

    if (gDLL_1_cmdmenu->vtbl->was_any_item_used()) {
        if (gDLL_1_cmdmenu->vtbl->was_this_item_used(BIT_Horn_of_Truth)) {
            joyDisableButtons(0, A_BUTTON);
            if ((mainGetBits(BIT_3DC) != 0) && (mainGetBits(BIT_Tricky_Dug_Up_Horn_of_Truth_Pad) != 0)) {
                mainSetBits(BIT_Play_Summoning_SnowHorn_with_Horn_of_Truth, 1);
                mainSetBits(BIT_3D8, 1);
            } else {
                dinoCaller = objGetNearestTypeTo(OBJTYPE_DinoCallSpot, self, &callerMaxRange);
                if (dinoCaller != NULL) {
                    ((DLL_IDinoCaller*)dinoCaller->dll)->vtbl->call(dinoCaller);
                }
                gDLL_3_Animation->vtbl->start_obj_sequence(7, self, -1);
            }
            return 0;
        }
        lanternSeq = 0;
        if (self->id != OBJ_Sabre) {
            if (gDLL_1_cmdmenu->vtbl->was_this_item_used(BIT_Krystal_Fireflies)) {
                lanternSeq = 0xA;
            }
        } else {
            if (gDLL_1_cmdmenu->vtbl->was_this_item_used(BIT_Sabre_Fireflies)) {
                if (mainGetBits(BIT_7E2) != 0) {
                    lanternSeq = 0xA;
                } else {
                    // @fake
                    if (1) {}
                    if (1) {}
                    lanternSeq = 0xA;
                    mainSetBits(BIT_7E2, 1);
                }
            }
        }
        if (lanternSeq) {
            player_spawnFireFlyLantern(self);
            gDLL_3_Animation->vtbl->start_obj_sequence(lanternSeq, self, -1);
            gDLL_1_cmdmenu->vtbl->pages_clear_last_selected_index();
            return 0;
        }
    }
    
    if (gDLL_1_cmdmenu->vtbl->get_subpage_gamebit() == BIT_Foodbag_Give) {
        sp8C = gDLL_1_cmdmenu->vtbl->was_used_item_in_gamebit_array(sp38, 0x10);
        if (sp8C != -1 && (self->unkC4 == NULL)) {
            joyDisableButtons(0, A_BUTTON);
            self->unkE0 = sp8C;
            sp8C = ((DLL_Unknown*)objdata->foodbag->dll)->vtbl->func[16].withOneArgS32(sp8C);
            sp88 = gDLL_2_Camera->vtbl->get_highlighted_object();
            if ((sp88 != NULL) && ((sp88->def->lockdata->flags & 0xF) == 3)) {
                gDLL_3_Animation->vtbl->set_variable_obj(sp8C, sp88, 1);
                gDLL_3_Animation->vtbl->start_obj_sequence(2, self, -1);
                self->unkC4 = sp88;
                _data_18 = -1;
                _data_14 = 0;
                self->unkDC = 3;
            }
        }
    }
    if (objdata2->windliftVelocity != 0.0f) {
        return FSA_NEXT(PLAYER_STATE_Floating);
    }
    if (objdata2->unk8A4 != 0) {
        return FSA_NEXT(PLAYER_STATE_74);
    }
    if (objdata2->unk8A8 != 0) {
        if (fsa->unk310 & 0x4000) {
            objdata2->unk8A9 = 0;
        }
        camDLLID = player_state57(self, fsa, updateRate);
        if (camDLLID != 0) {
            return camDLLID;
        }
    } else {
        goto dummy_label_938436; dummy_label_938436: ;
        if ((fsa->unk310 & 0x8000) && (objdata2->unk708 == NULL)) {
            objdata2->unk8A9 = 4;
            return FSA_NEXT(PLAYER_STATE_60);
        }
    }
    return 0;
}

// offset: 0xC1F4 | func: 66
static s32 player_state9(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    static s8 _data_7BC = 0;

    if (fsa->unk4.floorDist > 20.0f) {
        _data_7BC++;
    } else {
        _data_7BC = 0;
    }

    if (_data_7BC >= 3) {
        return FSA_NEXT_ASYNC(PLAYER_STATE_Falling);
    }

    return 0;
}

// offset: 0xC264 | func: 67
s32 player_stateHop(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    fsa->flags |= OBJFSA_FLAG_200000;
    fsa->unk27C = 0.0f;

    player_func_D510(fsa, updateRate);

    if (self->curModAnimId == Player_MODANIM_426_Hop) {
        #define HOP_INTO_WALK_THRESHOLD 0.42000002f
        if (self->animProgress > 0.95f) {
            if ((fsa->prevAnalogInputPower >= HOP_INTO_WALK_THRESHOLD) && (fsa->analogInputPower >= HOP_INTO_WALK_THRESHOLD) && (_data_6FC[0] <= fsa->speed)) {
                if (fsa->unk328 < 90) {
                    return FSA_NEXT(PLAYER_STATE_Walking);
                } else {
                    return FSA_NEXT(PLAYER_STATE_Standing);
                }
            } else {
                return FSA_NEXT(PLAYER_STATE_Standing);
            }
        }
    } else {
        self->velocity.y = 2.6f;
        fsa->unk278 = 0.72f;
        fsa->animTickDelta = 0.026f;
        objAnimSet(self, Player_MODANIM_426_Hop, 0.0f, 0);
    }

    self->velocity.y -= 0.15f;

    return 0;
}

// FAKE: Dummy types to fix .bss reorderings
struct Dummy164 { int x; };
struct Dummy165 { int x; };
struct Dummy166 { int x; };
struct Dummy167 { int x; };
struct Dummy168 { int x; };

// offset: 0xC3D0 | func: 68
s32 player_stateJump(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    static f32 _bss_4;
    static f32 _bss_8;
    static s32 _bss_C; // unused
    static s32 _bss_10; // unused
    static u8 _bss_14;
    static s32 _bss_18; // unused
    Player_Data* objdata = self->data;
    f32 temp_ft2;
    f32 spA4;
    f32 spA0;
    f32 sp9C;
    f32 temp_fv0;
    f32 temp_fv1;
    f32 var_fa0;
    f32 var_fv0;
    s32 temp_v1;
    s32 var;
    s32 pad;
    Player_Data3B4 sp44;
    
    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_STATE_Falling;
    }

    var = player_func_7E6C(self, objdata, fsa, &sp44, updateRate, 0x14);
    if (var == 0x11) {
        return FSA_NEXT(PLAYER_STATE_Ledge_Grab_From_Jump);
    }

    if (var == 0xC) {
        var_fv0 = objdata->unk430.unk8 + 30.0f;
        var_fa0 = objdata->unk430.unk4 - 5.0f;
        temp_fv1 = self->srt.transl.y + 26.0f;
        if (var_fv0 <= temp_fv1 && temp_fv1 <= var_fa0) {
            return FSA_NEXT(PLAYER_STATE_26);
        }
    }

    objdata->airState = PLAYER_AIR_STATE_Jumping;
    fsa->flags |= 0x200000;
    player_func_D510(fsa, updateRate);
    switch (self->curModAnimId) {
        case 0x417:
            fsa->animTickDelta = 0.1f;
            gDLL_18_objfsa->vtbl->func7(self, fsa, 1.0f, 1);
            if (self->animProgress > 0.99f) {
                objAnimSet(self, 0x12, 0.0f, 0);
                fsa->unk278 = 2.0f;
                fsa->animTickDelta = 0.0f;
                _bss_8 = 0.5f;
                _bss_8 = 38.4f * _bss_8;
                _bss_4 = 0.0f;
                self->velocity.y = 0.1f * _bss_8;
                _bss_8 = _bss_8 + _bss_8;
                dll_amSfx->Play(self, objdata->unk3B8[0x8], MAX_VOLUME, NULL, NULL, 0, NULL);
                if (_bss_14 != 0) {
                    self->velocity.y *= *_data_8;
                    fsa->unk278 *= *_data_8;
                }
            }
            break;
        case 0x12:
            self->velocity.y += -0.1f * updateRate;
            _bss_4 += updateRate;
            objAnimSetProgress(self, _bss_4 / _bss_8);
            if ((_bss_4 > 10.0f) && (fsa->unk4.unk25C & 0x10)) {
                objAnimSet(self, 0x11, 0.0f, 0);
                fsa->unk278 = 0.0f;
                fsa->unk27C = 0.0f;
                fsa->animTickDelta = 0.045f;
                dll_amSfx->Play(self, objdata->unk898[objAnim_func_80025CD4(fsa->unk4.unk68.unk50[0])], MAX_VOLUME, NULL, NULL, 0, NULL);
                dll_amSfx->Play(self, objdata->unk3B8[0x16], MAX_VOLUME, NULL, NULL, 0, NULL);
            } else {
                if ((_bss_8 + 2.0f) < _bss_4) {
                    return FSA_NEXT(PLAYER_STATE_Falling);
                }
                if ((self->velocity.y < 0.0f) && (fsa->unk4.underwaterDist > 5.0f)) {
                    return FSA_NEXT(PLAYER_STATE_31);
                }
            }
            spA4 = mathSinfInterp(self->srt.yaw);
            spA0 = mathCosfInterp(self->srt.yaw);
            temp_v1 = mathAtan2f(fsa->xAnalogInput, -fsa->yAnalogInput) - fsa->unk324;
            sp9C = mathSinfInterp(temp_v1);
            var_fv0 = mathCosfInterp(temp_v1);
            temp_fv0 = (spA4 * sp9C) + (spA0 * var_fv0);
            var_fa0 = temp_fv0;
            if (temp_fv0 < 0.0f) {
                var_fa0 = -temp_fv0;
            }
            temp_fv0 = var_fa0;
            var_fv0 = fsa->analogInputPower;
            if (var_fv0 < 0.4f) {
                var_fv0 = 0;
            }
            temp_fv0 = (1.0f - temp_fv0) * var_fv0;
            if (fsa->unk32A > 0) {
                temp_fv0 = -temp_fv0;
            }
            fsa->unk27C += (temp_fv0 - fsa->unk27C) * 0.05f * updateRate;
            fsa->unk27C *= 0.98f;
            fsa->unk27C += (temp_fv0 - fsa->unk27C) * 0.015f * updateRate;
            if (fsa->unk27C > 0.3f) {
                fsa->unk27C = 0.3f;
            } else if (fsa->unk27C < -0.3f) {
                fsa->unk27C = -0.3f;
            }
            fsa->unk27C *= 0.99f;
            break;
        case 0x11:
            gDLL_18_objfsa->vtbl->func7(self, fsa, 1.0f, 1);
            self->velocity.y += -0.1f * updateRate;
            if (self->animProgress > 0.99f) {
                self->velocity.y = 0.0f;
                return FSA_NEXT(PLAYER_STATE_Standing);
            }
            break;
        default:
            if (fsa->analogInputPower < *_data_4) {
                _bss_14 = 1;
            } else {
                _bss_14 = 0;
            }
            objAnimSet(self, 0x417, 0.0f, 0);
            break;
    }
    return 0;
}

// offset: 0xCAA8 | func: 69
s32 player_stateFallReset(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data *objdata = self->data;

    // @fake
    if (fsa) {}
    
    fsa->flags |= 0x200000;
    fsa->unk27C = 0.0f;
    if (fsa->enteredAnimState) {
        self->velocity.y = -2.0f;
        dll_amSfx->Play(self, objdata->unk3B8[9], MAX_VOLUME, NULL, NULL, 0, NULL);
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMDROP, TRUE, 0, 0, NULL, 0, Cam_Ease_None);
        objAnimSet(self, 0xA, 0.0f, 0);
    }
    self->velocity.y -= 0.12f * updateRate;
    fsa->unk278 *= 0.98f;
    if (self->curModAnimId == 0xA) {
        fsa->animTickDelta = 0.01f;
    }
    if (fsa->animStateTime > 30) {
        player_Func_4634(self, 9, 0);
    }
    return 0;
}

// offset: 0xCC24 | func: 70
s32 player_stateFalling(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    s32 pad;
    Player_Data* objdata = self->data;
    
    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_STATE_Falling;
    }
    fsa->unk27C = 0.0f;
    fsa->flags |= 0x200000;
    objdata->airState = PLAYER_AIR_STATE_Falling;
    switch (self->curModAnimId) {
    case 0x54: // normal fall
        fsa->animTickDelta = 0.01f;
        if (fsa->unk4.unk25C & 0x10) {
            if (fsa->unk4.unk68.unk50[0] == 8) {
                player_Func_4634(self, 9, 0);
                return FSA_NEXT(PLAYER_STATE_15);
            }
            if ((fsa->prevAnalogInputPower >= 0.42000002f) && (fsa->analogInputPower >= 0.42000002f) && (*_data_6FC <= fsa->speed)) {
                // fall -> walking
                objAnimSet(self, 0x418, 0.0f, 0);
                fsa->animTickDelta = 0.08f;
            } else {
                // fall -> standing
                objAnimSet(self, 0x13, 0.0f, 0);
                fsa->unk278 = 0.0f;
                fsa->unk27C = 0.0f;
                fsa->animTickDelta = 0.035f;
            }
            dll_amSfx->Play(self, objdata->unk898[objAnim_func_80025CD4(fsa->unk4.unk68.unk50[0])], MAX_VOLUME, NULL, NULL, 0, NULL);
            dll_amSfx->Play(self, objdata->unk3B8[0x16], MAX_VOLUME, NULL, NULL, 0, NULL);
        }
        if (fsa->animStateTime > 80) {
            // enter freefall
            dll_amSfx->Play(self, objdata->unk3B8[9], MAX_VOLUME, NULL, NULL, 0, NULL);
            objAnimSet(self, 9, 0.0f, 0);
        }
        self->velocity.y -= 0.1f * updateRate;
        fsa->unk278 *= 0.98f;
        break;
    case 0x13: // fall -> standing
        gDLL_18_objfsa->vtbl->func7(self, fsa, 1.0f, 1);
        self->velocity.y = 0.0f;
        if (self->animProgress > 0.99f) {
            return FSA_NEXT(PLAYER_STATE_Standing);
        }
        objdata->airState = PLAYER_AIR_STATE_Landing;
        break;
    case 0x418: // fall -> walking
        gDLL_18_objfsa->vtbl->func7(self, fsa, 1.0f, 1);
        self->velocity.y = 0.0f;
        if (self->animProgress > 0.99f) {
            if ((fsa->prevAnalogInputPower >= 0.42000002f) && (fsa->analogInputPower >= 0.42000002f) && (*_data_6FC <= fsa->speed)) {
                return FSA_NEXT(PLAYER_STATE_Walking);
            }
            return FSA_NEXT(PLAYER_STATE_Standing);
        }
        objdata->airState = PLAYER_AIR_STATE_Landing;
        break;
    case 9: // freefall 1
        fsa->animTickDelta = 0.02f;
        if (fsa->unk33A != 0) {
            objAnimSet(self, 0xA, 0.0f, 0);
        }
        if (fsa->unk4.floorDist == 0.0f) {
            if (fsa->unk4.unk68.unk50[0] == 8) {
                player_Func_4634(self, 9, 0);
                return FSA_NEXT(PLAYER_STATE_15);
            }
            dll_amSfx->Play(self, SOUND_226_Fall_Impact, MAX_VOLUME, NULL, NULL, 0, NULL);
            objAnimSet(self, 0xB, 0.0f, 0);
            player_AddHealth(self, -4);
        }
        self->velocity.y -= 0.1f * updateRate;
        fsa->unk278 *= 0.98f;
        break;
    case 10: // freefall 2
        fsa->animTickDelta = 0.01f;
        if (fsa->unk4.floorDist == 0.0f) {
            if (fsa->unk4.unk68.unk50[0] == 8) {
                player_Func_4634(self, 9, 0);
                return FSA_NEXT(PLAYER_STATE_15);
            }
            dll_amSfx->Play(self, SOUND_226_Fall_Impact, MAX_VOLUME, NULL, NULL, 0, NULL);
            objAnimSet(self, 0xB, 0.0f, 0);
            player_AddHealth(self, -8);
        }
        if (fsa->animStateTime > 60) {
            player_Func_4634(self, 9, 0);
        }
        self->velocity.y -= 0.1f * updateRate;
        fsa->unk278 *= 0.98f;
        break;
    case 0xB: // rolling land
        fsa->animTickDelta = 0.015f;
        fsa->unk278 = 0.0f;
        if (fsa->unk33A != 0) {
            if (objdata->stats->health > 0) {
                objAnimSet(self, 0xC, 0.0f, 0);
                break;
            }
            player_func_9F1C(self, /*revivingNotAllowed*/TRUE);
            return FSA_NEXT_ASYNC(PLAYER_STATE_14);
        }
        break;
    case 0xC: // rolling land -> get up
        fsa->animTickDelta = 0.004f;
        fsa->unk278 = 0.0f;
        if (fsa->unk33A != 0) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_Standing);
        }
        break;
    default:
        objAnimSet(self, 0x54, 0.0f, 0);
        break;
    }

    if (gDLL_2_Camera->vtbl->get_dll_ID() == DLL_ID_CAMCLIMB) {
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, FALSE, 2, 0, NULL, 0, Cam_Ease_All);
    }

    if ((self->velocity.y < 0.0f) && (fsa->unk4.underwaterDist > 5.0f)) {
        return FSA_NEXT(PLAYER_STATE_31);
    }
    return 0;
}

// offset: 0xD3E4 | func: 71
s32 player_state14(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data *objdata = self->data;

    if (!(fsa->unk4.unk25C & 0x10) && (fsa->unk4.underwaterDist > 5.0f)) {
        return FSA_NEXT(PLAYER_STATE_31);
    }

    fsa->unk341 = 3;

    if (objdata->stats->health > 0) {
        objAnimSet(self, 0xC, 0.0f, 0);
        return FSA_NEXT_ASYNC(PLAYER_STATE_Falling);
    }
    return 0;
}

// offset: 0xD480 | func: 72
s32 player_state15(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    if (!(fsa->unk4.unk25C & 0x10) && (fsa->unk4.underwaterDist > 5.0f)) {
        return FSA_NEXT(PLAYER_STATE_31);
    }

    player_func_A024(self, fsa);
    fsa->flags |= 0x200000;
    return 0;
}

// offset: 0xD510 | func: 73
static void player_func_D510(ObjFSA_Data* fsa, f32 updateRate) {
    f32 tValue;

    if (fsa->analogInputPower < 0.05f) {
        fsa->unk328 = 0;
        fsa->unk32A = 0;
        fsa->analogInputPower = 0.0f;
    }

    tValue = (fsa->analogInputPower - 0.4f) / 0.6f;
    if (tValue < 0.0f) {
        tValue = 0.0f;
    }
    if (tValue > 1.0f) {
        tValue = 1.0f;
    }

    fsa->speed += (((tValue * 1.6f) - fsa->speed) / fsa->unk2B0) * updateRate;
    if (fsa->speed > 1.65f) {
        fsa->speed = 1.65f;
    }
}

// offset: 0xD5F0 | func: 74
s32 player_stateLedgeGrabFromJump(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;

    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_STATE_Ledge_Grab_From_Jump;
    }
    {
        s32 nextState = player_state22(self, fsa, updateRate);
        if (nextState) { return nextState; }
    }
    self->velocity.y = 0;
    if (self->curModAnimId == 0x419) {
        if (fsa->unk33A != 0) {
            _bss_200 = 3;
            gDLL_2_Camera->vtbl->reposition_player(self->srt.transl.x, objdata->unk490.unk10, self->srt.transl.z);
            return FSA_NEXT_ASYNC(PLAYER_STATE_Ledge_Grab_Holding);
        }
    } else {
        objAnimSet(self, 0x419, 0, 1);
        self->srt.yaw = mathAtan2f(objdata->unk490.unk1C.x, objdata->unk490.unk1C.z); 
        self->srt.transl.x = objdata->unk490.unk2C.x;
        self->srt.transl.y = objdata->unk490.unk4;
        self->srt.transl.z = objdata->unk490.unk2C.z;
        objdata->unk490.unkC = objdata->unk490.unk2C.x;
        objdata->unk490.unk10 = (objdata->unk490.unk4 - 26.0f);
        objdata->unk490.unk14 = objdata->unk490.unk2C.z;
        fsa->animTickDelta = 0.04f;
    }
    gDLL_2_Camera->vtbl->reposition_player(self->srt.transl.x, objdata->unk490.unk10, self->srt.transl.z);
    return 0;
}

typedef struct {
    AttentionCam_Params unk0;
    s32 pad;
    f32 unk8;
    f32 unkC;
    f32 unk10;
} UnkStruct_D788;

// offset: 0xD788 | func: 75
s32 player_stateLedgeGrabStart(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    s32 nextState;
    s32 var_v0;
    UnkStruct_D788 sp44;
    Player_Data* objdata = self->data;

    if (fsa->enteredAnimState != 0) {
        dll_amSfx->Play(self, objdata->unk3B8[0x17], MAX_VOLUME, NULL, NULL, 0, NULL);
        fsa->unk270 = PLAYER_STATE_Ledge_Grab_Start;
    }
    objdata->unk7FC = 0;
    goto dummy_label_21840; dummy_label_21840: ;
    nextState = player_state22(self, fsa, updateRate);
    if (nextState != 0) {
        return nextState;
    }
    self->velocity.y = 0.0f;
    sp44.unk10 = objdata->unk490.unk2C.x;
    sp44.unk8 = objdata->unk490.unk2C.z;
    switch (self->curModAnimId) {
    case 0xD:
        sp44.unkC = objdata->unk490.unk4 + ((objdata->unk490.unk10 - objdata->unk490.unk4) * self->animProgress);
        gDLL_18_objfsa->vtbl->func9(self, fsa, updateRate, 0.2f);
        if (fsa->unk33A != 0) {
            objAnimSet(self, _data_564[12], 0.0f, 0);
            fsa->animTickDelta = 0.021f;
            sp44.unk0.endThresholdDegrees = 0;
            sp44.unk0.playWhooshSound = FALSE;
            sp44.unk0.doIntersectCheck = TRUE;
        }
        break;
    case 0x22:
        sp44.unkC = objdata->unk490.unk4 + ((objdata->unk490.unk10 - objdata->unk490.unk4) * self->animProgress);
        gDLL_18_objfsa->vtbl->func9(self, fsa, updateRate, 0.2f);
        if (fsa->unk33A != 0) {
            objAnimSet(self, _data_564[13], 0.0f, 0);
            fsa->animTickDelta = 0.021f;
            sp44.unk0.endThresholdDegrees = 0;
            sp44.unk0.playWhooshSound = FALSE;
            sp44.unk0.doIntersectCheck = TRUE;
        }
        break;
    case 0x4F:
    case 0x50:
        sp44.unkC = objdata->unk490.unk10;
        gDLL_18_objfsa->vtbl->func9(self, fsa, updateRate, 0.2f);
        gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 2);
        if (fsa->unk33A != 0) {
            _bss_200 = 3;
            gDLL_2_Camera->vtbl->reposition_player(sp44.unk10, sp44.unkC, sp44.unk8);
            return FSA_NEXT_ASYNC(PLAYER_STATE_Ledge_Grab_Holding);
        }
        break;
    default:
        nextState = mathAtan2f(objdata->unk490.unk1C.x, objdata->unk490.unk1C.z) - self->srt.yaw;
        CIRCLE_WRAP(nextState)
        if (objdata->unk490.unk47 == 1) {
            var_v0 = 0xA;
        } else {
            var_v0 = 0xB;
        }
        self->srt.yaw += nextState;
        self->srt.transl.f[1] = objdata->unk490.unk4;
        objAnimSet(self, _data_564[var_v0], 0.0f, 4);
        fsa->animTickDelta = 0.033f;
        fsa->unk2EC.x = ((objdata->unk490.unk2C.x - self->srt.transl.f[0]) + (objdata->unk490.unk1C.x * 0.5f));
        fsa->unk2EC.y = 0.0f;
        fsa->unk2EC.z = ((objdata->unk490.unk2C.z - self->srt.transl.f[2]) + (objdata->unk490.unk1C.z * 0.5f));
        fsa->unk2A4 = 0.0f;
        objdata->unk490.unkC = objdata->unk490.unk2C.x;
        objdata->unk490.unk10 = (objdata->unk490.unk4 - 26.0f);
        objdata->unk490.unk14 = objdata->unk490.unk2C.z;
        sp44.unkC = objdata->unk490.unk4;
        // @bug: sp44.unk0 is uninitialized
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_ATTENTIONCAM, TRUE, 0, sizeof(sp44.unk0), &sp44.unk0, 0, Cam_Ease_All);
        break;
    }

    objdata->unk8BD |= 4;
    gDLL_2_Camera->vtbl->reposition_player(sp44.unk10, sp44.unkC, sp44.unk8);
    return 0;
}

// offset: 0xDC10 | func: 76
s32 player_stateLedgeClimbOver(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata;
    f32 var_fa0;
    f32 var_fv0;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 var_fv1;
    s32 pad;

    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_STATE_Ledge_Climb_Over;
    }
    objdata = self->data;
    {
        s32 nextState = player_state22(self, fsa, updateRate);
        if (nextState) { return nextState; }
    }
    self->velocity.y = 0.0f;
    switch (_bss_200) {
        case 0xE:
        case 0x12:
        case 0x16:
        case 0x1A:
            if (fsa->unk308 & 1) {
                dll_amSfx->Play(self, objdata->unk3B8[mathRnd(10, 11)], MAX_VOLUME, NULL, NULL, 0, NULL);
            }
            if (fsa->unk33A != 0) {
                self->globalPosition.x = objdata->unk7EC.x;
                self->globalPosition.y = objdata->unk490.unk4;
                self->globalPosition.z = objdata->unk7EC.z;
                camInverseTransformPointByObject(
                    self->globalPosition.x, self->globalPosition.y, self->globalPosition.z, 
                    &self->srt.transl.x, &self->srt.transl.y, &self->srt.transl.z, 
                    self->parent);
                self->curModAnimIdLayered = -1;
                player_func_7260(self, objdata);
                objAnimSet(self, *objdata->modAnims, 0.0f, 1);
                return FSA_NEXT(PLAYER_STATE_Standing);
            }
            break;
        default:
            if (objdata->unk490.unk46 == 6) {
                if (_bss_1B0[4] <= objdata->unk490.unk0) {
                    _bss_200 = 0xE;
                    var_fa0 = _bss_1B0[5];
                    var_fv1 = _bss_1B0[4];
                    fsa->animTickDelta = 0.009f;
                } else if (_bss_1B0[8] <= objdata->unk490.unk0) {
                    _bss_200 = 0x16;
                    var_fa0 = _bss_1B0[9];
                    var_fv1 = _bss_1B0[8];
                    fsa->animTickDelta = 0.011f;
                } else {
                    _bss_200 = 0x12;
                    var_fv1 = _bss_1B0[6];
                    var_fa0 = _bss_1B0[7];
                    fsa->animTickDelta = 0.014f;
                }
            } else {
                _bss_200 = 0x1A;
                var_fv1 = _bss_1B0[10];
                var_fa0 = _bss_1B0[11];
                fsa->animTickDelta = 0.01f;
            }
            var_fv0 = ((objdata->unk490.unk0 - var_fv1) / (var_fa0 - var_fv1));
            var_fv0 *= 1023.0f;
            if (var_fv0 < 0.0f) {
                var_fv0 = 0.0f;
            } else if (var_fv0 > 1023.0f) {
                var_fv0 = 1023.0f;
            }
            objdata->unk490.unk44 = var_fv0;
            player_func_8AE0(self, _data_564[_bss_200 + 0], _data_564[_bss_200 + 2], &objdata->unk490.unk38, &objdata->unk490.unk1C, 0.0f, fsa->animTickDelta, 2, 9);
            player_func_8AE0(self, _data_564[_bss_200 + 0], _data_564[_bss_200 + 1], &objdata->unk490.unk38, &objdata->unk490.unk1C, 0.0f, fsa->animTickDelta, 2, 0x34);
            player_func_8AE0(self, _data_564[_bss_200 + 2], _data_564[_bss_200 + 3], &objdata->unk490.unk38, &objdata->unk490.unk1C, 0.0f, fsa->animTickDelta, 2, 0x1A);
            self->srt.yaw = mathAtan2f(objdata->unk490.unk1C.x, objdata->unk490.unk1C.z);
            self->srt.transl.x = objdata->unk490.unk2C.x;
            self->srt.transl.z = objdata->unk490.unk2C.z;
            player_func_7260(self, objdata);
            break;
    }
    objAnim_func_80024DD0(self, 0, 2, 0);
    objAnim_func_80024DD0(self, 1, 2, 0);
    objAnim_func_80024DD0(self, 1, 0, objdata->unk490.unk44);
    objAnimAdvanceLayered(self, fsa->animTickDelta, updateRate, 0);
    sp60 = objdata->unk7EC.x;
    sp5C = self->srt.transl.y;
    sp5C += (objdata->unk490.unk4 - self->srt.transl.y) * self->animProgress;
    sp58 = objdata->unk7EC.z;
    gDLL_2_Camera->vtbl->reposition_player(sp60, sp5C, sp58);
    shadowsSetCustomObjPos(self, sp60, sp5C, sp58);
    return 0;
}

// offset: 0xE14C | func: 77
s32 player_stateLedgeGrabHolding(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    f32 temp_fa0;
    f32 temp_ft1;
    f32 temp_fv0;
    Vec3f sp88;
    Vec3f sp7C;
    Vec3f sp70;
    f32 sp6C;
    f32 sp68;
    f32 temp_fv1;
    s16 pad;
    s16 sp60;
    s16 sp5E;
    ModelInstance* sp58;
    Player_Data* objdata;
    Vec3f sp48;
    u8 sp47;

    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_STATE_Ledge_Grab_Holding;
        self->velocity.y = 0.0f;
    }
    objdata = self->data;
    objdata->unk7FC = 0.0f;
    sp58 = self->modelInsts[self->modelInstIdx];
    {
        s32 nextState = player_state22(self, fsa, updateRate);
        if (nextState) { return nextState; }
    }
    // @fake
    if ((_bss_200 && _bss_200) && _bss_200) {}
    _bss_202 = _bss_200;
    sp5E = 0;
    sp47 = 0;
    switch (_bss_200) {
    case 0:
        if (fsa->unk33A != 0) {
            self->globalPosition.x = objdata->unk7EC.x;
            self->globalPosition.y = objdata->unk7EC.y;
            self->globalPosition.z = objdata->unk7EC.z;
            camInverseTransformPointByObject(
                self->globalPosition.x, self->globalPosition.y, self->globalPosition.z, 
                &self->srt.transl.x, &self->srt.transl.y, &self->srt.transl.z, 
                self->parent);
            objAnimSet(self, _data_564[2], 0.0f, 1);
            fsa->animTickDelta = 0.01f;
            _bss_202 = _bss_200 = 2;
            mod_func_8001A3FC(sp58, 0, 0, 0.0f, self->srt.scale, &sp7C, &sp60);
            self->srt.transl.y -= sp7C.y;
            temp_fa0 = _bss_1B0[2] + (objdata->unk490.unk4 - objdata->unk7EC.y);
            temp_fa0 = -temp_fa0 * -0.3f;
            if (temp_fa0 >= 0.0f) {
                self->velocity.y = sqrtf(temp_fa0);
            } else {
                self->velocity.y = 0.0f;
            }

            sp48.f[0] = _bss_1F8[0] * objdata->unk490.unk1C.x;
            sp48.f[1] = _bss_1F8[0] * objdata->unk490.unk1C.y;
            sp48.f[2] = _bss_1F8[0] * objdata->unk490.unk1C.z;
            sp70.f[0] = sp48.f[0] + objdata->unk490.unk2C.f[0];
            sp70.f[1] = sp48.f[1] + objdata->unk490.unk2C.f[1];
            sp70.f[2] = sp48.f[2] + objdata->unk490.unk2C.f[2];
            fsa->unk2EC.y = 0.0f;
            fsa->unk2EC.x = objdata->unk490.unk2C.x - self->srt.transl.x;
            fsa->unk2EC.z = objdata->unk490.unk2C.z - self->srt.transl.z;
            _bss_204 = self->srt.transl.x;
            _bss_208 = self->srt.transl.z;
            dll_amSfx->Play(self, objdata->unk3B8[8], MAX_VOLUME, NULL, NULL, 0, NULL);
        } else {
            gDLL_18_objfsa->vtbl->func10(self, fsa, updateRate, 0.1f);
        }
        gDLL_2_Camera->vtbl->reposition_player(objdata->unk490.unkC, objdata->unk490.unk10, objdata->unk490.unk14);
        break;
    case 2:
        temp_fa0 = _bss_1B0[2] + objdata->unk490.unk4;
        self->velocity.y += -0.15f * updateRate;
        sp68 = (objdata->unk7EC.y - objdata->unk490.unk8) / (temp_fa0 - objdata->unk490.unk8);
        if (sp68 < 0.0f) {
            sp68 = 0.0f;
        } else if (sp68 > 1.0f) {
            sp68 = 1.0f;
        }
        self->srt.transl.x = (fsa->unk2EC.x * sp68) + _bss_204;
        self->srt.transl.z = (fsa->unk2EC.z * sp68) + _bss_208;
        if (temp_fa0 <= objdata->unk7EC.y) {
            _bss_200 = 3;
            sp47 = 1;
            sp6C = 0.035f;
            self->srt.transl.y = objdata->unk490.unk4;
            self->velocity.y = 0.0f;
        }
        objdata->unk490.unk10 += (self->srt.transl.y - objdata->unk490.unk10) * 0.02f * updateRate;
        gDLL_2_Camera->vtbl->reposition_player(objdata->unk490.unkC, objdata->unk490.unk10, objdata->unk490.unk14);
        shadowsSetCustomObjPos(self, objdata->unk490.unkC, objdata->unk490.unk10, objdata->unk490.unk14);
        break;
    case 3:
        if (fsa->unk33A != 0) {
            temp_fv0 = fsa->yAnalogInput;
            if (temp_fv0 > 5.0f) {
                _bss_200 = 5;
                sp6C = 0.014f;
                dll_amSfx->Play(self, objdata->unk3B8[mathRnd(10, 11)], MAX_VOLUME, NULL, NULL, 0, NULL);
            } else {
                if ((temp_fv0 < -5.0f) && (objdata->unk490.unk46 != 0x11)) {
                    return FSA_NEXT(PLAYER_STATE_Ledge_Grab_Let_Go);
                }
                _bss_200 = 6;
                sp6C = 0.008f;
            }
        }
        gDLL_2_Camera->vtbl->reposition_player(objdata->unk490.unkC, objdata->unk490.unk10, objdata->unk490.unk14);
        shadowsSetCustomObjPos(self, objdata->unk490.unkC, objdata->unk490.unk10, objdata->unk490.unk14);
        break;
    case 6:
        if (fsa->yAnalogInput > 5.0f) {
            _bss_200 = 5;
            sp6C = 0.014f;
            dll_amSfx->Play(self, objdata->unk3B8[mathRnd(10, 11)], MAX_VOLUME, NULL, NULL, 0, NULL);
        } else if ((fsa->yAnalogInput < -5.0f) && (objdata->unk490.unk46 != 17)) {
            return FSA_NEXT(PLAYER_STATE_Ledge_Grab_Let_Go);
        }
        gDLL_2_Camera->vtbl->reposition_player(objdata->unk490.unkC, objdata->unk490.unk10, objdata->unk490.unk14);
        shadowsSetCustomObjPos(self, objdata->unk490.unkC, objdata->unk490.unk10, objdata->unk490.unk14);
        break;
    case 5:
        if (fsa->unk33A != 0) {
            self->globalPosition.x = objdata->unk7EC.x;
            self->globalPosition.z = objdata->unk7EC.z;
            camInverseTransformPointByObject(
                self->globalPosition.x, 0.0f, self->globalPosition.z, 
                &self->srt.transl.x, &sp68, &self->srt.transl.z, 
                self->parent);
            player_func_7260(self, objdata);
            objAnimSet(self, *objdata->modAnims, 0.0f, 1);
            return FSA_NEXT(PLAYER_STATE_Standing);
        }
        sp88.z = objdata->unk490.unkC + ((self->srt.transl.x - objdata->unk490.unkC) * self->animProgress);
        sp88.y = objdata->unk490.unk10 + ((objdata->unk490.unk4 - objdata->unk490.unk10) * self->animProgress);
        sp88.x = objdata->unk490.unk14 + ((self->srt.transl.z - objdata->unk490.unk14) * self->animProgress);
        gDLL_2_Camera->vtbl->reposition_player(sp88.z, sp88.y, sp88.x);
        shadowsSetCustomObjPos(self, sp88.z, sp88.y, sp88.x);
        break;
    default:
        self->velocity.y = 0.0f;
        temp_fv0 = (1.0f - ((objdata->unk490.unk0 - 32.0f) / 32));
        sp5E = temp_fv0 * 1023.0f;
        _bss_200 = 0;
        sp6C = 0.029f;
        fsa->unk2F8 = mathAtan2f(objdata->unk490.unk1C.x, objdata->unk490.unk1C.z) - self->srt.yaw;
        if (fsa->unk2F8 > 32768.0f) {
            fsa->unk2F8 += -65535.0f;
        }
        if (fsa->unk2F8 < -32768.0f) {
            fsa->unk2F8 += 65535.0f;
        }
        fsa->unk2A0 = 0.0f;
        objdata->unk490.unkC = self->srt.transl.x;
        objdata->unk490.unk10 = self->srt.transl.y;
        objdata->unk490.unk14 = self->srt.transl.z;
        break;
    }
    if (_bss_202 != _bss_200) {
        objAnimSet(self, _data_564[_bss_200], 0.0f, sp47);
        if (sp5E != 0) {
            objAnimSetBlend(self, _data_564[_bss_200 + 1], sp5E);
        }
        fsa->animTickDelta = sp6C;
    }
    player_func_7260(self, objdata);
    return 0;
}

// offset: 0xEB1C | func: 78
s32 player_stateLedgeGrabLetGo(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata;
    ModelInstance* modelInstance;
    f32 sp7C;
    f32 temp_fa0;
    Vec3f sp6C;
    f32 temp_fa0_2;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 temp_fa1;
    s16 sp52[3];
    f32 temp_fv0;
    f32 temp_fv1;
    f32 var_fv1;

    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_STATE_Ledge_Grab_Let_Go;
        fsa->animExitAction = player_func_EF8C;
        _bss_200 = -1;
    }
    objdata = self->data;
    modelInstance = self->modelInsts[self->modelInstIdx];
    {
        s32 nextState = player_state22(self, fsa, updateRate);
        if (nextState) {
            return nextState;
        }
        nextState = player_state9(self, fsa, updateRate);
        if (nextState != 0) {
            return nextState;
        }
    }
    if (!(fsa->unk4.unk25C & 0x10) && (fsa->unk4.underwaterDist > 5.0f)) {
        return FSA_NEXT(PLAYER_STATE_31);
    }
    sp52[1] = 0;
    _bss_202 = _bss_200;
    temp_fv1 = objdata->unk7EC.x;
    sp64 = temp_fv1;
    temp_fa0 = objdata->unk7EC.z;
    sp5C = temp_fa0;
    switch (_bss_200) {
    default:
        _bss_200 = 7;
        sp7C = 0.03f;
        sp60 = objdata->unk490.unk10;
        break;
    case 7:
        temp_fv0 = 1.0f - self->animProgress;
        sp64 += (objdata->unk490.unk2C.x - sp64) * temp_fv0;
        sp60 = objdata->unk490.unk10;
        sp5C += (objdata->unk490.unk2C.z - sp5C) * temp_fv0;
        if (fsa->unk33A != 0) {
            self->globalPosition.x = temp_fv1;
            // @fake
            if (1) {}
            self->globalPosition.y = objdata->unk7EC.y;
            self->globalPosition.z = objdata->unk7EC.z;
            camInverseTransformPointByObject(self->globalPosition.x, self->globalPosition.y, self->globalPosition.z, &self->srt.transl.x, &self->srt.transl.f[1], &self->srt.transl.f[2], self->parent);
            objAnimSet(self, _data_564[8], 0.0f, 1);
            fsa->animTickDelta = 0.02f;
            _bss_202 = _bss_200 = 8;
            mod_func_8001A3FC(modelInstance, 0, 0, 0.0f, self->srt.scale, &sp6C, &sp52[2]);
            self->srt.transl.y -= sp6C.y;
            self->velocity.y = -2.0f;
            objdata->unk490.unk18 = 1.0f;
        }
        break;
    case 8:
        fsa->unk4.mode = 2;
        objdata->unk490.unk18 -= 0.05f * updateRate;
        if (objdata->unk490.unk18 < 0.0f) {
            objdata->unk490.unk18 = 0.0f;
        }
        temp_fv0 = self->srt.transl.y;
        sp60 = temp_fv0;
        sp60 += ((objdata->unk490.unk10 - temp_fv0) * objdata->unk490.unk18);
        self->velocity.y += -0.05f * updateRate;
        temp_fa1 = (_bss_1B0[3] + fsa->unk4.floorY);
        if (temp_fv0 <= temp_fa1) {
            objdata->unk490.unk10 = sp60;
            _bss_200 = 9;
            sp52[1] = 1;
            sp7C = 0.027f;
            self->srt.transl.y = fsa->unk4.floorY;
            self->velocity.y = 0.0f;
        }
        break;
    case 9:
        var_fv1 = self->animProgress;
        if (self->animProgress > 0.8f) {
            var_fv1 = 0.8f;
        }
        var_fv1 /= 0.8f;

        // @fake
        temp_fa1 = self->srt.transl.y;
        sp60 = self->srt.transl.y;
        sp60 += ((objdata->unk490.unk10 - sp60) * (1.0f - var_fv1));
        if (self->animProgress > 0.95f) {
            return FSA_NEXT(PLAYER_STATE_Standing);
        }
        break;
    }

    gDLL_2_Camera->vtbl->reposition_player(sp64, sp60, sp5C);
    if (_bss_202 != _bss_200) {
        objAnimSet(self, _data_564[_bss_200], 0.0f, sp52[1]);
        fsa->animTickDelta = sp7C;
    }
    player_func_7260(self, objdata);
    return 0;
}

// offset: 0xEF8C | func: 79
static void player_func_EF8C(Object *player, ObjFSA_Data *fsa) {

}

// offset: 0xEF9C | func: 80
s32 player_state21(Object* self, ObjFSA_Data *fsa, f32 updateRate) {
    return 0;
}

// offset: 0xEFB4 | func: 81
static s32 player_state22(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;

    objdata->flags &= ~2;
    fsa->unk4.mode = 0;
    fsa->unk278 = 0.0f;
    fsa->unk27C = 0.0f;
    fsa->flags |= 0x200000;
    self->velocity.x = 0.0f;
    self->velocity.z = 0.0f;

    return 0;
}

// offset: 0xF00C | func: 82
s32 player_stateLadderGetOn(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    f32 pad;
    f32 var_fv1;
    s32 spA4;
    Player_Data* objdata = self->data;
    s32 var_t0;
    s32 var_t0_2;
    s32 var_v1;
    s16 pad_sp92;
    s16 sp90;
    Vec3f sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    Vec3f sp6C;
    Vec4f sp5C;
    s16* var_v0;

    {
        s32 nextState = player_state22(self, fsa, updateRate);
        if (nextState) { return nextState; }
    }
    self->velocity.y = 0.0f;
    spA4 = objdata->unk3CC.unk0 != 1;
    if (spA4) {
        fsa->animTickDelta = 0.01f;
    } else {
        fsa->animTickDelta = 0.014f;
    }
    if (fsa->unk308 & 0x80) {
        dll_amSfx->Play(self, objdata->unk3B8[mathRnd(10, 14)], MAX_VOLUME, NULL, NULL, 0, NULL);
    }
    if (fsa->unk308 & 1) {
        dll_amSfx->Play(self, SOUND_B1C_Ladder_Climb_A, MAX_VOLUME, NULL, NULL, 0, NULL);
    }
    if (fsa->enteredAnimState != 0) {
        objdata->unk8A9 = 1;
        fsa->unk278 = 0.0f;
        fsa->unk27C = 0.0f;
        fsa->unk270 = PLAYER_STATE_Ladder_Get_On;
        fsa->animExitAction = player_func_12514;
        sp5C.y = 0.0f;
        if (spA4 != 0) {
            sp5C.x = -objdata->unk3CC.unk28.x;
            sp5C.z = -objdata->unk3CC.unk28.z;
            sp5C.w = -objdata->unk3CC.unk28.w;
        } else {
            sp5C.x = objdata->unk3CC.unk28.x;
            sp5C.z = objdata->unk3CC.unk28.z;
            sp5C.w = objdata->unk3CC.unk28.w;
        }
        var_v1 = mathAtan2f(sp5C.x, sp5C.z) - self->srt.yaw;
        CIRCLE_WRAP(var_v1)
        self->srt.yaw += var_v1;
        objdata->unk3CC.unk20 = self->srt.transl.x;
        objdata->unk3CC.unk24 = self->srt.transl.z;
        self->srt.transl.x = objdata->unk3CC.unk48.x;
        self->srt.transl.z = objdata->unk3CC.unk48.z;
        if (objdata->unk3CC.unk18 >= 0.0f) {
            var_t0 = 0;
        } else {
            var_t0 = 4;
        }
        if (spA4 != 0) {
            var_v0 = _data_6E0;
        } else {
            var_v0 = _data_6D0;
        }
        objdata->unk42C = player_func_8AE0(self, var_v0[var_t0], var_v0[var_t0 + 2], &objdata->unk3CC.unk54, &sp5C, 0.0f, fsa->animTickDelta, 2, 9);
        var_t0_2 = 0x34;
        if (spA4 != 0) {
            var_t0_2 = 0x74;
        }
        player_func_8AE0(self, var_v0[var_t0], var_v0[var_t0 + 1], &objdata->unk3CC.unk54, &objdata->unk3CC.unk38, 0.0f, fsa->animTickDelta, 0, var_t0_2);
        player_func_8AE0(self, var_v0[var_t0 + 2], var_v0[var_t0 + 3], &objdata->unk3CC.unk54, &objdata->unk3CC.unk38, 0.0f, fsa->animTickDelta, 0, 0x1A);
        objdata->unk3CC.unk10 = (objdata->unk3CC.unk8 + (objdata->unk3CC.unkC * objdata->unk3CC.unk0));
        objdata->unk3CC.unk14 = self->srt.transl.y;
        mod_func_8001A3FC(self->modelInsts[self->modelInstIdx], 0, 0, 1.0f, self->srt.scale, &sp84, &sp90);
        _bss_204 = sp84.f[1] + self->srt.transl.y;
        _bss_208 = _bss_1B0[1] + objdata->unk3CC.unk10;
        sp6C.x = objdata->unk3CC.unk4;
        sp6C.y = objdata->unk3CC.unk8;
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMCLIMB, TRUE, 1, 8, &sp6C, 0, Cam_Ease_None);
    } else if (self->animProgress > 0.9f) {
        objAnimAdvanceLayered(self, fsa->animTickDelta, updateRate, 0);
        return FSA_NEXT(PLAYER_STATE_Ladder_Climbing);
    }
    if (self->animProgress >= 0.7f) {
        var_fv1 = ((self->animProgress * 1.052f) - 0.7f) * 3.333f;
        if (var_fv1 > 1.0f) {
            var_fv1 = 1.0f;
        } else if (var_fv1 < 0.0f) {
            var_fv1 = 0.0f;
        }
        self->srt.transl.y = objdata->unk3CC.unk14 + ((_bss_208 - _bss_204) * var_fv1);
    }
    objAnim_func_80024DD0(self, 0, 2, 0);
    objAnim_func_80024DD0(self, 1, 2, 0);
    objAnim_func_80024DD0(self, 1, 0, objdata->unk42C);
    objAnimAdvanceLayered(self, fsa->animTickDelta, updateRate, 0);
    sp80 = objdata->unk3CC.unk20 + ((self->srt.transl.x - objdata->unk3CC.unk20) * self->animProgress);
    sp7C = self->srt.transl.y + ((objdata->unk3CC.unk10 - self->srt.transl.y) * self->animProgress);
    sp78 = objdata->unk3CC.unk24 + ((self->srt.transl.z - objdata->unk3CC.unk24) * self->animProgress);
    gDLL_2_Camera->vtbl->reposition_player(self->srt.transl.x, sp7C, self->srt.transl.z);
    shadowsSetCustomObjPos(self, sp80, sp7C, sp78);
    player_func_7260(self, self->data);
    return 0;
}

// offset: 0xF690 | func: 83
s32 player_stateLadderClimbing(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    f32 sp9C;
    f32 sp98;
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    Vec3f sp78;
    Vec3f sp6C;
    Player_Data* objdata = self->data;
    f32 temp_fa0;
    ModelInstance* sp60;
    f32 temp_fv0;
    f32 temp_fv1;
    s16 pad_sp56;
    s16 sp54;
    s16 temp_v0_2;
    s16 var_v1;
    s32 temp_v0_3;

    if (fsa->enteredAnimState != 0) {
        objdata->unk8A9 = 1;
        temp_v0_2 = self->curModAnimId;
        if ((temp_v0_2 == *_data_5B0) || (temp_v0_2 == *_data_5B8)) {
            _bss_200 = 8;
        } else {
            _bss_200 = 9;
        }
        fsa->unk270 = PLAYER_STATE_Falling;
        fsa->animExitAction = player_func_12514;
    }
    {
        s32 nextState = player_state22(self, fsa, updateRate);
        if (nextState) { return nextState; }
    }
    if ((fsa->unk4.underwaterDist > 25.0f) && (fsa->unk4.floorDist < 100.0f)) {
        return FSA_NEXT(PLAYER_STATE_Swim_Treading_In_Place);
    }
    self->velocity.y = 0.0f;
    sp9C = fsa->yAnalogInput / 60.0f;
    if (sp9C < 0.0f) {
        sp9C = -sp9C;
    }
    if (sp9C < 0.1f) {
        sp9C = 0.1f;
    }
    if (sp9C > 1.0f) {
        sp9C = 1.0f;
    }
    sp60 = self->modelInsts[self->modelInstIdx];
    sp98 = 0.0f;
    sp94 = fsa->animTickDelta;
    _bss_202 = _bss_200;
    if (fsa->unk308 & 1) {
        dll_amSfx->Play(self, SOUND_B1C_Ladder_Climb_A, MAX_VOLUME, NULL, NULL, 0, NULL);
    }
    switch (_bss_200) {
    case 8:
    case 9:
    case 12:
    case 13:
        self->srt.transl.y = objdata->unk3CC.unk10;
        self->curModAnimIdLayered = -1;
        objdata->unk3CC.unk2 = 0;
        objdata->unk3CC.unk14 = objdata->unk3CC.unk10;
        sp94 = 0.0f;
        if (_bss_200 & 1) {
            _bss_200 = 1;
        } else {
            _bss_200 = 0;
        }
        break;
    case 6:
    case 7:
        if (fsa->unk308 & 0x80) {
            dll_amSfx->Play(self, objdata->unk3B8[mathRnd(10, 14)], MAX_VOLUME, NULL, NULL, 0, NULL);
        }
        if (fsa->unk33A != 0) {
            self->srt.transl.y = objdata->unk3CC.unk4;
        } else {
            mod_func_8001A3FC(sp60, 0, 0, 0, self->srt.scale, &sp78, &sp54);
            mod_func_8001A3FC(sp60, 0, 0, 1, self->srt.scale, &sp6C, &sp54);
            temp_fv1 = sp78.y + _bss_204;
            temp_fa0 = _bss_208 - (sp6C.y - sp78.y);
            self->srt.transl.y = ((temp_fa0 - temp_fv1) * self->animProgress) + _bss_204;
        }
        /* fallthrough */
    case 10:
    case 11:
        if (fsa->unk33A != 0) {
            self->globalPosition.x = objdata->unk7EC.x;
            self->globalPosition.z = objdata->unk7EC.z;
            camInverseTransformPointByObject(self->globalPosition.x, 0.0f, self->globalPosition.z, &self->srt.transl.x, &sp84, &self->srt.transl.z, self->parent);
            player_func_7260(self, objdata);
            objAnimSet(self, *objdata->modAnims, 0.0f, 1);
            return FSA_NEXT_ASYNC(PLAYER_STATE_Standing);
        }
        break;
    case 4:
    case 5:
        if (fsa->yAnalogInput > 5.0f) {
            goto dummy_label_201559; dummy_label_201559: ;
            objAnimSetProgress(self, 0.0f);
        } else if (fsa->yAnalogInput < -5.0f) {
            goto dummy_label_201558; dummy_label_201558: ;
            objAnimSetProgress(self, 0.0f);
        } else if ((fsa->unk310 & 0x8000) && (objdata->unk3CC.unk0 >= 4)) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_Ladder_Slide_Down);
        } else {
            break;
        }
        /* fallthrough */
    default:
        if (fsa->unk308 & 0x80) {
            dll_amSfx->Play(self, SOUND_B1D_Ladder_Climb_B, MAX_VOLUME, NULL, NULL, 0, NULL);
        }
        if ((fsa->unk310 & 0x8000) && (objdata->unk3CC.unk0 >= 4)) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_Ladder_Slide_Down);
        }
        if (self->animProgress == 1.0f) {
            if (fsa->yAnalogInput < -5.0f) {
                objdata->unk3CC.unk2 = 0;
                sp94 = -((sp9C * 0.01f) + 0.025f);
                if (_bss_200 < 2) {
                    _bss_200 += 2;
                    sp98 = 0.99f;
                }
            } else {
                objdata->unk3CC.unk0 += 1;
                objdata->unk3CC.unk2 = 1;
                sp94 = 0.0f;
                if (_bss_200 < 2) {
                    _bss_200 ^= 1;
                }
                objdata->unk3CC.unk14 = self->srt.transl.y + objdata->unk3CC.unk1C;
                objdata->unk3CC.unk10 = objdata->unk3CC.unk8 + (objdata->unk3CC.unk0 * objdata->unk3CC.unkC);
                self->srt.transl.y = objdata->unk3CC.unk14;
            }
        }
        if (self->animProgress == 0.0f) {
            if (fsa->yAnalogInput > 5.0f) {
                objdata->unk3CC.unk2 = 1;
                sp98 = 0.0f;
                if (objdata->unk3CC.unk0 >= (objdata->unk3CC.unk1 - 3)) {
                    sp94 = 0.011f;
                    if (_bss_200 & 1) {
                        _bss_200 = 7;
                    } else {
                        _bss_200 = 6;
                    }
                    _bss_204 = self->srt.transl.y;
                    _bss_208 = *_bss_1B0 + objdata->unk3CC.unk4;
                    gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, FALSE, 1, 0, NULL, 30, Cam_Ease_All);
                    break;
                }
                sp94 = (sp9C * 0.012f) + 0.025f;
                if (_bss_200 >= 2) {
                    if (_bss_200 & 1) {
                        _bss_200 = 1;
                    } else {
                        _bss_200 = 0;
                    }
                }
            } else if (fsa->yAnalogInput < -5.0f) {
                objdata->unk3CC.unk2 = 0;
                objdata->unk3CC.unk0 -= 1;
                if (objdata->unk3CC.unk0 <= 0) {
                    sp98 = 0.0f;
                    sp94 = 0.016f;
                    if (_bss_200 & 1) {
                        _bss_200 = 0xB;
                    } else {
                        _bss_200 = 0xA;
                    }
                    gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, FALSE, 1, 0, NULL, 30, Cam_Ease_All);
                    self->srt.transl.y = objdata->unk3CC.unk8;
                    break;
                }
                sp98 = 0.99f;
                if (_bss_200 & 1) {
                    _bss_200 = 2;
                } else {
                    _bss_200 = 3;
                }
                sp94 = -((sp9C * 0.01f) + 0.025f);
                objdata->unk3CC.unk10 = objdata->unk3CC.unk8 + ((f32) objdata->unk3CC.unk0 * objdata->unk3CC.unkC);
                temp_fv0 = self->srt.transl.y - objdata->unk3CC.unk1C;
                objdata->unk3CC.unk14 = temp_fv0;
                self->srt.transl.y = temp_fv0;
            } else {
                if (objAnim_func_80024E2C(self) == 0) {
                    temp_v0_3 = _bss_200 & 1;
                    sp98 = 0.0f;
                    sp94 = 0.01f;
                    if ((temp_v0_3 != 0) && (_bss_200 != 5)) {
                        _bss_200 = 5;
                    } else if ((temp_v0_3 == 0) && (_bss_200 != 4)) {
                        _bss_200 = 4;
                    }
                    break;
                }
            }
        }
        if (sp94 < 0.0f) {
            sp94 = -((sp9C * 0.01f) + 0.025f);
        } else if (sp94 > 0.0f) {
            sp94 = (sp9C * 0.012f) + 0.025f;
        }
        if (objdata->unk3CC.unk2 != 0) {
            self->srt.transl.y = objdata->unk3CC.unk14 + ((objdata->unk3CC.unk10 - objdata->unk3CC.unk14) * self->animProgress);
        } else {
            self->srt.transl.y = objdata->unk3CC.unk14 + ((objdata->unk3CC.unk10 - objdata->unk3CC.unk14) * (1.0f - self->animProgress));
        }
        break;
    }

    fsa->animTickDelta = sp94;
    if (_bss_202 != _bss_200) {
        objAnimSet(self, _data_5A0[_bss_200], sp98, 1);
        if ((_bss_200 < 2) && (objdata->unk3CC.unk3 == 0)) {
            mod_func_8001A3FC(sp60, 0, 0, 0, self->srt.scale, &sp78, &sp54);
            mod_func_8001A3FC(sp60, 0, 0, 1, self->srt.scale, &sp6C, &sp54);
            objdata->unk3CC.unk1C = sp6C.y - sp78.y;
            objdata->unk3CC.unk3 = 1;
        }
    }
    sp90 = self->srt.transl.x;
    sp8C = self->srt.transl.y;
    sp88 = self->srt.transl.z;
    switch (_bss_200) {
    case 0:
    case 1:
    case 2:
    case 3:
        sp8C = (objdata->unk3CC.unk8 + ((f32) (objdata->unk3CC.unk0 + 1) * objdata->unk3CC.unkC));
        sp8C = self->srt.transl.y + ((sp8C - self->srt.transl.y) * self->animProgress);
        break;
    case 10:
    case 11:
        sp90 = self->srt.transl.x + ((objdata->unk7EC.x - self->srt.transl.x) * self->animProgress);
        sp8C = self->srt.transl.y + ((objdata->unk3CC.unk10 - self->srt.transl.y) * (1.0f - self->animProgress));
        sp88 = self->srt.transl.z + ((objdata->unk7EC.z - self->srt.transl.z) * self->animProgress);
        break;
    case 6:
    case 7:
        sp90 = self->srt.transl.x + ((objdata->unk7EC.x - self->srt.transl.x) * self->animProgress);
        sp8C = self->srt.transl.y + ((objdata->unk3CC.unk4 - self->srt.transl.y) * self->animProgress);
        sp88 = self->srt.transl.z + ((objdata->unk7EC.z - self->srt.transl.z) * self->animProgress);
        break;
    default:
        sp8C = self->srt.transl.y;
        break;
    }
    gDLL_2_Camera->vtbl->reposition_player(sp90, sp8C, sp88);
    shadowsSetCustomObjPos(self, sp90, sp8C, sp88);
    player_func_7260(self, objdata);
    return 0;
}

// offset: 0x1034C | func: 84
s32 player_stateLadderSlideDown(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    static f32 _bss_38;
    f32 sp6C;
    Player_Data* objdata = self->data;
    f32 temp_fv0;
    f32 temp_fv1;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 var_fv1;

    if (fsa->enteredAnimState != 0) {
        _bss_38 = 0.0f;
        objAnimSet(self, 0x35, 0.0f, 1);
        fsa->animTickDelta = 0.025f;
        objdata->unk3CC.unk1C = self->srt.transl.y;
        self->srt.transl.y = objdata->unk7EC.y;
        player_func_7260(self, objdata);
        fsa->unk270 = PLAYER_STATE_Falling;
    }
    if (!(fsa->unk4.unk25C & 0x10) && (fsa->unk4.underwaterDist > 5.0f)) {
        return FSA_NEXT(PLAYER_STATE_31);
    }
    fsa->unk4.mode = 2;
    fsa->flags |= 0x200000;
    switch (self->curModAnimId) {
    case 0x35:
        if (fsa->unk33A != 0) {
            objAnimSet(self, 0x36, 0.0f, 0);
            fsa->animTickDelta = 0.025f;
        }
        /* fallthrough */
    case 0x36:
        sp6C = -_bss_38 * 10.0f;
        if (fsa->unk308 & 1) {
            dll_amSfx->Play(self, SOUND_769_Whoosh_Ladder_Slide, MAX_VOLUME, NULL, NULL, 0, NULL);
        }
        var_fv1 = self->srt.transl.y - (objdata->unk3CC.unk8 + 32.0f);
        if (var_fv1 < 0.0f) {
            var_fv1 = 0.0f;
        }
        if (var_fv1 < sp6C) {
            temp_fv0 = SQ(_bss_38) / (2.0f * sp6C);
            temp_fv1 = -sqrtf(2.0f * (temp_fv0) * var_fv1);
            self->velocity.y = temp_fv1;
            if (temp_fv1 >= -0.01f) {
                objAnimSet(self, 0x37, 0.0f, 1);
                gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, FALSE, 1, 0, NULL, 0, Cam_Ease_All);
                fsa->animTickDelta = 0.02f;
                objdata->unk3CC.unk1C = self->srt.transl.y;
                self->srt.transl.y = objdata->unk3CC.unk8;
                player_func_7260(self, objdata);
                self->velocity.y = 0.0f;
            }
        } else {
            if (self->velocity.y > -3.0f) {
                self->velocity.y = self->velocity.y - (0.05f * updateRate);
            }
            if (self->velocity.y < -3.0f) {
                self->velocity.y = -3.0f;
            }
            if (self->velocity.y < _bss_38) {
                _bss_38 = self->velocity.y;
            }
        }
        break;
    case 0x37:
        if (fsa->unk308 & 1) {
            dll_amSfx->Play(self, objdata->unk898[objAnim_func_80025CD4(fsa->unk4.unk68.unk50[0])], MAX_VOLUME, NULL, NULL, 0, NULL);
        }
        if (fsa->unk33A != 0) {
            self->globalPosition.x = objdata->unk7EC.x;
            self->globalPosition.z = objdata->unk7EC.z;
            camInverseTransformPointByObject(self->globalPosition.x, 0.0f, self->globalPosition.z, &self->srt.transl.x, &sp5C, &self->srt.transl.z, self->parent);
            player_func_7260(self, objdata);
            objAnimSet(self, (s32) *objdata->modAnims, 0.0f, 1);
            return FSA_NEXT(PLAYER_STATE_Standing);
        }
        break;
    }

    sp58 = self->srt.transl.x;
    sp54 = self->srt.transl.y;
    sp50 = self->srt.transl.z;
    switch (self->curModAnimId) {
        default:
            sp54 = self->srt.transl.y;
            break;
        case 0x35:
            sp54 = objdata->unk3CC.unk1C + ((self->srt.transl.y - objdata->unk3CC.unk1C) * self->animProgress);
            break;
        case 0x37:
            sp58 = self->srt.transl.x + ((objdata->unk7EC.x - self->srt.transl.x) * self->animProgress);
            sp54 = self->srt.transl.y + ((objdata->unk3CC.unk1C - self->srt.transl.y) * (1.0f - self->animProgress));
            sp50 = self->srt.transl.z + ((objdata->unk7EC.z - self->srt.transl.z) * self->animProgress);
            break;
    }
    gDLL_2_Camera->vtbl->reposition_player(sp58, sp54, sp50);
    shadowsSetCustomObjPos(self, sp58, sp54, sp50);
    return 0;
}

// offset: 0x10898 | func: 85
s32 player_state26(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;
    f32 sp3C[2];

    {
        s32 nextState = player_state22(self, fsa, updateRate);
        if (nextState) { return nextState; }
    }
    self->velocity.y = 0.0f;
    if (fsa->enteredAnimState != 0) {
        fsa->animExitAction = player_func_12514;
        fsa->unk270 = PLAYER_STATE_Falling;
    }
    if (self->curModAnimId == 0x41A) {
        if (fsa->unk33A != 0) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_Wall_Clambering);
        }
    } else {
        sp3C[0] = objdata->unk430.unk4;
        sp3C[1] = objdata->unk430.unk8;
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMCLIMB, TRUE, 1, 8, &sp3C, 0, Cam_Ease_All);
        objAnimSet(self, 0x41A, 0.0f, 1);
        self->srt.yaw = mathAtan2f(objdata->unk430.unk24.x, objdata->unk430.unk24.z);
        self->srt.transl.x = objdata->unk430.unk44.x;
        self->srt.transl.y = objdata->unk7EC.y;
        self->srt.transl.z = objdata->unk430.unk44.z;
        fsa->animTickDelta = 0.035f;
    }
    return 0;
}

// offset: 0x10A0C | func: 86
s32 player_stateWallClamberingStart(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    s32 sp8C;
    Player_Data* objdata = self->data;
    f32 temp_fa0;
    f32 temp_fv0;
    s16 pad_sp7E;
    s16 sp7C;
    Vec3f sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 temp_fv1;
    u32 sp5C;
    f32 sp54[2];
    s32 var_v1;
    s16* var_v0;

    {
        s32 nextState = player_state22(self, fsa, updateRate);
        if (nextState) { return nextState; }
    }
    self->velocity.y = 0.0f;
    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_STATE_Wall_Clambering_Start;
        fsa->animExitAction = player_func_12514;
        objdata->unk8A9 = 1;
    }
    sp8C = objdata->unk430.unk1;
    if (sp8C != 0) {
        fsa->animTickDelta = 0.01f;
    } else {
        fsa->animTickDelta = 0.0145f;
    }
    if ((fsa->unk4.underwaterDist > 25.0f) && (fsa->unk4.floorDist < 100.0f)) {
        return FSA_NEXT(PLAYER_STATE_Swim_Treading_In_Place);
    }
    if (fsa->unk308 & 1) {
        dll_amSfx->Play(self, objdata->unk3B8[mathRnd(0xA, 0xE)], MAX_VOLUME, NULL, NULL, 0, NULL);
    }
    if (fsa->unk308 & 0x80) {
        sp5C = dll_amSfx->Play(self, _data_4D8[objdata->unk430.unk2], mathRnd(0x5A, MAX_VOLUME), NULL, NULL, 0, NULL);
        dll_amSfx->SetPitch(sp5C, (mathRnd(-100, 100) * 0.001f) + 1.0f);
    }
    if (fsa->enteredAnimState != 0) {
        fsa->unk278 = 0.0f;
        fsa->unk27C = 0.0f;
        self->srt.yaw = mathAtan2f(objdata->unk430.unk24.x, objdata->unk430.unk24.z);
        self->srt.transl.x = objdata->unk430.unk44.x;
        self->srt.transl.z = objdata->unk430.unk44.z;
        if (sp8C != 0) {
            var_v0 = _data_6F4;
        } else {
            var_v0 = _data_6F0;
        }
        var_v1 = 0x25;
        if (sp8C != 0) {
            var_v1 = 0x65;
        }
        objdata->unk430.unk5C = player_func_8AE0(self, var_v0[0], var_v0[1], &objdata->unk430.unk50, &objdata->unk430.unk24, 0.0f, 0.0f, 2, var_v1);
        mod_func_8001A3FC(self->modelInsts[self->modelInstIdx], 0, 0, 1.0f, self->srt.scale, &sp70, &sp7C);
        objdata->unk430.unk18.y = 0.0f;
        objdata->unk430.unk18.x = sp70.y;
        objdata->unk430.unk18.z = 0.0f;
        sp54[0] = objdata->unk430.unk4;
        sp54[1] = objdata->unk430.unk8;
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMCLIMB, TRUE, 1, 8, &sp54, 0, Cam_Ease_None);
    } else if (fsa->unk33A != 0) {
        return FSA_NEXT(PLAYER_STATE_Wall_Clambering);
    }
    objAnim_func_80024DD0(self, 0, 1, objdata->unk430.unk5C);
    sp6C = self->srt.transl.x + (objdata->unk430.unk18.y * self->animProgress);
    sp68 = self->srt.transl.y + (objdata->unk430.unk18.x * self->animProgress);
    sp64 = self->srt.transl.z + (objdata->unk430.unk18.z * self->animProgress);
    gDLL_2_Camera->vtbl->reposition_player(self->srt.transl.x, sp68, self->srt.transl.z);
    shadowsSetCustomObjPos(self, sp6C, sp68, sp64);
    player_func_7260(self, self->data);
    return 0;
}

// offset: 0x10E94 | func: 87
s32 player_stateWallClambering(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    f32 sp124;
    Vec3f sp118;
    f32 sp114;
    f32 sp110;
    f32 sp10C;
    f32 sp108;
    Player_Data* objdata;
    f32 temp_fa0;
    f32 temp_fa1;
    f32 var_fa0;
    f32 spF4;
    f32 spF0;
    s32 pad;
    s16 pad_spEA;
    s16 spE8;
    s16 spE6;
    s16 pad_spE4;
    ModelInstance* spE0;
    f32 var_fv1_2;
    f32 var_fv0;
    s32 spD4;
    s32 spD0;
    s32 spCC;
    s32 spC8;
    s32 spC4;
    s32 spC0;
    u32 spBC;
    Vec3f spB0;
    Vec3f spA4;
    TrackLineIntersectResult sp50;

    if (fsa->enteredAnimState) {
        _bss_200 = 0x10;
        fsa->unk270 = PLAYER_STATE_Falling;
        fsa->animExitAction = player_func_12514;
    }
    if ((fsa->unk4.underwaterDist > 25.0f) && (fsa->unk4.floorDist < 100.0f)) {
        return FSA_NEXT(PLAYER_STATE_Swim_Treading_In_Place);
    }
    {
        s32 nextState = player_state22(self, fsa, updateRate);
        if (nextState) { return nextState; }
    }
    // @fake
    if ((_bss_200 && _bss_200) && _bss_200) {}
    self->velocity.y = 0.0f;
    spE0 = self->modelInsts[self->modelInstIdx];
    objdata = self->data;
    sp124 = fsa->animTickDelta;
    _bss_202 = _bss_200;
    switch (_bss_200) {
    case 16:
        if (self->curModAnimId == 0x66) {
            objdata->unk430.unk5E = 0;
            _bss_200 = 0x16;
        } else {
            objdata->unk430.unk5E = 1;
            _bss_200 = 0x15;
        }
        self->srt.transl.y = objdata->unk7EC.y;
        sp124 = 0.006f;
        /* fallthrough */
    case 21:
    case 22:
        objdata->unk430.unk18.y = 0.0f;
        objdata->unk430.unk18.x = 0.0f;
        objdata->unk430.unk18.z = 0.0f;
        if (!(fsa->analogInputPower <= 0.1f)) {
            sp114 = self->animProgress;
            self->animProgress = 1.0f;
        } else {
            break;
        }
    default:
        if (self->animProgress == 1.0f) {
            spB0.x = objdata->unk7EC.x - (objdata->unk430.unk24.x * 30.0f);
            spB0.y = objdata->unk7EC.y;
            spB0.z = objdata->unk7EC.z - (objdata->unk430.unk24.z * 30.0f);
            if (trackGetLineIntersect(&objdata->unk7EC, &spB0, 0.0f, 3, &sp50, self, fsa->unk4.unk259, 3, 0xFFU, 0) != 0) {
                self->srt.transl.f[0] = spB0.f[0];
                self->srt.transl.f[2] = spB0.f[2];

                objdata->unk430.unk4 = sp50.unk38.f[1] + ((sp50.unk38.f[2] - sp50.unk38.f[1]) * sp50.unk48);
                objdata->unk430.unk8 = ((sp50.unk10 - sp50.unkC) * sp50.unk48) + sp50.unkC;

                objdata->unk430.unk24.x = sp50.unk1C.x;
                objdata->unk430.unk24.y = sp50.unk1C.y;
                objdata->unk430.unk24.z = sp50.unk1C.z;
                objdata->unk430.unk24.w = sp50.unk1C.w;

                objdata->unk430.unk34.x = -sp50.unk1C.z;
                objdata->unk430.unk34.y = 0.0f;
                objdata->unk430.unk34.z = sp50.unk1C.x;
                objdata->unk430.unk34.w = -((objdata->unk430.unk34.z * spB0.z) + ((spB0.x * objdata->unk430.unk34.x) + (spB0.y * objdata->unk430.unk34.y)));

                self->srt.yaw = mathAtan2f(objdata->unk430.unk24.x, objdata->unk430.unk24.z);
                if (sp50.unk52 & 4) {
                    spC0 = 0;
                } else if (sp50.unk52 & 8) {
                    spC0 = 1;
                } else {
                    if (sp50.unk52 & 2) {
                        spC0 = 2;
                    } else {
                        spC0 = 3;
                    }
                }
            } else {
                spC0 = 2;
            }
            if ((_bss_200 != 0x15) && (_bss_200 != 0x16)) {
                self->srt.transl.f[1] = objdata->unk7EC.y;
            }
            if (fsa->analogInputPower > 0.1f) {
                _bss_200 = ((mathAtan2f(fsa->xAnalogInput, -fsa->yAnalogInput) + 0x1000) >> 0xD) & 7;
                _bss_202 = -1;
                if ((_bss_200 == 4) || (_bss_200 == 0)) {
                    objdata->unk430.unk5E ^= 1;
                }
                spD0 = 0;
                spCC = 0;
                spC8 = 0;
                spC4 = 0;
                switch (_bss_200) {
                case 4:
                    spD0 = 1;
                    break;
                case 0:
                    spCC = 1;
                    break;
                case 6:
                    spC8 = 1;
                    break;
                case 2:
                    spC4 = 1;
                    break;
                case 3:
                    spD0 = 1;
                    spC4 = 1;
                    break;
                case 5:
                    spD0 = 1;
                    spC8 = 1;
                    break;
                case 1:
                    spCC = 1;
                    spC4 = 1;
                    break;
                case 7:
                    spCC = 1;
                    spC8 = 1;
                    break;
                }
                if (objdata->unk430.unk5E != 0) {
                    _bss_200 += 8;
                }
                if (spD0 != 0) {
                    var_fa0 = _bss_1B0[12];
                    var_fv0 = objdata->unk430.unk4 - objdata->unk7EC.y;
                    if (var_fa0 < 0.0f) {
                        var_fa0 = -var_fa0;
                    }
                    var_fv1_2 = _bss_1B0[13];
                    if (var_fv1_2 < 0.0f) {
                        var_fv1_2 = -var_fv1_2;
                    }
                    if ((var_fv0 < var_fv1_2) && ((spC0 == 0) || (spC0 == 3))) {
                        var_fv0 = (var_fv0 - var_fa0) / (var_fv1_2 - var_fa0);
                        if (var_fv0 < 0.0f) {
                            var_fv0 = 0.0f;
                        } else if (var_fv0 > 1.0f) {
                            var_fv0 = 1.0f;
                        }
                        objdata->unk430.unk5C = var_fv0 * 1023.0f;
                        objdata->unk430.unk18.f[0] = var_fv0;
                        return FSA_NEXT(PLAYER_STATE_Wall_Clambering_Climb_Over);
                    }
                } else if (spCC != 0) {
                    var_fv0 = objdata->unk7EC.y - objdata->unk430.unk8;
                    var_fa0 = _bss_1B0[14];
                    if (var_fa0 < 0.0f) {
                        var_fa0 = -var_fa0;
                    }
                    var_fv1_2 = _bss_1B0[15];
                    if (var_fv1_2 < 0.0f) {
                        var_fv1_2 = -var_fv1_2;
                    }
                    if ((var_fv0 < var_fv1_2) && ((spC0 == 1) || (spC0 == 3))) {
                        var_fv0 = (var_fv0 - var_fa0) / (var_fv1_2 - var_fa0);
                        if (var_fv0 < 0.0f) {
                            var_fv0 = 0.0f;
                        } else if (var_fv0 > 1.0f) {
                            var_fv0 = 1.0f;
                        }
                        objdata->unk430.unk5C = var_fv0 * 1023.0f;
                        objdata->unk430.unk18.f[0] = var_fv0;
                        return FSA_NEXT(PLAYER_STATE_Wall_Clambering_Drop_Down);
                    }
                }
                objAnimSetLayered(self, _data_5BC[_bss_200], 0.0f, 1);
                mod_func_8001A3FC(spE0, 1, 0, 1.0f, self->srt.scale, &sp118, &spE8);
                self->curModAnimIdLayered = -1;
                objdata->unk430.unk18.y = -sp118.x * objdata->unk430.unk34.x;
                objdata->unk430.unk18.x = sp118.y;
                objdata->unk430.unk18.z = -sp118.x * objdata->unk430.unk34.z;
                if ((spD0 == 0) && (spCC == 0)) {
                    objdata->unk430.unk18.f[0] = 0.f;
                }
                if ((spC8 == 0) && (spC4 == 0)) {
                    objdata->unk430.unk18.f[1] = 0.f;
                    objdata->unk430.unk18.f[2] = 0.f;
                }
                spD4 = 0;
                temp_fa0 = objdata->unk430.unk34.f[2];
                temp_fa1 = objdata->unk430.unk34.f[0];
                if (sp118.f[0] < 0.f) {
                    spF4 = temp_fa1 * 7.0f;
                    spF0 = temp_fa0 * 7.0f;
                } else {
                    spF4 = -temp_fa1 * 7.0f;
                    spF0 = -temp_fa0 * 7.0f;
                }
                if ((spD0 != 0) || (spCC != 0)) {
                    spB0.f[1] = sp118.f[1] + objdata->unk7EC.y;
                    if (sp118.f[1] < 0/*.0f*/) {
                        spB0.f[1] -= 11.0f;
                    } else {
                        spB0.f[1] += 11.0f;
                    }
                    for (spE6 = 0; spE6 < 2; spE6++) {
                        if (spE6 != 0) {
                            spB0.f[0] = objdata->unk7EC.f[0] + spF4;
                            spB0.f[2] = objdata->unk7EC.f[2] + spF0;
                        } else {
                            spB0.f[0] = objdata->unk7EC.f[0] - spF4;
                            spB0.f[2] = objdata->unk7EC.f[2] - spF0;
                        }
                        spA4.f[0] = spB0.f[0] - (objdata->unk430.unk24.f[0] * 30.0f);
                        spA4.f[1] = spB0.f[1];
                        spA4.f[2] = spB0.f[2] - (objdata->unk430.unk24.f[2] * 30.0f);
                        if (trackGetLineIntersect(&spB0, &spA4, 0/*.0f*/, 3, NULL, self, fsa->unk4.unk259, 3, 0xFF, 0) != 0) {
                            spD4 |= 1 << spE6;
                        }
                    }
                } else {
                    spD4 = 3;
                }
                if ((spC8 != 0) || (spC4 != 0)) {
                    spB0.f[0] = objdata->unk7EC.x + objdata->unk430.unk18.y + spF4;
                    spB0.f[2] = objdata->unk7EC.z + objdata->unk430.unk18.z + spF0;
                    for (spE6 = 0; spE6 < 2; spE6++) {
                        if (spE6 != 0) {
                            spB0.f[1] = objdata->unk7EC.y + 11.0f;
                        } else {
                            spB0.f[1] = objdata->unk7EC.y - 11.0f;
                        }
                        spA4.f[0] = spB0.f[0] - (objdata->unk430.unk24.f[0] * 30.0f);
                        spA4.f[1] = spB0.f[1];
                        spA4.f[2] = spB0.f[2] - (objdata->unk430.unk24.f[2] * 30.0f);
                        if (trackGetLineIntersect(&spB0, &spA4, 0.0f, 3, NULL, self, fsa->unk4.unk259, 3, 0xFF, 0) != 0) {
                            spD4 |= 1 << (spE6 + 2);
                        }
                    }
                } else {
                    spD4 |= 0xC;
                }
                sp124 = 0.02f;
                if (spD4 != 0xF) {
                    objdata->unk430.unk18.f[1] = 0;
                    objdata->unk430.unk18.f[0] = 0;
                    objdata->unk430.unk18.f[2] = 0;
                    if ((_bss_200 == 4) || (_bss_200 == 0) || (((_bss_200 == 0xC) | (_bss_200 == 8)) != 0)) {
                        objdata->unk430.unk5E ^= 1;
                    }
                    if (objdata->unk430.unk5E != 0) {
                        _bss_200 = 0x15;
                    } else {
                        _bss_200 = 0x16;
                    }
                    if (self->curModAnimId == _data_5E4[1] || self->curModAnimId == _data_5E8[0]) {
                        _bss_202 = _bss_200;
                        self->animProgress = sp114;
                    }
                    sp124 = 0.006f;
                }
            } else {
                self->srt.transl.y = objdata->unk7EC.y;
                sp124 = 0.006f;
                if (objdata->unk430.unk5E != 0) {
                    _bss_200 = 0x15;
                } else {
                    _bss_200 = 0x16;
                }
                // @fake
                if (1) {}
            }
        }
        if (_bss_200 != 0x15 && _bss_200 != 0x16) {
            var_fv0 = fsa->analogInputPower;
            if (sp124 < 0.0f) {
                sp124 = -((var_fv0 * 0.003999997f) + 0.034f);
            } else if (sp124 > 0.0f) {
                sp124 = (var_fv0 * 0.003999997f) + 0.034f;
            }
        }
        if (fsa->unk308 & 0x80) {
            spBC = dll_amSfx->Play(self, _data_4D8[objdata->unk430.unk2], mathRnd(0x5A, MAX_VOLUME), NULL, NULL, 0, NULL);
            dll_amSfx->SetPitch(spBC, (mathRnd(-100, 100) * 0.001f) + 1.0f);
        }
        break;
    }

    fsa->animTickDelta = sp124;
    if (_bss_202 != _bss_200) {
        objAnimSet(self, _data_5BC[_bss_200], 0.0f, 1);
    }
    sp110 = self->srt.transl.x + (objdata->unk430.unk18.y * self->animProgress);
    sp10C = self->srt.transl.y + (objdata->unk430.unk18.x * self->animProgress);
    sp108 = self->srt.transl.z + (objdata->unk430.unk18.z * self->animProgress);
    gDLL_2_Camera->vtbl->reposition_player(sp110, sp10C, sp108);
    shadowsSetCustomObjPos(self, sp110, sp10C, sp108);
    player_func_7260(self, self->data);
    return 0;
}

// offset: 0x11C60 | func: 88
s32 player_stateWallClamberingClimbOver(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata;
    Vec3f jointCoords;
    f32 x;
    f32 y;
    f32 z;
    f32 tempY;
    s32 nextState;
    s16 pad;
    s16 sp48;
    u32 soundHandle;

    objdata = self->data;

    if (fsa->unk308 & 0x80) {
        soundHandle = dll_amSfx->Play(self, _data_4D8[objdata->unk430.unk2], mathRnd(0x5A, MAX_VOLUME), NULL, NULL, 0, NULL);
        dll_amSfx->SetPitch(soundHandle, (mathRnd(-100, 100) * 0.001f) + 1.0f);
    }

    if (fsa->enteredAnimState) {
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, FALSE, 1, 0, NULL, 60, Cam_Ease_All);
        dll_amSfx->Play(self, objdata->unk3B8[mathRnd(10, 14)], MAX_VOLUME, NULL, NULL, 0, NULL);
        objAnimSet(self, _data_5DC[1], 0.0f, 1);
        objAnimSetBlend(self, _data_5E0[0], 0);
        fsa->animTickDelta = 0.012f;
        mod_func_8001A3FC(self->modelInsts[self->modelInstIdx], 0, 0, 1.0f, self->srt.scale, &jointCoords, &sp48);
        objdata->unk430.unk18.y = jointCoords.f[2] * objdata->unk430.unk24.x;
        objdata->unk430.unk18.z = jointCoords.f[2] * objdata->unk430.unk24.z;
        self->srt.transl.y = objdata->unk430.unk4;
        fsa->unk270 = PLAYER_STATE_Wall_Clambering_Climb_Over;
        fsa->animExitAction = player_func_12514;
    }

    {
        s32 nextState = player_state22(self, fsa, updateRate);
        if (nextState) { return nextState; }
    }

    self->velocity.y = 0.0f;

    objAnim_func_80024DD0(self, 0, 1, objdata->unk430.unk5C);
    if (self->animProgress > 0.99f) {
        self->globalPosition.x = objdata->unk7EC.x;
        self->globalPosition.z = objdata->unk7EC.z;
        camInverseTransformPointByObject(self->globalPosition.x, 0.0f, self->globalPosition.z, &self->srt.transl.x, &tempY, &self->srt.transl.z, self->parent);
        player_func_7260(self, objdata);
        objAnimSet(self, objdata->modAnims[0], 0.0f, 1);
        return FSA_NEXT_ASYNC(PLAYER_STATE_Standing);
    }

    x = self->srt.transl.x + (objdata->unk430.unk18.y * self->animProgress);
    y = self->srt.transl.y - (objdata->unk430.unk18.x * (1.0f - self->animProgress));
    z = self->srt.transl.z + (objdata->unk430.unk18.z * self->animProgress);
    gDLL_2_Camera->vtbl->reposition_player(x, y, z);
    shadowsSetCustomObjPos(self, x, y, z);
    player_func_7260(self, objdata);

    return 0;
}

// offset: 0x1209C | func: 89
s32 player_stateWallClamberingDropDown(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;
    Vec3f jointCoords;
    f32 x;
    f32 y;
    f32 z;
    f32 tempY;
    s32 nextState;
    s16 pad;
    s16 sp48;
    u32 soundHandle;

    if (!(fsa->unk4.unk25C & 0x10) && (fsa->unk4.underwaterDist > 5.0f)) {
        return FSA_NEXT(PLAYER_STATE_31);
    }

    if (fsa->unk308 & 1) {
        dll_amSfx->Play(self, objdata->unk3B8[mathRnd(10, 14)], MAX_VOLUME, NULL, NULL, 0, NULL);
    }

    if (fsa->unk308 & 0x80) {
        soundHandle = dll_amSfx->Play(self, _data_4D8[objdata->unk430.unk2], mathRnd(0x5A, MAX_VOLUME), NULL, NULL, 0, NULL);
        dll_amSfx->SetPitch(soundHandle, (mathRnd(-100, 100) * 0.001f) + 1.0f);
    }

    if (fsa->enteredAnimState) {
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, FALSE, 1, 0, NULL, 60, Cam_Ease_All);
        objAnimSet(self, _data_5E0[1], 0.0f, 1);
        objAnimSetBlend(self, _data_5E4[0], 0);
        fsa->animTickDelta = 0.015f;
        mod_func_8001A3FC(self->modelInsts[self->modelInstIdx], 0, 0, 1.0f, self->srt.scale, &jointCoords, &sp48);
        objdata->unk430.unk18.y = jointCoords.f[2] * objdata->unk430.unk24.x;
        objdata->unk430.unk18.z = jointCoords.f[2] * objdata->unk430.unk24.z;
        self->srt.transl.y = objdata->unk430.unk8;
        fsa->unk270 = PLAYER_STATE_Wall_Clambering_Drop_Down;
        fsa->animExitAction = player_func_12514;
    }

    {
        s32 nextState = player_state22(self, fsa, updateRate);
        if (nextState != 0) { return nextState; }
    }

    self->velocity.y = 0.0f;

    objAnim_func_80024DD0(self, 0, 1, objdata->unk430.unk5C);
    if (self->animProgress > 0.99f) {
        self->globalPosition.x = objdata->unk7EC.x;
        self->globalPosition.z = objdata->unk7EC.z;
        camInverseTransformPointByObject(self->globalPosition.x, 0.0f, self->globalPosition.z, &self->srt.transl.x, &tempY, &self->srt.transl.z, self->parent);
        player_func_7260(self, objdata);
        objAnimSet(self, objdata->modAnims[0], 0.0f, 1);
        return FSA_NEXT_ASYNC(PLAYER_STATE_Standing);
    }

    x = self->srt.transl.x + (objdata->unk430.unk18.y * self->animProgress);
    y = self->srt.transl.y - (objdata->unk430.unk18.x * (1.0f - self->animProgress));
    z = self->srt.transl.z + (objdata->unk430.unk18.z * self->animProgress);
    gDLL_2_Camera->vtbl->reposition_player(x, y, z);
    shadowsSetCustomObjPos(self, x, y, z);
    player_func_7260(self, objdata);

    return 0;
}

// offset: 0x12514 | func: 90
static void player_func_12514(Object* player, ObjFSA_Data *fsa) {
    Player_Data *objdata = player->data;

    if ((objdata->unk818 > 0.0f) && (gDLL_2_Camera->vtbl->get_dll_ID() != DLL_ID_CAMNORMAL)) {
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, FALSE, 1, 0, NULL, 0, Cam_Ease_All);
    }
}

// offset: 0x125BC | func: 91
s32 player_state31(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    f32 temp_fs0;
    f32 temp_fs1;
    f32 f2;
    f32 f0;
    s32 i;
    DLL27_Data *collider;

    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_STATE_31;
    }
    fsa->flags |= 0x200000;
    collider = &fsa->unk4;
    if (fsa->enteredAnimState != 0) {
        dll_amSfx->Play(self, SOUND_3D8_Water_Splash, MAX_VOLUME, NULL, NULL, 0, NULL);
        for (i = 0; i < 3; i++) {
            temp_fs0 = (mathRnd(-50, 50) / 10.0f) + self->srt.transl.x;
            temp_fs1 = (mathRnd(-50, 50) / 10.0f) + self->srt.transl.z;
            gDLL_24_Waterfx->vtbl->spawn_splash(temp_fs0, collider->waterY, temp_fs1, 4.0f);
            gDLL_24_Waterfx->vtbl->spawn_circular_ripple(temp_fs0, collider->waterY, temp_fs1, 0, 0.0f, 3);
        }
    }
    if (collider->underwaterDist > 25.0f && collider->floorDist < 100.0f) {
        return FSA_NEXT(PLAYER_STATE_Swim_Treading_In_Place);
    }
    if (collider->unk25C & 0x10) {
        return FSA_NEXT(PLAYER_STATE_Standing);
    }
    f0 = collider->waterY - 6.0f;
    f2 = f0 - self->srt.transl.y;
    if (f2 > 25.0f) {
        f2 = 25.0f;
    }
    self->velocity.y += (f2 / 25.0f) * 0.13f * gUpdateRateF;
    self->velocity.y -= 0.1f * gUpdateRateF;
    self->velocity.y *= 0.96f;
    if (self->velocity.y > 1.4f) {
        self->velocity.y = 1.4f;
    }
    self->velocity.x *= 0.98f;
    self->velocity.z *= 0.98f;
    for (i = 0; i < 4; i++) {
        gDLL_17_partfx->vtbl->spawn(self, PARTICLE_202, NULL, PARTFXFLAG_NONE, -1, NULL);
    }
    return 0;
}

// offset: 0x128F4 | func: 92
static void player_func_128F4(f32* velocityX, f32* velocityZ, f32 deltaT, Object* player) {
    Object* flowObj;
    s32 objCount;
    Object** objects;
    s32 pad[2];
    f32 dx;
    f32 dz;
    f32 range;
    f32 pushZ;
    f32 pushX;
    s32 i;
    s32 riverInfluences;
    Player_Data* objdata;

    objdata = player->data;
    pushX = pushZ = 0.0f;
    objects = objGetAllOfType(OBJTYPE_Riverflow, &objCount);
    
    riverInfluences = 0;
    for (i = 0; i < objCount; i++) {
        flowObj = objects[i];
        if (((Riverflow_Setup*)flowObj->setup)->flags & 2) {
            riverInfluences = 1;
            dz = flowObj->srt.transl.y - player->srt.transl.y;
            if ((dz <= 200.0f) && (dz >= -200.0f)) {
                dx = flowObj->srt.transl.x - player->srt.transl.x;
                dz = flowObj->srt.transl.z - player->srt.transl.z;
                dx = sqrtf(SQ(dx) + SQ(dz));
                range = ((Riverflow_Setup*)flowObj->setup)->range * 1.5f;
                if (dx < range) {
                    dx = ((range - dx) / range);
                    dx *= (flowObj->srt.scale * 10.0f);
                    pushX += mathSinfInterp(flowObj->srt.yaw) * dx;
                    pushZ += mathCosfInterp(flowObj->srt.yaw) * dx;
                }
            }
        }
    }

    if (riverInfluences != 0) {
        pushX /= riverInfluences;
        pushZ /= riverInfluences;
        objdata->unk674 -= pushX * 0.05f;
        objdata->unk678 -= pushZ * 0.05f;
        objdata->unk674 *= 0.99f;
        objdata->unk678 *= 0.99f;
        dz = sqrtf(SQ(objdata->unk674) + SQ(objdata->unk678));
        if (dz > 0.85f) {
            range = 0.85f / dz;
            objdata->unk674 *= range;
            objdata->unk678 *= range;
        }
        *velocityX = objdata->unk674 * deltaT;
        *velocityZ = objdata->unk678 * deltaT;
    } else {
        *velocityX = 0.0f;
        *velocityZ = 0.0f;
    }
}

// offset: 0x12BF0 | func: 93
s32 player_stateSwimTreadingInPlace(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    s32 pad;
    DLL27_Data* temp_s0;
    f32 spC4;
    f32 var_fa0;
    f32 var_fv0;
    MtxF sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    s32 i;
    Player_Data* objdata;
    SRT sp50;

    objdata = self->data;
    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_STATE_Swim_Treading_In_Place;
    }
    fsa->flags |= 0x200000;
    fsa->unk340 |= 2;
    if (fsa->enteredAnimState != 0) {
        objdata->unk880 = mathRnd(300, 600);
        objdata->unk88A = 0;
        objAnimSet(self, 0x412, 0.0f, 0);
        fsa->animTickDelta = 0.015f;
        if (fsa->prevAnimState == PLAYER_STATE_31) {
            objdata->unk67C = 1;
        } else {
            objdata->unk67C = 0;
        }
        objdata->unk674 = 0.0f;
        objdata->unk678 = 0.0f;
        if (fsa->prevAnimState != PLAYER_STATE_Swim_Forward) {
            objdata->unk838 = 0.0f;
        }
    }
    temp_s0 = &fsa->unk4;
    objdata->unk838 += gUpdateRateF;
    if ((objdata->unk838 > 120.0f) && (objdata->flags & 0x80000)) {
        gDLL_3_Animation->vtbl->start_obj_sequence(0xB, self, -1);
    } else {
        if ((temp_s0->underwaterDist <= 0.0f) && (temp_s0->floorDist > 20.0f)) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_Falling);
        }
        if ((temp_s0->underwaterDist < 23.0f) && (temp_s0->unk25C & 0x10)) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_Standing);
        }
        spC4 = temp_s0->waterY - 6.0f;
        spC4 += mathSinfInterp(objdata->unk88A);
        objdata->unk88A += gUpdateRateF * 128.0f;
        var_fa0 = spC4 - self->srt.transl.y;
        if (var_fa0 > 25.0f) {
            var_fa0 = 25.0f;
        }
        self->velocity.y += (var_fa0 / 25.0f) * 0.13f * gUpdateRateF;
        self->velocity.y -= 0.1f * gUpdateRateF;
        self->velocity.y *= 0.96f;
        if (self->velocity.y > 1.4f) {
            self->velocity.y = 1.4f;
        }
        if (fsa->analogInputPower > 0.1f) {
            self->srt.yaw += ((fsa->unk32A * updateRate) / 24.0f) * 182.0f;
        }
        if (var_fa0 < 25.0f) {
            if (fsa->unk308 & 0x200) {
                sp50.transl.x = self->srt.transl.x;
                sp50.transl.y = 0.0f;
                sp50.transl.z = self->srt.transl.z;
                sp50.yaw = self->srt.yaw;
                sp50.scale = 1.0f;
                sp50.pitch = 0;
                sp50.roll = 0;
                mathYprXyzMtx(&sp7C, &sp50);
                sp78 = (mathRnd(-20, 20) / 10.0f) + 5.0f;
                sp70 = (mathRnd(-20, 20) / 10.0f) + 2.0f;
                mathMtxXFMF(&sp7C, sp78, 0.0f, sp70, &sp78, &sp74, &sp70);
                gDLL_24_Waterfx->vtbl->spawn_circular_ripple(sp78, temp_s0->waterY, sp70, 0, 0.0f, 3);
                sp78 = (mathRnd(-20, 20) / 10.0f) + -5.0f;
                sp70 = (mathRnd(-20, 20) / 10.0f) + 2.0f;
                mathMtxXFMF(&sp7C, sp78, 0.0f, sp70, &sp78, &sp74, &sp70);
                gDLL_24_Waterfx->vtbl->spawn_circular_ripple(sp78, temp_s0->waterY, sp70, 0, 0.0f, 3);
            }
            if ((self->velocity.y > -0.1f) && (self->velocity.y < 0.1f)) {
                objdata->unk880 -= gUpdateRate;
                if (objdata->unk880 <= 0) {
                    if (mathRnd(0, 1)) {
                        dll_amSfx->Play(self, SOUND_3EC_Water_Wade_Slow_A, MAX_VOLUME, NULL, NULL, 0, NULL);
                    } else {
                        dll_amSfx->Play(self, SOUND_3ED_Water_Wade_Slow_B, MAX_VOLUME, NULL, NULL, 0, NULL);
                    }
                    objdata->unk880 = mathRnd(300, 600);
                }
            }
        }
        if ((self->velocity.y < 0.0f) && (objdata->unk67C != 0)) {
            for (i = 0; i < 4; i++) {
                dll_partfx->spawn(self, PARTICLE_202, NULL, 0, -1, NULL);
            }
        } else {
            objdata->unk67C = 0;
            for (i = 0; i < 2; i++) {
                dll_partfx->spawn(self, PARTICLE_201, NULL, 0, -1, NULL);
            }
        }
        player_func_128F4(&self->velocity.x, &self->velocity.z, updateRate, self);
        self->velocity.x *= 0.98f;
        self->velocity.z *= 0.98f;
        if (fsa->analogInputPower < 0.05f) {
            fsa->unk328 = 0;
            fsa->unk32A = 0;
            fsa->analogInputPower = 0.0f;
        }
        var_fv0 = (fsa->analogInputPower - 0.4f) / 0.6f;
        if (var_fv0 < 0.0f) {
            var_fv0 = 0.0f;
        }
        if (var_fv0 > 1.0f) {
            var_fv0 = 1.0f;
        }
        fsa->speed += (((var_fv0 * 1.6f) - fsa->speed) / 24.0f) * updateRate;
        if (fsa->speed > 1.65f) {
            fsa->speed = 1.65f;
        }
        if ((fsa->prevAnalogInputPower >= 0.42000002f) && (fsa->analogInputPower >= 0.42000002f) && (*_data_724 <= fsa->speed)) {
            return FSA_NEXT(PLAYER_STATE_Swim_Forward);
        }
    }

    return 0;
}

// offset: 0x13524 | func: 94
s32 player_stateSwimForward(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    f32 temp_fs0;
    f32 temp_fv0;
    f32 temp_fv1;
    f32 var_fs1;
    f32 var_fv0;
    f32 sp120;
    DLL27_Data* collider;
    Player_Data* objdata;
    f32 sp114;
    f32 sp110;
    f32 sp10C;
    MtxF spCC;
    s32 i;
    SRT spB0;
    Player_Data3B4 playerdata;

    objdata = self->data;
    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_STATE_Swim_Forward;
    }
    if ((fsa->unk4.underwaterDist < 24.0f) && (fsa->unk4.unk25C & 0x10)) {
        return FSA_NEXT_ASYNC(PLAYER_STATE_Standing);
    }
    if (player_func_7E6C(self, objdata, fsa, &playerdata, updateRate, 0x400) == 5) {
        _bss_200 = -1;
        return FSA_NEXT(PLAYER_STATE_Ledge_Climb_Over);
    }
    fsa->flags |= 0x200000;
    if (fsa->enteredAnimState != 0) {
        self->srt.yaw += fsa->unk32A * 0xB6;
        fsa->unk328 = 0;
        fsa->unk32A = 0;
        if (fsa->prevAnimState != PLAYER_STATE_Swim_Treading_In_Place) {
            objdata->unk838 = 0.0f;
        }
    }
    objdata->unk838 += gUpdateRateF;
    collider = &fsa->unk4;
    if ((objdata->unk838 > 120.0f) && (objdata->flags & 0x80000)) {
        gDLL_3_Animation->vtbl->start_obj_sequence(0xB, self, -1);
    } else {
        temp_fs0 = collider->waterY - 6.0f;
        temp_fs0 += mathSinfInterp(objdata->unk88A);
        objdata->unk88A += gUpdateRateF * 128.0f;
        sp120 = temp_fs0 - self->srt.transl.y;
        if (sp120 > 25.0f) {
            sp120 = 25.0f;
        }
        self->velocity.y += (sp120 / 25.0f) * 0.13f * gUpdateRateF;
        self->velocity.y -= 0.1f * gUpdateRateF;
        self->velocity.y *= 0.96f;
        if (self->velocity.y > 1.4f) {
            self->velocity.y = 1.4f;
        }
        if (fsa->analogInputPower < 0.05f) {
            fsa->unk328 = 0;
            fsa->unk32A = 0;
            fsa->analogInputPower = 0.0f;
        }
        var_fv0 = (fsa->analogInputPower - 0.4f) / 0.6f;
        if (var_fv0 < 0.0f) {
            var_fv0 = 0.0f;
        }
        if (var_fv0 > 1.0f) {
            var_fv0 = 1.0f;
        }
        temp_fv1 = var_fv0 * 0.7f;
        var_fs1 = temp_fv1;
        if (fsa->unk328 < 0x5A) {
            self->srt.yaw += (((fsa->unk32A * updateRate) / 28.0f) * 182.0f);
        } else {
            var_fs1 = -temp_fv1;
        }
        player_func_128F4(self->velocity.f, &self->velocity.z, updateRate, self);
        temp_fs0 = mathSinfInterp(self->srt.yaw);
        temp_fv0 = mathCosfInterp(self->srt.yaw);
        fsa->unk27C = (self->velocity.x * temp_fv0) - (self->velocity.z * temp_fs0);
        fsa->unk278 = (-self->velocity.z * temp_fv0) - (self->velocity.x * temp_fs0);
        fsa->speed += ((var_fs1 - fsa->speed) / 25.0f) * updateRate;
        fsa->unk278 += fsa->speed;
        fsa->unk278 *= 0.98f;
        fsa->unk27C *= 0.97f;
        if (fsa->speed < *_data_728) {
            return FSA_NEXT(PLAYER_STATE_Swim_Treading_In_Place);
        }
        if (self->curModAnimId != 0x413) {
            objAnimSet(self, 0x413, 0.0f, 0);
        }
        objGetAnimChange(self, fsa->speed, &fsa->animTickDelta);
        if (sp120 < 25.0f) {
            spB0.transl.x = self->srt.transl.x;
            spB0.transl.y = 0.0f;
            spB0.transl.z = self->srt.transl.z;
            spB0.yaw = self->srt.yaw;
            spB0.scale = 1.0f;
            spB0.pitch = 0;
            spB0.roll = 0;
            mathYprXyzMtx(&spCC, &spB0);
            if (fsa->unk308 & 0x200) {
                for (i = 0; i < 2; i++) {
                    sp114 = (mathRnd(-20, 20) / 10.0f) + 10.0f;
                    sp10C = (mathRnd(-20, 20) / 10.0f) + -17.0f;
                    mathMtxXFMF(&spCC, sp114, 0.0f, sp10C, &sp114, &sp110, &sp10C);
                    gDLL_24_Waterfx->vtbl->spawn_circular_ripple(sp114, collider->waterY, sp10C, 0, 0.0f, 3);
                }
            }
            if (fsa->unk308 & 0x400) {
                for (i = 0; i < 2; i++) {
                    sp114 = (mathRnd(-20, 20) / 10.0f) + -10.0f;
                    sp10C = (mathRnd(-20, 20) / 10.0f) + -17.0f;
                    mathMtxXFMF(&spCC, sp114, 0.0f, sp10C, &sp114, &sp110, &sp10C);
                    gDLL_24_Waterfx->vtbl->spawn_circular_ripple(sp114, collider->waterY, sp10C, 0, 0.0f, 3);
                }
            }
        }
    }
    return 0;
}

// offset: 0x13D08 | func: 95
s32 player_stateVehicleGettingOn(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    s32 pad;
    s32 mountSide;
    ObjectShadow* shadow;
    Object* vehicle;
    Vec3f sp74;
    Vec3f sp68;
    f32 goalZ;
    f32 goalY;
    f32 goalX;
    Vec3f pos;
    Player_Data* objdata;
    s8 animIdx;
    s16 sp48;
    ModelInstance* modelInstance;

    objdata = self->data;
    vehicle = objdata->vehicle;

    {
        s32 nextState = player_state22(self, fsa, updateRate);
        if (nextState != 0) { return nextState; }
    }

    // @fake
    if (((!fsa) && (!fsa)) && (!fsa)) {}

    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_STATE_Vehicle_Getting_On;
    }

    func_800267A4(self);
    self->velocity.y = 0.0f;

    if (fsa->enteredAnimState != 0) {
        objdata->unk8A9 = 1;

        switch (vehicle->id) {
        case OBJ_IMSnowBike:
        case OBJ_CRSnowBike:
            objdata->unk76C = _data_158;
            objdata->unk770 = 3;
            gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMSLIDE, TRUE, 0, 0, NULL, 0, Cam_Ease_All);
            break;
        case OBJ_DR_CloudRunner:
            objdata->unk76C = _data_170;
            gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMCLOUDRUNNER, TRUE, 0, 0, NULL, 0, Cam_Ease_All);
            break;
        case OBJ_BWLog:
            objdata->unk76C = _data_188;
            objdata->unk770 = 3;
            gDLL_2_Camera->vtbl->change_mode(0, 41);
            break;
        case OBJ_DR_EarthWarrior:
            objdata->unk76C = _data_170;
            objdata->unk770 = 4;
            gDLL_2_Camera->vtbl->change_mode(0, 105);
            break;
        default:
            objdata->unk76C = _data_170;
            objdata->unk770 = 4;
            gDLL_2_Camera->vtbl->change_mode(0, 29);
            break;
        }

        mountSide = dll_vehicle(vehicle)->GetMountSide(vehicle);
        dll_vehicle(vehicle)->SetMountState(vehicle, VEHICLE_Mounting);
        switch (mountSide) {
            case 1:
                animIdx = 6;
                break;
            case 2:
            default:
                animIdx = 7;
                break;
        }

        self->srt.yaw = vehicle->srt.yaw;
        objAnimSet(self, objdata->unk76C[animIdx], 0.0f, 4);
        modelInstance = self->modelInsts[self->modelInstIdx];
        mod_func_8001A3FC(modelInstance, 0, 0, 0.0f, self->srt.scale, &sp74, &sp48);
        mod_func_8001A3FC(modelInstance, 0, 0, 1.0f, self->srt.scale, &sp68, &sp48);
        dll_vehicle(vehicle)->GetRiderPosition(vehicle, &goalX, &goalY, &goalZ);
        goalX -= self->srt.transl.x;
        goalY -= self->srt.transl.y;
        goalZ -= self->srt.transl.z;
        objdata->unk738.x = self->srt.transl.x;
        objdata->unk738.y = self->srt.transl.y;
        objdata->unk738.z = self->srt.transl.z;
        objdata->unk744.x = goalX;
        objdata->unk744.y = goalY - sp68.y;
        objdata->unk744.z = goalZ;
        self->srt.flags |= OBJFLAG_MANUAL_PREV_POSITIONS;
        self->shadow->flags |= OBJ_SHADOW_FLAG_FADE_OUT;
        fsa->animTickDelta = 0.022f;
    }

    self->srt.transl.x = objdata->unk738.x + (self->animProgress * objdata->unk744.x);
    self->srt.transl.y = objdata->unk738.y + (self->animProgress * objdata->unk744.y);
    self->srt.transl.z = objdata->unk738.z + (self->animProgress * objdata->unk744.z);
    dll_vehicle(vehicle)->GetCameraPosition(vehicle, &goalX, &goalY, &goalZ);

    //Linear interpolate the player's position onto the vehicle as the animation progresses
    pos.z = ((goalX - objdata->unk738.x) * self->animProgress) + objdata->unk738.x;
    pos.y = ((goalY - objdata->unk738.y) * self->animProgress) + objdata->unk738.y;
    pos.x = ((goalZ - objdata->unk738.z) * self->animProgress) + objdata->unk738.z;
    gDLL_2_Camera->vtbl->reposition_player(pos.z, pos.y, pos.x);

    if ((fsa->enteredAnimState == FALSE) && fsa->unk33A) {
        objAnimSet(self, objdata->unk76C[0], 0.0f, 1);
        dll_vehicle(vehicle)->SetMountState(vehicle, VEHICLE_Mounted);
        if (vehicle->id == OBJ_BWLog) {
            return FSA_NEXT(PLAYER_STATE_Log_Riding);
        } else {
            return FSA_NEXT(PLAYER_STATE_Vehicle_Riding);
        }
    }

    return 0;
}

// offset: 0x1426C | func: 96
s32 player_state35(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    if (mainGetBits(BIT_2D0) != 0) {
        return -1;
    }

    return 0;
}

// offset: 0x142C4 | func: 97
s32 player_stateVehicleRiding(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata;
    Object* vehicle;
    f32 maxSpeed;
    f32 sp40;
    f32 tValueSpeed;
    s32 sp38;
    s32 sp34;
    s32 sp30;

    gDLL_2_Camera->vtbl->apply_highlight_flags(2);
    objdata = self->data;
    fsa->unk4.mode = 0;
    fsa->animExitAction = player_func_14B70;
    func_800267A4(self);
    vehicle = objdata->vehicle;
    if (vehicle == NULL) {
        self->curModAnimIdLayered = -1;
        return 0;
    }
    if (fsa->enteredAnimState != 0) {
        if (objdata->unk76C == NULL) {
            objdata->unk76C = _data_158;
        }
        // @bug: sp30 may be uninitialized
        if (objdata->unk770 & 2) {
            sp30 = 8;
            objAnimSetLayered(self, objdata->unk76C[0], 0.0f, 0);
            objAnimAdvanceLayered(self, 0.0f, 0, 0); // arg2 should be 0.0f
            objAnimSetLayered(self, objdata->unk76C[1], 0.0f, 0xA);
            objAnimAdvanceLayered(self, 0.0f, 0, 0); // arg2 should be 0.0f
        }
        objAnimSet(self, *objdata->unk76C, 0.0f, sp30);
        objAnimAdvance(self, 0.0f, 0.0f, NULL);
    }
    if (objdata->unk770 & 4) {
        objAnimSetProgress(self, vehicle->animProgress);
        fsa->animTickDelta = 0;
    } else {
        tValueSpeed = dll_vehicle(vehicle)->Func16(vehicle, &maxSpeed);
        if (maxSpeed <= 1.0f) {
            fsa->animTickDelta = maxSpeed;
        } else {
            fsa->animTickDelta = ((tValueSpeed * 0.05f) + 0.01f);
        }
    }
    if (objdata->unk770 & 1) {
        dll_vehicle(vehicle)->GetPlayerAnim(vehicle, &sp40, &sp34);
        sp38 = (sp40 * 1023.0f);
        if (sp38 < 0) {
            sp38 = -sp38;
        }
        if (sp34 != 0) {
            objAnimSetBlend(self, objdata->unk76C[3], sp38);
            objAnimSetBlendLayered(self, objdata->unk76C[5], sp38);
        } else {
            objAnimSetBlend(self, objdata->unk76C[2], sp38);
            objAnimSetBlendLayered(self, objdata->unk76C[4], sp38);
        }
    }
    if (objdata->unk770 & 1) {
        objAnim_func_80024DD0(self, 0, 2, 0);
        objAnim_func_80024DD0(self, 1, 2, 0);
    }
    if (objdata->unk770 & 2) {
        objAnim_func_80024DD0(self, 1, 0, tValueSpeed * 1023.0f);
        objAnimAdvanceLayered(self, fsa->animTickDelta, updateRate, 0);
    }
    if (dll_vehicle(vehicle)->CanDismount(vehicle, self) != 0) {
        return FSA_NEXT(PLAYER_STATE_Vehicle_Getting_Off);
    }
    return 0;
}

// offset: 0x146D8 | func: 98
s32 player_stateLogRiding(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata;
    Object* log;
    s32 roll;
    s32 pitch;
    SeqJoint* seqJoint;
    s32 animIdx;
    s32 curModAnimId;
    f32 animProgress;
    s32 angle;
    s32 soundHandle;

    gDLL_2_Camera->vtbl->apply_highlight_flags(2);
    objdata = self->data;
    fsa->unk4.mode = 0;
    fsa->animExitAction = player_func_14B70;
    func_800267A4(self);

    log = objdata->vehicle;
    if (log == NULL) {
        self->curModAnimIdLayered = -1;
        return 0;
    }

    log = objdata->vehicle;
    if (dll_vehicle(log)->CanDismount(log, self)) {
        seqJoint = objExpr_func_80034804(self, 9);
        if (seqJoint != NULL) {
            seqJoint->roll = 0;
            seqJoint->pitch = 0;
        }
        return FSA_NEXT(PLAYER_STATE_Vehicle_Getting_Off);
    }

    seqJoint = objExpr_func_80034804(self, 9);
    if (seqJoint != NULL) {
        roll = log->srt.roll;
        if (log->srt.roll < -M_30_DEGREES) {
            roll = -M_30_DEGREES;
        } else {
            if (roll > M_30_DEGREES) {
                angle = M_30_DEGREES;
            } else {
                angle = roll;
            }
            roll = angle;
        }
        seqJoint->roll = -roll;

        pitch = log->srt.pitch;
        if (log->srt.pitch < -M_30_DEGREES) {
            pitch = -M_30_DEGREES;
        } else {
            if (pitch > M_30_DEGREES) {
                angle = M_30_DEGREES;
            } else {
                angle = pitch;
            }
            pitch = angle;
        }
        seqJoint->pitch = -pitch;
    }

    dll_vehicle(log)->GetPlayerAnim(log, &animProgress, &animIdx);
    curModAnimId = self->curModAnimId;    
    switch (self->curModAnimId) {
    case 0x1B:
        fsa->animTickDelta = 0.007f;
        curModAnimId = objdata->unk76C[animIdx];
        if (curModAnimId == 0x1D) {
        }
        break;
    case 0x453:
    case 0x454:
        objAnimSetProgress(self, animProgress);
        if (animProgress == 1.0f) {
            curModAnimId = objdata->unk76C[0];
        }
        break;
    default:
        if (fsa->unk308 & 1) {
            soundHandle = dll_amSfx->Play(self, SOUND_A78_Water_Paddle, mathRnd(0x50, MAX_VOLUME), NULL, NULL, 0, NULL);
            dll_amSfx->SetPitch(soundHandle, (mathRnd(-15, 15) / 100.0f) + 1.0f);
        }
        if ((fsa->unk308 & 0x80) && (mathRnd(0, 0x64) >= 0x47)) {
            soundHandle = dll_amSfx->Play(self, objdata->unk3B8[mathRnd(10, 14)], mathRnd(0x50, MAX_VOLUME), NULL, NULL, 0, NULL);
            dll_amSfx->SetPitch(soundHandle, (mathRnd(-15, 15) / 100.0f) + 1.0f);
        }
        fsa->animTickDelta = 0.01f;
        if (fsa->unk33A != 0) {
            curModAnimId = objdata->unk76C[0];
        }
        break;
    }

    if (curModAnimId != self->curModAnimId) {
        objAnimSet(self, curModAnimId, 0.0f, 0);
    }

    return 0;
}

// offset: 0x14B70 | func: 99
static void player_func_14B70(Object* player, ObjFSA_Data *fsa) {
    SeqJoint* seqJoint;

    player->shadow->flags &= ~OBJ_SHADOW_FLAG_FADE_OUT;
    player->srt.flags &= ~OBJFLAG_MANUAL_PREV_POSITIONS;
    player->curModAnimIdLayered = -1;
    seqJoint = objExpr_func_80034804(player, 9);
    if (seqJoint != NULL) {
        seqJoint->pitch = 0;
        seqJoint->yaw = 0;
        seqJoint->roll = 0;
    }
}

// offset: 0x14BE8 | func: 100
s32 player_stateVehicleGettingOff(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Object* vehicle;
    s32 dismountSide;
    f32 temp;
    s32 var_v0_2;
    Vec3f sp8C;
    Vec3f sp80;
    Player_Data* objdata;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 temp_fv0;
    SRT sp54;
    ModelInstance* sp50;
    SeqJoint* seqJointEarL;

    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_STATE_Vehicle_Getting_Off;
    }
    objdata = self->data;
    vehicle = objdata->vehicle;
    {
        s32 nextState = player_state22(self, fsa, updateRate);
        if (nextState != 0) { return nextState; }
    }
    func_800267A4(self);
    self->velocity.y = 0.0f;
    if (fsa->enteredAnimState != 0) {
        dll_vehicle(vehicle)->GetRiderPosition(vehicle, &self->srt.transl.x, &self->srt.transl.y, &self->srt.transl.z);
        if ((vehicle->id == OBJ_IMSnowBike) || (vehicle->id == OBJ_CRSnowBike)) {
            gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, FALSE, 1, 0, NULL, 100, Cam_Ease_All);
        } else {
            gDLL_2_Camera->vtbl->change_mode(0, 1);
        }
        dismountSide = dll_vehicle(vehicle)->GetDismountSide(vehicle);
        dll_vehicle(vehicle)->SetMountState(vehicle, VEHICLE_Dismounting);
        switch (dismountSide) {
        case 1:
            var_v0_2 = 8;
            break;
        case 2:
        default:
            var_v0_2 = 9;
            break;
        }
        self->srt.yaw = vehicle->srt.yaw;
        self->srt.pitch = 0;
        self->srt.roll = 0;
        objAnimSet(self, objdata->unk76C[var_v0_2], 0.0f, 1);
        sp50 = self->modelInsts[self->modelInstIdx];
        mod_func_8001A3FC(sp50, 0, 0, 0.0f, self->srt.scale, &sp8C, &sp54.yaw);
        mod_func_8001A3FC(sp50, 0, 0, 1.0f, self->srt.scale, &sp80, &sp54.yaw);
        sp54.yaw = self->srt.yaw;
        sp54.pitch = 0;
        sp54.roll = 0;
        mathRotateRPY(&sp54, sp80.f);
        sp80.x += self->srt.transl.x;
        sp80.z += self->srt.transl.z;
        self->srt.transl.y -= sp8C.y;
        temp_fv0 = gDLL_27->vtbl->func_DF4(self, sp80.x, self->srt.transl.y, sp80.z, 20.0f);
        objdata->unk738.x = sp80.x;
        objdata->unk738.y = temp_fv0;
        objdata->unk738.z = sp80.z;
        objdata->unk744.y = self->srt.transl.y - objdata->unk738.y;
        objdata->unk750 = dismountSide;
        self->srt.flags &= ~OBJFLAG_MANUAL_PREV_POSITIONS;
        self->curModAnimIdLayered = -1;
        fsa->animTickDelta = 0.016f;
    }
    temp_fv0 = (1.0f - self->animProgress);
    self->srt.transl.y = objdata->unk738.y + (objdata->unk744.y * temp_fv0);
    sp54.transl.x = temp_fv0;
    seqJointEarL = objExpr_func_80034804(self, 5);
    temp_fv0 = sp54.transl.x;
    // @fake
    seqJointEarL++;
    seqJointEarL--;
    if (seqJointEarL != NULL) {
        seqJointEarL->pitch = vehicle->srt.pitch * temp_fv0;
        seqJointEarL->roll = vehicle->srt.roll * temp_fv0;
    }
    dll_vehicle(vehicle)->GetCameraPosition(vehicle, &sp70, &sp74, &sp78);
    gDLL_2_Camera->vtbl->reposition_player(
        ((objdata->unk738.x - sp70) * self->animProgress) + sp70, 
        ((objdata->unk738.y - sp74) * self->animProgress) + sp74, 
        temp= ((objdata->unk738.z - sp78) * self->animProgress) + sp78);
    if ((fsa->enteredAnimState == 0) && (fsa->unk33A != 0)) {
        if (seqJointEarL != NULL) {
            seqJointEarL->pitch = 0;
            seqJointEarL->roll = 0;
        }
        self->shadow->flags &= ~OBJ_SHADOW_FLAG_FADE_OUT;
        self->globalPosition.x = objdata->unk7EC.x;
        self->globalPosition.z = objdata->unk7EC.z;
        camInverseTransformPointByObject(self->globalPosition.x, 0.0f, self->globalPosition.z, &self->srt.transl.x, &sp54.scale, &self->srt.transl.z, self->parent);
        if (objdata->unk750 == 1) {
            self->srt.yaw += 0x4000;
        } else {
            self->srt.yaw -= 0x4000;
        }
        objAnimSet(self, 0, 0.0f, 1);
        objAnim_func_80024DD0(self, 0, 0, 0);
        dll_vehicle(vehicle)->SetMountState(vehicle, VEHICLE_NoRider);
        player_func_7260(self, objdata);
        func_8002674C(self);
        objdata->vehicle = 0;
        return FSA_NEXT_ASYNC(PLAYER_STATE_Standing);
    }
    return 0;
}

// offset: 0x151A0 | func: 101
s32 player_stateCrawl(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    CurveSetup* sp64;
    f32 var_fv0;
    s32 sp5C;
    s32 temp_v0_3;
    Player_Data* objdata;
    s32 v0;

    objdata = self->data;
    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_STATE_Crawl;
    }
    {
        s32 nextState = player_state22(self, fsa, updateRate);
        if (nextState != 0) { return nextState; }
    }
    self->velocity.y = 0.0f;
    switch (self->curModAnimId) {
    case 0x40D:
        var_fv0 = fsa->yAnalogInput / 60.0f;
        if (var_fv0 < 0.0f) {
            var_fv0 = -var_fv0;
        }
        if (var_fv0 < 0.1f) {
            var_fv0 = 0.1f;
        }
        if (var_fv0 > 1.0f) {
            var_fv0 = 1.0f;
        }
        if (fsa->yAnalogInput > 10.0f) {
            fsa->unk278 = (var_fv0 * 0.1f) + 0.1f;
        } else if (fsa->yAnalogInput < -10.0f) {
            fsa->unk278 = -0.1f - (var_fv0 * 0.1f);
        } else {
            fsa->unk278 = 0.0f;
        }
        objGetAnimChange(self, fsa->unk278, &fsa->animTickDelta);
        // incorrect cast?
        v0 = curves_func_800053B0(&objdata->unk4E8, fsa->unk278 / gUpdateRateF);
        fsa->unk278 = 0.0f;
        if (v0 != 0) {
            objAnimSet(self, 0x40F, 0.0f, 0);
            gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, TRUE, 1, 0, NULL, 0, Cam_Ease_All);
        } else {
            self->srt.transl.x = objdata->unk4E8.unk68.x;
            self->srt.transl.y = objdata->unk4E8.unk68.y;
            self->srt.transl.z = objdata->unk4E8.unk68.z;
            self->srt.yaw = mathAtan2f(-objdata->unk4E8.unk74, -objdata->unk4E8.unk7C);
            self->srt.pitch = mathAtan2f(objdata->unk4E8.unk78, sqrtf(SQ(objdata->unk4E8.unk74) + SQ(objdata->unk4E8.unk7C)));
        }
        break;
    case 0x40F:
        fsa->animTickDelta = 0.015f;
        gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 1);
        if (fsa->unk33A != 0) {
            return FSA_NEXT(PLAYER_STATE_Standing);
        }
        break;
    case 0x40E:
        fsa->animTickDelta = 0.015f;
        gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 1);
        curves_func_800053B0(&objdata->unk4E8, fsa->unk278 / gUpdateRateF);
        fsa->unk278 = 0.0f;
        self->srt.transl.x = objdata->unk4E8.unk68.x;
        self->srt.transl.y = objdata->unk4E8.unk68.y;
        self->srt.transl.z = objdata->unk4E8.unk68.z;
        self->srt.yaw = mathAtan2f(objdata->unk4D8.x, objdata->unk4D8.z);
        self->srt.pitch = mathAtan2f(objdata->unk4D8.y, sqrtf(SQ(objdata->unk4D8.x) + SQ(objdata->unk4D8.z)));
        if (fsa->unk33A != 0) {
            objAnimSet(self, 0x40D, 0.0f, 0);
        }
        break;
    default:
        sp5C = 0x1F;
        temp_v0_3 = gDLL_26_Curves->vtbl->func_1E4(self->srt.transl.x, self->srt.transl.y, self->srt.transl.z, &sp5C, 1, 0);
        if (temp_v0_3 != -1) {
            sp64 = gDLL_26_Curves->vtbl->FindByUID(temp_v0_3);
            self->srt.transl.x = sp64->pos.x;
            self->srt.transl.y = sp64->pos.y;
            self->srt.transl.z = sp64->pos.z;
            self->srt.yaw = mathAtan2f(objdata->unk4D8.x, objdata->unk4D8.z);
            self->srt.pitch = mathAtan2f(objdata->unk4D8.y, sqrtf(SQ(objdata->unk4D8.x) + SQ(objdata->unk4D8.z)));
            objdata->unk4E8.numControlPoints = gDLL_26_Curves->vtbl->func_E40(sp64, &objdata->unk584, &objdata->unk5D4, &objdata->unk624, NULL);
            objdata->unk4E8.unk80 = 0;
            objdata->unk4E8.unk84 = &objdata->unk584;
            objdata->unk4E8.unk88 = &objdata->unk5D4;
            objdata->unk4E8.unk8C = &objdata->unk624;
            objdata->unk4E8.splineFunc = curvesHermite;
            objdata->unk4E8.splineConverterFunc = curvesHermiteConverter;
            curvesMove(&objdata->unk4E8);
        }
        objAnimSet(self, 0x40E, 0.0f, 0);
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMCRAWL, TRUE, 0, 0, NULL, 40, Cam_Ease_All);
        break;
    }

    return 0;
}


// offset: 0x15744 | func: 102
s32 player_statePushBlockAway(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata;
    f32 var_fv0;
    f32 var_fv1;
    s32 var_a0;
    s32 var_v0;
    s32 var_v0_2;

    objdata = self->data;
    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_STATE_Push_Block_Away;
    }
    player_func_A024(self, fsa);
    if (fsa->enteredAnimState != 0) {
        var_fv0 = objdata->unk680.unk0.x;
        var_a0 = 0;
        if (var_fv0 < 0.0f) {
            var_a0 = 1;
            var_fv0 = -var_fv0;
        }
        var_fv1 = objdata->unk680.unk0.z;
        var_v0_2 = 0;
        if (var_fv1 < 0.0f) {
            var_v0_2 = 1;
            var_fv1 = -var_fv1;
        }
        if (var_fv1 < var_fv0) {
            if (var_a0 != 0) {
                objdata->unk680.unk2E = 0;
            } else {
                objdata->unk680.unk2E = 1;
            }
        } else if (var_v0_2 != 0) {
            objdata->unk680.unk2E = 2;
        } else {
            objdata->unk680.unk2E = 3;
        }
        objAnimSet(self, 0x57, 0.0f, 0);
        fsa->animTickDelta = 0.016f;
        dll_amSfx->Play(self, objdata->unk3B8[mathRnd(0, 3) + 15], MAX_VOLUME, NULL, NULL, 0, NULL);
    }
    if (fsa->unk33A != 0) {
        return FSA_NEXT_ASYNC(PLAYER_STATE_Standing);
    }
    return 0;
}

// offset: 0x158E0 | func: 103
s32 player_stateBlockPushing(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    u8 temp_v1;
    s32 var_a3;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    Object* sp58;
    s32 sp54;
    s32 sp50;
    Player_Data* objdata;
    f32 temp_fv0_2;
    AttentionCam_Params sp44;

    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_STATE_Block_Pushing;
    }
    objdata = self->data;
    objdata->unk8BD |= 4;
    if (fsa->enteredAnimState != 0) {
        objdata->unk8A9 = 1;
        sp44.endThresholdDegrees = 0;
        sp44.playWhooshSound = TRUE;
        sp44.doIntersectCheck = TRUE;
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_ATTENTIONCAM, TRUE, 0, sizeof(sp44), &sp44, 0, Cam_Ease_All);
        fsa->flags |= 0x4000;
        fsa->animExitAction = player_func_16204;
        fsa->unk278 = 0.0f;
    }
    fsa->unk27C = 0.0f;
    sp54 = -1;
    sp50 = objdata->unk680.unk2C;
    sp58 = objdata->unk680.unk28;
    switch (self->curModAnimId) {
    case 0x5E:
        fsa->animTickDelta = 0.035f;
        if (!(fsa->unk30C & 0x8000)) {
            fsa->animTickDelta = -0.035f;
        }
        gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 1);
        if ((self->animProgress < 0.1f) && (fsa->animTickDelta < 0.0f)) {
            return FSA_NEXT(PLAYER_STATE_Standing);
        }
        if (fsa->unk33A != 0) {
            if (self->animProgress == 1.0f) {
                objAnimSet(self, 0x5F, 0.0f, 0);
                break;
            }
            return FSA_NEXT(PLAYER_STATE_Standing);
        }
    case 0x73:
        break;
    case 0x5F:
        temp_fv0_2 = fsa->yAnalogInput;
        fsa->animTickDelta = 0.01f;
        fsa->unk278 = 0.0f;
        if (temp_fv0_2 > 10.0f) {
            objdata->unk680.unk2C++;
            objAnimSet(self, 0x48, 0.0f, 0);
        } else if (temp_fv0_2 < -10.0f) {
            objdata->unk680.unk2C--;
            objAnimSet(self, 0x62, 0.0f, 0);
        }
        if (!(fsa->unk30C & 0x8000)) {
            objAnimSet(self, 0x5E, 0.99f, 0);
        }
        break;
    case 0x48:
        fsa->animTickDelta = 0.024f;
        gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 0);
        if (fsa->unk33A != 0) {
            sp50++;
            sp54 = 0x4A;
        }
        break;
    case 0x62:
        fsa->animTickDelta = 0.015f;
        gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 1);
        if (fsa->unk33A != 0) {
            sp50--;
            sp54 = 0x63;
        }
        break;
    case 0x4A:
    case 0x4B:
        objdata->flags |= 0x200;
        fsa->animTickDelta = 0.02f;
        if (sp58 != NULL) {
            fsa->animTickDelta += mathSinfInterp(-self->srt.pitch) * 0.02f;
            var_a3 = 1;
        } else {
            fsa->unk278 = 0.0f;
            var_a3 = 0;
        }
        gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, var_a3);
        if ((fsa->unk33A != 0) || (objdata->unk680.unk2D != 0)) {
            if ((fsa->yAnalogInput > 10.0f) && (objdata->unk680.unk2D == 0)) {
                if (self->curModAnimId == 0x4A) {
                    sp50++;
                    sp54 = 0x4B;
                } else {
                    sp50--;
                    sp54 = 0x4A;
                }
            } else {
                sp50 = 0;
                fsa->unk33A = 0;
                if (self->curModAnimId == 0x4A) {
                    sp54 = 0x4E;
                } else {
                    sp54 = 0x4D;
                }
            }
        }
        if (sp58 != NULL) {
            camTransformPointByObject(objdata->unk680.unk10.x, objdata->unk680.unk10.y, objdata->unk680.unk10.z, &self->srt.transl.x, &sp64, &self->srt.transl.z, sp58);
            self->srt.transl.x += objdata->unk680.unk0.x * 14.5f;
            self->srt.transl.z += objdata->unk680.unk0.z * 14.5f;
            player_func_7260(self, objdata);
            self->srt.pitch = fsa->unk4.relativeFloorPitchSmooth;
        }
        break;
    case 0x63:
    case 0x64:
        fsa->animTickDelta = 0.015f;
        if (sp58 != NULL) {
            fsa->animTickDelta += mathSinfInterp(self->srt.pitch) * 0.015f;
            var_a3 = 1;
        } else {
            fsa->unk278 = 0.0f;
            var_a3 = 0;
        }
        gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, var_a3);
        if (fsa->unk33A != 0) {
            if (fsa->yAnalogInput < -10.0f) {
                if (self->curModAnimId == 0x63) {
                    sp50--;
                    sp54 = 0x64;
                } else {
                    sp50++;
                    sp54 = 0x63;
                }
            } else {
                sp50 = 0;
                fsa->unk33A = 0;
                sp54 = 0x65;
            }
        }
        if (sp58 != NULL) {
            camTransformPointByObject(objdata->unk680.unk10.x, objdata->unk680.unk10.y, objdata->unk680.unk10.z, &self->srt.transl.x, &sp64, &self->srt.transl.z, sp58);
            self->srt.transl.x += objdata->unk680.unk0.x * 9.0f;
            self->srt.transl.z += objdata->unk680.unk0.z * 9.0f;
            player_func_7260(self, objdata);
            self->srt.pitch = fsa->unk4.relativeFloorPitchSmooth;
        }
        break;
    case 0x4D:
    case 0x4E:
    case 0x65:
        fsa->animTickDelta = 0.028f;
        gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 1);
        if (fsa->unk33A != 0) {
            return FSA_NEXT(PLAYER_STATE_Standing);
        }
        break;
    default:
        objdata->unk680.unk2C = 0;
        self->srt.yaw = mathAtan2f(objdata->unk680.unk0.x, objdata->unk680.unk0.z);
        if (sp58 != NULL) {
            camTransformPointByObject(objdata->unk680.unk10.x, objdata->unk680.unk10.y, objdata->unk680.unk10.z, &self->srt.transl.x, &sp64, &self->srt.transl.z, sp58);
            self->srt.transl.x += objdata->unk680.unk0.x * 11.45f;
            self->srt.transl.z += objdata->unk680.unk0.z * 11.45f;
            player_func_7260(self, objdata);
        } else {
            self->srt.transl.x = objdata->unk680.unk10.x + (objdata->unk680.unk0.x * 11.45f);
            self->srt.transl.z = objdata->unk680.unk10.z + (objdata->unk680.unk0.z * 11.45f);
            player_func_7260(self, objdata);
        }
        objAnimSet(self, 0x5E, 0.0f, 0);
        break;
    }

    if (sp58 != NULL) {
        temp_v1 = ((DLL_Unknown *)sp58->dll)->vtbl->func[7].withFiveArgsCustom3(sp58, self, (s8) objdata->unk680.unk2C, &sp60, &sp5C);
        if (temp_v1 == 1) {
            self->srt.transl.x = sp58->srt.transl.x + sp60;
            self->srt.transl.z = sp58->srt.transl.z + sp5C;
            player_func_7260(self, objdata);
        } else if (temp_v1 == 2) {
            objdata->unk680.unk2D = 1;
        }
    }
    if (sp54 != -1) {
        objdata->unk680.unk2C = sp50;
        objAnimSet(self, sp54, 0.0f, 0);
    }
    return 0;
}

// offset: 0x16204 | func: 104
static void player_func_16204(Object* player, ObjFSA_Data *fsa) {
    fsa->flags &= ~0x4000;
}

// offset: 0x16220 | func: 105
s32 player_state42(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Object* temp_v0;
    Object* temp_v0_2;
    f32 var_fv0;
    Player_Data* objdata;

    objdata = self->data;
    func_800267A4(self);
    fsa->unk27C = 0.0f;
    fsa->animExitAction = player_func_1660C;
    objdata->unk8A9 = 1;
    if (self->curModAnimId == 0xC7) {
        fsa->animTickDelta = 0.01f;
        fsa->unk278 = 0.0f;
        if (self->animProgress > 0.5f) {
            if (objdata->unk708->srt.flags & OBJFLAG_INVISIBLE) {
                objdata->unk710 -= 0.04f * updateRate;
            } else {
                gDLL_28_ScreenFade->vtbl->fade(0x3C, 1);
            }
            temp_v0 = objdata->unk708;
            temp_v0->srt.flags |= OBJFLAG_INVISIBLE;
            func_800267A4(objdata->unk708);
            if (objdata->unk710 < 0.0f) {
                objdata->unk710 = 0.0f;
            }
        } else {
            objdata->unk710 = 1.0f;
            self->srt.yaw += (s32) (objAngleToObjectXZ(self, objdata->unk708, 0) * (s32) updateRate) >> 4;
        }
        temp_v0_2 = objdata->unk708;
        temp_v0_2->srt.scale = temp_v0_2->def->scale * (0.5f + (objdata->unk710 * 0.5f));
        if ((fsa->unk33A != 0) && (gDLL_28_ScreenFade->vtbl->is_complete != NULL)) {
            gDLL_3_Animation->vtbl->start_obj_sequence(0, self, -1);
            gDLL_28_ScreenFade->vtbl->fade_reversed(0x3C, 1);
            fsa->animStateTime = 0;
        }
    } else {
        var_fv0 = (objdata->unk708->srt.transl.y - self->srt.transl.y) / 70.0f;
        if (var_fv0 > 0.2f) {
            var_fv0 += 0.4f;
        }
        objAnimSet(self, 0xC7, var_fv0, 0);
        objdata->unk710 = 1.0f;
    }
    return 0;
}

// offset: 0x164DC | func: 106
s32 player_stateCollecting(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;

    fsa->animExitAction = player_func_1660C;
    fsa->unk27C = 0.0f;
    func_800267A4(self);
    objdata->unk8A9 = 1;
    if (self->curModAnimId == 0xC7) {
        fsa->animTickDelta = 0.02f;
        fsa->unk278 = 0.0f;
        objdata->unk708->srt.flags |= OBJFLAG_INVISIBLE;
        func_800267A4(objdata->unk708);
        if (self->animProgress > 0.8f) {
            objdata->unk708 = NULL;
            return FSA_NEXT(PLAYER_STATE_Standing);
        }
        objdata->unk708->srt.scale = objdata->unk708->def->scale * (1.0f - self->animProgress);
    } else {
        objAnimSet(self, 0xC7, 0.0f, 0);
    }
    return 0;
}

// offset: 0x1660C | func: 107
static void player_func_1660C(Object* player, ObjFSA_Data* fsa) {
    func_8002674C(player);
}

// offset: 0x16648 | func: 108
s32 player_stateRopeClimbStart(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;
    s32 pad;
    Vec3f sp7C;
    Vec3f sp70;
    f32 animTickDelta;
    f32 temp_fa1;
    f32 var_fv0;
    s16 pad_sp62;
    s16 sp60;
    ModelInstance* modelInstance = self->modelInsts[self->modelInstIdx];
    s32 pad2;
    Vec3f sp4C;
    u8 animArg;

    {
        s32 nextState = player_state22(self, fsa, updateRate);
        if (nextState) { return nextState; }
    }

    // @fake
    if ((_bss_200 && _bss_200) && _bss_200) {}
    _bss_202 = _bss_200;
    animArg = 0;

    switch (_bss_200) {
    case 0:
        if (fsa->unk33A != 0) {
            self->globalPosition.x = objdata->unk7EC.x;
            self->globalPosition.y = objdata->unk7EC.y;
            self->globalPosition.z = objdata->unk7EC.z;
            camInverseTransformPointByObject(self->globalPosition.x, self->globalPosition.y, self->globalPosition.z, &self->srt.transl.x, &self->srt.transl.y, &self->srt.transl.z, self->parent);
            objAnimSet(self, _data_69C[1], 0.0f, 1);
            fsa->animTickDelta = 0.01f;
            _bss_202 = _bss_200 = 1;
            mod_func_8001A3FC(modelInstance, 0, 0, 0.0f, self->srt.scale, &sp7C, &sp60);
            self->srt.transl.y -= sp7C.f[1];
            temp_fa1 = (_bss_1B0[2] + (objdata->unk6B0.unk0.y - objdata->unk7EC.y));
            self->velocity.y = sqrtf(-temp_fa1 * -5.6f);
            self->velocity.y = sqrtf(-temp_fa1 * -0.34f);
            sp4C.f[0] = _bss_1F8[0] * objdata->unk6B0.unkC.x;
            sp4C.f[1] = _bss_1F8[0] * objdata->unk6B0.unkC.y;
            sp4C.f[2] = _bss_1F8[0] * objdata->unk6B0.unkC.z;
            sp70.f[0] = objdata->unk6B0.unk1C.x + sp4C.x;
            sp70.f[1] = objdata->unk6B0.unk1C.y + sp4C.y;
            sp70.f[2] = objdata->unk6B0.unk1C.z + sp4C.z;
            fsa->unk2EC.f[0] = sp70.f[0] - self->srt.transl.x;
            fsa->unk2EC.f[1] = 0.0f;
            fsa->unk2EC.f[2] = sp70.f[2] - self->srt.transl.z;
            _bss_204 = self->srt.transl.x;
            _bss_208 = self->srt.transl.z;
        } else {
            self->velocity.y = 0.0f;
            gDLL_18_objfsa->vtbl->func10(self, fsa, updateRate, 0.1f);
        }
        break;
    case 1:
        temp_fa1 = _bss_1B0[2] + objdata->unk6B0.unk0.y;
        self->velocity.y += -0.17f * updateRate;
        var_fv0 = (objdata->unk7EC.y - objdata->unk6B0.unk0.z) / (temp_fa1 - objdata->unk6B0.unk0.z);
        if (var_fv0 < 0.0f) {
            var_fv0 = 0.0f;
        } else if (var_fv0 > 1.0f) {
            var_fv0 = 1.0f;
        }
        self->srt.transl.x = (fsa->unk2EC.f[0] * var_fv0) + _bss_204;
        self->srt.transl.z = (fsa->unk2EC.f[2] * var_fv0) + _bss_208;
        if ((temp_fa1 - 1.0f) <= objdata->unk7EC.y) {
            if (objdata->unk848 == 0) {
                objdata->unk848 = dll_amSfx->Play(self, SOUND_768_Rope_Climb, MAX_VOLUME, NULL, NULL, 0, NULL);
                dll_amSfx->SetPitch(objdata->unk848, (mathRnd(-15, 15) / 100.0f) + 1.0f);
            }
            _bss_200 = 7;
            animArg = 1;
            animTickDelta = 0.035f;
            objAnimSet(self, 16, 0.0f, 1);
            fsa->animTickDelta = 0.035f;
            self->srt.transl.x = objdata->unk6B0.unk1C.x;
            self->srt.transl.y = objdata->unk6B0.unk1C.y;
            self->srt.transl.z = objdata->unk6B0.unk1C.z;
            self->velocity.y = 0.0f;
        }
        break;
    case 7:
    case 8:
        if (fsa->unk33A != 0) {
            self->globalPosition.x = objdata->unk7EC.x;
            self->globalPosition.y = objdata->unk7EC.y;
            self->globalPosition.z = objdata->unk7EC.z;
            camInverseTransformPointByObject(self->globalPosition.x, self->globalPosition.y, self->globalPosition.z, &self->srt.transl.x, &self->srt.transl.y, &self->srt.transl.z, self->parent);
            player_func_7260(self, objdata);
            objAnimSet(self, _data_6C0[0], 0.0f, 1);
            return FSA_NEXT(PLAYER_STATE_Rope_Climb);
        }
        break;
    case 2:
        if (fsa->unk33A != 0) {
            if (fsa->yAnalogInput > 5.0f) {
                self->globalPosition.x = objdata->unk7EC.x;
                self->globalPosition.y = objdata->unk7EC.y;
                self->globalPosition.z = objdata->unk7EC.z;
                camInverseTransformPointByObject(self->globalPosition.x, self->globalPosition.y, self->globalPosition.z, &self->srt.transl.x, &self->srt.transl.y, &self->srt.transl.z, self->parent);
                player_func_7260(self, objdata);
                objAnimSet(self, _data_6C0[0], 0.0f, 1);
                return FSA_NEXT(PLAYER_STATE_Rope_Climb);
            }
            if (fsa->yAnalogInput < -5.0f) {
                return FSA_NEXT(PLAYER_STATE_Rope_Climb_End);
            }
            _bss_200 = 3;
            animTickDelta = 0.008f;
        }
        break;
    case 3:
        if (fsa->yAnalogInput > 5.0f) {
            self->globalPosition.x = objdata->unk7EC.x;
            self->globalPosition.y = objdata->unk7EC.y;
            self->globalPosition.z = objdata->unk7EC.z;
            camInverseTransformPointByObject(self->globalPosition.x, self->globalPosition.y, self->globalPosition.z, &self->srt.transl.x, &self->srt.transl.y, &self->srt.transl.z, self->parent);
            player_func_7260(self, objdata);
            objAnimSet(self, _data_6C0[0], 0.0f, 1);
            return FSA_NEXT(PLAYER_STATE_Rope_Climb);
        }
        if (fsa->yAnalogInput < -5.0f) {
            return FSA_NEXT(PLAYER_STATE_Rope_Climb_End);
        }
        break;
    default:
        _bss_200 = 0;
        animTickDelta = 0.029f;
        fsa->unk2F8 = objdata->unk6B0.unk54 - self->srt.yaw;
        if (objdata->unk6B0.unk45 == 0) {
            fsa->unk2F8 += M_180_DEGREES;
        }
        if (fsa->unk2F8 > M_180_DEGREES) {
            fsa->unk2F8 += -(M_360_DEGREES - 1);
        }
        if (fsa->unk2F8 < -M_180_DEGREES) {
            fsa->unk2F8 += (M_360_DEGREES - 1);
        }
        fsa->unk2A0 = 0.0f;
        break;
    }

    if (_bss_202 != _bss_200) {
        objAnimSet(self, _data_69C[_bss_200], 0.0f, animArg);
        fsa->animTickDelta = animTickDelta;
    }

    player_func_7260(self, objdata);

    return 0;
}

// offset: 0x16EB4 | func: 109
s32 player_stateRopeClimb(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    f32 stickY;
    f32 animProgress;
    f32 animTickDelta;
    Vec3f sp80;
    Vec3f sp74;
    ModelInstance* modelInstance;
    Player_Data* objdata;
    s16 pad_sp6A;
    s16 sp68;
    f32 x;
    f32 y;
    f32 z;
    Object* rope;
    s32 pad;

    objdata = self->data;

    if (fsa->enteredAnimState) {
        if ((self->curModAnimId == _data_6C0[0]) || (self->curModAnimId == _data_6C8[0])) {
            _bss_200 = 8;
        } else {
            _bss_200 = 9;
        }

        // @fake
        if ((s32)&self->srt.transl.x) {}
        if ((s32)&self->srt.transl.y) {}
        if ((s32)&self->srt.transl.z) {}
    }

    {
        s32 nextState = player_state22(self, fsa, updateRate);
        if (nextState) { return nextState; }
    }

    x = self->srt.transl.x;
    y = self->srt.transl.y;
    z = self->srt.transl.z;
    self->velocity.y = 0.0f;

    stickY = fsa->yAnalogInput / 60.0f;
    if (stickY < 0.0f) {
        stickY = -stickY;
    }
    if (stickY < 0.1f) {
        stickY = 0.1f;
    }
    // @fake
    if (!objdata) {}
    if (stickY > 0.8f) {
        stickY = 0.8f;
    }

    modelInstance = self->modelInsts[self->modelInstIdx];
    animProgress = 0.0f;
    animTickDelta = fsa->animTickDelta;
    _bss_202 = _bss_200;

    switch (_bss_200) {
    case 8:
    case 9:
    case 12:
    case 13:
        rope = objdata->unk6B0.unk38;
        dll_DFropenode(rope)->func8(rope, objdata->unk6B0.unk48, &self->srt.transl.x, &self->srt.transl.y, &self->srt.transl.z);
        self->curModAnimIdLayered = -1;
        animTickDelta = 0.0f;
        if (_bss_200 & 1) {
            _bss_200 = 1;
        } else {
            _bss_200 = 0;
        }
        break;
    case 6:
    case 7:
    case 10:
    case 11:
        return FSA_NEXT(PLAYER_STATE_Rope_Climb_End);
    case 4:
    case 5:
        rope = objdata->unk6B0.unk38;
        dll_DFropenode(rope)->func8(rope, objdata->unk6B0.unk48, &self->srt.transl.x, &self->srt.transl.y, &self->srt.transl.z);
        if (fsa->yAnalogInput > 5.0f) {
            objAnimSetProgress(self, 0.0f);
        } else if (fsa->yAnalogInput < -5.0f) {
            objAnimSetProgress(self, 0.0f);
        } else if ((fsa->unk310 & A_BUTTON) && (mainGetBits(BIT_Player_Rope_Controls_No_Letting_Go) == FALSE)) {
            objAnimSet(self, 18, 0.0f, 1);
            fsa->animTickDelta = 0.2f;
            fsa->unk278 = 0.0f;
            self->velocity.y = 0.0f;
            return FSA_NEXT(PLAYER_STATE_Rope_Climb_End);
        } else {
            break;
        }
    default:
        if (self->animProgress == 0.0f) {
            if (fsa->yAnalogInput > 5.0f) {
                if (((objdata->unk6B0.unk48 < 0.3f) && (objdata->unk6B0.unk45 == 1)) || ((objdata->unk6B0.unk48 > 6.7f) && (objdata->unk6B0.unk45 == 0))) {
                    objAnimSet(self, 18, 0.0f, 1);
                    fsa->animTickDelta = 0.2f;
                    fsa->unk278 = 0.0f;
                    self->velocity.y = 0.0f;
                    return FSA_NEXT(PLAYER_STATE_Rope_Climb_End);
                }

                animTickDelta = (stickY * 0.033999998f) + 0.015f;
                if (_bss_200 >= 2) {
                    if (_bss_200 & 1) {
                        _bss_200 = 1;
                    } else {
                        _bss_200 = 0;
                    }
                }
            } else if (fsa->yAnalogInput < -5.0f) {
                pad_sp6A = objdata->unk6B0.unk45;
                objdata->unk6B0.unk45 = pad_sp6A == 0;
                objdata->unk6B0.unk50 = -objdata->unk6B0.unk50;
                self->srt.yaw += M_180_DEGREES;
                animProgress = 0.99f;
                animTickDelta = -((stickY * 0.013000001f) + 0.015f);
                if (_bss_200 & 1) {
                    _bss_200 = 2;
                } else {
                    _bss_200 = 3;
                }
            } else if (objAnim_func_80024E2C(self) == 0) {
                animTickDelta = 0.01f;
                if (((_bss_200 & 1) != FALSE) && (_bss_200 != 5)) {
                    _bss_200 = 5;
                } else if (((_bss_200 & 1) == FALSE) && (_bss_200 != 4)) {
                    _bss_200 = 4;
                }
                break;
            }
        }

        if (self->animProgress == 1.0f) {
            if (fsa->yAnalogInput < -5.0f) {
                pad_sp6A = objdata->unk6B0.unk45;
                objdata->unk6B0.unk45 = pad_sp6A == 0;
                objdata->unk6B0.unk50 = -objdata->unk6B0.unk50;
                self->srt.yaw += M_180_DEGREES;
                animTickDelta = -((stickY * 0.01f) + 0.025f);
                if (_bss_200 < 2) {
                    _bss_200 += 2;
                    animProgress = 0.99f;
                }
            } else {
                animTickDelta = 0.0f;
                if (_bss_200 < 2) {
                    _bss_200 ^= 1;
                    animProgress = 0.0f;
                }
                rope = objdata->unk6B0.unk38;
                dll_DFropenode(rope)->func9(rope, &objdata->unk6B0.unk4C, objdata->unk6B0.unk50);
                objdata->unk6B0.unk48 = objdata->unk6B0.unk4C;
                self->animProgress = 0.0f;
            }
        }

        if (fsa->unk308 & 1) {
            objdata->unk848 = dll_amSfx->Play(self, SOUND_768_Rope_Climb, mathRnd(0x32, MAX_VOLUME), NULL, NULL, 0, NULL);
            dll_amSfx->SetPitch(objdata->unk848, (mathRnd(-15, 15) / 100.0f) + 1.0f);
        }

        if (animTickDelta < 0.0f) {
            animTickDelta = -((stickY * 0.013000001f) + 0.015f);
        } else if (animTickDelta > 0.0f) {
            animTickDelta = (stickY * 0.033999998f) + 0.015f;
        }

        rope = objdata->unk6B0.unk38;
        dll_DFropenode(rope)->func8(rope, objdata->unk6B0.unk48, &self->srt.transl.x, &self->srt.transl.y, &self->srt.transl.z);
        stickY = objdata->unk6B0.unk4C;
        rope = objdata->unk6B0.unk38;
        dll_DFropenode(rope)->func9(rope, &stickY, objdata->unk6B0.unk50 * self->animProgress);
        rope = objdata->unk6B0.unk38;
        dll_DFropenode(rope)->func8(rope, stickY, &x, &y, &z);
        rope = objdata->unk6B0.unk38;
        dll_DFropenode(rope)->func10(rope, stickY, 1.0f);
        break;
    }

    gDLL_2_Camera->vtbl->reposition_player(x, y, z);
    fsa->animTickDelta = animTickDelta;

    if (_bss_202 != _bss_200) {
        objAnimSet(self, _data_6B0[_bss_200], animProgress, 1);
        if ((_bss_200 < 2) && (objdata->unk6B0.unk46 == 0)) {
            mod_func_8001A3FC(modelInstance, 0, 0, 0.0f, self->srt.scale, &sp80, &sp68);
            mod_func_8001A3FC(modelInstance, 0, 0, 1.0f, self->srt.scale, &sp74, &sp68);
            objdata->unk6B0.unk28.x = sp74.f[0] - sp80.f[0];
            objdata->unk6B0.unk28.z = sp74.f[2] - sp80.f[2];
            objdata->unk6B0.unk50 = sqrtf(SQ(objdata->unk6B0.unk28.x) + SQ(objdata->unk6B0.unk28.z));
            if (objdata->unk6B0.unk45 == 1) {
                objdata->unk6B0.unk50 = -objdata->unk6B0.unk50;
            }
            objdata->unk6B0.unk46 = 1;
        }
    }

    player_func_7260(self, self->data);

    return 0;
}

// offset: 0x178A0 | func: 110
s32 player_stateRopeEnd(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    player_func_7260(self, self->data);
    return FSA_NEXT(PLAYER_STATE_Falling);
}

// offset: 0x178EC | func: 111
s32 player_state47(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;

    if (fsa->enteredAnimState != 0) {
        objAnimSet(self, 0xEF, 0.0f, 1);
        fsa->animTickDelta = 0.015f;
        fsa->unk278 = 0.0f;
        fsa->unk27C = 0.0f;
        self->velocity.x = 0.0f;
        self->velocity.y = 0.0f;
        self->velocity.z = 0.0f;
    }
    if ((objdata->unk708 != NULL) && (self->animProgress > 0.66f)) {
        ((DLL_Unknown *)objdata->unk708->dll)->vtbl->func[7].withFiveArgsCustom2(
            objdata->unk708,
            self,
            2.0f * -mathSinfInterp(self->srt.yaw),
            0x40400000,
            2.0f * -mathCosfInterp(self->srt.yaw)
        );
        objdata->unk708->srt.flags &= ~OBJFLAG_INVISIBLE;
        func_8002674C(objdata->unk708);
        objdata->unk708 = NULL;
    }
    if (fsa->unk33A != 0) {
        gDLL_1_cmdmenu->vtbl->disable_buttons(0);
        return FSA_NEXT(PLAYER_STATE_Standing);
    }
    return 0;
}

// offset: 0x17A88 | func: 112
s32 player_stateHurtTumbling(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    fsa->unk341 = 3;
    if (fsa->enteredAnimState != 0) {
        objAnimSet(self, 0x88, 0.25f, 0);
    }

    fsa->animTickDelta = 0.01f;
    fsa->unk278 = 0.0f;
    gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 2);
    if (fsa->unk33A != 0) {
        return FSA_NEXT(player_func_A018());
    }
    return 0;
}

// offset: 0x17B5C | func: 113
s32 player_stateHurtStunned(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    player_func_A024(self, fsa);
    fsa->unk341 = 3;
    if (fsa->enteredAnimState != 0) {
        objAnimSet(self, 0x42F, 0.0f, 0);
    }
    fsa->animTickDelta = 0.006f;
    if (fsa->unk33A != 0) {
        return FSA_NEXT(player_func_A018());
    }
    return 0;
}

// offset: 0x17C14 | func: 114
s32 player_stateHurtFlattened(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Object* hitBy;
    Player_Data* objdata;

    objdata = self->data;
    fsa->unk341 = 3;
    if (fsa->enteredAnimState != 0) {
        func_80025F40(self, &hitBy, NULL, NULL);
        self->srt.yaw = mathAtan2f(-hitBy->velocity.x, -hitBy->velocity.z);
        objAnimSet(self, 0x407, 0.0f, 0);
        fsa->animTickDelta = 0.015f;
    }
    switch (self->curModAnimId) {
    case 0x407:
        if (fsa->unk33A != 0) {
            if (objdata->stats->health <= 0) {
                return FSA_NEXT(PLAYER_STATE_Dead);
            }
            objAnimSet(self, 0x408, 0.0f, 0);
            fsa->animTickDelta = 0.02f;
        }
        break;
    case 0x408:
        if (fsa->unk33A != 0) {
            return FSA_NEXT(player_func_A018());
        }
        break;
    }

    gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 1);
    return 0;
}

// offset: 0x17DA8 | func: 115
s32 player_state51(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;

    fsa->unk341 = 3;
    if (fsa->enteredAnimState != 0) {
        objAnimSet(self, 0x44C, 0.0f, 0);
        fsa->animTickDelta = 0.013f;
    }
    switch (self->curModAnimId) {
    case 0x44C:
        if (fsa->unk33A != 0) {
            if (objdata->stats->health <= 0) {
                return FSA_NEXT(PLAYER_STATE_Dead);
            }
            objAnimSet(self, 0x44D, 0.0f, 0);
            fsa->animTickDelta = 0.02f;
        }
        break;
    case 0x44D:
        if (fsa->unk33A != 0) {
            return FSA_NEXT(player_func_A018());
        }
        break;
    }

    gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 1);
    return 0;
}

// offset: 0x17EF0 | func: 116
s32 player_stateDead(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    if (fsa->enteredAnimState != 0) {
        player_func_9F1C(self, /*revivingNotAllowed*/FALSE);
        gDLL_3_Animation->vtbl->start_obj_sequence(8, self, -1);
    }
    fsa->unk341 = 3;
    fsa->unk278 = 0.0f;
    fsa->unk27C = 0.0f;
    return 0;
}

// offset: 0x17F90 | func: 117
s32 player_stateTargettingIdle(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    s32 nextState;

    if (fsa->enteredAnimState != 0) {
        objAnimSet(self, 0x89, 0.0f, 0);
        player_func_A024(self, fsa);
    }
    fsa->animTickDelta = 0.012f;
    fsa->unk2B0 = 4.0f;
    gDLL_18_objfsa->vtbl->func16(self, fsa, updateRate, 1.65f);
    gDLL_18_objfsa->vtbl->turn_to_target(self, fsa, updateRate, 4);
    if (fsa->speed > 0.0f) {
        return FSA_NEXT(PLAYER_STATE_Targetting_Moving);
    }
    nextState = player_state56(self, fsa, updateRate);
    if (nextState != 0) {
        return nextState;
    }
    return 0;
}

// offset: 0x180D4 | func: 118
s32 player_stateTargettingMoving(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    u8 temp_t4;
    u8 sp56;
    f32 sp50;
    f32 temp_fv0;
    f32 sp48;
    f32 var_ft4;
    f32 sp40;
    s32 temp_v0;
    s16 sp3A;
    s32 pad;

    sp56 = 0;
    while (self->curModAnimId != _data_128[sp56] && sp56 < 12) {
        sp56++;
    }
    if (sp56 >= 12) {
        sp56 = 0;
    }
    if (sp56 & 1) {
        sp56--;
    }
    sp3A = mathAtan2f(fsa->xAnalogInput, -fsa->yAnalogInput) - (fsa->unk324 & 0xFFFF & 0xFFFF);
    sp50 = -mathSinfInterp(sp3A) * fsa->analogInputPower * 1.65f;
    var_ft4 = -mathCosfInterp(sp3A) * fsa->analogInputPower * 1.65f;
    if (fsa->analogInputPower < 0.02f) {
        sp50 = 0.0f;
        var_ft4 = 0.0f;
    }
    self->velocity.x += ((sp50 - self->velocity.x) * updateRate) / fsa->unk2B0;
    self->velocity.z += ((var_ft4 - self->velocity.z) * updateRate) / fsa->unk2B0;
    fsa->speed = sqrtf(SQ(self->velocity.x) + SQ(self->velocity.z));
    if (fsa->speed < 0.04f) {
        fsa->speed = 0.0f;
        self->velocity.x = 0.0f;
        self->velocity.z = 0.0f;
    }
    sp48 = mathSinfInterp(self->srt.yaw);
    temp_fv0 = mathCosfInterp(self->srt.yaw);
    fsa->unk27C = (self->velocity.x * temp_fv0) - (self->velocity.z * sp48);
    fsa->unk278 = (-self->velocity.z * temp_fv0) - (self->velocity.x * sp48);
    gDLL_18_objfsa->vtbl->turn_to_target(self, fsa, updateRate, 4);
    temp_t4 = (sp56 >> 1);
    if (fsa->speed < _data_748[temp_t4]) {
        if (sp56 == 4) {
            return FSA_NEXT(PLAYER_STATE_Targetting_Idle);
        }
        sp56 -= 4;
    } else if (_data_748[temp_t4 + 1] <= fsa->speed) {
        if (sp56 == 0) {
            if (fsa->unk278 > 0.0f) {
                objAnimSet(self, _data_128[0], 0.0f, 0);
            } else {
                objAnimSet(self, _data_128[1], 0.0f, 0);
            }
        }
        sp56 += 4;
    }
    if (fsa->unk278 > 0.0f && self->curModAnimId != _data_128[sp56]) {
        objAnimSet(self, _data_128[sp56], self->animProgress, 0);
        fsa->unk33A = 0;
    } else if (fsa->unk278 < 0.0f && self->curModAnimId != _data_128[sp56 + 1]) {
        objAnimSet(self, _data_128[sp56 + 1], self->animProgress, 0);
        fsa->unk33A = 0;
    }
    if (objGetAnimChange(self, fsa->speed, &sp40) != 0) {
        fsa->animTickDelta = sp40;
    }
    if (fsa->speed != 0.0f) {
        sp40 = fsa->unk27C / fsa->speed;
    } else {
        sp40 = 0.0f;
    }
    temp_v0 = sp40 * 1023.0f;
    if (temp_v0 < 0) {
        temp_v0 = -temp_v0;
    }
    if (temp_v0 > 0x3FF) {
        temp_v0 = 0x3FF;
    }
    if (fsa->unk27C > 0.0f) {
        objAnimSetBlend(self, _data_128[sp56 + 3], temp_v0);
    } else {
        objAnimSetBlend(self, _data_128[sp56 + 2], temp_v0);
    }
    temp_v0 = player_state56(self, fsa, updateRate);
    if (temp_v0 != 0) {
        return temp_v0;
    }
    return 0;
}

// FAKE: Dummy types to fix .bss reorderings
struct Dummy364 { int x; };
struct Dummy365 { int x; };
struct Dummy366 { int x; };
struct Dummy367 { int x; };
struct Dummy368 { int x; };
struct Dummy369 { int x; };

// offset: 0x18630 | func: 119
s32 player_stateAttacking(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    /*0x1C*/ static f32 _bss_1C;
    u8 sp47;
    Object* weapon;
    Player_Data* objdata;

    objdata = self->data;
    weapon = self->linkedObject;
    fsa->unk341 = 1;
    if (fsa->enteredAnimState == 0) {
        sp47 = 0;
        if (fsa->animTickDelta > 0.0f) {
            if (!(fsa->unk34A & 1)) {
                if (objdata->unk3B4[objdata->unk8A1].unk24 < self->animProgress) {
                    dll_amSfx->Play(self, objdata->unk3B4[objdata->unk8A1].unk2C, MAX_VOLUME, NULL, NULL, 0, NULL);
                    fsa->unk34A |= 1;
                }
            }
            if (!(fsa->unk34A & 2) && ((&objdata->unk3B4[objdata->unk8A1])->unk28 < self->animProgress)) {
                dll_amSfx->Play(self, objdata->unk3B8[mathRnd(0, 2)], MAX_VOLUME, NULL, NULL, 0, NULL);
                fsa->unk34A |= 2;
            }
        }
        if (objdata->unk3B4[objdata->unk8A1].unk9 >= 0) {
            if ((objdata->unk3B4[objdata->unk8A1].unk18 < self->animProgress) || ((fsa->animTickDelta < 0.0f) && (self->animProgress < _bss_1C))) {
                fsa->unk33E |= 2;
            }
            if (objdata->unk3B4[objdata->unk8A1].unk10 < self->animProgress) {
                fsa->unk33E |= 1;
            }
            if (objdata->unk3B4[objdata->unk8A1].unk14 < self->animProgress) {
                fsa->unk33E &= ~1;
            }
            if (fsa->unk310 & 0x8000) {
                if (fsa->unk33E & 1) {
                    fsa->unk33E |= 4;
                }
            }
            if ((fsa->unk33E & 4) && (fsa->unk33E & 2)) {
                objdata->unk8A1 = (u8) (&objdata->unk3B4[objdata->unk8A1])->unk9;
                sp47 = 1;
            }
        }
    } else {
        if (weapon->controlNo == OBJCONTROL_Weapon) {
            ((DLL_IWeapon *)weapon->dll)->vtbl->func11(weapon);
        }
        sp47 = 1;
        objdata->flags &= ~0x40;
        self->objhitInfo->unk61 = 0;
        player_func_A024(self, fsa);
        fsa->animExitAction = player_func_18DB0;
    }
    if (sp47 != 0) {
        self->unk5C = &objdata->unk3B4[objdata->unk8A1].unk34;
        if (objdata->unk3B4[objdata->unk8A1].unk0 != self->curModAnimId && objdata->unk3B4[objdata->unk8A1].unk2 != self->curModAnimId ) {
            objAnimSet(self, fsa->target != NULL ? objdata->unk3B4[objdata->unk8A1].unk0 : objdata->unk3B4[objdata->unk8A1].unk2, 0.0f, 0);
        }
        fsa->unk33E &= ~0xEF;
        fsa->animTickDelta = (&objdata->unk3B4[objdata->unk8A1])->unkC;
        fsa->unk34A = 0;
        fsa->unk27C = 0.0f;
        if (fsa->target == NULL) {
            if (fsa->analogInputPower > 0.3f) {
                self->srt.yaw += fsa->unk32A * 0xB6;
                fsa->unk328 = 0;
                fsa->unk32A = 0;
            }
        } else {
            gDLL_18_objfsa->vtbl->turn_to_target(self, fsa, updateRate, 2);
        }
        if (self->objhitInfo != NULL) {
            self->objhitInfo->unk61 = 0;
        }
        if (weapon->controlNo == OBJCONTROL_Weapon) {
            ((DLL_IWeapon *)weapon->dll)->vtbl->func12(weapon, 1);
            ((DLL_IWeapon *)weapon->dll)->vtbl->func13(weapon, objdata->unk3B4[objdata->unk8A1].unk30);
            ((DLL_IWeapon *)weapon->dll)->vtbl->func18(weapon, objdata->unk3B4[objdata->unk8A1].unk1C, objdata->unk3B4[objdata->unk8A1].unk20);
        }
    }
    self->objhitInfo->unk5F = objdata->unk3B4[objdata->unk8A1].unk4;
    self->objhitInfo->unk60 = objdata->unk3B4[objdata->unk8A1].unk8;
    gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 1);
    if (self->animProgress > 0.99f) {
        self->objhitInfo->unk61 = 0;
        if (fsa->target != NULL) {
            gDLL_18_objfsa->vtbl->func17(self, fsa);
            return FSA_NEXT(PLAYER_STATE_Targetting_Idle);
        }
        return FSA_NEXT(PLAYER_STATE_Standing);
    }
    if ((self->animProgress > 0.7f) && (objdata->unk3B4[objdata->unk8A1].unk9 < 0) && (fsa->unk310 & 0x8000)) {
        self->objhitInfo->unk61 = 0;
        if (fsa->target != NULL) {
            gDLL_18_objfsa->vtbl->turn_to_target(self, fsa, updateRate, 2);
            return FSA_NEXT(PLAYER_STATE_59);
        }
        if (fsa->analogInputPower > 0.3f) {
            self->srt.yaw += fsa->unk32A * 0xB6;
            fsa->unk328 = 0;
            fsa->unk32A = 0;
        }
        return FSA_NEXT(PLAYER_STATE_60);
    }
    return 0;
}

// offset: 0x18DB0 | func: 120
static void player_func_18DB0(Object* player, ObjFSA_Data* fsa) {
    Object* temp_a2;

    temp_a2 = player->linkedObject;
    if (temp_a2->controlNo == OBJCONTROL_Weapon) {
        ((DLL_Unknown *)temp_a2->dll)->vtbl->func[12].withTwoArgsCustom(temp_a2, 0);
    }
}

// offset: 0x18E10 | func: 121
static s32 player_state56(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data *objdata = self->data;

    if (fsa->unk33D != 1) {
        return FSA_NEXT_ASYNC(PLAYER_STATE_Standing);
    }

    if (objdata->unk878 == 1 || objdata->unk878 == 2) {
        return 0;
    }

    if (fsa->unk310 & 0x8000) {
        return FSA_NEXT(PLAYER_STATE_59);
    }

    if (fsa->unk310 & 0x4000) {
        return FSA_NEXT(PLAYER_STATE_61);
    }

    return 0;
}

// offset: 0x18E80 | func: 122
static s32 player_state57(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    if (fsa->unk310 & 0x8000) {
        return FSA_NEXT(PLAYER_STATE_60);
    }
    return 0;
}

// offset: 0x18EAC | func: 123
s32 player_stateAimingSpell(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    static f32 _bss_20;
    static f32 _bss_24;
    static f32 _bss_28;
    static f32 _bss_2C;
    static f32 _bss_30;
    static s8 _bss_34;
    static DLL_IModgfx *_data_7C0 = NULL;
    static s16 _data_7C4[2] = { 0, 0 };
    s32 sp9C;
    s32 magic;
    Object* weapon;
    f32 temp_fa1;
    f32 sp8C;
    f32 var_fa0;
    f32 var_ft4;
    f32 sp80;
    SRT fxTransform;
    f32 var_fv0;
    f32 var_fv1;
    s32 camDLLID;
    s8 temp_v0_4;
    s16 temp_ft5;
    u32 temp_a0_4;
    s32 i;
    Player_Data* objdata;

    objdata = self->data;
    if (fsa->enteredAnimState != 0) {
        if (fsa->target != NULL) {
            objAnimSet(self, 0x43E, 0.0f, 0);
            player_func_6DD8(self, objdata, sProjectileActiveSpell);
            fsa->animTickDelta = 0.015f;
        } else if (objdata->unk8A8 != 0) {
            objAnimSet(self, 0x43D, 0.0f, 0);
            fsa->animTickDelta = 0.04f;
        } else {
            objAnimSet(self, 0x448, 0.0f, 0);
            if (self->id == OBJ_Krystal) {
                fsa->animTickDelta = 0.035f;
            } else {
                fsa->animTickDelta = 0.024f;
            }
        }
        fsa->animExitAction = player_func_1AAD8;
        player_func_A024(self, fsa);
        objdata->unk830 = 0.0f;
        objdata->unk82C = 0.0f;
        weapon = self->linkedObject;
        _bss_34 = 0;
        _bss_28 = _bss_30 = _bss_20 = _bss_2C = 0.0f;
        ((DLL_Unknown*)weapon->dll)->vtbl->func[14].withTwoArgs((s32)weapon, 0);
    }
    switch (self->curModAnimId) {
    case 0x43D: // entering aim (weapon already pulled out)
        if (fsa->unk33A != 0) {
            objAnimSet(self, 0x43E, 0.0f, 0);
            player_func_6DD8(self, objdata, BIT_Spell_Projectile);
            dll_amSfx->Play(self, SOUND_BA4_Spell_Aim_Hum_Loop, MAX_VOLUME, &objdata->unk848, NULL, 0, NULL);
            fsa->animTickDelta = 0.015f;
        }
        break;
    case 0x449: // exiting aim
        if (fsa->unk33A != 0) {
            if (fsa->target != NULL) {
                return FSA_NEXT(PLAYER_STATE_Targetting_Idle);
            }
            return FSA_NEXT_ASYNC(PLAYER_STATE_Standing);
        }
        break;
    case 0x448: // entering aim and pulling out weapon
        if ((self->animProgress > 0.4f) && (objdata->unk8A8 == 0)) {
            dll_amSfx->Play(self, objdata->unk3B8[4], MAX_VOLUME, NULL, NULL, 0, NULL);
            objdata->unk8A8 = 2;
            objdata->unk8A9 = 2;
            weapon = self->linkedObject;
            ((DLL_Unknown*)weapon->dll)->vtbl->func[7].withOneS32OneF32((s32)weapon, 0.15f);
        }
        if (fsa->unk33A != 0) {
            objAnimSet(self, 0x43E, 0.0f, 0);
            player_func_6DD8(self, objdata, BIT_Spell_Projectile);
            dll_amSfx->Play(self, SOUND_BA4_Spell_Aim_Hum_Loop, MAX_VOLUME, &objdata->unk848, NULL, 0, NULL);
            fsa->animTickDelta = 0.015f;
        }
        break;
    case 0x43E: // aiming
        if (fsa->target != NULL) {
            if (fsa->target->unk74 != NULL) {
                var_fv0 = fsa->target->unk74->refPoint.x - self->srt.transl.x;
                sp8C = fsa->target->unk74->refPoint.y - self->srt.transl.y;
                var_fv1 = fsa->target->unk74->refPoint.z - self->srt.transl.z;
            } else {
                var_fv0 = fsa->target->srt.transl.x - self->srt.transl.x;
                sp8C = fsa->target->srt.transl.y - self->srt.transl.y;
                var_fv1 = fsa->target->srt.transl.z - self->srt.transl.z;
            }
            var_fv0 = (s16) (mathAtan2f(sp8C, sqrtf(SQ(var_fv0) + SQ(var_fv1))) - 0x800);
            var_fv0 /= 5461.0f;
            if (var_fv0 < -1.0f) {
                var_fv0 = -1.0f;
            } else if (var_fv0 > 1.0f) {
                var_fv0 = 1.0f;
            }
            var_fv1 = _bss_28;
            var_fv0 -= var_fv1;

            var_fv1 += (var_fv0) * 0.01f * updateRate;
            _bss_28 = var_fv1;
        } else {
            if (sProjectileActiveSpell == BIT_Spell_Grenade) {
                var_fa0 = fsa->yAnalogInput / 50.0f;
                if (var_fa0 < -1.45f) {
                    var_fa0 = -1.45f;
                } else if (var_fa0 > 1.45f) {
                    var_fa0 = 1.45f;
                }
            } else {
                var_fa0 = fsa->yAnalogInput / 60.0f;
                if (var_fa0 < -1.0f) {
                    var_fa0 = -1.0f;
                } else if (var_fa0 > 1.0f) {
                    var_fa0 = 1.0f;
                }
            }
            var_fa0 -= objdata->unk830;
            objdata->unk830 += var_fa0 * 0.1f * updateRate;
            var_fv1 = fsa->xAnalogInput / 60.0f;
            if (var_fv1 < -1.0f) {
                var_fv1 = -1.0f;
            } else if (var_fv1 > 1.0f) {
                var_fv1 = 1.0f;
            }
            var_fv1 -= objdata->unk82C;
            objdata->unk82C += var_fv1 * 0.1f * updateRate;
            if (objdata->unk82C > 0.0f) {
                var_fv1 = objdata->unk82C - 0.75f;
                if (var_fv1 < 0.0f) {
                    var_fv1 = 0.0f;
                }
            } else {
                var_fv1 = objdata->unk82C + 0.75f;
                if (var_fv1 > 0.0f) {
                    var_fv1 = 0.0f;
                }
            }
            self->srt.yaw = (self->srt.yaw + (var_fv1 * -1000.0f));
        }
        magic = objdata->stats->magic;
        weapon = self->linkedObject;
        fxTransform.scale = ((DLL_Unknown*)weapon->dll)->vtbl->func[16].withOneArgS32((s32)weapon);
        if ((objdata->unk766 & 0x8000) && (magic == 0)) {
            dll_amSfx->Play(self, SOUND_912_Object_Refused, MAX_VOLUME, NULL, NULL, 0, NULL);
        }
        if ((objdata->unk764 & 0x8000) && (magic != 0)) {
            // @fake
            if (_bss_34) {}
            if (_bss_34 != 0) {
                _bss_2C -= updateRate;
                if (_bss_2C < 400.0f) {
                    _bss_2C = 400.0f;
                    _bss_34 ^= 1;
                }
            } else {
                _bss_2C += updateRate;
                if (_bss_2C > 420.0f) {
                    _bss_2C = 420.0f;
                    _bss_34 ^= 1;
                }
            }
            if (sProjectileActiveSpell != BIT_Spell_Ice_Blast) {
                if ((_bss_2C >= 10.0f) && (objdata->unk848 == 0)) {
                    dll_amSfx->Play(self, SOUND_6AB_Electric_Arcing_Loop, 1, &objdata->unk848, NULL, 0, NULL);
                    dll_amSfx->SetPitch(objdata->unk848, 0.5f);
                } else if (_bss_2C < 10.0f) {
                    if (objdata->unk848 != 0) {
                        dll_amSfx->Stop(objdata->unk848);
                        objdata->unk848 = 0;
                    }
                }
                if (_bss_2C >= 420.0f) {
                    _bss_30 -= updateRate;
                    if (_bss_30 <= 0.0f) {
                        dll_amSfx->Play(self, SOUND_6AD_Electric_Crackle, mathRnd(0x20, 0x60), NULL, NULL, 0, NULL);
                        _bss_30 = mathRnd(0x4B0, 0x708);
                    }
                } else if (_bss_2C < 0.0f) {
                    _bss_2C = 0.0f;
                }
                if (fxTransform.scale == 0.0f) {
                    if (_bss_2C > 120.0f) {
                        if (magic >= 3) {
                            weapon = self->linkedObject;
                            ((DLL_Unknown*)weapon->dll)->vtbl->func[14].withTwoArgs((s32)weapon, 1);
                            dll_amSfx->Play(self, SOUND_6AC_Electric_Zap, 0x60, NULL, NULL, 0, NULL);
                        } else {
                            _bss_2C = 120.0f;
                        }
                    }
                } else if (fxTransform.scale == 1.0f) {
                    fsa->animTickDelta = 0.02f;
                    if (_bss_2C > 300.0f) {
                        if (magic >= 9) {
                            weapon = self->linkedObject;
                            ((DLL_Unknown*)weapon->dll)->vtbl->func[14].withTwoArgs((s32)weapon, 2);
                            dll_amSfx->Play(self, SOUND_6AC_Electric_Zap, MAX_VOLUME, NULL, NULL, 0, NULL);
                        } else {
                            _bss_2C = 300.0f;
                        }
                    }
                } else {
                    fsa->animTickDelta = 0.027f;
                }
                if (objdata->unk848 != 0) {
                    sp80 = ((_bss_2C / 420.0f) * 0.5f) + 0.5f;
                    if (sp80 > 1.0f) {
                        sp80 = 1.0f;
                    }
                    if (sProjectileActiveSpell == BIT_Spell_Grenade) {
                        temp_ft5 = ((sp80 - 0.5f) * 127.0f);
                        diPrintf("throwdist %d\n", temp_ft5);
                        weapon = self->linkedObject;
                        ((DLL_Unknown*)weapon->dll)->vtbl->func[14].withTwoArgs((s32)weapon, temp_ft5);
                    }
                    dll_amSfx->SetPitch(objdata->unk848, sp80);
                    dll_amSfx->SetVol(objdata->unk848, 127.0f * sp80);
                }
                _bss_20 -= updateRate;
                if (_bss_20 <= 0.0f) {
                    gDLL_17_partfx->vtbl->spawn(self->linkedObject, PARTICLE_3EC, &fxTransform, PARTFXFLAG_2, -1, NULL);
                    if (fxTransform.scale == 0.0f) {
                        _bss_20 = 8.0f;
                    } else if (fxTransform.scale == 1.0f) {
                        _bss_20 = 5.0f;
                    } else {
                        _bss_20 = 3.0f;
                    }
                }
            } else {
                if (sProjectileActiveSpell == BIT_Spell_Ice_Blast) {
                    //Using Ice Blast Spell
                    if (objdata->unk848 == 0) {
                        dll_amSfx->Play(self->linkedObject, SOUND_95A_Frigid_Air_Loop, 1, &objdata->unk848, NULL, 0, NULL);
                    }
                    if (*_bss_210 == 0) {
                        player_func_1DC48(self);
                    }
                    if (_bss_210[3] == 0) {
                        _bss_210[3] = player_func_1DD94(self, 0x249);
                    }
                    _bss_24 -= updateRate;
                    if (_bss_24 <= 0.0f) {
                        if (_data_7C0 == NULL) {
                            _data_7C0 = dllLoad(DLL_ID_176, 1);
                        }
                        if (_data_7C0 != NULL) {
                            _data_7C0->vtbl->Spawn(self->linkedObject, self->id == 0, 0, 0x10404, -1, 0);
                        }
                        _bss_24 = 35.0f;
                    }
                    if (_bss_1AA == 0) {
                        var_fv0 = (*_data_7C4 - self->linkedObject->srt.pitch);
                        var_fv0 /= 3000.0f;
                        sp80 = 0.7f + var_fv0;
                        dll_amSfx->SetVol(objdata->unk848, (127.0f * sp80));
                        if (sp80 > 0.775f) {
                            sp80 = 0.775f;
                        } else if (sp80 < 0.625f) {
                            sp80 = 0.625f;
                        }
                        dll_amSfx->SetPitch(objdata->unk848, sp80);
                        *_data_7C4 = self->linkedObject->srt.pitch;
                    }
                    if (self->id == 0) {
                        fxTransform.pitch = -0x8000;
                    }
                    if (mathRnd(0, 2) == 0) {
                        gDLL_17_partfx->vtbl->spawn(self->linkedObject, PARTICLE_525, &fxTransform, PARTFXFLAG_1, -1, NULL);
                    }
                    if (mathRnd(0, 2) == 0) {
                        gDLL_17_partfx->vtbl->spawn(self->linkedObject, PARTICLE_526, &fxTransform, PARTFXFLAG_1, -1, NULL);
                    }
                    if (mathRnd(0, 2) == 0) {
                        gDLL_17_partfx->vtbl->spawn(self->linkedObject, PARTICLE_529, &fxTransform, PARTFXFLAG_1, -1, NULL);
                    }
                }
            }
        }
        if (objdata->unk830 > 0.0f) {
            objAnimSetBlend(self, 0x441, objdata->unk830 * 1023.0f);
        } else {
            objAnimSetBlend(self, 0x440, -objdata->unk830 * 1023.0f);
        }
        objExpr_func_80034804(self, 9)->yaw = objdata->unk82C * -10240.0f;
        objdata->flags &= ~0x400;
        if ((fsa->target == NULL) && (player_func_1A9D4(self, &objdata->aimX, &objdata->aimY, &objdata->aimZ, objdata->unk82C, objdata->unk830) != 0)) {
            objdata->flags |= 0x400;
        }
        if ((((fsa->target != NULL) && !(objdata->unk764 & 0x8000)) || ((fsa->target == NULL) && (objdata->unk768 & 0x8000))) && (magic != 0) && (sProjectileActiveSpell != BIT_Spell_Ice_Blast)) {
            gDLL_13_Expgfx->vtbl->func4(self->linkedObject);
            fxTransform.transl.x = self->linkedObject->srt.transl.x;
            fxTransform.transl.y = self->linkedObject->srt.transl.y;
            fxTransform.transl.z = self->linkedObject->srt.transl.z;
            for (sp9C = 0; sp9C < 20; sp9C++) {
                gDLL_17_partfx->vtbl->spawn(self->linkedObject, PARTICLE_3ED, &fxTransform, PARTFXFLAG_200000 | PARTFXFLAG_1, -1, NULL);
            }
            if (fxTransform.scale == 0.0f) {
                magic = 1;
            } else if (fxTransform.scale == 1.0f) {
                magic = 3;
            } else {
                magic = 9;
            }
            player_AddMagic(self, -magic);
            sProjectileFireFunc(self, fsa, objdata->unk830);
            fsa->animTickDelta = 0.02f;
            objAnimSet(self, 0x43F, 0.0f, 0);
            if (objdata->unk830 > 0.0f) {
                objAnimSetBlend(self, 0x44B, objdata->unk830 * 1023.0f);
            } else {
                objAnimSetBlend(self, 0x44A, -objdata->unk830 * 1023.0f);
            }
            if (fxTransform.scale < 2.0f) {
                _bss_34 = 0;
            } else {
                _bss_34 = 2;
            }
            if (objdata->unk848 != 0) {
                dll_amSfx->Stop(objdata->unk848);
                objdata->unk848 = 0;
            }
            weapon = self->linkedObject;
            _bss_30 = 0.0f;
            _bss_20 = 0.0f;
            _bss_2C = 0.0f;
            ((DLL_Unknown*)weapon->dll)->vtbl->func[14].withTwoArgs((s32)weapon, 0);
            objdata->flags &= ~0x400;
        } else if ((objdata->unk768 & 0x8000) && (magic != 0) && (sProjectileActiveSpell == BIT_Spell_Ice_Blast)) {
            if (_data_7C0 != 0) {
                dllFree(_data_7C0);
            }
            _data_7C0 = 0;
            if (objdata->unk848 != 0) {
                dll_amSfx->Stop(objdata->unk848);
                objdata->unk848 = 0;
            }
            for (i = 0; i < 4; i++) {
                weapon = _bss_210[i];
                if (weapon != NULL) {
                    objFreeObject(weapon);
                    _bss_210[i] = 0;
                }
            }
        }
        break;
    case 0x43F: // fired spell
        if (objdata->unk830 > 0.0f) {
            objAnimSetBlend(self, 0x44B, objdata->unk830 * 1023.0f);
        } else {
            objAnimSetBlend(self, 0x44A, -objdata->unk830 * 1023.0f);
        }
        objdata->flags &= ~0x400;
        if ((fsa->target == NULL) && (player_func_1A9D4(self, &objdata->aimX, &objdata->aimY, &objdata->aimZ, objdata->unk82C, objdata->unk830) != 0)) {
            objdata->flags |= 0x400;
        }
        if (fsa->unk33A != 0) {
            _bss_34--;
            if (_bss_34 < 0 || sProjectileActiveSpell == BIT_Spell_Grenade) {
                _bss_34 = 0;
                if (fsa->target != NULL) {
                    return FSA_NEXT(PLAYER_STATE_Targetting_Idle);
                }
                objAnimSet(self, 0x43E, 0.0f, 0);
                if (objdata->unk830 > 0.0f) {
                    objAnimSetBlend(self, 0x441, objdata->unk830 * 1023.0f);
                } else {
                    objAnimSetBlend(self, 0x440, -objdata->unk830 * 1023.0f);
                }
                fsa->animTickDelta = 0.015f;
                dll_amSfx->Play(self, SOUND_BA4_Spell_Aim_Hum_Loop, MAX_VOLUME, &objdata->unk848, NULL, 0, NULL);
            } else {
                fxTransform.transl.x = self->linkedObject->srt.transl.x;
                fxTransform.transl.y = self->linkedObject->srt.transl.y;
                fxTransform.transl.z = self->linkedObject->srt.transl.z;
                for (sp9C = 0; sp9C < 0x14; sp9C++) {
                    gDLL_17_partfx->vtbl->spawn(self->linkedObject, PARTICLE_3ED, &fxTransform, PARTFXFLAG_200000 | PARTFXFLAG_1, -1, NULL);
                }
                sProjectileFireFunc(self, fsa, objdata->unk830);
                fsa->animTickDelta = 0.02f;
                objAnimSet(self, 0x43F, 0.0f, 0);
            }
        }
        break;
    default:
        break;
    }

    if (fsa->target == NULL && ((objdata->flags & 0x400000 && objdata->unk766 & 0x4000) || !(objdata->flags & 0x401000)) && self->curModAnimId != 0x449) {
        objAnimSet(self, 0x449, 0.0f, 0);
        fsa->animTickDelta = 0.04f;
        camDLLID = gDLL_2_Camera->vtbl->get_dll_ID();
        if ((camDLLID != DLL_ID_CAMNORMAL) && (camDLLID != DLL_ID_CAMSEQ)) {
            gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, FALSE, 1, 0, NULL, 60, Cam_Ease_All & ~Cam_Ease_Yaw);
        }
    }
    if (fsa->target != NULL) {
        gDLL_18_objfsa->vtbl->turn_to_target(self, fsa, updateRate, 4);
    }
    return 0;
}

// not part of player_stateAimingSpell, keep outside of func after it's matched
static const char str1[] = "error\n";
static const char str2[] = " Light Created ";
static const char str3[] = " WARNING: Screen Overlay already used \n";
static const char str4[] = " WARNING: Screen Overlay already Killed \n";

/*0x7C8*/ static u8 _data_7C8[] = { 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0xFF, 0x00, 0x00, 0x00 };
/*0x7D4*/ static u8 _data_7D4[] = { 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x08, 0x00, 0x00, 0x00 };

// offset: 0x1A9D4 | func: 124
static s32 player_func_1A9D4(Object* player, s32* arg1, s32* arg2, s32* arg3, f32 arg4, f32 arg5) {
    s32 temp_t6;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;

    temp_v0 = viGetCurrentSize();
    temp_t6 = GET_VIDEO_WIDTH(temp_v0) >> 1;
    *arg1 = temp_t6 + (arg4 * ((temp_t6 >> 1) + 0xA));
    if (arg5 < 0.0f) {
        temp_v1 = temp_v0 >> 0x11;
        *arg2 = ((temp_v1 + 0xC) + (arg5 * (temp_v1 >> 1)));
    } else {
        temp_v1 = temp_v0 >> 0x11;
        *arg2 = ((temp_v1 + 0xC) + (arg5 * (temp_v1 >> 2)));
    }
    return 1;
}

// offset: 0x1AAD8 | func: 125
static void player_func_1AAD8(Object* player, ObjFSA_Data *fsa) {
    Object* temp_a0;
    SeqJoint* seqJoint;
    s32 i;
    Player_Data* temp_s0;

    temp_s0 = player->data;
    temp_s0->currSpell = NO_GAMEBIT;
    temp_s0->flags &= ~0x400;
    temp_a0 = player->linkedObject;
    ((DLL_Unknown*)temp_a0->dll)->vtbl->func[14].withThreeArgs((s32)temp_a0, 0, (s32)player);
    if (temp_s0->unk848 != 0) {
        dll_amSfx->Stop(temp_s0->unk848);
        temp_s0->unk848 = 0;
    }
    if (gDLL_2_Camera->vtbl->get_dll_ID() != DLL_ID_CAMNORMAL) {
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, FALSE, 1, 0, NULL, 120, Cam_Ease_All);
    }
    for (i = 0; i < 4; i++) {
        temp_a0 = _bss_210[i];
        if (temp_a0 != 0) {
            objFreeObject(temp_a0);
            _bss_210[i] = 0;
        }
    }
    seqJoint = objExpr_func_80034804(player, 9);
    seqJoint->yaw = 0;
    seqJoint->pitch = 0;
}

// offset: 0x1AC3C | func: 126
s32 player_state59(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;

    if (objdata->currSpell == BIT_Spell_Projectile) {
        return FSA_NEXT(PLAYER_STATE_Aiming_Spell);
    }

    if (fsa->unk33F == 2 && fsa->analogInputPower > 0.3f) {
        objAnimSet(self, objdata->unk3B4->unk0, 0.0f, 0);
        objdata->unk8A1 = 0;
        return FSA_NEXT(PLAYER_STATE_Attacking);
    }

    if (fsa->unk33F == 3 && fsa->analogInputPower > 0.3f) {
        objAnimSet(self, objdata->unk3B4[3].unk0, 0.0f, 0);
        objdata->unk8A1 = 3;
        return FSA_NEXT(PLAYER_STATE_Attacking);
    }

    if (fsa->unk33F == 1 && fsa->analogInputPower > 0.3f) {
        objAnimSet(self, objdata->unk3B4[1].unk0, 0.0f, 0);
        objdata->unk8A1 = 1;
        return FSA_NEXT(PLAYER_STATE_Attacking);
    }

    objAnimSet(self, objdata->unk3B4[1].unk0, 0.0f, 0);
    objdata->unk8A1 = 1;
    return FSA_NEXT(PLAYER_STATE_Attacking);
}

// offset: 0x1ADA4 | func: 127
// selects which melee attack to do
s32 player_state60(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    s32 pad[2];
    f32 sp4C;
    f32 temp_fv0;
    f32 range;
    Object* obj;
    u8 altAttack;
    u8 normalAttack;
    Vec3f vec;
    Player_Data* objdata = self->data;

    altAttack = 0;
    normalAttack = 1;
    // change melee attack selection logic depending on certain nearby objects
    range = 100.0f;
    obj = objGetNearestTypeTo(OBJTYPE_63, self, &range);
    if (obj != NULL) {
        vec.f[0] = obj->srt.transl.f[0] - self->srt.transl.f[0];
        vec.f[1] = obj->srt.transl.f[1] - self->srt.transl.f[1];
        vec.f[2] = obj->srt.transl.f[2] - self->srt.transl.f[2];
        vec.f[1] = 0.0f;
        vec3Normalize(&vec);
        sp4C = mathSinfInterp(self->srt.yaw);
        temp_fv0 = mathCosfInterp(self->srt.yaw);
        switch (obj->def->playerAttackConfig) {
            case 3: // magic plant
                if ((vec.f[0] * temp_fv0) < (vec.f[2] * sp4C)) {
                    normalAttack = 3; // attack right -> left
                }
                altAttack = normalAttack; // override overhead attack to do lateral swing
                break;
            case 2:
                normalAttack = 0; // always overhead attack
                break;
            case 1:
                // reverse (move forward to lateral, stand to overhead)
                altAttack = 1;
                normalAttack = 0;
                break;
            case 0: // sharpclaw, crate, bigcrate
            default:
                // alternate lateral attack dir
                objdata->lateralAttackSelector ^= 1;
                if (objdata->lateralAttackSelector) {
                    normalAttack = 3;
                }
                break;
        }
    } else {
        // alternate lateral attack dir
        objdata->lateralAttackSelector ^= 1;
        if (objdata->lateralAttackSelector) {
            normalAttack = 3;
        }
    }
    if ((fsa->unk33F == 2) && (fsa->analogInputPower > 0.3f)) {
        // moving straight foward, do alternate attack
        objAnimSet(self, objdata->unk3B4[altAttack].unk2, 0.0f, 0);
        objdata->unk8A1 = altAttack;
        return FSA_NEXT(PLAYER_STATE_Attacking);
    } else {
        // do normal attack
        objAnimSet(self, objdata->unk3B4[normalAttack].unk2, 0.0f, 0);
        objdata->unk8A1 = normalAttack;
        return FSA_NEXT(PLAYER_STATE_Attacking);
    }
}

// offset: 0x1AFF8 | func: 128
s32 player_state61(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;

    if (fsa->unk33F == 3) {
        return FSA_NEXT(PLAYER_STATE_Targetting_Dodge_Right);
    }
    if (fsa->unk33F == 4) {
        return FSA_NEXT(PLAYER_STATE_Targetting_Dodge_Backflip);
    }
    if (fsa->unk33F == 2) {
        objAnimSet(self, objdata->unk3B4[5].unk0, 0.0f, 0);
        objdata->unk8A1 = 5;
        return FSA_NEXT(PLAYER_STATE_Attacking);
    }
    if (fsa->unk33F == 1) {
        return FSA_NEXT(PLAYER_STATE_Targetting_Dodge_Left);
    }
    return FSA_NEXT(PLAYER_STATE_Targetting_Dodge_Neutral);
}

// offset: 0x1B0A8 | func: 129
s32 player_stateTargettingDodgeNeutral(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    if (fsa->enteredAnimState != 0) {
        objAnimSet(self, 0xF8, 0.0f, 0);
        fsa->animTickDelta = 0.017f;
        player_func_A024(self, fsa);
    }

    gDLL_18_objfsa->vtbl->turn_to_target(self, fsa, updateRate, 1);
    gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 2);
    if (fsa->unk33A != 0) {
        return FSA_NEXT(PLAYER_STATE_75);
    }

    if (self->animProgress > 0.8f) {
        if (fsa->unk310 & 0x4000) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_61);
        }
        if (fsa->unk310 & 0x8000) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_59);
        }
    }

    return 0;
}

// offset: 0x1B1E8 | func: 130
s32 player_stateTargettingDodgeLeft(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;

    if (fsa->enteredAnimState != 0) {
        objdata->flags |= 0x800;
        fsa->animExitAction = player_func_1BAC8;
        objAnimSet(self, 0x94, 0.0f, 0);
        fsa->animTickDelta = 0.021f;
        fsa->unk34A = 0;
        player_func_A024(self, fsa);
    }
    gDLL_18_objfsa->vtbl->turn_to_target(self, fsa, updateRate, 1);
    gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 2);
    if (fsa->unk308 & 1) {
        dll_amSfx->Play(self, objdata->unk3B8[5], MAX_VOLUME, NULL, NULL, 0, NULL);
    }
    if (!(fsa->unk34A & 1) && (self->animProgress > 0.2f)) {
        dll_amSfx->Play(self, objdata->unk3B8[7], MAX_VOLUME, NULL, NULL, 0, NULL);
        fsa->unk34A |= 1;
    }
    if (fsa->unk33A != 0) {
        return FSA_NEXT(PLAYER_STATE_75);
    }
    if (self->animProgress > 0.85f) {
        if (fsa->unk310 & 0x4000) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_61);
        }
        if (fsa->unk310 & 0x8000) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_59);
        }
    }
    return 0;
}

// offset: 0x1B414 | func: 131
s32 player_stateTargettingDodgeRight(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;

    if (fsa->enteredAnimState != 0) {
        objdata->flags |= 0x800;
        fsa->animExitAction = player_func_1BAC8;
        objAnimSet(self, 0x95, 0.0f, 0);
        fsa->animTickDelta = 0.021f;
        fsa->unk34A = 0;
        player_func_A024(self, fsa);
    }
    gDLL_18_objfsa->vtbl->turn_to_target(self, fsa, updateRate, 1);
    gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 2);
    if (fsa->unk308 & 1) {
        dll_amSfx->Play(self, objdata->unk3B8[5], MAX_VOLUME, NULL, NULL, 0, NULL);
    }
    if (!(fsa->unk34A & 1) && (self->animProgress > 0.2f)) {
        dll_amSfx->Play(self, objdata->unk3B8[6], MAX_VOLUME, NULL, NULL, 0, NULL);
        fsa->unk34A |= 1;
    }
    if (fsa->unk33A != 0) {
        return FSA_NEXT(PLAYER_STATE_75);
    }
    if (self->animProgress > 0.85f) {
        if (fsa->unk310 & 0x4000) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_61);
        }
        if (fsa->unk310 & 0x8000) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_59);
        }
    }
    return 0;
}

// offset: 0x1B640 | func: 132
s32 player_state65(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;

    if (fsa->enteredAnimState != 0) {
        objAnimSet(self, 0x96, 0.0f, 0);
        fsa->animTickDelta = 0.025f;
        player_func_A024(self, fsa);
    }
    gDLL_18_objfsa->vtbl->turn_to_target(self, fsa, updateRate, 0x10);
    gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 1);
    if (!(fsa->unk34A & 1) && self->animProgress > 0.2f) {
        dll_amSfx->Play(self, objdata->unk3B8[6], MAX_VOLUME, NULL, NULL, 0, NULL);
        fsa->unk34A |= 1;
    }
    if (!(fsa->unk34A & 2) && self->animProgress > 0.7f) {
        dll_amSfx->Play(self, objdata->unk3B8[5], MAX_VOLUME, NULL, NULL, 0, NULL);
        fsa->unk34A |= 2;
    }
    if (fsa->unk33A != 0) {
        return FSA_NEXT(PLAYER_STATE_75);
    }
    if (self->animProgress > 0.85f) {
        if (fsa->unk310 & 0x4000) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_61);
        }
        if (fsa->unk310 & 0x8000) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_59);
        }
    }
    return 0;
}

// offset: 0x1B878 | func: 133
s32 player_stateTargettingDodgeBackflip(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;

    if (fsa->enteredAnimState != 0) {
        objdata->flags |= 0x800;
        fsa->animExitAction = player_func_1BAC8;
        objAnimSet(self, 0x97, 0.0f, 0);
        fsa->animTickDelta = 0.018f;
        player_func_A024(self, fsa);
    }
    gDLL_18_objfsa->vtbl->turn_to_target(self, fsa, updateRate, 0x10);
    gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 1);
    if (!(fsa->unk34A & 1) && (self->animProgress > 0.2f)) {
        dll_amSfx->Play(self, objdata->unk3B8[7], MAX_VOLUME, NULL, NULL, 0, NULL);
        fsa->unk34A |= 1;
    }
    if (!(fsa->unk34A & 2) && (self->animProgress > 0.7f)) {
        dll_amSfx->Play(self, objdata->unk3B8[5], MAX_VOLUME, NULL, NULL, 0, NULL);
        fsa->unk34A |= 2;
    }

    if (fsa->unk33A != 0) {
        return FSA_NEXT(PLAYER_STATE_75);
    }

    if (self->animProgress > 0.85f) {
        if (fsa->unk310 & 0x4000) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_61);
        }
        if (fsa->unk310 & 0x8000) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_59);
        }
    }
    return 0;
}

// offset: 0x1BAC8 | func: 134
static void player_func_1BAC8(Object* player, ObjFSA_Data *fsa) {
    Player_Data* objdata = player->data;
    objdata->flags &= ~0x800;
}

// offset: 0x1BAE8 | func: 135
s32 player_state67(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    if (fsa->target == NULL) {
        return FSA_NEXT_ASYNC(PLAYER_STATE_Standing);
    }
    if (fsa->enteredAnimState != 0) {
        objAnimSet(self, 0x402, 0.0f, 0);
        player_func_A024(self, fsa);
    }
    fsa->animTickDelta = 0.012f;
    fsa->unk2B0 = 4.0f;
    gDLL_18_objfsa->vtbl->func16(self, fsa, updateRate, 1.65f);
    gDLL_18_objfsa->vtbl->turn_to_target(self, fsa, updateRate, 4);
    if (fsa->speed > 0.0f) {
        return FSA_NEXT(PLAYER_STATE_69);
    }
    return 0;
}

// offset: 0x1BC14 | func: 136
s32 player_state68(Object* self, ObjFSA_Data *fsa, f32 updateRate) {
    return 0;
}

// offset: 0x1BC2C | func: 137
s32 player_state69(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    u8 temp_t4;
    u8 i;

    if (fsa->target == NULL) {
        return FSA_NEXT_ASYNC(PLAYER_STATE_Standing);
    }

    for (i = 0; self->curModAnimId != _data_140[i] && i < 12; i++) {
    }

    if (i >= 12) {
        i = 0;
    }

    if (i & 1) {
        i--;
    }

    gDLL_18_objfsa->vtbl->func16(self, fsa, updateRate, 1.65f);
    gDLL_18_objfsa->vtbl->turn_to_target(self, fsa, updateRate, 4);
    temp_t4 = (i >> 1);
    if (fsa->speed < _data_760[temp_t4]) {
        if (i == 4) {
            return FSA_NEXT(PLAYER_STATE_67);
        }
        i -= 4;
    } else if (_data_760[temp_t4 + 1] <= fsa->speed) {
        if (i == 0) {
            if (fsa->unk278 > 0.0f) {
                objAnimSet(self, _data_140[0], 0.0f, 0);
            } else {
                objAnimSet(self, _data_140[1], 0.0f, 0);
            }
        }
        i += 4;
    }

    gDLL_18_objfsa->vtbl->func18(self, fsa, _data_140[i], _data_140[i + 1]);
    gDLL_18_objfsa->vtbl->func19(self, fsa, _data_140[i + 2], _data_140[i + 3]);
    return 0;
}

// offset: 0x1BEBC | func: 138
s32 player_state70(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata;

    if (fsa->enteredAnimState != 0) {
        self->shadow->flags |= OBJ_SHADOW_FLAG_FADE_OUT;
        fsa->animExitAction = player_func_1BF8C;
    }
    gDLL_1_cmdmenu->vtbl->disable_buttons(L_CBUTTONS | R_CBUTTONS | D_CBUTTONS);
    objdata = self->data;
    objdata->flags &= ~2;
    if (self->curModAnimId != 0x300) {
        objAnimSet(self, 0x300, 0.0f, 0);
    }
    fsa->animTickDelta = 0.005f;
    return 0;
}

// offset: 0x1BF8C | func: 139
static void player_func_1BF8C(Object* player, ObjFSA_Data *fsa) {
    ObjectShadow* shadow;
    player->shadow->flags &= ~OBJ_SHADOW_FLAG_FADE_OUT;
}

// offset: 0x1BFAC | func: 140
s32 player_state71(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    if (fsa->enteredAnimState != 0) {
        objAnimSet(self, 0xE, 0.0f, 0);
        fsa->unk33A = 0;
    }

    fsa->animTickDelta = 0.009f;
    if (fsa->unk33A != 0) {
        return FSA_NEXT(PLAYER_STATE_72);
    }
    return 0;
}

// offset: 0x1C02C | func: 141
s32 player_state72(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    if (fsa->enteredAnimState != 0) {
        fsa->unk34B = 0;
    }
    fsa->unk34B++;
    if (fsa->unk33A != 0 && fsa->unk34B > 30) {
        return FSA_NEXT(PLAYER_STATE_Standing);
    }
    return 0;
}

// offset: 0x1C07C | func: 142
s32 player_stateFloating(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    f32 var_fv0;
    Player_Data* objdata;

    objdata = self->data;
    fsa->flags |= 0x200000;
    if (objdata->windliftVelocity == 0.0f) {
        return FSA_NEXT(PLAYER_STATE_Falling);
    }
    if (fsa->enteredAnimState != 0) {
        objAnimSet(self, 0x12, 0.0f, 1);
    }
    var_fv0 = (objdata->windliftVelocity + 1.0f) * 0.5f;
    CLAMP(var_fv0, 0.0f, 1.0f)
    var_fv0 = 1.0f - var_fv0;
    objAnimSetProgress(self, var_fv0);
    gDLL_18_objfsa->vtbl->func16(self, fsa, updateRate, 1.0f);
    fsa->unk2B0 = 16.0f;
    fsa->animTickDelta = 0.01f;
    self->velocity.y = objdata->windliftVelocity * updateRate;
    gDLL_18_objfsa->vtbl->func8(self, fsa, updateRate, fsa->unk32A, 32.0f);
    return 0;
}

// offset: 0x1C230 | func: 143
s32 player_state74(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata;
    f32 var_fv0;
    Vec3f sp34;

    objdata = self->data;
    fsa->flags |= 0x200000;
    if (objdata->unk8A4 == 0) {
        return FSA_NEXT(PLAYER_STATE_Falling);
    }
    gDLL_18_objfsa->vtbl->func16(self, fsa, updateRate, 1.0f);
    fsa->unk2B0 = 16.0f;
    if (objdata->unk820 != NULL) {
        sp34.f[0] = objdata->unk820->globalPosition.x - self->globalPosition.x;
        sp34.f[1] = objdata->unk820->globalPosition.y - self->globalPosition.y;
        sp34.f[2] = objdata->unk820->globalPosition.z - self->globalPosition.z;
        self->velocity.x += (sp34.f[0] / 3000.0f) * updateRate;
        self->velocity.y += (sp34.f[1] / 3000.0f) * updateRate;
        self->velocity.z += (sp34.f[2] / 3000.0f) * updateRate;
    }
    if (fsa->enteredAnimState != 0) {
        objAnimSet(self, 0x12, 0.0f, 1);
    }
    var_fv0 = self->velocity.y;
    CLAMP(var_fv0, 0.0f, 1.0f)
    var_fv0 = 1.0f - var_fv0;
    objAnimSetProgress(self, var_fv0);
    fsa->animTickDelta = 0.01f;
    gDLL_18_objfsa->vtbl->func8(self, fsa, updateRate, fsa->unk32A, 32.0f);
    return 0;
}

// offset: 0x1C460 | func: 144
s32 player_state75(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    if (fsa->enteredAnimState != 0) {
        objAnimSet(self, 0x89, 0.0f, 0);
        fsa->unk33A = 0;
    }
    gDLL_18_objfsa->vtbl->turn_to_target(self, fsa, updateRate, 4);
    fsa->animTickDelta = 0.0f;
    {
        s32 nextState = player_state56(self, fsa, updateRate);
        if (nextState != 0) {
            return nextState;
        }
    }

    if (fsa->animStateTime >= 4) {
        gDLL_18_objfsa->vtbl->func17(self, fsa);
        return FSA_NEXT(PLAYER_STATE_Targetting_Idle);
    }

    return 0;
}

// offset: 0x1C564 | func: 145
s32 player_state76(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    if (fsa->enteredAnimState != 0) {
        objAnimSet(self, 0x89, 0.0f, 0);
        fsa->unk33A = 0;
    }
    gDLL_18_objfsa->vtbl->turn_to_target(self, fsa, updateRate, 4);
    gDLL_18_objfsa->vtbl->func17(self, fsa);
    return FSA_NEXT(PLAYER_STATE_Targetting_Idle);
}

// offset: 0x1C620 | func: 146
s32 player_stateHurtKnockedDown(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    f32 lateralSpeed;
    s32 yawDiff;
    Player_Data* objdata = self->data;

    switch (self->curModAnimId) {
    case Player_MODANIM_450:
        fsa->animTickDelta = 0.02f;
        if ((self->velocity.y < 1.0f) && (fsa->unk4.unk25C & 0x10)) {
            //@bug: this accesses the sound array way out-of-bounds, and is probably intended to be SOUND_227_Thud
            dll_amSfx->Play(self, objdata->unk3B8[SOUND_227_Thud], MAX_VOLUME, NULL, NULL, 0, NULL);
            objAnimSet(self, Player_MODANIM_C3, 0.0f, 0);
        }
        lateralSpeed = SQ(self->velocity.x) + SQ(self->velocity.z);
        if (lateralSpeed > 1.0f) {
            yawDiff = mathAtan2f(self->velocity.x, self->velocity.z) - (self->srt.yaw & 0xFFFF);
            CIRCLE_WRAP(yawDiff)
            self->srt.yaw += (yawDiff * (s32) updateRate) >> 3;
        }
        break;
    case Player_MODANIM_C1:
        fsa->animTickDelta = 0.05f;
        if ((self->velocity.y < 1.0f) && (fsa->unk4.unk25C & 0x10)) {
            //@bug: this accesses the sound array way out-of-bounds, and is probably intended to just be SOUND_227_Thud
            dll_amSfx->Play(self, objdata->unk3B8[SOUND_227_Thud], MAX_VOLUME, NULL, NULL, 0, NULL);
            objAnimSet(self, Player_MODANIM_C3, 0.0f, 0);
        }
        lateralSpeed = SQ(self->velocity.x) + SQ(self->velocity.z);
        if (lateralSpeed > 1.0f) {
            yawDiff = mathAtan2f(self->velocity.x, self->velocity.z) - (self->srt.yaw & 0xFFFF);
            CIRCLE_WRAP(yawDiff)
            self->srt.yaw += (yawDiff * (s32) updateRate) >> 3;
        }
        break;
    case Player_MODANIM_C3:
        fsa->animTickDelta = 0.05f;
        if (fsa->unk33A) {
            if (objdata->stats->health > 0) {
                objAnimSet(self, Player_MODANIM_C5, 0.0f, 0);
            } else {
                player_func_9F1C(self, FALSE);
                return FSA_NEXT_ASYNC(PLAYER_STATE_78);
            }
        }
        self->velocity.x = 0.0f;
        self->velocity.z = 0.0f;
        break;
    case Player_MODANIM_C5:
        fsa->animTickDelta = 0.01f;
        if (fsa->unk33A) {
            return FSA_NEXT_ASYNC(PLAYER_STATE_Standing);
        }
        break;
    default:
        objAnimSet(self, Player_MODANIM_C1, 0.0f, 0);
        break;
    }

    fsa->unk340 |= 2;

    self->velocity.x *= 0.96f;
    self->velocity.z *= 0.96f;

    return 0;
}

// offset: 0x1C9D8 | func: 147
s32 player_state78(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;

    fsa->unk341 = 3;
    
    if (objdata->stats->health > 0) {
        objAnimSet(self, Player_MODANIM_C5, 0.0f, 0);
        return FSA_NEXT_ASYNC(PLAYER_STATE_Hurt_Knocked_Down);
    }

    return 0;
}

// offset: 0x1CA44 | func: 148
s32 player_stateHurtStagger(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;

    fsa->unk341 = 3;
    if (fsa->enteredAnimState != 0) {
        objAnimSet(self, 0xA2, 0.0f, 0);
        fsa->unk33A = 0;
    }
    fsa->unk27C = 0.0f;
    fsa->animTickDelta = 0.025f;
    gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 3);
    if (fsa->unk33A != 0) {
        if (objdata->stats->health <= 0) {
            return FSA_NEXT(PLAYER_STATE_Dead);
        }
        return FSA_NEXT(player_func_A018());
    }
    return 0;
}


// offset: 0x1CB3C | func: 149
s32 player_stateHurtStagger2(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = self->data;

    fsa->unk341 = 3;
    if (fsa->enteredAnimState != 0) {
        objAnimSet(self, 0xA3, 0.0f, 0);
        fsa->unk33A = 0;
    }
    fsa->unk27C = 0.0f;
    fsa->animTickDelta = 0.025f;
    gDLL_18_objfsa->vtbl->func7(self, fsa, updateRate, 3);
    if (fsa->unk33A != 0) {
        if (objdata->stats->health <= 0) {
            return FSA_NEXT(PLAYER_STATE_Dead);
        }

        return FSA_NEXT(player_func_A018());
    }

    return 0;
}

// offset: 0x1CC34 | func: 150
s32 player_aiStateStub(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    return 0;
}

// offset: 0x1CC4C | func: 151 | export: 7
Object* player_GetVehicle(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->vehicle;
}

// offset: 0x1CC5C | func: 152 | export: 69
void player_Func_1CC5C(Object* player, s32 arg1) {
    Player_Data* objdata = player->data;

    if (arg1 != 0) {
        objdata->flags |= 0x200000;
    } else {
        objdata->flags &= ~0x200000;
    }
}

// offset: 0x1CC94 | func: 153 | export: 68
void player_Func_1CC94(Object* player) {
    Player_Data* objdata = player->data;
    objdata->flags &= ~2;
}

// offset: 0x1CCB0 | func: 154 | export: 50
s32 player_GetCurrentSpell(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->currSpell;
}

// offset: 0x1CCC0 | func: 155 | export: 51
void player_Func_1CCC0(Object* player, s32 arg1) {
    player_func_6DD8(player, player->data, arg1);
}

// offset: 0x1CD04 | func: 156 | export: 22
void player_SetHealth(Object* player, s32 health) {
    Player_Data* objdata;

    objdata = player->data;
    if (health < 0) {
        health = 0;
    } else if (objdata->stats->healthMax < health) {
        health = objdata->stats->healthMax;
    }

    objdata->stats->health = health;
}

// offset: 0x1CD3C | func: 157 | export: 23
void player_SetHealthMax(Object* player, s32 healthMax) {
    Player_Data* objdata = player->data;

    if (healthMax < 0) {
        healthMax = 0;
    } else if (healthMax > MAX_HEALTH) {
        healthMax = MAX_HEALTH;
    }

    objdata->stats->healthMax = healthMax;
}

// offset: 0x1CD6C | func: 158 | export: 24
void player_AddHealth(Object* player, s32 amount) {
    Player_Data* objdata = player->data;
    s32 newHealth;

    newHealth = objdata->stats->health;
    newHealth += amount;
    if (newHealth < 0) {
        newHealth = 0;
    } else if (objdata->stats->healthMax < newHealth) {
        newHealth = objdata->stats->healthMax;
    }

    objdata->stats->health = newHealth;
}

// offset: 0x1CDAC | func: 159 | export: 25
void player_IncreaseHealthMax(Object* player, s32 amount) {
    Player_Data* objdata;
    s32 newHealthMax;

    objdata = player->data;
    newHealthMax = objdata->stats->healthMax;
    newHealthMax += amount;

    if (newHealthMax < 0){
        newHealthMax = 0;
    } else if (newHealthMax > MAX_HEALTH){
        newHealthMax = MAX_HEALTH;
    }

    objdata->stats->healthMax = newHealthMax;
}

// offset: 0x1CDE4 | func: 160 | export: 26
s8 player_GetHealth(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->stats->health;
}

// offset: 0x1CDF8 | func: 161 | export: 27
s8 player_GetHealthMax(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->stats->healthMax;
}

// offset: 0x1CE0C | func: 162 | export: 13
void player_SetMagicMax(Object* player, s32 magicMax) {
    Player_Data* objdata;

    objdata = player->data;
    if (objdata->unk8BB == 0) {
        return;
    }

    if (magicMax < 0) {
        magicMax = 0;
    } else if (magicMax > MAX_MAGIC) {
        magicMax = MAX_MAGIC;
    }

    objdata->stats->magicMax = magicMax;
}

// offset: 0x1CE48 | func: 163 | export: 15
void player_IncreaseMagicMax(Object* player, s32 amount) {
    Player_Data* objdata = player->data;
    s32 newMagicMax;

    if (objdata->unk8BB == 0) {
        return;
    }

    newMagicMax = objdata->stats->magicMax;
    newMagicMax += amount;
    if (newMagicMax < 0) {
        newMagicMax = 0;
    } else if (newMagicMax > MAX_MAGIC) {
        newMagicMax = MAX_MAGIC;
    }

    objdata->stats->magicMax = newMagicMax;
}

// offset: 0x1CE8C | func: 164 | export: 17
s16 player_GetMagicMax(Object* player) {
    Player_Data* objdata;

    objdata = player->data;
    if (objdata->unk8BB == 0) {
        return 0;
    }
    return objdata->stats->magicMax;
}

// offset: 0x1CEB4 | func: 165 | export: 12
void player_SetMagic(Object* player, s32 amount) {
    s32 temp_a0;
    s32 var_a1;
    Player_Data* objdata;

    objdata = player->data;
    if (objdata->unk8BB == 0) {
        return;
    }

    if (amount < 0) {
        amount = 0;
    } else if (objdata->stats->magicMax < amount) {
        amount = objdata->stats->magicMax;
    }
    objdata->stats->magic = amount;
}

// offset: 0x1CEFC | func: 166 | export: 14
void player_AddMagic(Object* player, s32 amount) {
    Player_Data* objdata = player->data;
    PlayerStats* stats;
    s32 magic;


    if (objdata->unk8BB == 0) {
        return;
    }

    stats = objdata->stats;
    magic = stats->magic;
    magic += amount;
    if (magic < 0) {
        magic = 0;
    } else if (stats->magicMax < magic) {
        magic = stats->magicMax;
    }
    stats->magic = magic;
    if (amount > 0) {
        //@bug: undebounced sound call, plays rapidly in Kamerian Heart room and other areas
        dll_amSfx->Play(NULL, SOUND_5EB_Magic_Refill_Chime, MAX_VOLUME, 0, 0, 0, 0);
    }
}

// offset: 0x1CFA4 | func: 167 | export: 16
s16 player_GetMagic(Object* player) {
    Player_Data* objdata;

    objdata = player->data;
    if (objdata->unk8BB == 0) {
        return 0;
    }

    return objdata->stats->magic;
}

// offset: 0x1CFCC | func: 168 | export: 70
s8 player_Func_1CFCC(Object* player) {
    Player_Data* objdata = player->data;
    
    if (objdata->fsa.unk4.unk25C & 0x10) {
        return objdata->fsa.unk4.unk68.unk50[0];
    }

    return -1;
}

// offset: 0x1CFF4 | func: 169 | export: 62
void player_Func_1CFF4(Object* player, s16* arg1, s16* arg2) {
    Player_Data* objdata;

    objdata = player->data;
    *arg1 = objdata->unk82C * 10240.0f;
    *arg2 = objdata->unk830 * 14336.0f;
}

// offset: 0x1D04C | func: 170 | export: 18
void player_SetScarabs(Object* player, s32 scarabs) {
    Player_Data* objdata = player->data;

    if (scarabs < 0) {
        scarabs = 0;
    } else if (scarabs > MAX_SCARABS) {
        scarabs = MAX_SCARABS;
    }

    objdata->stats->scarabs = scarabs;
}

// offset: 0x1D07C | func: 171 | export: 19
void player_AddScarabs(Object* player, s32 amount) {
    s32 newScarabCount;
    Player_Data* objdata = player->data;

    newScarabCount = objdata->stats->scarabs;
    newScarabCount += amount;
    if (objdata->stats->scarabsLargestRecent < amount) {
        objdata->stats->scarabsLargestRecent = amount;
    }

    if (newScarabCount < 0) {
        newScarabCount = 0;
    } else if (newScarabCount > MAX_SCARABS) {
        newScarabCount = MAX_SCARABS;
    }

    objdata->stats->scarabs = newScarabCount;

    if (player->id != PLAYER_SABRE) {
        mainSetBits(BIT_Scarab_Count_Krystal, newScarabCount);
    } else {
        mainSetBits(BIT_Scarab_Count_Sabre, newScarabCount);
    }
}

// offset: 0x1D128 | func: 172 | export: 20
u16 player_GetScarabs(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->stats->scarabs;
}

// offset: 0x1D13C | func: 173 | export: 21
/**
  * Returns the largest Scarab size recently collected, and resets the recent Scarab record to 0.
  * 
  * Used to cause the Scarab UI to spin upon collection, etc.
  */
s8 player_GetScarabsLargestRecentlyCollected(Object* player) {
    Player_Data* objdata = player->data;
    s8 previous;

    previous = objdata->stats->scarabsLargestRecent;
    objdata->stats->scarabsLargestRecent = 0;
    return previous;
}

// offset: 0x1D154 | func: 174 | export: 28
void player_Func_1D154(Object* player, s32 arg1) {
    Player_Data* objdata = player->data;
    objdata->unk8A9 = arg1 ? 4 : 2;
}

// offset: 0x1D178 | func: 175 | export: 29
void player_Func_1D178(Object* player, s32 arg1) {
    Player_Data* objdata = player->data;
    objdata->unk8A9 = arg1 ? 1 : 0;
}

// offset: 0x1D198 | func: 176 | export: 30
s32 player_Func_1D198(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->unk8A9 == 2;
}

// offset: 0x1D1B0 | func: 177 | export: 31
void player_Func_1D1B0(Object* player, s32 arg1) {
    Player_Data* objdata = player->data;
    objdata->unk8A9 = arg1;
}

// offset: 0x1D1C0 | func: 178 | export: 32
u8 player_Func_1D1C0(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->unk8A9;
}

// offset: 0x1D1D0 | func: 179 | export: 78
Object* player_GetFishingNet(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->fishingnet;
}

// offset: 0x1D1E0 | func: 180 | export: 79
f32 player_Func_1D1E0(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->unk7FC;
}

// offset: 0x1D1F0 | func: 181 | export: 8
s32 player_Func_1D1F0(Object* player, Object** arg1) {
    Player_Data* objdata = player->data;
    *arg1 = objdata->unk708;
    return objdata->unk708 != NULL;
}

// offset: 0x1D210 | func: 182 | export: 9
void player_Func_1D210(Object* player, Object *arg1) {
    Player_Data* objdata;

    objdata = player->data;
    gDLL_1_cmdmenu->vtbl->disable_buttons(L_CBUTTONS | R_CBUTTONS | D_CBUTTONS);
    objdata->unk708 = arg1;
    objdata->unk710 = 0.0f;
    if (arg1 != 0) {
        objdata->unk8A9 = 1;
    }
}

// offset: 0x1D288 | func: 183 | export: 10
s32 player_GetHeldObj(Object* player, Object** heldObj) {
    Player_Data* objdata = player->data;
    *heldObj = objdata->heldObj;
    return objdata->heldObj != NULL;
}

// offset: 0x1D2A8 | func: 184 | export: 11
s32 player_SetHeldObj(Object* player, Object* obj) {
    Player_Data* objdata = player->data;
    Object* heldObj;

    if (obj != NULL) {
        objdata->heldObj = obj;
        gDLL_18_objfsa->vtbl->set_anim_state(player, &objdata->fsa, PLAYER_STATE_Picking_Up);
    } else {
        heldObj = objdata->heldObj;
        if (heldObj != NULL) {
            heldObj->unkE0 = 0;
            objdata->heldObj = NULL;
            objdata->unk870 = 0;
            gDLL_18_objfsa->vtbl->set_anim_state(player, &objdata->fsa, PLAYER_STATE_Standing);
        }
    }

    heldObj = objdata->heldObj;
    return heldObj != NULL;
}

// offset: 0x1D368 | func: 185 | export: 36
u8 player_Func_1D368(Object* player, f32* arg1) {
    Player_Data* objdata = player->data;

    *arg1 = objdata->unk800;
    return objdata->unk8B7;
}

// offset: 0x1D380 | func: 186 | export: 37
void player_Func_1D380(Object* player, s32 arg1) {
    Player_Data* objdata = player->data;
    objdata->unk8B7 = arg1;
}

// offset: 0x1D390 | func: 187 | export: 38
/** Get Krazoa Spirit bit value (spirit index provided as mask, e.g. 4th spirit queried via 0x8) */
s32 player_GetSpiritBits(Object* player, s32 mask) {
    Player_Data* objdata = player->data;
    return objdata->spirits & mask;
}

// offset: 0x1D3A4 | func: 188 | export: 39
/** Set Krazoa Spirit bit value (spirit index provided as mask, e.g. 4th spirit edited via 0x8) */
void player_SetSpiritBits(Object* player, s32 mask, s32 value) {
    Player_Data* objdata;

    objdata = player->data;
    if (value != 0) {
        objdata->spirits |= mask;
    } else {
        objdata->spirits &= ~mask;
    }
    mainSetBits(BIT_Spirit_Bits, objdata->spirits);
}

// offset: 0x1D40C | func: 189 | export: 40
/** is_magic_spell_obtained? */
s32 player_Func_1D40C(Object* player, u32 spellIndex) {
    Player_Data* objdata = player->data;
    if (spellIndex >= ARRAYCOUNT(_data_4E0)) {
        return 0;
    }
    return objdata->unk8BB & (1 << spellIndex);
}

// offset: 0x1D438 | func: 190 | export: 41
/** set_magic_spell_gamebit? */
void player_Func_1D438(Object* player, UNK_TYPE_32 spellIndex, UNK_TYPE_32 obtained) {
    Player_Data* objdata;

    objdata = player->data;
    if (spellIndex >= ARRAYCOUNT(_data_4E0)) {
        return;
    }

    if (obtained != 0) {
        objdata->unk8BB |= 1 << spellIndex;
    } else {
        objdata->unk8BB &= ~(1 << spellIndex);
    }
    mainSetBits(_data_4E0[spellIndex], obtained);
}

// offset: 0x1D4C8 | func: 191 | export: 44
/** is_player_blinking? */
s32 player_Func_1D4C8(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->unk354.blinkState == BLINK_Animate;
}

// offset: 0x1D4E0 | func: 192 | export: 33
void player_Func_1D4E0(Object* player, s32 arg1) {
    Player_Data* objdata;

    objdata = player->data;
    if (arg1 != 0) {
        gDLL_18_objfsa->vtbl->set_anim_state(player, &objdata->fsa, PLAYER_STATE_68);
        objdata->flags |= 1;
    } else {
        gDLL_18_objfsa->vtbl->set_anim_state(player, &objdata->fsa, PLAYER_STATE_Standing);
        objdata->flags &= ~1;
    }
}

// offset: 0x1D588 | func: 193 | export: 35
s32 player_Func_1D588(s32 player) {
    return 1;
}

// offset: 0x1D598 | func: 194 | export: 34
s32 player_Func_1D598(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->flags & 1;
}

// offset: 0x1D5B0 | func: 195 | export: 42
u8 player_GetAirState(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->airState;
}

// offset: 0x1D5C0 | func: 196 | export: 43
int player_IsSwimming(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->fsa.animState == PLAYER_STATE_Swim_Treading_In_Place || 
           objdata->fsa.animState == PLAYER_STATE_Swim_Forward;
}

// offset: 0x1D5E8 | func: 197 | export: 47
u8 player_Func_1D5E8(Object* player, Object* pushblock, u8* arg2) {
    Player_Data* objdata = player->data;
    ObjFSA_Data* fsa = player->data;

    *arg2 = objdata->unk680.unk2E;
    return (fsa->animState == PLAYER_STATE_Push_Block_Away && objdata->unk680.unk28 == pushblock);
}

// offset: 0x1D620 | func: 198 | export: 60
s32 player_Func_1D620(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->fsa.unk4.unk25C & 0x10;
}

// offset: 0x1D638 | func: 199 | export: 61
void player_Func_1D638(Object* player, s32 arg1) {
    Player_Data* objdata = player->data;

    if (arg1 != 0) {
        objdata->flags |= 0x10;
    } else {
        objdata->flags &= ~0x10;
    }
}

// offset: 0x1D668 | func: 200 | export: 58
void player_SetWindLiftVelocity(Object* player, f32 velocity) {
    Player_Data* objdata = player->data;
    objdata->windliftVelocity = velocity;
}

// offset: 0x1D680 | func: 201 | export: 59
void player_Func_1D680(Object* player, u8 arg1, f32 arg2, f32 arg3, Object *arg4) {
    Player_Data* objdata = player->data;

    if (arg1 != 0) {
        objdata->unk8A4 = 1;
        objdata->unk824 = arg2;
        objdata->unk828 = arg3;
        objdata->unk820 = arg4;
    } else {
        objdata->unk8A4 = 0;
        objdata->unk820 = 0;
        objdata->unk824 = 0.0f;
        objdata->unk828 = 0.0f;
    }
}

// offset: 0x1D6E0 | func: 202 | export: 71
void player_Func_1D6E0(Object* player, Vec3f* arg1, SRT* arg2, UNK_TYPE_32 arg3) {
    Player_Data* objdata = player->data;

    objdata->flags &= ~0x4000;

    if (arg1 != NULL) {
        player->srt.transl.f[0] = arg1->f[0];
        player->srt.transl.f[1] = arg1->f[1];
        player->srt.transl.f[2] = arg1->f[2];
        objdata->flags |= 0x4000;
    }

    if (arg2 != NULL) {
        player->srt.yaw = arg2->yaw;
        player->srt.pitch = arg2->pitch;
        player->srt.roll = arg2->roll;
        objdata->flags |= 0x4000;
    }
}

// offset: 0x1D754 | func: 203 | export: 52
void* player_Func_1D754(Object* player) {
    Player_Data* objdata = player->data;
    objdata->unk854 = 0;
    return 0;
}

// offset: 0x1D768 | func: 204 | export: 53
Object* player_GetTarget(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->fsa.target;
}

// offset: 0x1D778 | func: 205 | export: 54
HeadAnimation* player_Func_1D778(Object* player) {
    Player_Data* objdata = player->data;
    return &objdata->unk354;
}

// offset: 0x1D788 | func: 206 | export: 56
f32 player_Func_1D788(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->fsa.unk278;
}

// offset: 0x1D798 | func: 207 | export: 55
void player_Func_1D798(Object* player, f32 arg1, void** arg2, s8* arg3, Vec3f** arg4) {
    Player_Data* objdata2 = player->data;

    *arg3 = 0x7F;
    *arg2 = objdata2->unk89C;
    *arg4 = &objdata2->unk39C;
}

// offset: 0x1D7C4 | func: 208 | export: 57
DLL27_Data* player_Func_1D7C4(Object* player) {
  Player_Data* objdata;
  objdata = player->data;
  return &objdata->fsa.unk4;
}

// offset: 0x1D7D4 | func: 209 | export: 72
void player_Func_1D7D4(Object* player, s16 arg1) {
    Player_Data* objdata = player->data;
    objdata->unk886 = arg1;
}

// offset: 0x1D7F0 | func: 210 | export: 73
void player_Func_1D7F0(s32 arg0, f32 arg1, f32 arg2) {
    _data_C[0] = arg1;
    _data_C[1] = arg2;
}

// offset: 0x1D820 | func: 211 | export: 74
s16 player_Func_1D820(s32 player) {
    s16 var_v1;

    if (_data_14 == 0) {
        var_v1 = _data_18;
    } else {
        var_v1 = -1;
    }
    return var_v1;
}

// offset: 0x1D85C | func: 212 | export: 75
s32 player_Func_1D85C(s32 player, s32 arg1) {
    _data_14 = arg1;
    return 0;
}

// offset: 0x1D880 | func: 213 | export: 77
//While aiming with the Projectile Spell
s32 player_Func_1D880(Object* player, s32* arg1, s32* arg2) {
    Player_Data* objdata;

    objdata = player->data;
    if (objdata->flags & 0x400) {
        *arg1 = objdata->aimX;
        *arg2 = objdata->aimY;
        return 1;
    }
    return 0;
}

// offset: 0x1D8B8 | func: 214 | export: 76
void player_Func_1D8B8(Object* player) {
    Player_Data* objdata = player->data;

    objdata->unk8BE = 1;
    objdata->unk840 = -0.2f;
    objdata->unk844 = 0.0f;
}

// offset: 0x1D8EC | func: 215
static void player_func_1D8EC(Object* player, Player_Data* arg1, s32 arg2) {
    s32 i;
    s32 counter;
    s32 var_v1;
    TextureAnimator* result;
    TextureAnimator* var_s1;

    counter = 0;
    var_s1 = NULL;
    if (arg1->unk8BF == 1) {
        for (i = 6; i < 0xF; i++) {
            result = objExprGetTexAnimator(player, i, 0);
            if (var_s1 == NULL || var_s1->frame >= _data_7C8[i - 6]) {
                var_v1 = result->frame + (_data_7D4[i - 6] * arg2);
                if (var_v1 > 0xFF) {
                    var_v1 = 0xFF;
                }
                result->frame = var_v1;
            }
            var_s1 = result;
        }
        return;
    }

    if (arg1->unk8BF == -1) {
        for (i = 6; i < 0xF; i++) {
            result = objExprGetTexAnimator(player, i, 0);
            if (var_s1 == NULL || _data_7C8[i - 6] >= var_s1->frame) {
                var_v1 = result->frame - (_data_7D4[i - 6] * arg2);
                if (var_v1 <= 0) {
                    var_v1 = 0;
                }
                result->frame = var_v1;
                if (var_v1 != 0) {
                    counter++;
                }
            }
            var_s1 = result;
        }
        if (counter == 0) {
            arg1->unk8BF = 0;
            objSetModel(player, 0);
        }
    }
}

// offset: 0x1DAB0 | func: 216
static void player_spawnFireFlyLantern(Object* player) {
    ObjSetup* lanternSetup;

    lanternSetup = objAllocSetup(sizeof(Generic_Setup), OBJ_FireFlyLantern);
    lanternSetup->objId = OBJ_FireFlyLantern;
    lanternSetup->quarterSize = sizeof(Generic_Setup) / 4;
    lanternSetup->loadFlags = OBJSETUP_LOAD_MANUAL;
    lanternSetup->loadDistance = 255;
    lanternSetup->fadeFlags = OBJSETUP_FADE_MANUAL;
    lanternSetup->fadeDistance = 255;
    lanternSetup->x = player->srt.transl.x;
    lanternSetup->y = player->srt.transl.y + 15.0f;
    lanternSetup->z = player->srt.transl.z;
    objSetupObject(lanternSetup, OBJINIT_STANDALONE | OBJINIT_FLAG4, -1, -1, player->parent);
}

// offset: 0x1DB6C | func: 217
static void player_func_1DB6C(Object* player, f32 arg1) {
    f32 sp2C;
    f32 sp28;
    ObjectHitInfo* temp_v0;
    f32 sp20;

    temp_v0 = player->objhitInfo;
    if (temp_v0 != NULL) {
        sp28 = temp_v0->unk52;
    } else {
        sp28 = player->visRadius;
    }
    sp2C = (player->unk74->drawPoint.y - player->srt.transl.y) - arg1;
    sp20 = mathSinfInterp(player->srt.yaw);
    gDLL_3_Animation->vtbl->func31(-sp20 * sp28, sp2C, -mathCosfInterp(player->srt.yaw) * sp28);
}

// offset: 0x1DC48 | func: 218
static void player_func_1DC48(Object* player) {
    s8 i;
    Iceblast_Setup* objsetup;

    for (i = 0; i < 3; i++) {
        if (_bss_210[i] != 0) {
            continue;
        }

        objsetup = objAllocSetup(sizeof(Iceblast_Setup), OBJ_iceblast);
        if (objsetup == NULL) {
            break;
        }

        objsetup->base.x = player->globalPosition.x;
        objsetup->base.y = player->globalPosition.y;
        objsetup->base.z = player->globalPosition.z;
        objsetup->base.loadFlags = OBJSETUP_LOAD_MANUAL;
        objsetup->base.fadeFlags = OBJSETUP_FADE_MANUAL;
        objsetup->base.loadDistance = 0xFF;
        objsetup->base.fadeDistance = 0xFF;
        objsetup->timer = i * 10;
        if (player->id != 0) {
            objsetup->unk1C = 0;
        } else {
            objsetup->unk1C = 0x8000;
        }
        _bss_210[i] = objSetupObject(&objsetup->base, OBJINIT_STANDALONE | OBJINIT_FLAG4, player->mapID, -1, player->parent);
    }
}

// offset: 0x1DD94 | func: 219
static Object *player_func_1DD94(Object* player, s32 arg1) {
    LFXEmitter_Setup* objsetup;

    objsetup = objAllocSetup(sizeof(LFXEmitter_Setup), OBJ_LFXEmitter);
    objsetup->base.loadFlags = OBJSETUP_LOAD_MANUAL;
    objsetup->base.fadeFlags = OBJSETUP_FADE_MANUAL;
    objsetup->base.loadDistance = 0xFF;
    objsetup->base.fadeDistance = 0xFF;
    objsetup->base.x = player->srt.transl.x;
    objsetup->base.y = player->srt.transl.y;
    objsetup->base.z = player->srt.transl.z;
    objsetup->lifetime = 0;
    objsetup->actionIndex = arg1;
    objsetup->enableBit = NO_GAMEBIT;
    return objSetupObject(&objsetup->base, OBJINIT_STANDALONE | OBJINIT_FLAG4, player->mapID, -1, player->parent);
}

// offset: 0x1DE50 | func: 220
static void player_func_1DE50(Object *player, UNK_TYPE_32 *arg1, s32 arg2) { }

// offset: 0x1DE64 | func: 221
static void player_func_1DE64(UNK_TYPE_32 *player) { }
