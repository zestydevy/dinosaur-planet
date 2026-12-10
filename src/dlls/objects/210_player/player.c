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

typedef void (*UnkPlayerCallback)(Object* obj, ObjFSA_Data* fsa, f32 arg2);

static void dll_210_func_1BC0(Object* player, Player_Data* arg1);
static void dll_210_func_618C(Object* player, Player_Data* arg1, s32 arg2, f32 arg3);
static void dll_210_func_6DD8(Object* player, Player_Data* data, s32 arg2);
static void dll_210_func_7260(Object* player, Player_Data* arg1);
static s32 dll_210_func_7300(Object* player, Player_Data* arg1, TrackLineIntersectResult* arg2, Player_Data490* arg3, Vec3f* arg4, f32 arg5);
static s32 dll_210_func_7AAC(Object* player, Player_Data* arg1, TrackLineIntersectResult* arg2, Vec3f* arg3, Player_Data430* arg4, s32 arg5);
static void dll_210_func_7B98(Object* player, TrackLineIntersectResult* arg1, Vec4f* arg2);
static void dll_210_func_7CF8(ObjFSA_Data* fsa, Vec3f* arg1);
static void dll_210_func_7DA0(Object* player, ObjFSA_Data* fsa, Vec3f* arg2);
static s32 dll_210_func_7E6C(Object* player, Player_Data* arg1, ObjFSA_Data* fsa, Player_Data3B4* arg3, f32 arg4, s32 arg5);
static void dll_210_func_8EA4(Object* player, Player_Data* arg1, Object* vehicle, Gfx** arg3, Mtx** arg4, Vtx** arg5, DLTri** arg6, s32 arg7);
static void dll_210_func_90A0(Object* player, ObjFSA_Data* fsa, f32 arg2);
static void dll_210_func_955C(Object* player, ObjFSA_Data* fsa, f32 arg2);
static void dll_210_func_98CC(Object* player, ObjFSA_Data* fsa, f32 arg2);
static void dll_210_func_9F1C(Object* player, s32 arg1);
static void dll_210_func_A024(Object* player, ObjFSA_Data* fsa);
static s32 dll_210_func_BA38(Object* player, ObjFSA_Data* fsa, f32 arg2);
static void dll_210_func_B4C8(Object* player, ObjFSA_Data *fsa);
static s32 dll_210_func_C1F4(Object* player, ObjFSA_Data* fsa, f32 arg2);
static void dll_210_func_D510(ObjFSA_Data* fsa, f32 updateRate);
static void dll_210_func_EF8C(Object *player, ObjFSA_Data *fsa);
static s32 dll_210_func_EFB4(Object* player, ObjFSA_Data* fsa, f32 arg2);
static void dll_210_func_12514(Object* player, ObjFSA_Data *fsa);
static void dll_210_func_14B70(Object* player, ObjFSA_Data *fsa);
static void dll_210_func_16204(Object* player, ObjFSA_Data *fsa);
static void dll_210_func_1660C(Object* player, ObjFSA_Data* fsa);
static void dll_210_func_18DB0(Object* player, ObjFSA_Data* fsa);
static s32 dll_210_func_18E10(Object *player, ObjFSA_Data *fsa, f32 arg2);
static s32 dll_210_func_18E80(Object* player, ObjFSA_Data* fsa, f32 arg2);
static void dll_210_func_1BAC8(Object* player, ObjFSA_Data *fsa);
static void dll_210_func_1BF8C(Object* player, ObjFSA_Data *fsa);
static void dll_210_func_1DAB0(Object *player);
static void dll_210_func_1DE50(Object *player, UNK_TYPE_32 *arg1, s32 arg2);
static void dll_210_func_1DE64(UNK_TYPE_32 *player);

// These funcs are partially matched but other funcs requires these are static
/* static */ void dll_210_func_1D8EC(Object* player, Player_Data* arg1, s32 arg2);
/* static */ void dll_210_func_41F4(Object* player, Player_Data* arg1);
/* static */ void dll_210_func_9E00(Object* player);
/* static */ void dll_210_func_363C(Object* player, Player_Data* arg1, Gfx** arg2, Mtx** arg3, Vtx** arg4);
/* static */ void dll_210_func_3B40(Object* player, Gfx** arg1, Mtx** arg2, Vtx** arg3, DLTri** arg4);
/* static */ void dll_210_func_1DB6C(Object* player, f32 arg1);
/* static */ f32 dll_210_func_63F0(Player_Data* player, f32 updateRate);
/* static */ void dll_210_func_60A8(Object* player, Object* animObj, AnimObj_Data* animData);
/* static */ void dll_210_func_1AAD8(Object* player, ObjFSA_Data *fsa);
/* static */ s32 dll_210_func_1A9D4(Object* player, s32* arg1, s32* arg2, s32* arg3, f32 arg4, f32 arg5);
/* static */ Object *dll_210_func_1DD94(Object* player, s32 arg1);
/* static */ void dll_210_func_1DC48(Object* player);
/* static */ void dll_210_func_11A0(Object* player, Player_Data* arg1, f32 arg2);
/* static */ void dll_210_func_64B4(Object* player, Player_Data* arg1, f32 arg2);
/* static */ void dll_210_func_692C(Object* player, Player_Data* arg1, f32 arg2);
/* static */ int dll_210_func_4910(Object* player, Object* arg1, AnimObj_Data* arg2, s8 arg3);
/* static */ void dll_210_func_47B8(Object* player, Player_Data* arg1);
/* static */ void dll_210_func_2534(Object* player, Player_Data* arg1, ObjFSA_Data* fsa);
/* static */ void dll_210_func_1CA8(Object* player, Player_Data* arg1, ObjFSA_Data* fsa);
/* static */ void dll_210_func_1DDC(Object* player, Player_Data* arg1, ObjFSA_Data* fsa);
/* static */ void dll_210_func_7180(Object* player, Player_Data* objData, f32 updateRate);
/* static */ void dll_210_func_A058(Object* player);
/* static */ int dll_210_func_24FC(Object *player, ObjFSA_Data *fsa);
/* static */ s32 dll_210_func_A3E4(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_A3FC(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_A8CC(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_AA80(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_AE34(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_B4E0(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_B73C(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_B864(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_C264(Object* player, ObjFSA_Data* fsa, f32 updateRate);
/* static */ s32 dll_210_func_C3D0(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_CAA8(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_CC24(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_D3E4(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_D480(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_D5F0(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_D788(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_DC10(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_E14C(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_EB1C(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_EF9C(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_F00C(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_F690(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1034C(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_10898(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_10A0C(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_10E94(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_11C60(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1209C(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_125BC(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_12BF0(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_13524(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_13D08(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1426C(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_142C4(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_146D8(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_14BE8(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_151A0(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_15744(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_158E0(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_16220(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_164DC(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_16648(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_16EB4(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_178A0(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_178EC(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_17A88(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_17B5C(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_17C14(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_17DA8(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_17EF0(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_17F90(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_180D4(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_18630(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_18EAC(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1AC3C(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1ADA4(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1AFF8(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1B0A8(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1B1E8(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1B414(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1B640(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1B878(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1BAE8(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1BC14(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1BC2C(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1BEBC(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1BFAC(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1C02C(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1C07C(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1C230(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1C460(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1C564(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1C620(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1C9D8(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1CA44(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1CB3C(Object *player, ObjFSA_Data *fsa, f32 arg2);
/* static */ s32 dll_210_func_1CC34(Object *player, ObjFSA_Data *fsa, f32 arg2);

// Used before declared / implemented
void dll_210_func_1D8B8(Object* player);
void dll_210_func_1D4E0(Object* player, s32 arg1);
s32 dll_210_func_1D2A8(Object* player, Object* arg1);
void dll_210_add_health(Object* player, s32 amount);
void dll_210_add_scarab(Object *player, s32 amount);
void dll_210_add_magic(Object* player, s32 amount);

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
/*0x120*/ static const u32 _rodata_120[] = {
    0x7a627566, 0x74202566, 0x2025660a, 0x00000000, 0x574f424a, 0x20636861, 0x6e67650a, 0x00000000, 
    0x574f424a, 0x20636861, 0x6e676520, 0x320a0000, 0x20484944, 0x44454e20, 0x00000000, 0x554e4b4e, 
    0x4f574e20, 0x6d61696e, 0x47657420, 0x56414c55, 0x45202564, 0x0a000000, 0x20466972, 0x65696e67, 
    0x204f626a, 0x65637420, 0x4d696e64, 0x20526561, 0x64204269, 0x74202569, 0x20000000, 0x204d696e, 
    0x64205245, 0x41442053, 0x7065656c, 0x6c200000, 0x20486176, 0x65204c6f, 0x636b2000, 0x20536574, 
    0x696e6720, 0x53747566, 0x66200000, 0x20616e67, 0x20256920, 0x00000000, 0x20506f72, 0x74616c20, 
    0x52454144, 0x20537065, 0x656c6c20, 0x00000000, 0x20486176, 0x65204c6f, 0x636b2000, 0x20536574, 
    0x696e6720, 0x53747566, 0x66200000, 0x20616e67, 0x20256920, 0x00000000, 0x706f7765, 0x72202564, 
    0x0a000000, 0x20466972, 0x696e6720, 0x4d6f6465, 0x6c206678, 0x20000000, 0x20686974, 0x20736f6d, 
    0x6574696d, 0x65200000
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
/*0x460*/ static s16 _data_460[] = {
    0x00b6, 0x00b7, 0x00b8, 0x0675, 0x0676, 0x0370, 0x00df, 0x00e0,
    0x0b10, 0x0b0f, 0x0a79, 0x0a7a, 0x0a7b, 0x0a7c, 0x0a7d, 0x07aa,
    0x07ab, 0x07ac, 0x07ad, 0x00d9, 0x00da, 0x00db, 0x0b12, 0x0b14
};
/*0x490*/ static s16 _data_490[] = {
    0x067a, 0x067b, 0x067c, 0x0675, 0x0676, 0x0664, 0x0665, 0x0666,
    0x0667, 0x07a9, 0x06a6, 0x06a7, 0x06a8, 0x06a9, 0x06aa, 0x07aa,
    0x07ab, 0x07ac, 0x07ad, 0x066b, 0x066c, 0x066d, 0x0b11, 0x0b13
};

//Sidekick command soundIDs
/*0x4C0*/ static s16 _data_4C0[] = { SOUND_E9_Krystal_Heel, SOUND_EA_Krystal_Find, SOUND_EC_Krystal_Distract, SOUND_ED_Krystal_Guard, SOUND_EB_Krystal_Flame, SOUND_EE_Krystal_Fetch };
/*0x4CC*/ static s16 _data_4CC[] = { SOUND_20_Sabre_Heel, SOUND_21_Sabre_Find, SOUND_23_Sabre_Distract, SOUND_24_Sabre_Guard, SOUND_22_Sabre_Flame, SOUND_25_Sabre_Fetch };

/*0x4D8*/ static u16 _data_4D8[] = { SOUND_B22_Climb_Sound_A, SOUND_B1E_Climb_Sound_B, SOUND_B22_Climb_Sound_A, 0x0000 };
/*0x4E0*/ static s16 _data_4E0[] = { BIT_Spell_Projectile, BIT_Spell_Illusion, BIT_Spell_Forcefield, BIT_Spell_Portal, BIT_Spell_Ice_Blast, BIT_Spell_Mind_Read, BIT_Spell_Grenade, BIT_0 };

/*0x0*/ static u8 _bss_0[0x2]; // dll_210_func_4910
/*0x2*/ static u8 _bss_2[0x2]; // dll_210_func_4910
/*0x4*/ static f32 _bss_4[1]; // dll_210_func_C3D0
/*0x8*/ static f32 _bss_8[2]; // dll_210_func_C3D0
/*0x10*/ static u8 _bss_10[0x4];
/*0x14*/ static u8 _bss_14[0x4]; // dll_210_func_C3D0 (probably)
/*0x18*/ static u8 _bss_18[0x4];
/*0x1C*/ static f32 _bss_1C; // dll_210_func_18630 (probably)
/*0x20*/ static f32 _bss_20; // dll_210_func_18EAC
/*0x24*/ static f32 _bss_24; // dll_210_func_18EAC
/*0x28*/ static f32 _bss_28; // dll_210_func_18EAC
/*0x2C*/ static f32 _bss_2C; // dll_210_func_18EAC
/*0x30*/ static f32 _bss_30; // dll_210_func_18EAC
/*0x34*/ static s8 _bss_34; // dll_210_func_18EAC
/*0x38*/ static f32 _bss_38; // dll_210_func_1034C
/*0x3C*/ static f32 _bss_3C; // dll_210_func_9E00
/*0x40*/ static u8 _bss_40[0xc]; // srt *? dll_210_func_363C
/*0x4C*/ static f32 _bss_4C; // obj x dll_210_func_363C
/*0x50*/ static f32 _bss_50; // obj y dll_210_func_363C
/*0x54*/ static f32 _bss_54; // obj z dll_210_func_363C
/* END OF BSS FUNC STATICS */
/*0x58*/ static ObjFSA_StateCallback _bss_58[81];
/*0x19C*/ static ObjFSA_StateCallback _bss_19C[1];
/*0x1A0*/ static s16 _bss_1A0[2];
/*0x1A4*/ static s32 _bss_1A4;
/*0x1A8*/ static s16 _bss_1A8;
/*0x1AA*/ static u8 _bss_1AA[0x2];
/*0x1AC*/ static f32 _bss_1AC;
/*0x1B0*/ static f32 _bss_1B0[0x4];
/*0x1C0*/ static u8 _bss_1C0[0x8];
/*0x1C8*/ static f32 _bss_1C8[2];
/*0x1D0*/ static u8 _bss_1D0[0xc];
/*0x1DC*/ static f32 _bss_1DC;
/*0x1E0*/ static u8 _bss_1E0[0x18];
/*0x1F8*/ static f32 _bss_1F8[2];
/*0x200*/ static s16 _bss_200; //animIdx
/*0x202*/ static s16 _bss_202; //prevAnimIdx?
/*0x204*/ static f32 _bss_204;
/*0x208*/ static f32 _bss_208;
/*0x20C*/ static Camera *_bss_20C;
/*0x210*/ static Object *_bss_210[4];
/*0x220*/ static s16 _bss_220;
/*0x224*/ static UnkPlayerCallback _bss_224;
/*0x228*/ //static u8 _bss_228[0x8]; // probably bss padding

// offset: 0x0 | func: 0
#ifndef NON_MATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/210_player/dll_210_func_0.s")
#else
// Just requires all these funcs to be matched:
// dll_210_func_C3D0
// dll_210_func_CC24
// dll_210_func_F690
// dll_210_func_1034C
// dll_210_func_18EAC
void dll_210_func_0(void) {
    _bss_58[0] = dll_210_func_A3E4;
    _bss_58[1] = dll_210_func_A3FC;
    _bss_58[2] = dll_210_func_A8CC;
    _bss_58[3] = dll_210_func_AA80;
    _bss_58[4] = dll_210_func_AE34;
    _bss_58[5] = dll_210_func_B4E0;
    _bss_58[6] = dll_210_func_B73C;
    _bss_58[7] = dll_210_func_B864;
    _bss_58[8] = dll_210_func_BA38;
    _bss_58[9] = dll_210_func_C1F4;
    _bss_58[PLAYER_ASTATE_Hop] = dll_210_func_C264;
    _bss_58[11] = dll_210_func_C3D0;
    _bss_58[12] = dll_210_func_CAA8;
    _bss_58[13] = dll_210_func_CC24;
    _bss_58[14] = dll_210_func_D3E4;
    _bss_58[15] = dll_210_func_D480;
    _bss_58[16] = dll_210_func_D5F0;
    _bss_58[17] = dll_210_func_D788;
    _bss_58[18] = dll_210_func_DC10;
    _bss_58[19] = dll_210_func_E14C;
    _bss_58[20] = dll_210_func_EB1C;
    _bss_58[21] = dll_210_func_EF9C;
    _bss_58[22] = dll_210_func_EFB4;
    _bss_58[23] = dll_210_func_F00C;
    _bss_58[24] = dll_210_func_F690;
    _bss_58[25] = dll_210_func_1034C;
    _bss_58[26] = dll_210_func_10898;
    _bss_58[27] = dll_210_func_10A0C;
    _bss_58[28] = dll_210_func_10E94;
    _bss_58[PLAYER_ASTATE_Wall_Clambering_Climb_Over] = dll_210_func_11C60;
    _bss_58[PLAYER_ASTATE_Wall_Clambering_Drop_Down] = dll_210_func_1209C;
    _bss_58[31] = dll_210_func_125BC;
    _bss_58[32] = dll_210_func_12BF0;
    _bss_58[33] = dll_210_func_13524;
    _bss_58[PLAYER_ASTATE_Vehicle_Getting_On] = dll_210_func_13D08;
    _bss_58[35] = dll_210_func_1426C;
    _bss_58[36] = dll_210_func_142C4;
    _bss_58[PLAYER_ASTATE_Log_Riding] = dll_210_func_146D8;
    _bss_58[38] = dll_210_func_14BE8;
    _bss_58[39] = dll_210_func_151A0;
    _bss_58[40] = dll_210_func_15744;
    _bss_58[41] = dll_210_func_158E0;
    _bss_58[42] = dll_210_func_16220;
    _bss_58[43] = dll_210_func_164DC;
    _bss_58[PLAYER_ASTATE_Rope_Climb_Start] = dll_210_func_16648;
    _bss_58[PLAYER_ASTATE_Rope_Climb] = dll_210_func_16EB4;
    _bss_58[PLAYER_ASTATE_Rope_Climb_End] = dll_210_func_178A0;
    _bss_58[47] = dll_210_func_178EC;
    _bss_58[48] = dll_210_func_17A88;
    _bss_58[49] = dll_210_func_17B5C;
    _bss_58[50] = dll_210_func_17C14;
    _bss_58[51] = dll_210_func_17DA8;
    _bss_58[52] = dll_210_func_17EF0;
    _bss_58[53] = dll_210_func_17F90;
    _bss_58[54] = dll_210_func_180D4;
    _bss_58[55] = dll_210_func_18630;
    _bss_58[56] = dll_210_func_18E10;
    _bss_58[57] = dll_210_func_18E80;
    _bss_58[58] = dll_210_func_18EAC;
    _bss_58[59] = dll_210_func_1AC3C;
    _bss_58[60] = dll_210_func_1ADA4;
    _bss_58[61] = dll_210_func_1AFF8;
    _bss_58[62] = dll_210_func_1B0A8;
    _bss_58[63] = dll_210_func_1B1E8;
    _bss_58[64] = dll_210_func_1B414;
    _bss_58[65] = dll_210_func_1B640;
    _bss_58[66] = dll_210_func_1B878;
    _bss_58[67] = dll_210_func_1BAE8;
    _bss_58[68] = dll_210_func_1BC14;
    _bss_58[69] = dll_210_func_1BC2C;
    _bss_58[70] = dll_210_func_1BEBC;
    _bss_58[71] = dll_210_func_1BFAC;
    _bss_58[72] = dll_210_func_1C02C;
    _bss_58[73] = dll_210_func_1C07C;
    _bss_58[74] = dll_210_func_1C230;
    _bss_58[75] = dll_210_func_1C460;
    _bss_58[76] = dll_210_func_1C564;
    _bss_58[77] = dll_210_func_1C620;
    _bss_58[78] = dll_210_func_1C9D8;
    _bss_58[79] = dll_210_func_1CA44;
    _bss_58[80] = dll_210_func_1CB3C;
    _bss_19C[0] = dll_210_func_1CC34;
}
#endif

// offset: 0x3F8 | ctor
#ifndef NON_MATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/210_player/dll_210_ctor.s")
#else
// requires dll_210_func_0 as static
void dll_210_ctor(s32 arg0) {
    dll_210_func_0();
}
#endif

// offset: 0x438 | dtor
void dll_210_dtor(void *dll) { }

// offset: 0x444 | func: 1 | export: 0
#ifndef NON_MATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/210_player/dll_210_setup.s")
#else
// matches but requires these as static:
// dll_210_func_4910
// dll_210_func_692C (matched)
// dll_210_func_64B4 (matched)
// dll_210_func_A058 ("matched")
void dll_210_setup(Object* player, u32 arg1) {
    s32 i;
    Player_Data* data;

    data = player->data;
    objAddObjectType(player, OBJTYPE_Player);
    objAddObjectType(player, OBJTYPE_39);
    objSetPriority(player, OBJPRIORITY_PLAYER);
    objInitMesgQueue(player, 20);
    player->setup = NULL;
    player->animCallback = dll_210_func_4910;
    _bss_1A4 = 0;
    data->stats = gDLL_29_Gplay->vtbl->get_player_stats();
    player->srt.yaw = gDLL_29_Gplay->vtbl->get_player_saved_location()->rotationY << 8;
    data->unk87C = -1;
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
    gDLL_18_objfsa->vtbl->func0(player, &data->unk0, 81, 1);
    data->unk0.unk274 = &data->unk774;
    gDLL_27->vtbl->init(&data->unk0.unk4, 
        DLL27FLAG_2000000, 
        DLL27FLAG_1 | DLL27FLAG_2 | DLL27FLAG_4 | DLL27FLAG_20 | DLL27FLAG_80 | DLL27FLAG_40000, 
        DLL27MODE_1);
    gDLL_27->vtbl->setup_hits_collider(&data->unk0.unk4, 1, _data_7C, _data_88, 1);
    gDLL_27->vtbl->setup_terrain_collider(&data->unk0.unk4, 2, _data_3C, _data_6C, _data_20);
    data->unk0.unk4.boundsYExtension = 0x64;
    dll_210_func_7260(player, data);
    player->objhitInfo->unkA1 = 0x29;
    player->opacity = 0xFF;
    *_bss_1A0 = 0;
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
        data->unk3BC = dll_210_func_692C;
        data->unk8A0 = 6U;
    } else {
        data->unk3B4 = _data_190;
        data->unk3B8 = _data_460;
        data->unk3BC = dll_210_func_64B4;
        data->unk8A0 = 6U;
    }
    for (i = 0; i < data->unk8A0; i++) {
        data->unk3B4[i].unk34.data = mmAlloc(0x320, 0x1A, NULL);
        objLoadWeapondata(player, player->id, &data->unk3B4[i].unk34, data->unk3B4[i].unk0, /*yieldLoad=*/FALSE);
    }
    data->spirits = mainGetBits(BIT_Spirit_Bits);
    for (i = 0; i < 7; i++) {
        if (mainGetBits(_data_4E0[i]) != 0) {
            data->unk8BB = (u8) (data->unk8BB | (1 << i));
        }
    }
    dll_210_func_A058(player);
    _bss_220 = BIT_Spell_Projectile;
    _bss_224 = dll_210_func_90A0;
}
#endif

// offset: 0x934 | func: 2 | export: 1
#ifndef NON_MATCHING
/*0x4F0*/ static s32 _data_4F0[] = { 0, 1, 2, 3, 4, 5 };
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/210_player/dll_210_control.s")
#else
// Requires these as static:
// dll_210_func_11A0 (matched)
// dll_210_func_1CA8 (matched)
// dll_210_func_1DDC (matched)
// dll_210_func_2534
// dll_210_func_7180 (matched)
// dll_210_func_47B8 (matched)
// dll_210_func_1DE64 (matched)
// stack alloc: https://decomp.me/scratch/gO4st
void dll_210_control(Object* player) {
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
        dll_210_add_scarab(player, 1);
    }
    _bss_1AC = gUpdateRateF;
    if (_bss_1AC > 4.0f) {
        _bss_1AC = 4.0f;
    }
    sp6C = dll_210_func_63F0(data, gUpdateRateF);
    sp80 = gUpdateRate;
    if (sp80 >= 5) {
        sp80 = 4;
    }
    if ((player->parent == NULL) && (mapWorldCoordsToBlockIndex(player->srt.transl.x, player->srt.transl.y, player->srt.transl.z) < 0)) {
        data->unk0.target = NULL;
        data->unk854 = 0;
        gDLL_2_Camera->vtbl->set_target_object(NULL);
    }
    _bss_20C = camGetMain();
    dll_210_func_1DDC(player, data, &data->unk0);
    dll_210_func_1CA8(player, data, &data->unk0);
    if (player->parent != NULL) {
        var_v0 = (M_180_DEGREES - _bss_20C->srt.yaw);
        var_v0 = (player->parent->srt.yaw & 0xFFFF) - (var_v0 & 0xFFFF);
        CIRCLE_WRAP(var_v0)
        data->unk0.unk324 = var_v0 + M_180_DEGREES;
    } else {
        data->unk0.unk324 = _bss_20C->srt.yaw;
    }

    data->unk8BC = gDLL_2_Camera->vtbl->get_dll_ID();
    if (data->unk8BC == DLL_ID_CAM1STPERSON && data->unk0.animState != PLAYER_ASTATE_Standing) {
        gDLL_18_objfsa->vtbl->set_anim_state(player, &data->unk0, PLAYER_ASTATE_Standing);
    }

    data->unk7FC = 100000.0f;
    data->unk8BD = 1;
    data->unk0.unk304 = 0;
    for (i = 0; i < data->unk8AD; i++) { data->unk0.unk304 |= (1 << (data->unk8AE[i] & 0xFF)) & 0xFF; }
    if (data->unk0.unk304 & 1 && data->unk0.animState != PLAYER_ASTATE_Fall_Reset) {
        gDLL_18_objfsa->vtbl->set_anim_state(player, &data->unk0, PLAYER_ASTATE_Fall_Reset);
    }
    if (data->vehicle == NULL) {
        sp70 = sp6C / _bss_1AC;
        for (i = 0; i < sp80; i++) {
            *_bss_1AA = i;
            dll_210_func_11A0(player, data, sp70);
            camGetObjectChildPosition(player, &player->globalPosition.x, &player->globalPosition.y, &player->globalPosition.z);
            data->unk7EC.x += player->velocity.x;
            data->unk7EC.y += player->velocity.y;
            data->unk7EC.z += player->velocity.z;
        }
    } else {
        *_bss_1AA = 0;
        dll_210_func_11A0(player, data, _bss_1AC);
    }
    i = gDLL_1_cmdmenu->vtbl->was_used_item_in_gamebit_array(sp48, 6);
    if (i != -1) {
        dll_amSfx->Play(player, (player->id != PLAYER_SABRE ? _data_4C0 : _data_4CC)[i], MAX_VOLUME, NULL, NULL, 0, NULL);
    }
    dll_210_func_7180(player, data, gUpdateRateF);
    if ((data->unk87C != -1) && ((joyGetPressed(0) & B_BUTTON) || (data->stats->magic == 0))) {
        data->unk87C = -1;
        data->unk8BF = -1;
        if (*_data_38 != 0) {
            dll_210_func_1DE64(_data_38);
        }
    }
    tempObj = player->linkedObject;
    if (tempObj == NULL) {
        player->linkedObject = objSetupObject(objAllocSetup(0x18, _data_24[data->unk8B4]), OBJINIT_FLAG4, -1, -1, player->parent);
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
        diPrintf(_rodata_120, &data->unk844, &data->unk840);
    }
    gDLL_2_Camera->vtbl->apply_highlight_flags(data->unk8BD);
    data->unk870 = 0;
    data->unk8AD = 0U;
    dll_210_func_2534(player, data, &data->unk0);
    gDLL_27->vtbl->func_1E8(player, &data->unk0.unk4, gUpdateRateF);
    gDLL_27->vtbl->func_5A8(player, &data->unk0.unk4);
    gDLL_27->vtbl->func_624(player, &data->unk0.unk4, gUpdateRateF);
    if (data->unk868 != NULL) {
        dll_210_func_47B8(player, data);
    }
}
#endif

// offset: 0x11A0 | func: 3
void dll_210_func_11A0(Object* player, Player_Data* arg1, f32 arg2) {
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
    DLL27_Data* temp_v0_3;
    f32 sp4C;

    sp4C = 0.0f;
    arg1->unk754 = 0;
    arg1->unk758 = 0;
    arg1->unk764 = 0;
    arg1->unk766 = 0;
    arg1->unk768 = 0;
    if (!(arg1->flags & 0x200000)) {
        if (arg1->unk884 != -1) {
            if ((arg1->unk8BC != 0x56) && (arg1->unk8BC != 0x60)) {
                arg1->unk754 = joyGetStickXBuffered(arg1->unk884, *_bss_1AA);
                arg1->unk758 = joyGetStickYBuffered(arg1->unk884, *_bss_1AA);
                arg1->unk764 = joyGetButtonsBuffered(arg1->unk884, *_bss_1AA);
                arg1->unk766 = joyGetPressedBuffered(arg1->unk884, *_bss_1AA);
                arg1->unk768 = joyGetReleasedBuffered(arg1->unk884, *_bss_1AA);
            }
        }
    }
    arg1->unk760 = arg1->unk754;
    arg1->unk75C = arg1->unk758;
    if (!(arg1->flags & 0x1000)) {
        if (arg1->unk766 & 0x2000) {
            arg1->flags |= 0x1000;
            arg1->unk834 = 0.0f;
        }
    } else {
        if (arg1->unk768 & 0x2000) {
            arg1->flags &= ~0x1000;
            arg1->unk834 = 0.0f;
        }
        arg1->unk834 += arg2;
        if (arg1->unk834 > 100.0f) {
            arg1->unk834 = 100.0f;
        }
    }
    arg1->flags &= ~0x300;
    dll_210_func_618C(player, arg1, arg2, arg2);
    if (!(arg1->unk0.unk340 & 2) && !(arg1->unk0.unk340 & 1)) {
        sp9C.yaw = player->srt.yaw;
        sp9C.pitch = 0;
        sp9C.roll = 0;
        sp9C.transl.x = 0;
        sp9C.transl.y = 0;
        sp9C.transl.z = 0;
        sp9C.scale = 1.0f;
        mathYprXyzMtx(&sp5C, &sp9C);
        mathMtxXFMF(&sp5C, arg1->unk0.unk27C, 0, -arg1->unk0.unk278, &player->velocity.x, &spC8, &player->velocity.z);
    } else {
        spC4 = mathSinfInterp(player->srt.yaw);
        temp_fv0 = mathCosfInterp(player->srt.yaw);
        arg1->unk0.unk27C = (player->velocity.x * temp_fv0) - (player->velocity.z * spC4);
        arg1->unk0.unk278 = (-player->velocity.z * temp_fv0) - (player->velocity.x * spC4);
    }
    temp_v0_3 = &arg1->unk0.unk4;
    if (!(arg1->unk0.flags & 0x200000)) {
        player->velocity.y *= 0.97f;
        player->velocity.y -= arg1->unk0.unk29C * arg2;
    }
    if (((s8*)temp_v0_3)[0x25C] & 0x10) {
        switch (((s8*)temp_v0_3)[0xB8]) {
        case 6:
            arg1->unk87A -= gUpdateRate;
            if (arg1->unk87A <= 0) {
                arg1->unk87A = 0x3C;
                func_8002635C(player, NULL, Damage_Type_13, 1, 0);
            }
            break;
        case 29:
            spCC = 500.0f;
            tempObj = objGetNearestTypeTo(OBJTYPE_WindLiftable, player, &spCC); // note: looking for DIM2conveyor, the objtype is confusing
            if (tempObj != NULL) {
                ((DLL_Unknown *)tempObj->dll)->vtbl->func[7].withThreeArgsCustom(tempObj, player, 1.0f);
            }
            break;
        case 26:
            arg1->unk87A -= gUpdateRate;
            if (arg1->unk87A <= 0) {
                arg1->unk87A = 0x3C;
                func_8002635C(player, NULL, Damage_Type_13, 1, 0);
            }
            break;
        case 8:
            func_8002635C(player, NULL, Damage_Type_1, 0, 0);
            break;
        case 28:
            if ((mainGetBits(BIT_DF_Toxic_Cave_Destroyed_Gas_Vent) == FALSE) && (arg1->unk87C != BIT_Spell_Forcefield)) {
                arg1->unk88E = arg1->unk88E + arg2;
                if (arg1->unk88E >= 0x79) {
                    arg1->unk88E -= 0x78;
                    func_8002635C(player, NULL, Damage_Type_Toxic, 2, 0);
                }
            }
            break;
        case 32:
            if (arg1->unk0.unk278 > 0.5f) {
                temp_fv0 = arg1->unk83C + 0.05f;
                if (temp_fv0 < 0.0f) {
                    arg1->unk83C = temp_fv0;
                } else {
                    arg1->unk83C = 0.0f;
                }
            } else {
                arg1->unk83C -= 0.04f;
                if (_data_1C > 0.0f) {
                    _data_1C -= arg2;
                } else {
                    dll_amSfx->Play(player, (mathRnd(0, 1) + SOUND_883_Footstep_Mud_1), MAX_VOLUME, NULL, NULL, 0, NULL);
                    _data_1C = mathRnd(40, 60);
                }
            }
            temp_v0_6 = trackGetHeight(player, player->srt.transl.x, player->srt.transl.y, player->srt.transl.z, &sp54, 0, 0x20);
            sp4C = -arg1->unk83C;
            if (temp_v0_6 >= 2) {
                sp4C += sp54[0]->y - sp54[temp_v0_6 - 1]->y;
            }
            if (sp4C > 25.0f) {
                dll_210_add_health(player, -1);
                if (arg1->stats->health <= 0) {
                    gDLL_18_objfsa->vtbl->set_anim_state(player, &arg1->unk0, PLAYER_ASTATE_Dead);
                } else {
                    gDLL_29_Gplay->vtbl->savepoint(NULL, 0, GPLAY_SAVEPOINT_SkipMapSave, mapGetLayer());
                    gDLL_29_Gplay->vtbl->start_loaded_game();
                }
            }
            break;
        case 31:
            mainSetBits(BIT_643, 1U);
            break;
        default:
            arg1->unk87A = 0x3C;
            if (arg1->unk83C < 0.0f) {
                temp_fv1 = arg1->unk83C + (arg1->unk0.unk278 * 0.1f);
                if (temp_fv1 < 0.0f) {
                    arg1->unk83C = temp_fv1;
                } else {
                    arg1->unk83C = 0.0f;
                }
                sp4C = -arg1->unk83C;
            }
            break;
        }
        if (sp4C != 0.0f) {
            if (1.0f - (sp4C * 0.05f) < 0.2f) {
                sp4C = 0.2f;
            } else {
                sp4C = 1.0f - (sp4C * 0.05f);
            }
            player->velocity.x *= sp4C;
            player->velocity.z *= sp4C;
        }
    }
    if (player->velocity.x < -3.0f) {
        player->velocity.x = -3.0f;
    }
    if (player->velocity.x > 3.0f) {
        player->velocity.x = 3.0f;
    }
    if (player->velocity.y < -4.0f) {
        player->velocity.y = -4.0f;
    }
    if (player->velocity.y > 4.0f) {
        player->velocity.y = 4.0f;
    }
    if (player->velocity.z < -3.0f) {
        player->velocity.z = -3.0f;
    }
    if (player->velocity.z > 3.0f) {
        player->velocity.z = 3.0f;
    }
    temp_fv0 = player->srt.scale / player->def->scale;
    objMove(player, player->velocity.x * arg2 * temp_fv0, player->velocity.y * arg2 * temp_fv0, player->velocity.z * arg2 * temp_fv0);
    dll_210_func_1BC0(player, arg1);
}

// offset: 0x1BC0 | func: 4
void dll_210_func_1BC0(Object* player, Player_Data* arg1) {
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
void dll_210_func_1CA8(Object* player, Player_Data* arg1, ObjFSA_Data* fsa) {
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
#ifndef NON_MATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/210_player/dll_210_func_1DDC.s")
#else
// Matches but requires dll_210_func_24FC, dll_210_func_6DD8 as static
void dll_210_func_1DDC(Object* player, Player_Data* arg1, ObjFSA_Data* fsa) {
    Object* sp8C;
    s32 messageArgument;
    f32 temp_fv0;
    u32 message;
    f32 var_fs0;
    f32 var_fs1;
    s32 camDLLID;

    messageArgument = NULL;
    while (objRecvMesg(player, &message, &sp8C, (ObjMesg*)&messageArgument)) {
        switch (message) {
        case MSG_Cmdmenu_Spell:
            if (messageArgument == BIT_Spell_Projectile) {
                if (dll_210_func_24FC(player, fsa) != 0) {
                    camDLLID = gDLL_2_Camera->vtbl->get_dll_ID();
                    if ((camDLLID != DLL_ID_CAMSPELLAIM) && (camDLLID != DLL_ID_CAMSEQ)) {
                        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMSPELLAIM, TRUE, 0, 0, NULL, 60, Cam_Ease_All);
                        gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_ASTATE_Aiming_Spell);
                        arg1->flags |= 0x400000;
                    }
                } else {
                    dll_amSfx->Play(player, SOUND_912_Object_Refused, MAX_VOLUME, NULL, NULL, 0, NULL);
                }
            } else {
                dll_210_func_6DD8(player, arg1, messageArgument);
            }
            break;
        case MSG_Clear_Target:
            if (sp8C == fsa->target) {
                fsa->target = 0;
                fsa->unk33D = 0;
                gDLL_2_Camera->vtbl->set_target_object(NULL);
            }
            break;
        case MSG_Hurt_Player_Knock_Down:
            var_fs0 = sp8C->srt.transl.x - player->srt.transl.x;
            var_fs1 = sp8C->srt.transl.z - player->srt.transl.z;
            temp_fv0 = sqrtf(SQ(var_fs0) + SQ(var_fs1));
            if (temp_fv0 > 1.0f) {
                var_fs0 /= temp_fv0;
                var_fs1 /= temp_fv0;
            }
            player->velocity.y = 2.5f;
            player->velocity.x = var_fs0 * 2.5f;
            player->velocity.z = var_fs1 * 2.5f;
            gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_ASTATE_Hurt_Knocked_Down);
            dll_210_add_health(player, -messageArgument);
            if (arg1->unk868 != NULL) {
                arg1->unk868->unkE0 = 0;
                arg1->unk868 = NULL;
            }
            break;
        case MSG_Hurt_Player_Knock_Down_Reverse:
            var_fs0 = sp8C->srt.transl.x - player->srt.transl.x;
            var_fs1 = sp8C->srt.transl.z - player->srt.transl.z;
            temp_fv0 = sqrtf((var_fs0 * var_fs0) + (var_fs1 * var_fs1));
            if (temp_fv0 > 1.0f) {
                var_fs0 /= temp_fv0;
                var_fs1 /= temp_fv0;
            }
            player->velocity.y = 2.5f;
            player->velocity.x = -var_fs0 * 2.5f;
            player->velocity.z = -var_fs1 * 2.5f;
            gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_ASTATE_Hurt_Knocked_Down);
            dll_210_add_health(player, -messageArgument);
            if (arg1->unk868 != NULL) {
                arg1->unk868->unkE0 = 0;
                arg1->unk868 = NULL;
            }
            break;
        case MSG_Hurt_Player_DFP_FloorTile_Zap:
            var_fs0 = sp8C->srt.transl.x - player->srt.transl.x;
            var_fs1 = sp8C->srt.transl.z - player->srt.transl.z;
            temp_fv0 = sqrtf((var_fs0 * var_fs0) + (var_fs1 * var_fs1));
            if (temp_fv0 > 1.0f) {
                var_fs0 /= temp_fv0;
                var_fs1 /= temp_fv0;
            }
            player->velocity.y = 2.5f;
            player->velocity.x = -var_fs0 * 2.5f;
            player->velocity.z = -var_fs1 * 2.5f;
            dll_amSfx->Play(player, SOUND_DA_Krystal_Hurt_Ough, MAX_VOLUME, NULL, NULL, 0, NULL);
            gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_ASTATE_Hurt_Knocked_Down);
            objAnimSet(player, 0x450, 0.0f, 0);
            dll_210_add_health(player, -messageArgument);
            if (arg1->unk868 != NULL) {
                arg1->unk868->unkE0 = 0;
                arg1->unk868 = NULL;
            }
            break;
        case MSG_Collect_Item:
            if (messageArgument > 0) {
                if (mainGetBits(messageArgument) != 0) {
                    // Not the first time this item was collected, skip sequence
                    objSendMesg(sp8C, MSG_Item_Collected, player, OBJMESG_NONE);
                    if (fsa->animState != PLAYER_ASTATE_Collecting) {
                        gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_ASTATE_Collecting);
                    }
                } else {
                    mainSetBits(messageArgument, 1);
                    if (fsa->animState != PLAYER_ASTATE_42) {
                        gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_ASTATE_42);
                    }
                }
            } else if (fsa->animState != PLAYER_ASTATE_42) {
                gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_ASTATE_42);
            }
            arg1->unk708 = sp8C;
            arg1->unk70C = messageArgument & 0xFFFF;
            if (arg1->unk708->shadow != NULL) {
                arg1->unk708->shadow->flags = OBJ_SHADOW_FLAG_20000;
            }
            arg1->unk8A9 = 1;
            break;
        case MSG_Carrying_Object:
            arg1->unk870 = 1;
            if (arg1->unk868 == NULL) {
                arg1->unk868 = sp8C;
                arg1->unk86C = (messageArgument >> 0x10) / 10.0f;
                gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_ASTATE_Picking_Up);
                arg1->unk8A9 = 1;
            }
            break;
        case MSG_Carrying_Basket:
            arg1->unk870 = 1;
            if (arg1->unk868 == NULL) {
                arg1->unk868 = sp8C;
                arg1->unk86C = messageArgument >> 0x10;
                gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_ASTATE_Picking_Up);
                arg1->unk8A9 = 1;
            }
            break;
        }
    }
}
#endif

// offset: 0x24FC | func: 7
int dll_210_func_24FC(Object *player, ObjFSA_Data *fsa) {
  return fsa->animState == PLAYER_ASTATE_Standing || 
         fsa->animState == PLAYER_ASTATE_Turning_On_Spot || 
         fsa->animState == PLAYER_ASTATE_Walking;
}

// offset: 0x2534 | func: 8
void dll_210_func_2534(Object* self, Player_Data* objData, ObjFSA_Data* fsa) {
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
        aState = PLAYER_ASTATE_Hurt_Stagger;
        break;
    case Damage_Type_Sword_Staff_Strike1:
    case Damage_Type_Sword_Strike_Clockwise:
        aState = PLAYER_ASTATE_Hurt_Stagger_80;
        break;
    case Damage_Type_4:
        aState = PLAYER_ASTATE_Hurt_Flattened;
        break;
    case Damage_Type_Explosion:
        aState = PLAYER_ASTATE_Hurt_Tumbling;
        break;
    case Damage_Type_1:
        hitDamage = objData->stats->health;
        break;
    case Damage_Type_Speeding_Vehicle:
        dll_amSfx->Play(self, SOUND_D9_Krystal_Hurt_Agh, MAX_VOLUME, NULL, NULL, 0, NULL);
        break;
    case Damage_Type_Toxic:
        aState = PLAYER_ASTATE_Hurt_Stunned;
        break;
    case Damage_Type_17:
        aState = PLAYER_ASTATE_51;
        break;
    case Damage_Type_18:
        dll_amSfx->Play(self, SOUND_D9_Krystal_Hurt_Agh, MAX_VOLUME, NULL, NULL, 0, NULL);
        camUseShake();
        camSetShakeOffset(1.0f);
        break;
    case Damage_Type_1B:
        aState = fsa->unk270;
        if (aState == PLAYER_ASTATE_Falling) {
            dll_210_func_A024(self, fsa);
            self->srt.transl.x += mathSinfInterp(self->srt.yaw) * 10.0f;
            self->srt.transl.z += mathCosfInterp(self->srt.yaw) * 10.0f;
            dll_210_func_7260(self, objData);
        }
        break;
    case Damage_Type_Icy_Water:
        switch (hitDamage) {
            case 0x7F:
                dll_amSfx->Play(self, SOUND_184_Sabre_Exit_Icy_Water, MAX_VOLUME, NULL, NULL, 0, NULL);
                hitDamage = 0;
                dll_210_add_health(self, 1);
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
        aState = PLAYER_ASTATE_Hurt_Stagger;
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
            objData->unk868 = NULL;
            objData->unk708 = NULL;
            gDLL_18_objfsa->vtbl->set_anim_state(self, fsa, aState);
        }
    }

    dll_210_add_health(self, -hitDamage);
    
    if (objData->stats->health <= 0) {
        gDLL_18_objfsa->vtbl->set_anim_state(self, fsa, PLAYER_ASTATE_Dead);
    }
}

// offset: 0x2C7C | func: 9 | export: 2
void dll_210_update(Object* player) {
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
    gDLL_18_objfsa->vtbl->func2(player, &objdata->unk0, _bss_58);
    if ((objdata->unk0.unk341 == 1) && (player->linkedObject->objhitInfo->unk48 != NULL || player->linkedObject->objhitInfo->unk9D != 0)) {
        player->objhitInfo->unk61 = 1;
    }
    if (objdata->flags & 2) {
        temp_a1 = objdata->unk0.unk4.unkD4;
        if ((temp_a1 != NULL) && (temp_a1->def->flags & OBJDEF_IS_MOBILE_MAP) != 0 && !(temp_a1->def->flags & OBJDEF_MOBILE_MAP_NEVER_PLAYER_PARENT)) {
            trackIntersect_func_8005B5B8(player, temp_a1, 1);
        } else if ((player->parent != NULL) && (temp_a1 == NULL)) {
            trackIntersect_func_8005B5B8(player, NULL, 1);
        }
    }
    vehicle = objdata->vehicle;
    objdata->flags |= 2;
    if ((vehicle != NULL) && ((player->stateFlags & OBJSTATE_IN_SEQ) || objdata->unk0.animState == 0x24 || objdata->unk0.animState == 0x25)) {
        dll_vehicle(vehicle)->GetCameraPosition(vehicle, &sp58, &sp54, &sp50);
        gDLL_2_Camera->vtbl->reposition_player(sp58, sp54, sp50);
        dll_210_func_8EA4(player, objdata, objdata->vehicle, NULL, NULL, NULL, NULL, 0);
    }
    if (objdata->unk0.unk4.mode == 1) {
        if (!(objdata->flags & 0x2000) && (objdata->unk0.unk4.unk25C != 0)) {
            temp_fv0 = (player->globalPosition.y - player->prevGlobalPosition.y) / updateRate;
            player->velocity.y = temp_fv0;
            if (temp_fv0 < -4.0f) {
                player->velocity.y = -4.0f;
            }
            if (player->velocity.y > 0.0f) {
                player->velocity.y = 0.0f;
            }
        }
        if (objdata->unk0.flags & 0x800000) {
            if (player->parent != NULL) {
                player->velocity.x = (player->srt.transl.x - player->prevLocalPosition.x) / updateRate;
                player->velocity.z = (player->srt.transl.z - player->prevLocalPosition.z) / updateRate;
            } else {
                player->velocity.x = (player->globalPosition.x - player->prevGlobalPosition.x) / updateRate;
                player->velocity.z = (player->globalPosition.z - player->prevGlobalPosition.z) / updateRate;
            }
            if (((objdata->unk0.unk4.unk25C & 6) && !(objdata->unk0.unk4.unk25C & 0x60)) || (objdata->unk0.unk4.hitsTouchBits != 0)) {
                sp4C = mathSinfInterp(player->srt.yaw);
                temp_fv0 = mathCosfInterp(player->srt.yaw);
                objdata->unk0.unk278 = (temp_fv0 * -player->velocity.z) - (player->velocity.x * sp4C);
                if (objdata->unk0.unk278 > 1.65f) {
                    objdata->unk0.unk278 = 1.65f;
                }
                objdata->unk0.speed = objdata->unk0.unk278;
            }
            objdata->unk0.flags &= ~0x800000;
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
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/210_player/dll_210_print.s")
#else
// https://decomp.me/scratch/cPQdS
void dll_210_print(Object* player, Gfx** arg1, Mtx** arg2, Vtx** arg3, DLTri** arg4, s8 arg5) {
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
        if ((data->vehicle != NULL) && ((player->stateFlags & OBJSTATE_IN_SEQ) || data->unk0.animState == PLAYER_ASTATE_Vehicle_Riding || data->unk0.animState == PLAYER_ASTATE_Log_Riding)) {
            dll_210_func_8EA4(player, data, data->vehicle, arg1, arg2, arg3, arg4, 1);
        }
        if (data->unk8BE == 1) {
            dll_210_func_3B40(player, arg1, arg2, arg3, arg4);
        }
        gDLL_16->vtbl->func1(player);
        if (data->vehicle != NULL && ((player->stateFlags & OBJSTATE_IN_SEQ) || data->unk0.animState == PLAYER_ASTATE_Vehicle_Riding || data->unk0.animState == PLAYER_ASTATE_Log_Riding)) {
            dll_vehicle(data->vehicle)->HandleRiderScale(data->vehicle, player->def->scale);
        }
        if (data->unk818 > 0.0f) {
            objprintSetBlendColor(0xC8U, 0U, 0U, data->unk81C);
        }
        player->srt.transl.y += data->unk83C;
        objprintDrawModel(player, arg1, arg2, arg3, arg4, 1.0f);
        player->srt.transl.y -= data->unk83C;
        if (data->vehicle != NULL && ((player->stateFlags & OBJSTATE_IN_SEQ) || data->unk0.animState == PLAYER_ASTATE_Vehicle_Riding || data->unk0.animState == PLAYER_ASTATE_Log_Riding)) {
            objprintSetModelMatrixOverride(NULL);
        }
        if (arg5 != 0) {
            dll_210_func_363C(player, data, arg1, arg2, arg3);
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
        if (data->unk0.animState == PLAYER_ASTATE_Block_Pushing) {
            objGetAttachPointWorldSpace(player, 7, &data->unk680.unk1C, &data->unk680.unk20, &data->unk680.unk24, 0);
        }
        if (data->unk868 != NULL && data->unk868->unkE0 == 1) {
            objGetAttachPointWorldSpace(player, 6, &sp7C, &sp78, &sp74, 0);
            objGetAttachPointWorldSpace(player, 7, &sp70, &sp6C, &sp68, 0);
            sp7C = (sp7C + sp70) * 0.5f;
            sp78 = (sp78 + sp6C) * 0.5f;
            sp74 = (sp74 + sp68) * 0.5f;
            sp7C -= mathSinfInterp(player->srt.yaw) * data->unk86C;
            sp74 -= mathCosfInterp(player->srt.yaw) * data->unk86C;
            data->unk868->srt.transl.x = sp7C;
            data->unk868->srt.transl.y = sp78;
            data->unk868->srt.transl.z = sp74;
            data->unk868->srt.yaw = player->srt.yaw;
            data->unk868->dll->vtbl->Print(data->unk868, arg1, arg2, arg3, arg4, -1);
        }
        shadowsUpdateDynamicTex(player, arg1, arg2, arg3, arg4);
    }
}
#endif

// offset: 0x363C | func: 11
#ifndef NON_MATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/210_player/dll_210_func_363C.s")
#else
// Matches but has weird bss issues
void dll_210_func_363C(Object* player, Player_Data* arg1, Gfx** arg2, Mtx** arg3, Vtx** arg4) {
    static SRT _bss_40;
    s32 i;

    dll_modgfx->Func6(arg2, arg3, arg4, 1, player->linkedObject);
    if (arg1->unk87C == 0x40) {
        *_data_0 += gUpdateRate;
        if ((*_data_0 >= 0x65) && !(player->stateFlags & OBJSTATE_IN_SEQ)) {
            dll_210_add_magic(player, -1);
            *_data_0 = 0;
        }
    }
    if (((arg1->unk8BF == 1U) || (arg1->unk8BF == -1)) && (player->modelInstIdx == 2) && ((arg1->unk8BF == 1) || (arg1->unk8BF == -1))) {
        dll_210_func_1D8EC(player, arg1, gUpdateRate);
    }
    if (arg1->unk87C == 0x1D7) {
        gDLL_32_modelfx->vtbl->func4(arg2, arg3, player);
        *_data_0 += gUpdateRate;
        if ((*_data_0 >= 0x65) && !(player->stateFlags & OBJSTATE_IN_SEQ)) {
            dll_210_add_magic(player, -1);
            *_data_0 = 0;
        }
    }
    if (arg1->unk886 != 0) {
        gDLL_32_modelfx->vtbl->func2(player, arg1->unk886, 0);
    }
    arg1->unk886 = 0;
    if (arg1->unk8BE == 1) {
        dll_210_func_9E00(player);
    }
    if (arg1->spirits != 0) {
        gDLL_32_modelfx->vtbl->func5(arg2, arg3, player);
    }
    if (gDLL_7_Newday->vtbl->func12() != 0) {
        dll_210_func_41F4(player, arg1);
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
#endif

// offset: 0x3B40 | func: 12
#ifndef NON_MATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/210_player/dll_210_func_3B40.s")
#else
// https://decomp.me/scratch/oPG0g
void dll_210_func_3B40(Object* player, Gfx** arg1, Mtx** arg2, Vtx** arg3, DLTri **arg4) {
    Vtx* sp74;
    Vtx_t *curVtx;
    Vtx_t* sp70;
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
            curVtx->ob[1] = 800;
        } else {
            curVtx->ob[1] = ((40.0f - sp64) * 20.0f);
        }
        if (i < 4) {
            curVtx->ob[0] = _rodata_C0[i].x * 20.0f;
            curVtx->ob[2] = _rodata_C0[i].z * 20.0f;
        } else {
            curVtx->ob[0] = _rodata_C0[i].x * 20.0f;
            curVtx->ob[2] = _rodata_C0[i].z * 20.0f;
        }
        curVtx->cn[0] = 0xFF;
        curVtx->cn[1] = 0;
        curVtx->cn[2] = 0;
        curVtx->cn[3] = 0x40;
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
void dll_210_free(Object* player, UNK_TYPE_32 arg1) {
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
u32 dll_210_get_model_flags(Object *player) {
    return MODFLAGS_1 | MODFLAGS_SHADOW | MODFLAGS_8 | MODFLAGS_EVENTS | MODFLAGS_80 | MODFLAGS_100;
}

// offset: 0x3F50 | func: 15 | export: 6
u32 dll_210_get_data_size(Object *player, s32 arg1) {
    return sizeof(Player_Data);
}

// offset: 0x3F64 | func: 16 | export: 63
s32 dll_210_func_3F64(Object* player) {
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
void dll_210_func_4038(Object* player, Object *arg1, s32 arg2) {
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
Object *dll_210_func_4114(Object* player) {
    Player_Data* objdata = player->data;

    if (objdata->unk8B5 == 7) {
        return objdata->unk6B0.unk38;
    }
    return 0;
}

// offset: 0x413C | func: 19 | export: 46
u8 dll_210_func_413C(Object* player) {
    Player_Data *objdata = player->data;

    return objdata->unk8B5 != 5 && objdata->unk8B5 != 4 && objdata->unk8B5 != 9 && objdata->unk8B5 != 0xA && objdata->unk8B5 != 0x11;
}

// offset: 0x4198 | func: 20 | export: 48
s16 dll_210_func_4198(Object* player) {
    Player_Data* objdata = player->data;
    Object* heldObject;

    if (objdata->flags & 0x10000) {
        heldObject = objdata->unk868;
        if (heldObject != NULL) {
            return heldObject->id;
        }
    }
    return 0;
}

// offset: 0x41CC | func: 21 | export: 49
s16 dll_210_func_41CC(Object* player) {
    Player_Data* objdata = player->data;
    return !(objdata->flags & 0x100000);
}

// offset: 0x41F4 | func: 22
void dll_210_func_41F4(Object* player, Player_Data* arg1) {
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
void dll_210_func_43EC(Object* player, f32 x, f32 y, f32 z) {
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
    dll_210_func_7260(player, objdata);
    gDLL_18_objfsa->vtbl->set_anim_state(player, &objdata->unk0, PLAYER_ASTATE_Standing);
}

// offset: 0x44A4 | func: 24 | export: 66
void *dll_210_func_44A4(Object* player, s32 arg1) {
    s32 i;
    Player_Data* objdata2;
    ObjFSA_Data* fsa;
    s32 temp;

    fsa = &((Player_Data*)player->data)->unk0;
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
            case PLAYER_ASTATE_Standing:
                temp = 0;
                break;
            case PLAYER_ASTATE_Walking:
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
        return (void*)(s32)objdata2->unk87C;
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
void dll_210_func_4634(Object* player, s32 arg1, f32 effectIdx) { //@bug: effect seems to be an index, but it's passed as a float?
    Player_Data* objdata1;
    ObjFSA_Data* fsa;

    fsa = &((Player_Data*)player->data)->unk0;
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
        gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_ASTATE_71);
        return;
    case 3:
        if (fsa->animState != PLAYER_ASTATE_70) {
            gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_ASTATE_70);
        }
        break;
    case 5:
        gDLL_18_objfsa->vtbl->set_anim_state(player, fsa, PLAYER_ASTATE_Standing);
        return;
    case 9:
        if (*_bss_1A0 == 0) {
            gDLL_28_ScreenFade->vtbl->fade(30, 1);
            *_bss_1A0 = 100;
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
void dll_210_func_47B8(Object* player, Player_Data* arg1) {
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
    sp98.x = player->srt.transl.x - (mathSinfInterp(player->srt.yaw) * 15.0f);
    sp98.y = player->srt.transl.y + 5.0f;
    sp98.z = player->srt.transl.z - (mathCosfInterp(player->srt.yaw) * 15.0f);
    trackIntersectBuildAABB(&spB0, &player->srt.transl, &sp98, &spA4, 1);
    trackIntersectBroadphase(player, &spB0, 8);
    if (trackGetIntersect(player, &player->srt.transl.x, (f32*)&sp98, 1, &sp2C, 0U) != 0) {
        arg1->flags |= 0x100000;
        return;
    }
    arg1->flags &= ~0x100000;
}


// offset: 0x4910 | func: 27
#ifndef NON_MATCHING
/*0x528*/ static f32 _data_528 = 0.0f;
/*0x52C*/ static s8 _data_52C = 0;
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/210_player/dll_210_func_4910.s")
#else
// Needs these as static:
// dll_210_func_1DB6C (matched)
// dll_210_func_63F0 (matched)
// dll_210_func_60A8 (matched)
// https://decomp.me/scratch/Hz0FD

int dll_210_func_4910(Object* arg0, Object* arg1, AnimObj_Data* arg2, s8 arg3) {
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
    Object* vehicle; // sp8C
    s32 var_s1;
    Player_Data* objdata;
    Vec3f* temp_s0;
    Object* temp_v0_6;
    void *pad;
    //f32 *temp_data_528 = &_data_528;
    f32 sp6C[3];
    s16 sp6A;
    //s8 *temp_data_52C = &_data_52C;
    Object *tempObj;
    f32 sp60;

    objdata = arg0->data;
    animSetup = (AnimObj_Setup*)arg1->setup;
    spC8 = 0;
    arg2->unkF4 = (AnimObj_DataF4Callback)dll_210_func_60A8;
    objdata->unk818 = 0.0f;
    _bss_1AC = dll_210_func_63F0(objdata, gUpdateRateF);
    if (_bss_1AC > 4.0f) {
        _bss_1AC = 4.0f;
    }
    if (objdata->flags & 0x8000) {
        if (objdata->stats->health > 0) {
            gDLL_18_objfsa->vtbl->set_anim_state(arg0, &objdata->unk0, PLAYER_ASTATE_Standing);
            objdata->flags &= ~0x8000;
            return 0;
        }
        return 1;
    }
    if (arg0->linkedObject == NULL) {
        arg0->linkedObject = objSetupObject(objAllocSetup(0x18, _data_24[objdata->unk8B4]), OBJINIT_FLAG4, -1, -1, arg0->parent);
    } else {
        arg0->linkedObject->parent = arg0->parent;
    }
    func_800267A4(arg0);
    objdata->flags &= ~2;
    if (objdata->unk8A9 == OBJ_DIMSnowHorn1) {} // 0x18F
    if (objdata->unk8A9 == OBJ_DR_CloudRunner) {} // 0x419
    if (objdata->unk8A9 == OBJ_DR_EarthWarrior) {} // 0x416
    if (arg2->unk62 != 0) {
        objdata->unk8A9 = 1;
        objdata->flags &= ~0x400;
        if ((animSetup->unk20 == 0) || arg2->unk62 == 3 || arg2->unk62 == 2) {
            arg2->unk7A = arg2->unk7C;
            if (arg2->unk62 != 2) {
                arg2->unk58 = 1.0f;
                VECTOR_SUBTRACT(arg0->srt.transl, arg1->srt.transl, arg2->unk4C);
                arg2->yawDiff = arg0->srt.yaw - (arg1->srt.yaw & 0xFFFF);
                CIRCLE_WRAP(arg2->yawDiff)
                arg2->pitchDiff = arg0->srt.pitch - (arg1->srt.pitch & 0xFFFF);
                CIRCLE_WRAP(arg2->pitchDiff)
                arg2->rollDiff = (arg1->srt.roll  & 0xFFFF) - (arg0->srt.roll & 0xFFFF);
                CIRCLE_WRAP(arg2->rollDiff)
                arg2->unk62 = 2;
            }
            arg2->unk58 -= arg2->unk24 * gUpdateRateF;
            if (arg2->unk58 <= 0.0f) {
                arg2->unk62 = 0;
            }
            arg0->curModAnimIdLayered = -1;
        } else if (arg2->unk62 == 4) {
            arg2->unk7A &= ~0xC;
            arg2->unk7C &= ~0x8;
            temp_v0_6 = (Object *)gDLL_2_Camera->vtbl->get_highlighted_object();
            if (temp_v0_6 == NULL || temp_v0_6->unk74 == NULL) {
                return 0;
            }
            temp_s0 = &temp_v0_6->unk74->drawPoint;
            spB4 = arg0->srt.transl.x - temp_s0->x;
            spB0 = arg0->srt.transl.z - temp_s0->z;
            spA4 = (arg0->srt.transl.y + 30.0f) - temp_s0->y;
            _bss_2 = mathAtan2f(spB4, spB0);
            temp_fv0_4 = sqrtf(SQ(spB4) + SQ(spB0));
            arg2->yawDiff = _bss_2 - (arg0->srt.yaw & 0xFFFF);
            CIRCLE_WRAP(arg2->yawDiff)
            arg2->pitchDiff = -mathAtan2f(spA4, temp_fv0_4);
            arg2->rollDiff = 0;
            arg2->unk58 = 0.0f;
            arg2->unk24 = 0.083333336f;
            arg2->unk62 = 5;
            objdata->unk354.headStartAngle = objExpr_func_80034804(arg0, 0)->yaw;
            objdata->unk354.headGoalAngle = arg2->yawDiff;
            objdata->unk378.headStartAngle = 0;
            objdata->unk378.headGoalAngle = arg2->pitchDiff;
            _bss_0 = 0;
            sp6C[0] = temp_s0->x;
            sp6C[1] = temp_s0->y;
            sp6C[2] = temp_s0->z;
            if (arg0->curModAnimId != 0) {
                objAnimSet(arg0, 0, 0.0f, 0U);
            }
            return 1;
        } else if (arg2->unk62 == 5) {
            arg2->unk7A &= ~0x4;
            func_8002674C(arg0);
            seqJoint = objExpr_func_80034804(arg0, 0);
            if (_bss_0 == 3) {
                if ((arg2->unk58 >= 1.0f) && (gDLL_2_Camera->vtbl->has_interpolation_finished() == FALSE)) {
                    if (arg3 == 0) {
                        arg2->unk62 = 0;
                    } else {
                        arg2->unk62 = 6;
                    }
                    if (objdata->vehicle != NULL) {
                        gDLL_18_objfsa->vtbl->set_anim_state(arg0, &objdata->unk0, PLAYER_ASTATE_Vehicle_Riding);
                        return 1;
                    }
                    gDLL_18_objfsa->vtbl->set_anim_state(arg0, &objdata->unk0, PLAYER_ASTATE_Standing);
                    return 1;
                }
                temp_fv0_2 = arg2->unk58;
                arg2->unk58 += (arg2->unk24 * gUpdateRateF);
                if (arg2->unk58 > 1.0f) {
                    arg2->unk58 = 1.0f;
                }
                temp_fv0_2 = arg2->unk58 - temp_fv0_2;
                arg0->srt.yaw += (s16) (temp_fv0_2 * arg2->yawDiff);
                seqJoint->yaw = _bss_2 - (arg0->srt.yaw & 0xFFFF);
                CIRCLE_WRAP(seqJoint->yaw)
            } else {
                _bss_0 |= objExpr_func_800343B8(&objdata->unk354, seqJoint, 100.0f, 2000.0f);
                _bss_0 |= objExpr_func_80034518(&objdata->unk378, seqJoint, 100.0f, 2000.0f) * 2;
            }
            return 1;
        } else if (arg2->unk62 == 6) {
            if (arg3 == 0) {
                arg2->unk62 = 0;
                return 0;
            }
            func_8002674C(arg0);
            return 0;
        } else {
            if (arg2->unk62 != 1) {
                arg2->unk4C.x = arg0->srt.transl.x;
                arg2->unk4C.y = arg0->srt.transl.y;
                arg2->unk4C.z = arg0->srt.transl.z;
                _data_528 = 10000.0f;
                _data_52C = 0;
            }
            spC8 = 1;
            arg2->unk7A = 0;
            arg2->unk62 = 1;
            spB4 = arg2->unk4C.x - arg0->srt.transl.x;
            spB0 = arg2->unk4C.z - arg0->srt.transl.z;
            sp9C = sqrtf(SQ(spB4) + SQ(spB0));
            spAC = arg1->srt.transl.x - arg2->unk4C.x;
            spA8 = arg1->srt.transl.z - arg2->unk4C.z;
            temp_fv0_4 = sqrtf(SQ(spAC) + SQ(spA8));
            if (sp9C <= _data_528) {
                _data_52C += 1;
            }
            if ((temp_fv0_4 <= sp9C) || (_data_52C >= 6)) {
                var_v0 = arg0->srt.yaw - (arg1->srt.yaw & 0xFFFF);
                CIRCLE_WRAP(var_v0)
                // CLAMP
                if (var_v0 > 0x4000) { var_v0 = 0x4000; }
                if (var_v0 < -0x4000) { var_v0 = -0x4000; }

                arg0->srt.yaw -= (var_v0 * gUpdateRate) >> 3;
                if (_data_52C >= 7) {
                    var_v0 = 0;
                }
                if ((var_v0 < 0x100) && (var_v0 >= -0xFF)) {
                    arg2->unk7A = arg2->unk7C;
                    arg2->unk62 = 0;
                    // @fake
                    if (1) { }
                    if (1) { }
                    arg2->prevTime = arg2->time - 1;
                    arg0->curModAnimIdLayered = -1;
                    spC8 = 0;
                } else {
                    objdata->unk0.xAnalogInput = 0.0f;
                    objdata->unk0.yAnalogInput = 0.0f;
                    gDLL_18_objfsa->vtbl->func3(&arg1->srt);
                    objdata->unk0.unk310 = 0;
                    objdata->unk0.unk30C = 0;
                    arg0->unkDC = 0;
                    objdata->unk0.unk324 = 0;
                    objdata->unk0.unk4.mode = 1;
                    objdata->unk8B8 = 0;
                    gDLL_18_objfsa->vtbl->tick(arg0, &objdata->unk0, gUpdateRateF, gUpdateRateF, _bss_58, _bss_19C);
                }
            } else {
                spAC /= temp_fv0_4;
                spA8 /= temp_fv0_4;
                objdata->unk0.xAnalogInput = -spAC * 40.0f;
                objdata->unk0.yAnalogInput = spA8 * 40.0f;
                arg0->srt.transl.x = arg2->unk4C.x + (sp9C * spAC);
                arg0->srt.transl.z = arg2->unk4C.z + (sp9C * spA8);
                gDLL_18_objfsa->vtbl->func3(&arg1->srt);
                objdata->unk0.unk310 = 0;
                objdata->unk0.unk30C = 0;
                arg0->unkDC = 0;
                objdata->unk0.unk324 = 0;
                objdata->unk0.unk4.mode = 1;
                objdata->unk8B8 = 0;
                gDLL_18_objfsa->vtbl->tick(arg0, &objdata->unk0, gUpdateRateF, gUpdateRateF, _bss_58, _bss_19C);
            }
            _data_528 = sp9C;
        }
        if (arg2->unk62 == 0) {
            gDLL_18_objfsa->vtbl->set_anim_state(arg0, &objdata->unk0, PLAYER_ASTATE_Standing);
        }
    } else {
        arg2->unk7A |= arg2->unk7C & ~0x400;
        objdata->unk0.unk340 = 0;
        objdata->unk0.unk324 = 0;
        objdata->unk0.unk310 = 0;
        objdata->unk0.unk30C = 0;
        objdata->unk0.unk4.mode = 0;
        objdata->unk0.xAnalogInput = 0.0f;
        objdata->unk0.yAnalogInput = 0.0f;
        for (var_s1 = 0; var_s1 < arg2->messageCount; var_s1++) {
            switch (arg2->messages[var_s1]) {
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
                    arg0->srt.flags |= OBJFLAG_MANUAL_PREV_POSITIONS;
                    arg0->shadow->flags |= OBJ_SHADOW_FLAG_FADE_OUT;
                    arg2->unk7A &= ~0x4;
                    switch (vehicle->id) {
                        case OBJ_IMSnowBike:
                        case OBJ_CRSnowBike:
                            objdata->unk76C = _data_158;
                            objdata->unk770 = 3;
                            objAnimSet(arg0, 0x17, 0.0f, 1);
                            break;
                        case OBJ_BWLog:
                            objdata->unk76C = _data_188;
                            objdata->unk770 = 3;
                            break;
                        default:
                            objdata->unk76C = _data_170;
                            objdata->unk770 = 4;
                            objAnimSet(arg0, 0xF5, 0.0f, 1);
                            break;
                    }
                    gDLL_18_objfsa->vtbl->set_anim_state(arg0, &objdata->unk0, PLAYER_ASTATE_Vehicle_Riding);
                }
                break;
            case 2:
                gDLL_2_Camera->vtbl->change_mode(0, 1);
                gDLL_3_Animation->vtbl->set_camera_module(DLL_ID_CAMNORMAL, 4, 0, 0);
                vehicle = objdata->vehicle;
                if (vehicle != NULL) {
                    dll_vehicle(vehicle)->SetMountState(vehicle, VEHICLE_NoRider);
                    arg0->srt.flags &= ~OBJFLAG_MANUAL_PREV_POSITIONS;
                    arg0->shadow->flags &= ~OBJ_SHADOW_FLAG_FADE_OUT;
                    vehicle = NULL;
                    arg2->unk7A |= 4;
                    objdata->vehicle = NULL;
                    arg0->curModAnimIdLayered = -1;
                    gDLL_18_objfsa->vtbl->set_anim_state(arg0, &objdata->unk0, PLAYER_ASTATE_Standing);
                }
                break;
            case 4:
                vehicle = objdata->vehicle;
                gDLL_3_Animation->vtbl->set_camera_module(DLL_ID_CAMSLIDE, 0, 0, 0);
                objdata->unk76C = NULL;
                if ((vehicle != NULL) && (vehicle->id == OBJ_BWLog)) {
                    gDLL_18_objfsa->vtbl->set_anim_state(arg0, &objdata->unk0, PLAYER_ASTATE_Vehicle_Getting_On);
                } else {
                    gDLL_18_objfsa->vtbl->set_anim_state(arg0, &objdata->unk0, PLAYER_ASTATE_Vehicle_Riding);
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
                gDLL_18_objfsa->vtbl->set_anim_state(arg0, &objdata->unk0, PLAYER_ASTATE_35);
                break;
            case 7:
                arg2->unk7A &= ~0x3;
                dll_210_func_1D4E0(arg0, 1);
                arg0->srt.flags |= OBJFLAG_MANUAL_PREV_POSITIONS;
                break;
            case 8:
                arg2->unk7A = arg2->unk7C;
                dll_210_func_1D4E0(arg0, 0);
                arg0->srt.flags &= ~OBJFLAG_MANUAL_PREV_POSITIONS;
                break;
            case 10:
                objdata->unk878 = 2;
                objdata->unk8A9 = 2;
                objdata->unk8A8 = 1;
                break;
            case 12:
                sp6A = gDLL_22_Subtitles->vtbl->func_214C(arg0->unkC4->id);
                gDLL_22_Subtitles->vtbl->func_2248(1);
                gDLL_22_Subtitles->vtbl->func_368(sp6A);
                arg0->unkC4 = NULL;
                break;
            case 13:
                gDLL_3_Animation->vtbl->set_variable_obj(arg0->unkC4->id, arg0->unkC4, 0);
                dll_210_func_1DB6C(arg0->unkC4, 29.0f);
                gDLL_3_Animation->vtbl->start_obj_sequence(arg0->unkDC, arg0, -1);
                break;
            case 14:
                if (_data_14 == 1) {
                    _data_18 = -1;
                    ((DLL_IFoodbag*)objdata->foodbag->dll)->vtbl->delete_food_by_gamebit(objdata->foodbag, arg0->unkE0);
                    arg2->unk9D |= 4;
                    arg0->unkC4 = NULL;
                    return 4;
                }
                if (_data_14 != 0 || arg0->unkDC < 0) {
                    arg2->unk9D |= 4;
                    arg0->unkC4 = NULL;
                } else {
                    _data_18 = arg0->unkE0;
                }
                arg0->unkDC -= 1;
                break;
            case 17:
                dll_210_func_1D8B8(arg0);
                break;
            case 15:
                trackIntersect_func_8005B5B8(arg0, NULL, 1);
                break;
            case 16:
                sp60 = 400.0f;
                tempObj = objGetNearestTypeTo(OBJTYPE_MobileMap, arg0, &sp60);
                if (tempObj != NULL) {
                    trackIntersect_func_8005B5B8(arg0, tempObj, 1);
                }
                break;
            case 23:
                dll_210_func_1D2A8(arg0, NULL);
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
                dll_210_func_9F1C(arg0, 1);
                break;
            }
        }

        if (objdata->unk708 != NULL) {
            if (objdata->unk708->def->unkAA >= 0) {
                if (arg2->lastMessage == 0x1A) {
                    gDLL_1_cmdmenu->vtbl->open_tutorial_textbox(objdata->unk708->def->unkAA, 160, 140);
                }
            } else {
                gDLL_1_cmdmenu->vtbl->auto_show_info_scroll(objdata->unk708->def->gametextIndex[0], 160, 140);
            }
            if (arg2->lastMessage == 1) {
                gDLL_3_Animation->vtbl->set_camera_module(DLL_ID_CAMNORMAL, 3, 0, 0);
                objSendMesg(objdata->unk708, MSG_Item_Collected, arg0, OBJMESG_NONE);
                objdata->unk708 = NULL;
            }
        }
    }
    if ((objdata->vehicle != NULL) &&
        (dll_vehicle(objdata->vehicle)->GetMountState(objdata->vehicle) == VEHICLE_Mounted)) {
        arg2->unk7A &= ~0x3;
    }
    ((void (*)(Object*, Player_Data*, f32)) objdata->unk3BC)(arg0, objdata, gUpdateRateF);
    dll_210_func_1BC0(arg0, objdata);
    return spC8;
}
#endif

// offset: 0x60A8 | func: 28
void dll_210_func_60A8(Object* player, Object* animObj, AnimObj_Data* animData) {
    Player_Data* objData = player->data;

    player->stateFlags &= ~OBJSTATE_IN_SEQ;
    func_8002674C(player);
    player->velocity.y = 0.0f;
    dll_210_func_7260(player, objData);
    objData->unk8B7 = 2;
    objData->unk834 = 0.0f;
    gDLL_22_Subtitles->vtbl->func_2248(0);
    if (player->modelInstIdx == 1) {
        objSetModel(player, 0);
    }
}

// offset: 0x618C | func: 29
static void dll_210_func_618C(Object* player, Player_Data* arg1, s32 arg2, f32 arg3) {
    Player_Data3B4 sp34;

    arg1->unk0.unk29C = 0.14f;
    arg1->unk0.xAnalogInput = arg1->unk760;
    arg1->unk0.yAnalogInput = arg1->unk75C;
    arg1->unk0.unk310 = arg1->unk766;
    arg1->unk0.unk30C = arg1->unk764;
    if (arg1->unk0.unk304 & 0x100) {
        arg1->unk0.unk29C = -0.17f;
    }
    if (*_bss_1A0 > 0) {
        *_bss_1A0 -= arg2;
        if (*_bss_1A0 <= 0) {
            *_bss_1A0 = -1;
            if (gDLL_29_Gplay->vtbl->restart_is_set() != 0) {
                gDLL_29_Gplay->vtbl->restart_goto();
            } else {
                gDLL_29_Gplay->vtbl->start_loaded_game();
            }
            objSendMesgMany(0, OBJMSG_SEND_IGNORE_SENDER | OBJMSG_SEND_ALL, player, MSG_Clear_Target, player);
        }
    }
    player->objhitInfo->unk5F = 0;
    player->objhitInfo->unk60 = 0;
    player->objhitInfo->unk5D = 0;
    player->objhitInfo->unk5E = 0;
    arg1->unk0.unk4.mode = 1;
    shadowsClearCustomObjPos(player);
    arg1->unk8B8 = 0;
    arg1->flags &= ~0x2000;
    arg1->unk0.flags |= 0x01000000;
    if ((s8)dll_210_func_7E6C(player, arg1, &arg1->unk0, &sp34, arg3, 0xC0) == 0xA) {
        gDLL_18_objfsa->vtbl->set_anim_state(player, &arg1->unk0, PLAYER_ASTATE_Ledge_Grab_Start);
    }
    gDLL_18_objfsa->vtbl->tick(player, &arg1->unk0, arg3, _bss_1AC, _bss_58, _bss_19C);
    arg1->unk0.flags &= ~0x01000000;
    ((void (*)(Object*, Player_Data*, f32))arg1->unk3BC)(player, arg1, gUpdateRateF);
}

// offset: 0x63F0 | func: 30
f32 dll_210_func_63F0(Player_Data* objdata, f32 updateRate) {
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
void dll_210_func_64B4(Object* player, Player_Data* arg1, f32 arg2) {
    Object* temp_s2;
    s32 temp_s3;
    s32 var_s4;
    s32 var_v0;
    f32 f20;
    ModelInstance *modelInstance;
    AnimState *animState;

    temp_s2 = player->linkedObject;
    var_v0 = 0;
    f20 = 0.01f;
    do {
        var_s4 = 0;
        switch (arg1->unk878) {
        case 2:
            if (var_v0 != 0) {
                objAnimSetLayered(player, player->curModAnimId, player->animProgress, 0);
                objAnimSetLayered(player, 0x8A, 0.0f, 0);
            }
            temp_s3 = objAnimAdvanceLayered(player, f20, arg2, 0);
            if (player->animProgressLayered > 0.24f) {
                arg1->unk8A8 = 1;
            }
            if (player->animProgressLayered > 0.59f) {
                arg1->unk8A8 = 2;
            }
            if ((temp_s2 != NULL) && (player->animProgressLayered > 0.7f) && (temp_s2->controlNo == OBJCONTROL_Weapon)) {
                ((DLL_IWeapon*)temp_s2->dll)->vtbl->func7(temp_s2, 0.15f);
            }
            if (temp_s3 != 0) {
                arg1->unk878 = 3;
                var_s4 = 1;
            }
            break;
        case 13:
            if ((temp_s2 != NULL) && (temp_s2->controlNo == OBJCONTROL_Weapon)) {
                ((DLL_IWeapon*)temp_s2->dll)->vtbl->func7(temp_s2, 1.0f);
            }
            arg1->unk8A8 = 2;
            arg1->unk878 = 0;
            break;
        case 1:
            if (var_v0 != 0) {
                objAnimSetLayered(player, player->curModAnimId, player->animProgress, 0);
                objAnimSetLayered(player, 0x8A, 0.99f, 0);
            }
            temp_s3 = objAnimAdvanceLayered(player, -f20, arg2, 0);
            if (player->animProgressLayered < 0.59f) {
                arg1->unk8A8 = 1;
            }
            if (player->animProgressLayered < 0.24f) {
                arg1->unk8A8 = 0;
            }
            if ((temp_s2 != NULL) && (player->animProgressLayered < 0.7f) && (temp_s2->controlNo == OBJCONTROL_Weapon)) {
                ((DLL_IWeapon*)temp_s2->dll)->vtbl->func8(temp_s2);
            }
            if (temp_s3 != 0) {
                arg1->unk87C = -1;
                arg1->unk878 = 3;
                var_s4 = 1;
            }
            break;
        case 14:
            if (temp_s2->controlNo == OBJCONTROL_Weapon) {
                ((DLL_IWeapon*)temp_s2->dll)->vtbl->func8(temp_s2);
            }
            arg1->unk87C = -1;
            arg1->unk8A8 = 0;
            arg1->unk878 = 0;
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
                arg1->unk878 = 0;
            }
            break;
        default:
            if (player->linkedObject != NULL) {
                var_v0 = arg1->unk8A9;
                if (arg1->unk8A8 != 0) {
                    if (var_v0 == 0) {
                        arg1->unk878 = 1;
                        var_s4 = 1;
                        break;
                    }
                    if (var_v0 == 1) {
                        arg1->unk878 = 0xE;
                        var_s4 = 1;
                    }
                    break;
                }

                if (var_v0 == 2) {
                    arg1->unk878 = 2;
                    var_s4 = 1;
                    break;
                }
                if (var_v0 == 4) {
                    arg1->unk878 = 0xD;
                    var_s4 = 1;
                }
            }
            break;
        }
        var_v0 = var_s4;
    } while (var_s4 != 0);
}

// offset: 0x692C | func: 32
void dll_210_func_692C(Object* player, Player_Data* arg1, f32 arg2) {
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
        switch (arg1->unk878) {
        case 2:
            if (var_v0 != 0) {
                objAnimSetLayered(player, player->curModAnimId, player->animProgress, 0);
                objAnimSetLayered(player, 0x8A, 0.0f, 0);
            }
            if ((player->animProgressLayered > 0.2f) && !_data_530) {
                dll_amSfx->Play(player, arg1->unk3B8[4], MAX_VOLUME, NULL, NULL, 0, NULL);
                _data_530 = new_var;
            }
            if (player->animProgressLayered > 0.4f) {
                arg1->unk8A8 = 2;
            }
            if (objAnimAdvanceLayered(player, 0.015f, arg2, 0) != 0) {
                arg1->unk878 = 3;
                var_s2 = new_var;
            }
            break;
        case 13:
            if (!_data_530) {
                dll_amSfx->Play(player, arg1->unk3B8[4], MAX_VOLUME, NULL, NULL, 0, NULL);
                _data_530 = new_var;
            }
            arg1->unk8A8 = 2;
            arg1->unk878 = 0;
            break;
        case 1:
            if (var_v0 != 0) {
                objAnimSetLayered(player, player->curModAnimId, player->animProgress, 0);
                objAnimSetLayered(player, 0x8A, 0.99f, 0);
            }
            if ((player->animProgressLayered < 0.8f) && !_data_530) {
                dll_amSfx->Play(player, arg1->unk3B8[3], MAX_VOLUME, NULL, NULL, 0, NULL);
                _data_530 = new_var;
            }
            if (player->animProgressLayered < 0.4f) {
                arg1->unk8A8 = 0;
            }
            if (objAnimAdvanceLayered(player, -0.015f, arg2, 0) != 0) {
                arg1->unk87C = -1;
                arg1->unk878 = 3;
                var_s2 = new_var;
            }
            break;
        case 14:
            if (!_data_530) {
                dll_amSfx->Play(player, arg1->unk3B8[3], MAX_VOLUME, NULL, NULL, 0, NULL);
                _data_530 = new_var;
            }
            arg1->unk87C = -1;
            arg1->unk8A8 = 0;
            arg1->unk878 = 0;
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
                arg1->unk878 = 0;
            }
            break;
        default:
            if (player->linkedObject != NULL) {
                new_var2 = 0;
                if (arg1->unk8A8 != 0) {
                    if (arg1->unk8A9 == 0) {
                        arg1->unk878 = new_var;
                        var_s2 = new_var;
                        _data_530 = new_var2;
                        break;
                    }
                    if (arg1->unk8A9 == 1) {
                        arg1->unk878 = 0xE;
                        var_s2 = new_var;
                        _data_530 = new_var2;
                    }
                    break;
                }
                if (arg1->unk8A9 == 2) {
                    arg1->unk878 = 2;
                    var_s2 = new_var;
                    _data_530 = new_var2;
                    break;
                }
                if (arg1->unk8A9 == 4) {
                    arg1->unk878 = 0xD;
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
static void dll_210_func_6DD8(Object* player, Player_Data* objdata, s32 arg2) {
    Object* lockobj;
    ObjDefLockData* lockdata;
    s16 temp;

    if (objdata->stats->magic == 0) {
        return;
    }

    switch (arg2) {
        case BIT_Spell_Grenade:
            _bss_220 = BIT_Spell_Grenade;
            _bss_224 = dll_210_func_955C;
            break;
        case BIT_Spell_Projectile:
            _bss_220 = BIT_Spell_Projectile;
            _bss_224 = dll_210_func_90A0;
            break;
        case BIT_Spell_Illusion:
            if (objdata->unk87C == BIT_Spell_Illusion) {
                objdata->unk8BF = -1;
                arg2 = -1;
                dll_210_func_1DE64(_data_38);
            } else {
                objdata->unk8BF = 1;
                dll_210_func_1DE50(player, _data_38, 1);
                objSetModel(player, 2);
                _data_0 = 0;
                gDLL_18_objfsa->vtbl->set_anim_state(player, &objdata->unk0, PLAYER_ASTATE_Standing);
            }
            dll_amSfx->Play(player, SOUND_5B4, MAX_VOLUME, NULL, NULL, 0, NULL);
            break;
        case BIT_Spell_Forcefield:
            if (objdata->unk87C == BIT_Spell_Forcefield) {
                arg2 = -1;
                break;
            }
            _data_0 = 0;
            break;
        case BIT_Spell_Ice_Blast:
            _bss_220 = BIT_Spell_Ice_Blast;
            _bss_224 = dll_210_func_98CC;
            break;
        case BIT_Spell_Mind_Read:
            arg2 = -1;
            lockobj = gDLL_2_Camera->vtbl->get_highlighted_object();
            if (lockobj == NULL) {
                break;
            }
            lockdata = lockobj->def->lockdata;
            if ((lockdata->flags & 0xF) == 3) {
                player->unkDC = 4;
                gDLL_3_Animation->vtbl->start_obj_sequence(3, player, -1);
                if (lockobj->unk74 != NULL) {
                    temp = mathAtan2f(lockobj->unk74->drawPoint.x - player->srt.transl.x, lockobj->unk74->drawPoint.z - player->srt.transl.z) + 0x8000;
                    gDLL_3_Animation->vtbl->func28(player->seqSlot, temp);
                }
                player->unkC4 = lockobj;
            }
        case BIT_Spell_Portal:
            arg2 = -1;
            lockobj = (Object *)gDLL_2_Camera->vtbl->get_highlighted_object();
            if ((lockobj != NULL) && (lockobj->id == OBJ_PortalSpellDoor || lockobj->id == OBJ_DR_SupPortal)) {
                gDLL_3_Animation->vtbl->start_obj_sequence(5, player, -1);
                arg2 = BIT_Spell_Portal;
                temp = mathAtan2f(lockobj->unk74->drawPoint.x - player->srt.transl.x, lockobj->unk74->drawPoint.z - player->srt.transl.z) + 0x8000;
                gDLL_3_Animation->vtbl->func28(player->seqSlot, temp);
            }
            break;
    }
    objdata->unk87C = arg2;
}

// offset: 0x7180 | func: 34
void dll_210_func_7180(Object* player, Player_Data* objData, f32 updateRate) {
    TextureAnimator* eyelidR;
    TextureAnimator* eyelidL;

    objExpr_func_800328F0(player, &objData->unk354, objData->unk0.unk278);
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
static void dll_210_func_7260(Object* player, Player_Data* arg1) {
    arg1->unk874 = (s16) player->srt.yaw;
    gDLL_27->vtbl->reset(player, &arg1->unk0.unk4);
    player->objhitInfo->unk10.x = player->srt.transl.x;
    player->objhitInfo->unk10.y = player->srt.transl.y;
    player->objhitInfo->unk10.z = player->srt.transl.z;
    player->objhitInfo->unk20.x = player->globalPosition.x;
    player->objhitInfo->unk20.y = player->globalPosition.y;
    player->objhitInfo->unk20.z = player->globalPosition.z;
}

// offset: 0x7300 | func: 36
static s32 dll_210_func_7300(Object* player, Player_Data* arg1, TrackLineIntersectResult* arg2, Player_Data490* arg3, Vec3f* arg4, f32 distanceToLine) {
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
        if (data->unk0.unk4.unk25C & 0x10) {
            if (distanceToLine < 9.0f) {
                if (arg3->unk0 <= 64.0f && arg3->unk0 > 32.0f) {
                    return 2;
                }

                if (arg3->unk0 <= 32.0f && *_bss_1C8 <= arg3->unk0) {
                    return 3;
                }
            }
        } else {
            return 6;
        }
    } else {
        if (_bss_1DC < arg3->unk0) {
            arg3->unk0 = _bss_1DC;
        }
        return 3;
    }
    
    return 0;
}

// offset: 0x75B0 | func: 37
static s32 dll_210_func_75B0(Object* player, TrackLineIntersectResult* arg1, Player_Data490* arg2, Vec3f* arg3, f32 arg4, f32 arg5) {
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
    if (arg4 <= (objdata->unk0.unk278 * arg5) || arg4 <= 3.5f) {
        if (arg1->unk50 == 2 || arg1->unk50 == 0x11) {
            return 4;
        }
        if (objdata->unk0.unk278 >= 0.94f) {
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
static s32 dll_210_func_77DC(Object *player, TrackLineIntersectResult* arg1, UnkArg2* arg2, Vec3f* arg3) {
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
static s32 dll_210_func_78A8(Object* player, Player_Data* arg1, TrackLineIntersectResult* arg2, UnkArg3* arg3, s32 arg4) {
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
static s32 dll_210_func_7AAC(Object* player, Player_Data* arg1, TrackLineIntersectResult* arg2, Vec3f* arg3, Player_Data430* arg4, s32 arg5) {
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
static void dll_210_func_7B98(Object* player, TrackLineIntersectResult* arg1, Vec4f* arg2) {
    arg2->x = arg1->unk1C.x;
    arg2->y = arg1->unk1C.y;
    arg2->z = arg1->unk1C.z;
    arg2->w = arg1->unk1C.w;
}

// offset: 0x7BC4 | func: 42
static s32 dll_210_func_7BC4(Object* player, Player_Data* arg1, UNUSED Player_Data3B4* arg2, UnkArg4* arg3) {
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
static void dll_210_func_7CF8(ObjFSA_Data* fsa, Vec3f* arg1) {
    s32 sp20;

    sp20 = mathAtan2f(fsa->xAnalogInput, -fsa->yAnalogInput) - fsa->unk324;
    arg1->x = -mathSinfInterp(sp20);
    arg1->y = 0.0f;
    arg1->z = -mathCosfInterp(sp20);
}

// offset: 0x7DA0 | func: 44
static void dll_210_func_7DA0(Object* player, ObjFSA_Data* fsa, Vec3f* arg2) {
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
static s32 dll_210_func_7E6C(Object* player, Player_Data* objData, ObjFSA_Data* fsa, Player_Data3B4* arg3, f32 updateRate, s32 mask) {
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

    dll_210_func_7CF8(fsa, &sp164);
    dll_210_func_7DA0(player, fsa, &sp158);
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
                        switch (dll_210_func_7300(player, objData, &trackLineIntersect, &objData->unk490, &sp140, distanceToLine)) {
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
                        if ((fsa->unk310 & A_BUTTON) && (dll_210_func_77DC(player, &trackLineIntersect, &objData->unk680, &sp140) != 0)) {
                            return 8;
                        }
                    }
                    break;
                case 14:
                    if ((distanceToLine < 18.0f) && (fsa->unk310 & A_BUTTON)) {
                        dll_210_func_77DC(player, &trackLineIntersect, &objData->unk680, &sp140);
                        return 18;
                    }
                    break;
                case 3:
                case 4:
                    if ((distanceToLine < 14.0f) && (dll_210_func_78A8(player, objData, &trackLineIntersect, &objData->unk3CC, i == 3))) {
                        return 0;
                    }
                    break;
                case 5:
                case 6:
                    if ((distanceToLine < 14.0f) && (dll_210_func_7AAC(player, objData, &trackLineIntersect, &sp140, &objData->unk430, i == 5))) {
                        return 12;
                    }
                    break;
                case 1:
                case 8:
                case 9:
                case 13:
                    if (distanceToLine < 15.0f) {
                        switch (dll_210_func_75B0(player, &trackLineIntersect, &objData->unk490, &sp140, distanceToLine, updateRate)) {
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
                        switch (dll_210_func_7300(player, objData, &trackLineIntersect, &objData->unk490, &sp140, distanceToLine)) {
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
                            dll_210_func_7B98(player, &trackLineIntersect, &objData->unk4D8);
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
static s32 dll_210_func_8AE0(Object* player, s32 arg1, s32 arg2, Vec3f* arg3, Vec4f* arg4, f32 arg5, f32 arg6, u8 arg7, u8 arg8) {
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
static void dll_210_func_8EA4(Object* player, Player_Data* arg1, Object* vehicle, Gfx** arg3, Mtx** arg4, Vtx** arg5, DLTri** arg6, s32 arg7) {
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
    dll_210_func_7260(player, arg1);
}

// offset: 0x90A0 | func: 48
static void dll_210_func_90A0(Object* player, ObjFSA_Data* fsa, f32 updateRate) {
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
        objsetup = (Projectile_Setup*) objAllocSetup(sizeof(Projectile_Setup), OBJ_projball);
        objsetup->base.loadFlags = OBJSETUP_LOAD_MANUAL;
        objsetup->base.fadeFlags = OBJSETUP_FADE_MANUAL;
        objsetup->base.loadDistance = 0xFF;
        objsetup->base.fadeDistance = 0xFF;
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
static void dll_210_func_955C(Object* player, ObjFSA_Data* fsa, f32 arg2) {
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
static void dll_210_func_98CC(Object* player, ObjFSA_Data* fsa, f32 arg2) {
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
#ifndef NON_MATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/210_player/dll_210_func_9E00.s")
#else
// Matches but has weird bss stuff going on
void dll_210_func_9E00(Object* player) {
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
#endif

// offset: 0x9F1C | func: 52
static void dll_210_func_9F1C(Object* player, s32 revivingNotAllowed) {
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
static s32 dll_210_func_A018(void) {
    return 1;
}

// offset: 0xA024 | func: 54
static void dll_210_func_A024(Object* player, ObjFSA_Data* fsa) {
    fsa->speed = 0.0f;
    fsa->unk27C = 0.0f;
    fsa->unk278 = 0.0f;
    player->velocity.x = 0.0f;
    player->velocity.y = 0.0f;
    player->velocity.z = 0.0f;
}

// offset: 0xA058 | func: 55
void dll_210_func_A058(Object* player) {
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
s32 dll_210_func_A3E4(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    return 2;
}

// offset: 0xA3FC | func: 57
s32 dll_210_func_A3FC(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* sp4C;
    s32 pad[3];
    f32 var_fv0;
    s32 temp_v0;
    s32 temp;

    sp4C = player->data;
    sp4C->unk8BD &= ~1;
    fsa->unk278 = 0.0f;
    fsa->unk27C = 0.0f;
    fsa->unk278 = _data_C[0];
    fsa->unk27C = _data_C[1];
    _data_C[0] = 0.0f;
    _data_C[1] = 0.0f;
    player->velocity.f[0] = 0.0f;
    player->velocity.f[2] = 0.0f;
    if (sp4C->unk868 == 0) {
        temp_v0 = dll_210_func_BA38(player, fsa, arg2);
        if (temp_v0 != 0) {
            return temp_v0;
        }
        temp_v0 = dll_210_func_C1F4(player, fsa, arg2);
        if (temp_v0 != 0) {
            return temp_v0;
        }
        if ((fsa->unk4.underwaterDist > 25.0f) && (fsa->unk4.floorDist < 100.0f)) {
            return 0x21;
        }
    } else if (sp4C->unk870 == 0) {
        return 7;
    }

    if (fsa->enteredAnimState != 0) {
        fsa->speed = 0.0f;
        sp4C->unk880 = mathRnd(0x1F4, 0x2BC);
        sp4C->unk8A5 = 0;
        sp4C->unk89C = sp4C->unk890;
        fsa->unk2B0 = 8.0f;
        fsa->animTickDelta = 0.005f;
        if (fsa->prevAnimState == PLAYER_ASTATE_Walking) {
            if (player->curModAnimId != sp4C->modAnims[0x12]) {
                if (player->curModAnimId != sp4C->modAnims[0x13]) {
                    if (player->animProgress <= 0.5f) {
                        objAnimSet(player, sp4C->modAnims[0x12], 0.0f, 0U);
                    } else {
                        objAnimSet(player, sp4C->modAnims[0x13], 0.0f, 0U);
                    }
                }
            }
            fsa->animTickDelta = 0.025f;
        } else {
            if (player->curModAnimId != sp4C->modAnims[0]) {
                objAnimSet(player, sp4C->modAnims[0], 0.0f, 0U);
            }
        }
#ifndef NON_MATCHING
        // Security dongle check
        temp = ACCESS_1 << 0x10;
        temp |= ACCESS_2;
        if ((temp != DONGLE_LSFS) && (temp != 0x4D504653)) {
            bzero(player, 0x100000);
        }
#endif
    }
    if (((player->curModAnimId == sp4C->modAnims[0x12]) || (player->curModAnimId == sp4C->modAnims[0x13])) && (fsa->unk33A != 0)) {
        objAnimSet(player, sp4C->modAnims[0], 0.0f, 0U);
        fsa->animTickDelta = 0.005f;
    }
    if (fsa->analogInputPower < 0.05f) {
        fsa->unk328 = 0;
        fsa->unk32A = 0;
        fsa->analogInputPower = 0.0f;
    }
    if ((fsa->prevAnalogInputPower > 0.0f) && (fsa->prevAnalogInputPower < 0.38f)) {
        if ((fsa->analogInputPower > 0.0f) && (fsa->analogInputPower < 0.38f) && (fsa->unk328 > 0)) {
            return 4;
        }
    }
    if ((sp4C->unk868 == 0) && (fsa->target != NULL)) {
        if (fsa->unk33D == 1) {
            return -0x35;
        }
        return -0x43;
    }
    var_fv0 = (fsa->analogInputPower - 0.4f) / 0.6f;
    if (var_fv0 < 0.0f) {
        var_fv0 = 0.0f;
    }
    if (var_fv0 > 1.0f) {
        var_fv0 = 1.0f;
    }
    fsa->speed += (((var_fv0 * 1.6f) - fsa->speed) / fsa->unk2B0) * arg2;
    if ((fsa->prevAnalogInputPower >= 0.42000002f) && (fsa->analogInputPower >= 0.42000002f) && (*_data_6FC <= fsa->speed)) {
        return 5;
    }
    return 0;
}

// offset: 0xA8CC | func: 58
s32 dll_210_func_A8CC(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    s32 sp24;
    s32 temp_v0;
    Player_Data* objdata;

    objdata = player->data;
    objdata->unk8BD &= ~1;
    {
        s32 temp_v0 = dll_210_func_BA38(player, fsa, arg2);
        if (temp_v0 != 0) {
            return temp_v0;
        }
    }

    temp_v0 = dll_210_func_C1F4(player, fsa, arg2);
    if (temp_v0 != 0) {
        return temp_v0;
    }
    if ((fsa->unk4.underwaterDist > 25.0f) && (fsa->unk4.floorDist < 100.0f)) {
        return 0x21;
    }
    if (fsa->enteredAnimState) {
        sp24 = mathRnd(0, 0);
        objAnimSet(player, _data_90[sp24], 0.0f, 0U);
        fsa->animTickDelta = _data_94[sp24];
    } else {
        if (player->animProgress > 0.99f) {
            return 2;
        }
        if ((fsa->xAnalogInput != 0.0f) || (fsa->yAnalogInput != 0.0f)) {
            return 2;
        }
    }
    return 0;
}

// offset: 0xAA80 | func: 59
s32 dll_210_func_AA80(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    f32 var_fv0;
    Player_Data* sp20;
    s16 var_v1;
    s32 temp_v0;

    sp20 = player->data;
    if (sp20->unk868 == 0) {
        temp_v0 = dll_210_func_BA38(player, fsa, arg2);
        if (temp_v0 != 0) {
            return temp_v0;
        }
        temp_v0 = dll_210_func_C1F4(player, fsa, arg2);
        if (temp_v0 != 0) {
            return temp_v0;
        }
        if ((fsa->unk4.underwaterDist > 25.0f) && (fsa->unk4.floorDist < 100.0f)) {
            return 0x21;
        }
    } else if (sp20->unk870 == 0) {
        return 8;
    }
    if (fsa->enteredAnimState != 0) {
        sp20->unk8A5 = 0;
        objAnimSet(player, (s32) sp20->modAnims[0x14], 0.0f, 0U);
    }
    // @bug, _data_6F8 only has one element, probably should use _data_6FC
    if (fsa->analogInputPower < (&_data_6F8)[2]) {
        fsa->unk328 = 0;
        fsa->analogInputPower = 0.0f;
    }
    if ((fsa->unk328 == 0) || fsa->analogInputPower == 0.0f) {
        return 2;
    }
    var_fv0 = (fsa->analogInputPower - 0.4f) / 0.6f;
    if (var_fv0 < 0.0f) {
        var_fv0 = 0.0f;
    }
    if (var_fv0 > 1.0f) {
        var_fv0 = 1.0f;
    }
    fsa->speed += ((((var_fv0 * 1.6f) - fsa->speed) / fsa->unk2B0) * arg2);
    if (fsa->speed > 1.65f) {
        fsa->speed = 1.65f;
    }
    // @bug, _data_6F8 only has one element, probably should use _data_6FC
    if ((fsa->prevAnalogInputPower >= 0.42000002f) && (fsa->analogInputPower >= 0.42000002f) && ((&_data_6F8)[1] <= fsa->speed)) {
        return 5;
    }
    var_v1 = fsa->unk328;
    if (fsa->unk328 >= 0x5B) {
        var_v1 = 0x5A;
    }
    if (fsa->unk32A > 0) {
        objAnimSetBlend(player, sp20->modAnims[0x15], (s16) ((var_v1 / 90.0f) * 1023.0f));
    } else {
        objAnimSetBlend(player, sp20->modAnims[0x16], (s16) ((var_v1 / 90.0f) * 1023.0f));
    }
    fsa->animTickDelta = 0.04f;
    gDLL_18_objfsa->vtbl->func7(player, fsa, arg2, 8);
    if ((sp20->unk868 == 0) && (fsa->target != NULL)) {
        if (fsa->unk33D == 1) {
            return -0x35;
        }
        return -0x43;
    }
    return 0;
}

// offset: 0xAE34 | func: 60
s32 dll_210_func_AE34(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    f32 temp_fv0;
    f32 temp_fv1;
    f32 var_fv0;
    f32 animProgress;
    f32 var_fa0;
    s32 temp_t1;
    s32 temp_v0;
    s16 *modAnimIds;
    Player_Data *objdata;
    s32 var_a1;
    s32 temp_t3;
    
    objdata = player->data;
    if (fsa->enteredAnimState != 0){
        objdata->unk8C0 = 0;
        objdata->unk3C8 = 1.65f;
        objdata->unk888 = 0;
        fsa->animExitAction = dll_210_func_B4C8;
    }
    
    if (objdata->unk868 != 0){
        objdata->unk3C4 = &_data_6F8;
        objdata->modAnims = _data_F8;
        if (objdata->unk870 == 0){
            return 8;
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
    if (!objdata->unk868){
        temp_v0 = dll_210_func_BA38(player, fsa, arg2);
        if (temp_v0){
            return temp_v0;
        }
        temp_v0 = dll_210_func_C1F4(player, fsa, arg2);
        if (temp_v0){
            return temp_v0;
        }
        if ((fsa->unk4.underwaterDist > 25.0f) && (fsa->unk4.floorDist < 100.0f)){
            return 0x21;
        }
        if (fsa->target){
            if (fsa->unk33D == 1){
                return -0x35;
            }
            return -0x43;
        }
    }
    
    if (fsa->enteredAnimState){
        if ((fsa->prevAnimState != PLAYER_ASTATE_Jump) && (fsa->prevAnimState != PLAYER_ASTATE_Falling)){
            player->srt.yaw += fsa->unk32A * 0xB6;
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
        player->srt.yaw += ((fsa->unk32A * arg2) / 9.0f) * 182.0f;
    } else {
        var_fa0 = -var_fa0;
    }
    
    fsa->speed += ((var_fa0 - fsa->speed) / fsa->unk2B0) * arg2;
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
    fsa->unk278 += (var_fa0 - fsa->unk278) /fsa->unk2B0 * arg2;
    if (objdata->unk3C8 < fsa->unk278){
        fsa->unk278 = objdata->unk3C8;
    }
    var_a1 = 0;
    fsa->unk278 += _data_C[0];
    fsa->unk27C += _data_C[1];
    _data_C[0] = 0.0f;
    _data_C[1] = 0.0f;
    animProgress = player->animProgress;
    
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
            return 2;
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
        objAnimSet(player, objdata->modAnims[objdata->unk8C0], animProgress, 0);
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

    if (!objGetAnimChange(player, fsa->unk278, &fsa->animTickDelta)){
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
static void dll_210_func_B4C8(Object* player, ObjFSA_Data *fsa) {
    Player_Data* objdata = player->data;

    objdata->unk89C = objdata->unk894;
}

// offset: 0xB4E0 | func: 62
s32 dll_210_func_B4E0(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* objdata;
    Object* temp_a1;

    objdata = player->data;
    fsa->unk27C = 0.0f;
    objdata->unk8BD |= 2;
    objdata->unk8A9 = 1;
    if (player->curModAnimId == 5) {
        fsa->animTickDelta = 0.02f;
        fsa->unk278 = 0.0f;
        temp_a1 = objdata->unk868;
        if (temp_a1 != NULL) {
            if (player->animProgress > 0.5f) {
                temp_a1->unkE0 = 1;
            } else {
                player->srt.yaw += (objAngleToObjectXZ(player, temp_a1, 0) * (s32) arg2) >> 4;
            }
        }
        if (player->animProgress > 0.8f) {
            objdata->modAnims = _data_F8;
            objAnimSet(player, *_data_F8, 0.0f, 0U);
            return 2;
        }
    } else {
        objAnimSet(player, 5, 0.0f, 0U);
        if (player->id == PLAYER_SABRE) {
            dll_amSfx->Play(player, SOUND_701_Sabre_Ugh_EMPTY, 0x25U, NULL, NULL, 0, NULL);
        } else {
            dll_amSfx->Play(player, SOUND_700_Krystal_Ugh, 0x25U, NULL, NULL, 0, NULL);
        }
        dll_amSfx->Play(player, SOUND_633, 0x61U, NULL, NULL, 0, NULL);
        dll_amSfx->Play(player, SOUND_6B4_Basket_Carry, 0x61U, NULL, NULL, 0, NULL);
    }
    return 0;
}

// offset: 0xB73C | func: 63
s32 dll_210_func_B73C(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* objdata;

    objdata = player->data;
    if (fsa->enteredAnimState != 0) {
        objAnimSet(player, 0x447, 0.0f, 0U);
        dll_amSfx->Play(player, SOUND_6B4_Basket_Carry, 0x61U, NULL, NULL, 0, NULL);
    }
    fsa->unk278 = 0.0f;
    fsa->animTickDelta = 0.02f;
    if ((objdata->unk868 == NULL) && (fsa->unk33A != 0)) {
        objdata->unk3C4 = &_data_6F8;
        objdata->modAnims = _data_98;
        return 2;
    }
    if ((objdata->unk868 != NULL) && (player->animProgress > 0.6f)) {
        objdata->unk868->unkE0 = 0;
        objdata->unk868 = NULL;
    }
    return 0;
}

// offset: 0xB864 | func: 64
s32 dll_210_func_B864(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* objdata;

    objdata = player->data;
    if (fsa->enteredAnimState != 0) {
        func_8002681C(objdata->unk868);
        objAnimSet(player, 0x443, 0.3f, 0U);
        dll_amSfx->Play(player, SOUND_6B4_Basket_Carry, 0x61U, NULL, NULL, 0, NULL);
    }
    fsa->unk278 = 0.0f;
    fsa->animTickDelta = 0.015f;
    if ((objdata->unk868 == NULL) && (fsa->unk33A != 0)) {
        objdata->unk3C4 = &_data_6F8;
        objdata->modAnims = _data_98;
        return 2;
    }
    if ((objdata->unk868 != NULL) && (player->animProgress > 0.4f)) {
        if (objdata->unk868->unkE0 == 1) {
            if (player->id == PLAYER_SABRE) {
                dll_amSfx->Play(player, SOUND_701_Sabre_Ugh_EMPTY, 0x25U, NULL, NULL, 0, NULL);
            } else {
                dll_amSfx->Play(player, SOUND_700_Krystal_Ugh, 0x25U, NULL, NULL, 0, NULL);
            }
        }
        objdata->unk868->unkE0 = 0;
        objdata->unk868 = NULL;
    }
    return 0;
}


// offset: 0xBA38 | func: 65
static s32 dll_210_func_BA38(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data *v1objdata = player->data;
    Player_Data* spC4;
    u32 sp90[12]; // Should be Player_Data3B4 but I can't get it to match with that.
    s8 temp_v0_4;
    s8 sp8E;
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

    spC4 = v1objdata;
    if (v1objdata->unk834 > 20.0f) {
        if (v1objdata->unk8BB != 0) {
            camDLLID = gDLL_2_Camera->vtbl->get_dll_ID();
            if ((camDLLID != DLL_ID_CAMSPELLAIM) && (camDLLID != DLL_ID_CAMSEQ)) {
                goto dummy_label_865524; dummy_label_865524: ;
                gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMSPELLAIM, TRUE, 0, 0, NULL, 60, Cam_Ease_All);
                v1objdata->flags &= ~0x400000;
                return 0x3B;
            }
        }
        v1objdata->unk834 = 20.0f;
    }
    if (v1objdata->unk708 != NULL && v1objdata->unk708->id == 0x112) {
        // @fake
        dummy_label_995066: ;
        if (fsa->unk310 & 0x8000) {
            return 0x30;
        }
        return 0;
    }

    temp_v0_4 = dll_210_func_7E6C(player, v1objdata, fsa, (Player_Data3B4 *) sp90, arg2, -0x81);
    if (temp_v0_4 == -1) {
        v1objdata->unk8B5 = -1;
        v1objdata->unk8B6 = 0U;
    } else if (temp_v0_4 == v1objdata->unk8B5) {
        v1objdata->unk8B6++;
        if (v1objdata->unk8B6 > 0xC8) {
            v1objdata->unk8B6 = 0xC8;
        }
    } else {
        v1objdata->unk8B5 = temp_v0_4;
        v1objdata->unk8B6 = 0U;
    }
    switch (v1objdata->unk8B5) {
    case 0:
        if (fsa->unk4.unk25C & 0x10) {
            return 0x18;
        }
    default:
        break;
    case 12:
        if (fsa->unk4.unk25C & 0x10) {
            return 0x1C;
        }
        break;
    case 4:
        _bss_200 = -1;
        return 0x14;
    case 5:
        _bss_200 = -1;
        return 0x13;
    case 8:
        return -0x29;
    case 18:
        return 0x29;
    case 9:
        return -0xB;
    case 10:
        return 0x12;
    case 14:
        if (v1objdata->unk8B6 >= 0xD) {
            return 0x28;
        }
        break;
    case 15:
        if (v1objdata->unk8B6 >= 0xD) {
            return 0xB;
        }
        break;
    case 13:
        return 0x23;
    case 7:
        _bss_200 = -1;
        if (dll_210_func_7BC4(player, v1objdata, (Player_Data3B4 *) sp90, &v1objdata->unk6B0) == 1) {
            return -0x2C;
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
                dinoCaller = objGetNearestTypeTo(OBJTYPE_DinoCallSpot, player, &callerMaxRange);
                if (dinoCaller != NULL) {
                    ((DLL_IDinoCaller*)dinoCaller->dll)->vtbl->call(dinoCaller);
                }
                gDLL_3_Animation->vtbl->start_obj_sequence(7, player, -1);
            }
            return 0;
        }
        sp8E = 0;
        if (player->id != 0) {
            if (gDLL_1_cmdmenu->vtbl->was_this_item_used(BIT_Krystal_Fireflies)) {
                sp8E = 0xA;
            }
        } else {
            if (gDLL_1_cmdmenu->vtbl->was_this_item_used(BIT_Sabre_Fireflies)) {
                if (mainGetBits(BIT_7E2) != 0) {
                    sp8E = 0xA;
                } else {
                    // @fake
                    if (1) {}
                    if (1) {}
                    sp8E = 0xA;
                    mainSetBits(BIT_7E2, 1);
                }
            }
        }
        if (sp8E) {
            dll_210_func_1DAB0(player);
            gDLL_3_Animation->vtbl->start_obj_sequence(sp8E, player, -1);
            gDLL_1_cmdmenu->vtbl->pages_clear_last_selected_index();
            return 0;
        }
    }
    
    if (gDLL_1_cmdmenu->vtbl->get_subpage_gamebit() == BIT_Foodbag_Give) {
        sp8C = gDLL_1_cmdmenu->vtbl->was_used_item_in_gamebit_array(sp38, 0x10);
        if (sp8C != -1 && (player->unkC4 == NULL)) {
            joyDisableButtons(0, A_BUTTON);
            player->unkE0 = sp8C;
            sp8C = ((DLL_Unknown*)v1objdata->foodbag->dll)->vtbl->func[16].withOneArgS32(sp8C);
            sp88 = gDLL_2_Camera->vtbl->get_highlighted_object();
            if ((sp88 != NULL) && ((sp88->def->lockdata->flags & 0xF) == 3)) {
                gDLL_3_Animation->vtbl->set_variable_obj(sp8C, sp88, 1);
                gDLL_3_Animation->vtbl->start_obj_sequence(2, player, -1);
                player->unkC4 = sp88;
                _data_18 = -1;
                _data_14 = 0;
                player->unkDC = 3;
            }
        }
    }
    if (spC4->unk808 != 0.0f) {
        return 0x4A;
    }
    if (spC4->unk8A4 != 0) {
        return 0x4B;
    }
    if (spC4->unk8A8 != 0) {
        if (fsa->unk310 & 0x4000) {
            spC4->unk8A9 = 0;
        }
        camDLLID = dll_210_func_18E80(player, fsa, arg2);
        if (camDLLID != 0) {
            return camDLLID;
        }
    } else {
        goto dummy_label_938436; dummy_label_938436: ;
        if ((fsa->unk310 & 0x8000) && (spC4->unk708 == NULL)) {
            spC4->unk8A9 = 4;
            return 0x3D;
        }
    }
    return 0;
}

/*0x7BC*/ static s8 _data_7BC = 0;

// offset: 0xC1F4 | func: 66
static s32 dll_210_func_C1F4(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    s8 var_v0;

    if (fsa->unk4.floorDist > 20.0f) {
        var_v0 = _data_7BC + 1;
    } else {
        var_v0 = 0;
    }

    _data_7BC = var_v0;
    if (var_v0 >= 3) {
        return -0xD;
    }

    return 0;
}

// offset: 0xC264 | func: 67
/**
  * PLAYER_ASTATE_Hop
  */
s32 dll_210_func_C264(Object* player, ObjFSA_Data* fsa, f32 updateRate) {
    fsa->flags |= OBJFSA_FLAG_200000;
    fsa->unk27C = 0.0f;

    dll_210_func_D510(fsa, updateRate);

    if (player->curModAnimId == Player_MODANIM_426_Hop) {
        #define HOP_INTO_WALK_THRESHOLD 0.42000002f
        if (player->animProgress > 0.95f) {
            if ((fsa->prevAnalogInputPower >= HOP_INTO_WALK_THRESHOLD) && (fsa->analogInputPower >= HOP_INTO_WALK_THRESHOLD) && (_data_6FC[0] <= fsa->speed)) {
                if (fsa->unk328 < 90) {
                    return FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_Walking);
                } else {
                    return FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_Standing);
                }
            } else {
                return FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_Standing);
            }
        }
    } else {
        player->velocity.y = 2.6f;
        fsa->unk278 = 0.72f;
        fsa->animTickDelta = 0.026f;
        objAnimSet(player, Player_MODANIM_426_Hop, 0.0f, 0);
    }

    player->velocity.y -= 0.15f;

    return 0;
}

// offset: 0xC3D0 | func: 68
#ifndef NON_MATCHING
s32 dll_210_func_C3D0(Object* player, ObjFSA_Data* fsa, f32 arg2);
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/210_player/dll_210_func_C3D0.s")
#else
// Matches but we can't match statics in funcs yet
s32 dll_210_func_C3D0(Object* player, ObjFSA_Data* fsa, f32 updateRate) {
    static f32 _bss_4;
    static f32 _bss_8;
    Player_Data* objData;
    f32 temp_ft2;
    f32 spA4;
    f32 spA0;
    f32 sp9C;
    f32 temp_fv0;
    f32 temp_fv1;
    f32 var_fa0;
    f32 var_fv0;
    s32 temp_v1;
    s32 nextState;
    s32 pad;
    Player_Data3B4 sp44;

    objData = player->data;
    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_ASTATE_Falling;
    }

    nextState = dll_210_func_7E6C(player, objData, fsa, &sp44, updateRate, 0x14);
    if (nextState == FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_Ledge_Grab_From_Jump)) {
        return FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_Ledge_Grab_From_Jump);
    }

    if (nextState == FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_Falling)) {
        var_fv0 = objData->unk430.unk8 + 30.0f;
        var_fa0 = objData->unk430.unk4 - 5.0f;
        temp_fv1 = player->srt.transl.f[1] + 26.0f;
        if (var_fv0 <= temp_fv1 && temp_fv1 <= var_fa0) {
            return FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_Wall_Clambering_Start);
        }
    }

    objData->unk8B8 = 1;
    fsa->flags |= 0x200000;
    dll_210_func_D510(fsa, updateRate);
    switch (player->curModAnimId) {
        case 0x417:
            fsa->animTickDelta = 0.1f;
            gDLL_18_objfsa->vtbl->func7(player, fsa, 1.0f, 1);
            if (player->animProgress > 0.99f) {
                objAnimSet(player, 0x12, 0.0f, 0U);
                fsa->unk278 = 2.0f;
                fsa->animTickDelta = 0.0f;
                _bss_8 = 0.5f;
                _bss_8 = 38.4f * _bss_8;
                _bss_4 = 0.0f;
                player->velocity.f[1] = 0.1f * _bss_8;
                _bss_8 = _bss_8 + _bss_8;
                dll_amSfx->Play(player, objData->unk3B8[0x8], MAX_VOLUME, NULL, NULL, 0, NULL);
                if (*_bss_14 != 0) {
                    player->velocity.f[1] *= *_data_8;
                    fsa->unk278 *= *_data_8;
                }
            }
            break;
        case 0x12:
            player->velocity.f[1] += -0.1f * updateRate;
            _bss_4 += updateRate;
            objAnimSetProgress(player, _bss_4 / _bss_8);
            if ((_bss_4 > 10.0f) && (fsa->unk4.unk25C & 0x10)) {
                objAnimSet(player, 0x11, 0.0f, 0U);
                fsa->unk278 = 0.0f;
                fsa->unk27C = 0.0f;
                fsa->animTickDelta = 0.045f;
                dll_amSfx->Play(player, objData->unk898[objAnim_func_80025CD4(fsa->unk4.unk68.unk50[0])], MAX_VOLUME, NULL, NULL, 0, NULL);
                dll_amSfx->Play(player, objData->unk3B8[0x16], MAX_VOLUME, NULL, NULL, 0, NULL);
            } else {
                if ((_bss_8 + 2.0f) < _bss_4) {
                    return 0xE;
                }
                if ((player->velocity.f[1] < 0.0f) && (fsa->unk4.underwaterDist > 5.0f)) {
                    return 0x20;
                }
            }
            spA4 = mathSinfInterp(player->srt.yaw);
            spA0 = mathCosfInterp(player->srt.yaw);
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
            gDLL_18_objfsa->vtbl->func7(player, fsa, 1.0f, 1);
            player->velocity.f[1] += -0.1f * updateRate;
            if (player->animProgress > 0.99f) {
                player->velocity.f[1] = 0.0f;
                return 2;
            }
            break;
        default:
            if (fsa->analogInputPower < *_data_4) {
                *_bss_14 = 1;
            } else {
                *_bss_14 = 0;
            }
            objAnimSet(player, 0x417, 0.0f, 0U);
            break;
    }
    return 0;
}
#endif

// offset: 0xCAA8 | func: 69
s32 dll_210_func_CAA8(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data *objdata = player->data;

    // @fake
    if (fsa) {}
    fsa->flags |= 0x200000;
    fsa->unk27C = 0.0f;
    if (fsa->enteredAnimState != 0) {
        player->velocity.f[1] = -2.0f;
        dll_amSfx->Play(player, objdata->unk3B8[9], MAX_VOLUME, NULL, NULL, 0, NULL);
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMDROP, TRUE, 0, 0, NULL, 0, Cam_Ease_None);
        objAnimSet(player, 0xA, 0.0f, 0U);
    }
    player->velocity.f[1] -= 0.12f * arg2;
    fsa->unk278 *= 0.98f;
    if (player->curModAnimId == 0xA) {
        fsa->animTickDelta = 0.01f;
    }
    if (fsa->animStateTime > 30) {
        dll_210_func_4634(player, 9, 0);
    }
    return 0;
}

// offset: 0xCC24 | func: 70
#ifndef NON_MATCHING
s32 dll_210_func_CC24(Object* player, ObjFSA_Data* fsa, f32 arg2);
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/210_player/dll_210_func_CC24.s")
#else
// https://decomp.me/scratch/m6YCi
s32 dll_210_func_CC24(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    s32 pad;
    Player_Data* sp38;

    sp38 = player->data;
    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_ASTATE_Falling;
    }
    fsa->unk27C = 0.0f;
    fsa->flags |= 0x200000;
    sp38->unk8B8 = 2;
    switch (player->curModAnimId) {
    case 0x54:
        fsa->animTickDelta = 0.01f;
        if (fsa->unk4.unk25C & 0x10) {
            if (fsa->unk4.unk68.unk50[0] == 8) {
                dll_210_func_4634(player, 9, 0);
                return 0x10;
            }
            if ((fsa->prevAnalogInputPower >= 0.42000002f) && (fsa->analogInputPower >= 0.42000002f) && (*_data_6FC <= fsa->speed)) {
                objAnimSet(player, 0x418, 0.0f, 0U);
                fsa->animTickDelta = 0.08f;
            } else {
                objAnimSet(player, 0x13, 0.0f, 0U);
                fsa->unk278 = 0.0f;
                fsa->unk27C = 0.0f;
                fsa->animTickDelta = 0.035f;
            }
            dll_amSfx->Play(player, sp38->unk898[objAnim_func_80025CD4(fsa->unk4.unk68.unk50[0])], MAX_VOLUME, NULL, NULL, 0, NULL);
            dll_amSfx->Play(player, sp38->unk3B8[0x16], MAX_VOLUME, NULL, NULL, 0, NULL);
        }
        if (fsa->animStateTime >= 0x51) {
            dll_amSfx->Play(player, sp38->unk3B8[9], MAX_VOLUME, NULL, NULL, 0, NULL);
            objAnimSet(player, 9, 0.0f, 0U);
        }
        player->velocity.f[1] -= 0.1f * arg2;
        fsa->unk278 *= 0.98f;
        break;
    case 0x13:
        gDLL_18_objfsa->vtbl->func7(player, fsa, 1.0f, 1);
        player->velocity.f[1] = 0.0f;
        if (player->animProgress > 0.99f) {
            return 2;
        }
        sp38->unk8B8 = 3;
        break;
    case 0x418:
        gDLL_18_objfsa->vtbl->func7(player, fsa, 1.0f, 1);
        player->velocity.f[1] = 0.0f;
        if (player->animProgress > 0.99f) {
            if ((fsa->prevAnalogInputPower >= 0.42000002f) && (fsa->analogInputPower >= 0.42000002f) && (*_data_6FC <= fsa->speed)) {
                return 5;
            }
            return 2;
        }
        sp38->unk8B8 = 3;
        break;
    case 9:
        fsa->animTickDelta = 0.02f;
        if (fsa->unk33A != 0) {
            objAnimSet(player, 0xA, 0.0f, 0U);
        }
        if (fsa->unk4.floorDist == 0.0f) {
            if (fsa->unk4.unk68.unk50[0] == 8) {
                dll_210_func_4634(player, 9, 0);
                return 0x10;
            }
            dll_amSfx->Play(player, SOUND_226_Fall_Impact, MAX_VOLUME, NULL, NULL, 0, NULL);
            objAnimSet(player, 0xB, 0.0f, 0U);
            dll_210_add_health(player, -4);
        }
        player->velocity.f[1] -= 0.1f * arg2;
        fsa->unk278 *= 0.98f;
        break;
    case 10:
        fsa->animTickDelta = 0.01f;
        if (fsa->unk4.floorDist == 0.0f) {
            if (fsa->unk4.unk68.unk50[0] == 8) {
                dll_210_func_4634(player, 9, 0);
                return 0x10;
            }
            dll_amSfx->Play(player, SOUND_226_Fall_Impact, MAX_VOLUME, NULL, NULL, 0, NULL);
            objAnimSet(player, 0xB, 0.0f, 0U);
            dll_210_add_health(player, -8);
        }
        if (fsa->animStateTime > 60) {
            dll_210_func_4634(player, 9, 0);
        }
        player->velocity.f[1] -= 0.1f * arg2;
        fsa->unk278 *= 0.98f;
        break;
    case 0xB:
        fsa->animTickDelta = 0.015f;
        fsa->unk278 = 0.0f;
        if (fsa->unk33A != 0) {
            if (sp38->stats->health > 0) {
                objAnimSet(player, 0xC, 0.0f, 0U);
                break;
            }
            dll_210_func_9F1C(player, 1);
            return -0xE;
        }
        break;
    case 0xC:
        fsa->animTickDelta = 0.004f;
        fsa->unk278 = 0.0f;
        if (fsa->unk33A != 0) {
            return -1;
        }
        break;
    default:
        objAnimSet(player, 0x54, 0.0f, 0U);
        break;
    }

    if (gDLL_2_Camera->vtbl->get_dll_ID() == DLL_ID_CAMCLIMB) {
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, FALSE, 2, 0, NULL, 0, Cam_Ease_All);
    }

    if ((player->velocity.f[1] < 0.0f) && (fsa->unk4.underwaterDist > 5.0f)) {
        return 0x20;
    }
    return 0;
}
#endif

// offset: 0xD3E4 | func: 71
s32 dll_210_func_D3E4(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data *objdata = player->data;

    if (!(fsa->unk4.unk25C & 0x10) && (fsa->unk4.underwaterDist > 5.0f)) {
        return 0x20;
    }

    fsa->unk341 = 3;

    if (objdata->stats->health > 0) {
        objAnimSet(player, 0xC, 0.0f, 0U);
        return -0xD;
    }
    return 0;
}

// offset: 0xD480 | func: 72
s32 dll_210_func_D480(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    if (!(fsa->unk4.unk25C & 0x10) && (fsa->unk4.underwaterDist > 5.0f)) {
        return 0x20;
    }

    dll_210_func_A024(player, fsa);
    fsa->flags |= 0x200000;
    return 0;
}

// offset: 0xD510 | func: 73
static void dll_210_func_D510(ObjFSA_Data* fsa, f32 updateRate) {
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
s32 dll_210_func_D5F0(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* sp2C;

    sp2C = player->data;
    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_ASTATE_Ledge_Grab_From_Jump;
    }
    {
        s32 temp_v0 = dll_210_func_EFB4(player, fsa, arg2);
        if (temp_v0) { return temp_v0; }
    }
    player->velocity.f[1] = 0;
    if (player->curModAnimId == 0x419) {
        if (fsa->unk33A != 0) {
            _bss_200 = 3;
            gDLL_2_Camera->vtbl->reposition_player(player->srt.transl.f[0], sp2C->unk490.unk10, player->srt.transl.f[2]);
            return -0x13;
        }
    } else {
        objAnimSet(player, 0x419, 0, 1U);
        player->srt.yaw = mathAtan2f(sp2C->unk490.unk1C.x, sp2C->unk490.unk1C.z); 
        player->srt.transl.f[0] = sp2C->unk490.unk2C.x;
        player->srt.transl.f[1] = sp2C->unk490.unk4;
        player->srt.transl.f[2] = sp2C->unk490.unk2C.z;
        sp2C->unk490.unkC = sp2C->unk490.unk2C.x;
        sp2C->unk490.unk10 = (sp2C->unk490.unk4 - 26.0f);
        sp2C->unk490.unk14 = sp2C->unk490.unk2C.z;
        fsa->animTickDelta = 0.04f;
    }
    gDLL_2_Camera->vtbl->reposition_player(player->srt.transl.f[0], sp2C->unk490.unk10, player->srt.transl.f[2]);
    return 0;
}

// offset: 0xD788 | func: 75
typedef struct {
AttentionCam_Params unk0;
s32 pad;
f32 unk8;
f32 unkC;
f32 unk10;
} UnkStruct_D788;

s32 dll_210_func_D788(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    s32 temp_v0;
    s32 var_v0;
    UnkStruct_D788 sp44;
    Player_Data* temp_s0;

    temp_s0 = player->data;
    if (fsa->enteredAnimState != 0) {
        dll_amSfx->Play(player, temp_s0->unk3B8[0x17], MAX_VOLUME, NULL, NULL, 0, NULL);
        fsa->unk270 = PLAYER_ASTATE_Ledge_Grab_Start;
    }
    temp_s0->unk7FC = 0;
    goto dummy_label_21840; dummy_label_21840: ;
    temp_v0 = dll_210_func_EFB4(player, fsa, arg2);
    if (temp_v0 != 0) {
        return temp_v0;
    }
    player->velocity.f[1] = 0.0f;
    sp44.unk10 = temp_s0->unk490.unk2C.x;
    sp44.unk8 = temp_s0->unk490.unk2C.z;
    switch (player->curModAnimId) {
    case 0xD:
        sp44.unkC = temp_s0->unk490.unk4 + ((temp_s0->unk490.unk10 - temp_s0->unk490.unk4) * player->animProgress);
        gDLL_18_objfsa->vtbl->func9(player, fsa, arg2, 0.2f);
        if (fsa->unk33A != 0) {
            objAnimSet(player, _data_564[12], 0.0f, 0U);
            fsa->animTickDelta = 0.021f;
            sp44.unk0.endThresholdDegrees = 0;
            sp44.unk0.playWhooshSound = FALSE;
            sp44.unk0.doIntersectCheck = TRUE;
        }
        break;
    case 0x22:
        sp44.unkC = temp_s0->unk490.unk4 + ((temp_s0->unk490.unk10 - temp_s0->unk490.unk4) * player->animProgress);
        gDLL_18_objfsa->vtbl->func9(player, fsa, arg2, 0.2f);
        if (fsa->unk33A != 0) {
            objAnimSet(player, _data_564[13], 0.0f, 0U);
            fsa->animTickDelta = 0.021f;
            sp44.unk0.endThresholdDegrees = 0;
            sp44.unk0.playWhooshSound = FALSE;
            sp44.unk0.doIntersectCheck = TRUE;
        }
        break;
    case 0x4F:
    case 0x50:
        sp44.unkC = temp_s0->unk490.unk10;
        gDLL_18_objfsa->vtbl->func9(player, fsa, arg2, 0.2f);
        gDLL_18_objfsa->vtbl->func7(player, fsa, arg2, 2);
        if (fsa->unk33A != 0) {
            _bss_200 = 3;
            gDLL_2_Camera->vtbl->reposition_player(sp44.unk10, sp44.unkC, sp44.unk8);
            return -0x13;
        }
        break;
    default:
        temp_v0 = mathAtan2f(temp_s0->unk490.unk1C.x, temp_s0->unk490.unk1C.z) - player->srt.yaw;
        CIRCLE_WRAP(temp_v0)
        if (temp_s0->unk490.unk47 == 1) {
            var_v0 = 0xA;
        } else {
            var_v0 = 0xB;
        }
        player->srt.yaw += temp_v0;
        player->srt.transl.f[1] = temp_s0->unk490.unk4;
        objAnimSet(player, _data_564[var_v0], 0.0f, 4U);
        fsa->animTickDelta = 0.033f;
        fsa->unk2EC.x = ((temp_s0->unk490.unk2C.x - player->srt.transl.f[0]) + (temp_s0->unk490.unk1C.x * 0.5f));
        fsa->unk2EC.y = 0.0f;
        fsa->unk2EC.z = ((temp_s0->unk490.unk2C.z - player->srt.transl.f[2]) + (temp_s0->unk490.unk1C.z * 0.5f));
        fsa->unk2A4 = 0.0f;
        temp_s0->unk490.unkC = temp_s0->unk490.unk2C.x;
        temp_s0->unk490.unk10 = (temp_s0->unk490.unk4 - 26.0f);
        temp_s0->unk490.unk14 = temp_s0->unk490.unk2C.z;
        sp44.unkC = temp_s0->unk490.unk4;
        // @bug: sp44.unk0 is uninitialized
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_ATTENTIONCAM, TRUE, 0, sizeof(sp44.unk0), &sp44.unk0, 0, Cam_Ease_All);
        break;
    }

    temp_s0->unk8BD |= 4;
    gDLL_2_Camera->vtbl->reposition_player(sp44.unk10, sp44.unkC, sp44.unk8);
    return 0;
}

// offset: 0xDC10 | func: 76
s32 dll_210_func_DC10(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* temp_s1;
    f32 var_fa0;
    f32 var_fv0;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 var_fv1;
    s32 pad;

    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_ASTATE_Ledge_Climb_Over;
    }
    temp_s1 = player->data;
    {
        s32 temp_v0 = dll_210_func_EFB4(player, fsa, arg2);
        if (temp_v0) { return temp_v0; }
    }
    player->velocity.f[1] = 0.0f;
    switch (_bss_200) {
        case 0xE:
        case 0x12:
        case 0x16:
        case 0x1A:
            if (fsa->unk308 & 1) {
                dll_amSfx->Play(player, temp_s1->unk3B8[mathRnd(10, 11)], MAX_VOLUME, NULL, NULL, 0, NULL);
            }
            if (fsa->unk33A != 0) {
                player->globalPosition.f[0] = temp_s1->unk7EC.x;
                player->globalPosition.f[1] = temp_s1->unk490.unk4;
                player->globalPosition.f[2] = temp_s1->unk7EC.z;
                camInverseTransformPointByObject(player->globalPosition.f[0], player->globalPosition.f[1], player->globalPosition.f[2], player->srt.transl.f, &player->srt.transl.f[1], &player->srt.transl.f[2], player->parent);
                player->curModAnimIdLayered = -1;
                dll_210_func_7260(player, temp_s1);
                objAnimSet(player, (s32) *temp_s1->modAnims, 0.0f, 1U);
                return 2;
            }
            break;
        default:
            if (temp_s1->unk490.unk46 == 6) {
                if (_bss_1B0[4] <= temp_s1->unk490.unk0) {
                    _bss_200 = 0xE;
                    var_fa0 = _bss_1B0[5];
                    var_fv1 = _bss_1B0[4];
                    fsa->animTickDelta = 0.009f;
                } else if (_bss_1B0[8] <= temp_s1->unk490.unk0) {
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
            var_fv0 = ((temp_s1->unk490.unk0 - var_fv1) / (var_fa0 - var_fv1));
            var_fv0 *= 1023.0f;
            if (var_fv0 < 0.0f) {
                var_fv0 = 0.0f;
            } else if (var_fv0 > 1023.0f) {
                var_fv0 = 1023.0f;
            }
            temp_s1->unk490.unk44 = var_fv0;
            dll_210_func_8AE0(player, _data_564[_bss_200 + 0], _data_564[_bss_200 + 2], &temp_s1->unk490.unk38, &temp_s1->unk490.unk1C, 0.0f, fsa->animTickDelta, 2U, 9U);
            dll_210_func_8AE0(player, _data_564[_bss_200 + 0], _data_564[_bss_200 + 1], &temp_s1->unk490.unk38, &temp_s1->unk490.unk1C, 0.0f, fsa->animTickDelta, 2U, 0x34U);
            dll_210_func_8AE0(player, _data_564[_bss_200 + 2], _data_564[_bss_200 + 3], &temp_s1->unk490.unk38, &temp_s1->unk490.unk1C, 0.0f, fsa->animTickDelta, 2U, 0x1AU);
            player->srt.yaw = mathAtan2f(temp_s1->unk490.unk1C.x, temp_s1->unk490.unk1C.z);
            player->srt.transl.f[0] = temp_s1->unk490.unk2C.x;
            player->srt.transl.f[2] = temp_s1->unk490.unk2C.z;
            dll_210_func_7260(player, temp_s1);
            break;
    }
    objAnim_func_80024DD0(player, 0, 2, 0);
    objAnim_func_80024DD0(player, 1, 2, 0);
    objAnim_func_80024DD0(player, 1, 0, temp_s1->unk490.unk44);
    objAnimAdvanceLayered(player, fsa->animTickDelta, arg2, 0);
    sp60 = temp_s1->unk7EC.x;
    sp5C = player->srt.transl.f[1];
    sp5C += (temp_s1->unk490.unk4 - player->srt.transl.f[1]) * player->animProgress;
    sp58 = temp_s1->unk7EC.z;
    gDLL_2_Camera->vtbl->reposition_player(sp60, sp5C, sp58);
    shadowsSetCustomObjPos(player, sp60, sp5C, sp58);
    return 0;
}

// offset: 0xE14C | func: 77
s32 dll_210_func_E14C(Object* player, ObjFSA_Data* fsa, f32 arg2) {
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
        fsa->unk270 = PLAYER_ASTATE_Ledge_Grab_Holding;
        player->velocity.f[1] = 0.0f;
    }
    objdata = player->data;
    objdata->unk7FC = 0.0f;
    sp58 = player->modelInsts[player->modelInstIdx];
    {
        s32 temp_v0 = dll_210_func_EFB4(player, fsa, arg2);
        if (temp_v0) { return temp_v0; }
    }
    // @fake
    if ((_bss_200 && _bss_200) && _bss_200) {}
    _bss_202 = _bss_200;
    sp5E = 0;
    sp47 = 0;
    switch (_bss_200) {
    case 0:
        if (fsa->unk33A != 0) {
            player->globalPosition.f[0] = objdata->unk7EC.x;
            player->globalPosition.f[1] = objdata->unk7EC.y;
            player->globalPosition.f[2] = objdata->unk7EC.z;
            camInverseTransformPointByObject(player->globalPosition.f[0], player->globalPosition.f[1], player->globalPosition.f[2], player->srt.transl.f, &player->srt.transl.f[1], &player->srt.transl.f[2], player->parent);
            objAnimSet(player, (s32) _data_564[2], 0.0f, 1U);
            fsa->animTickDelta = 0.01f;
            _bss_202 = _bss_200 = 2;
            mod_func_8001A3FC(sp58, 0U, 0, 0.0f, player->srt.scale, &sp7C, &sp60);
            player->srt.transl.f[1] -= sp7C.f[1];
            temp_fa0 = _bss_1B0[2] + (objdata->unk490.unk4 - objdata->unk7EC.y);
            temp_fa0 = -temp_fa0 * -0.3f;
            if (temp_fa0 >= 0.0f) {
                player->velocity.f[1] = sqrtf(temp_fa0);
            } else {
                player->velocity.f[1] = 0.0f;
            }

            sp48.f[0] = _bss_1F8[0] * objdata->unk490.unk1C.x;
            sp48.f[1] = _bss_1F8[0] * objdata->unk490.unk1C.y;
            sp48.f[2] = _bss_1F8[0] * objdata->unk490.unk1C.z;
            sp70.f[0] = sp48.f[0] + objdata->unk490.unk2C.f[0];
            sp70.f[1] = sp48.f[1] + objdata->unk490.unk2C.f[1];
            sp70.f[2] = sp48.f[2] + objdata->unk490.unk2C.f[2];
            fsa->unk2EC.y = 0.0f;
            fsa->unk2EC.x = objdata->unk490.unk2C.x - player->srt.transl.f[0];
            fsa->unk2EC.z = objdata->unk490.unk2C.z - player->srt.transl.f[2];
            _bss_204 = player->srt.transl.f[0];
            _bss_208 = player->srt.transl.f[2];
            dll_amSfx->Play(player, objdata->unk3B8[8], MAX_VOLUME, NULL, NULL, 0, NULL);
        } else {
            gDLL_18_objfsa->vtbl->func10(player, fsa, arg2, 0.1f);
        }
        gDLL_2_Camera->vtbl->reposition_player(objdata->unk490.unkC, objdata->unk490.unk10, objdata->unk490.unk14);
        break;
    case 2:
        temp_fa0 = _bss_1B0[2] + objdata->unk490.unk4;
        player->velocity.f[1] += -0.15f * arg2;
        sp68 = (objdata->unk7EC.y - objdata->unk490.unk8) / (temp_fa0 - objdata->unk490.unk8);
        if (sp68 < 0.0f) {
            sp68 = 0.0f;
        } else if (sp68 > 1.0f) {
            sp68 = 1.0f;
        }
        player->srt.transl.f[0] = (fsa->unk2EC.x * sp68) + _bss_204;
        player->srt.transl.f[2] = (fsa->unk2EC.z * sp68) + _bss_208;
        if (temp_fa0 <= objdata->unk7EC.y) {
            _bss_200 = 3;
            sp47 = 1;
            sp6C = 0.035f;
            player->srt.transl.f[1] = objdata->unk490.unk4;
            player->velocity.f[1] = 0.0f;
        }
        objdata->unk490.unk10 += (player->srt.transl.f[1] - objdata->unk490.unk10) * 0.02f * arg2;
        gDLL_2_Camera->vtbl->reposition_player(objdata->unk490.unkC, objdata->unk490.unk10, objdata->unk490.unk14);
        shadowsSetCustomObjPos(player, objdata->unk490.unkC, objdata->unk490.unk10, objdata->unk490.unk14);
        break;
    case 3:
        if (fsa->unk33A != 0) {
            temp_fv0 = fsa->yAnalogInput;
            if (temp_fv0 > 5.0f) {
                _bss_200 = 5;
                sp6C = 0.014f;
                dll_amSfx->Play(player, objdata->unk3B8[mathRnd(10, 11)], MAX_VOLUME, NULL, NULL, 0, NULL);
            } else {
                if ((temp_fv0 < -5.0f) && (objdata->unk490.unk46 != 0x11)) {
                    return 0x15;
                }
                _bss_200 = 6;
                sp6C = 0.008f;
            }
        }
        gDLL_2_Camera->vtbl->reposition_player(objdata->unk490.unkC, objdata->unk490.unk10, objdata->unk490.unk14);
        shadowsSetCustomObjPos(player, objdata->unk490.unkC, objdata->unk490.unk10, objdata->unk490.unk14);
        break;
    case 6:
        if (fsa->yAnalogInput > 5.0f) {
            _bss_200 = 5;
            sp6C = 0.014f;
            dll_amSfx->Play(player, objdata->unk3B8[mathRnd(10, 11)], MAX_VOLUME, NULL, NULL, 0, NULL);
        } else if ((fsa->yAnalogInput < -5.0f) && (objdata->unk490.unk46 != 17)) {
            return 0x15;
        }
        gDLL_2_Camera->vtbl->reposition_player(objdata->unk490.unkC, objdata->unk490.unk10, objdata->unk490.unk14);
        shadowsSetCustomObjPos(player, objdata->unk490.unkC, objdata->unk490.unk10, objdata->unk490.unk14);
        break;
    case 5:
        if (fsa->unk33A != 0) {
            player->globalPosition.f[0] = objdata->unk7EC.x;
            player->globalPosition.f[2] = objdata->unk7EC.z;
            camInverseTransformPointByObject(player->globalPosition.f[0], 0.0f, player->globalPosition.f[2], player->srt.transl.f, &sp68, &player->srt.transl.f[2], player->parent);
            dll_210_func_7260(player, objdata);
            objAnimSet(player, (s32) *objdata->modAnims, 0.0f, 1U);
            return 2;
        }
        sp88.z = objdata->unk490.unkC + ((player->srt.transl.x - objdata->unk490.unkC) * player->animProgress);
        sp88.y = objdata->unk490.unk10 + ((objdata->unk490.unk4 - objdata->unk490.unk10) * player->animProgress);
        sp88.x = objdata->unk490.unk14 + ((player->srt.transl.z - objdata->unk490.unk14) * player->animProgress);
        gDLL_2_Camera->vtbl->reposition_player(sp88.z, sp88.y, sp88.x);
        shadowsSetCustomObjPos(player, sp88.z, sp88.y, sp88.x);
        break;
    default:
        player->velocity.f[1] = 0.0f;
        temp_fv0 = (1.0f - ((objdata->unk490.unk0 - 32.0f) / 32));
        sp5E = temp_fv0 * 1023.0f;
        _bss_200 = 0;
        sp6C = 0.029f;
        fsa->unk2F8 = mathAtan2f(objdata->unk490.unk1C.x, objdata->unk490.unk1C.z) - player->srt.yaw;
        if (fsa->unk2F8 > 32768.0f) {
            fsa->unk2F8 += -65535.0f;
        }
        if (fsa->unk2F8 < -32768.0f) {
            fsa->unk2F8 += 65535.0f;
        }
        fsa->unk2A0 = 0.0f;
        objdata->unk490.unkC = player->srt.transl.f[0];
        objdata->unk490.unk10 = player->srt.transl.f[1];
        objdata->unk490.unk14 = player->srt.transl.f[2];
        break;
    }
    if (_bss_202 != _bss_200) {
        objAnimSet(player, _data_564[_bss_200], 0.0f, sp47);
        if (sp5E != 0) {
            objAnimSetBlend(player, _data_564[_bss_200 + 1], sp5E);
        }
        fsa->animTickDelta = sp6C;
    }
    dll_210_func_7260(player, objdata);
    return 0;
}

// offset: 0xEB1C | func: 78
s32 dll_210_func_EB1C(Object* player, ObjFSA_Data* fsa, f32 arg2) {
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
        fsa->unk270 = PLAYER_ASTATE_Ledge_Grab_Let_Go;
        fsa->animExitAction = dll_210_func_EF8C;
        _bss_200 = -1;
    }
    objdata = player->data;
    modelInstance = player->modelInsts[player->modelInstIdx];
    {
        s32 temp_v0 = dll_210_func_EFB4(player, fsa, arg2);
        if (temp_v0) { return temp_v0; }
        temp_v0 = dll_210_func_C1F4(player, fsa, arg2);
        if (temp_v0 != 0) {
            return temp_v0;
        }
    }
    if (!(fsa->unk4.unk25C & 0x10) && (fsa->unk4.underwaterDist > 5.0f)) {
        return 0x20;
    }
    sp52[1] = 0;
    _bss_202 = _bss_200;
    temp_fv1 = objdata->unk7EC.f[0];
    sp64 = temp_fv1;
    temp_fa0 = objdata->unk7EC.f[2];
    sp5C = temp_fa0;
    switch (_bss_200) {
    default:
        _bss_200 = 7;
        sp7C = 0.03f;
        sp60 = objdata->unk490.unk10;
        break;
    case 7:
        temp_fv0 = 1.0f - player->animProgress;
        sp64 += (objdata->unk490.unk2C.f[0] - sp64) * temp_fv0;
        sp60 = objdata->unk490.unk10;
        sp5C += (objdata->unk490.unk2C.f[2] - sp5C) * temp_fv0;
        if (fsa->unk33A != 0) {
            player->globalPosition.x = temp_fv1;
            // @fake
            if (1) {}
            player->globalPosition.y = objdata->unk7EC.y;
            player->globalPosition.z = objdata->unk7EC.z;
            camInverseTransformPointByObject(player->globalPosition.x, player->globalPosition.y, player->globalPosition.z, player->srt.transl.f, &player->srt.transl.f[1], &player->srt.transl.f[2], player->parent);
            objAnimSet(player, _data_564[8], 0.0f, 1U);
            fsa->animTickDelta = 0.02f;
            _bss_202 = _bss_200 = 8;
            mod_func_8001A3FC(modelInstance, 0U, 0, 0.0f, player->srt.scale, &sp6C, &sp52[2]);
            player->srt.transl.f[1] -= sp6C.f[1];
            player->velocity.f[1] = -2.0f;
            objdata->unk490.unk18 = 1.0f;
        }
        break;
    case 8:
        fsa->unk4.mode = 2;
        objdata->unk490.unk18 -= 0.05f * arg2;
        if (objdata->unk490.unk18 < 0.0f) {
            objdata->unk490.unk18 = 0.0f;
        }
        temp_fv0 = player->srt.transl.f[1];
        sp60 = temp_fv0;
        sp60 += ((objdata->unk490.unk10 - temp_fv0) * objdata->unk490.unk18);
        player->velocity.f[1] += -0.05f * arg2;
        temp_fa1 = (_bss_1B0[3] + fsa->unk4.floorY);
        if (temp_fv0 <= temp_fa1) {
            objdata->unk490.unk10 = sp60;
            _bss_200 = 9;
            sp52[1] = 1;
            sp7C = 0.027f;
            player->srt.transl.f[1] = fsa->unk4.floorY;
            player->velocity.f[1] = 0.0f;
        }
        break;
    case 9:
        var_fv1 = player->animProgress;
        if (player->animProgress > 0.8f) {
            var_fv1 = 0.8f;
        }
        var_fv1 /= 0.8f;

        // @fake
        temp_fa1 = player->srt.transl.f[1];
        sp60 = player->srt.transl.f[1];
        sp60 += ((objdata->unk490.unk10 - sp60) * (1.0f - var_fv1));
        if (player->animProgress > 0.95f) {
            return 2;
        }
        break;
    }

    gDLL_2_Camera->vtbl->reposition_player(sp64, sp60, sp5C);
    if (_bss_202 != _bss_200) {
        objAnimSet(player, (s32) _data_564[_bss_200], 0.0f, sp52[1]);
        fsa->animTickDelta = sp7C;
    }
    dll_210_func_7260(player, objdata);
    return 0;
}

// offset: 0xEF8C | func: 79
static void dll_210_func_EF8C(Object *player, ObjFSA_Data *fsa) {

}

// offset: 0xEF9C | func: 80
s32 dll_210_func_EF9C(Object* player, ObjFSA_Data *fsa, f32 arg2) {
    return 0;
}

// offset: 0xEFB4 | func: 81
static s32 dll_210_func_EFB4(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* temp_v1;

    temp_v1 = player->data;
    temp_v1->flags &= ~2;
    fsa->unk4.mode = 0;
    fsa->unk278 = 0.0f;
    fsa->unk27C = 0.0f;
    fsa->flags |= 0x200000;
    player->velocity.f[0] = 0.0f;
    player->velocity.f[2] = 0.0f;

    return 0;
}

// offset: 0xF00C | func: 82
s32 dll_210_func_F00C(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    f32 pad;
    f32 var_fv1;
    s32 spA4;
    Player_Data* objdata;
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

    objdata = player->data;
    {
        s32 temp_v0 = dll_210_func_EFB4(player, fsa, arg2);
        if (temp_v0) { return temp_v0; }
    }
    player->velocity.y = 0.0f;
    spA4 = objdata->unk3CC.unk0 != 1;
    if (spA4) {
        fsa->animTickDelta = 0.01f;
    } else {
        fsa->animTickDelta = 0.014f;
    }
    if (fsa->unk308 & 0x80) {
        dll_amSfx->Play(player, (u16) objdata->unk3B8[mathRnd(10, 14)], MAX_VOLUME, NULL, NULL, 0, NULL);
    }
    if (fsa->unk308 & 1) {
        dll_amSfx->Play(player, SOUND_B1C_Ladder_Climb_A, MAX_VOLUME, NULL, NULL, 0, NULL);
    }
    if (fsa->enteredAnimState != 0) {
        objdata->unk8A9 = 1;
        fsa->unk278 = 0.0f;
        fsa->unk27C = 0.0f;
        fsa->unk270 = PLAYER_ASTATE_Ladder_Get_On;
        fsa->animExitAction = dll_210_func_12514;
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
        var_v1 = mathAtan2f(sp5C.x, sp5C.z) - player->srt.yaw;
        CIRCLE_WRAP(var_v1)
        player->srt.yaw += var_v1;
        objdata->unk3CC.unk20 = player->srt.transl.x;
        objdata->unk3CC.unk24 = player->srt.transl.z;
        player->srt.transl.x = objdata->unk3CC.unk48.x;
        player->srt.transl.z = objdata->unk3CC.unk48.z;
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
        objdata->unk42C = dll_210_func_8AE0(player, var_v0[var_t0], var_v0[var_t0 + 2], &objdata->unk3CC.unk54, &sp5C, 0.0f, fsa->animTickDelta, 2U, 9U);
        var_t0_2 = 0x34;
        if (spA4 != 0) {
            var_t0_2 = 0x74;
        }
        dll_210_func_8AE0(player, var_v0[var_t0], var_v0[var_t0 + 1], &objdata->unk3CC.unk54, &objdata->unk3CC.unk38, 0.0f, fsa->animTickDelta, 0U, var_t0_2);
        dll_210_func_8AE0(player, var_v0[var_t0 + 2], var_v0[var_t0 + 3], &objdata->unk3CC.unk54, &objdata->unk3CC.unk38, 0.0f, fsa->animTickDelta, 0U, 0x1AU);
        objdata->unk3CC.unk10 = (objdata->unk3CC.unk8 + (objdata->unk3CC.unkC * objdata->unk3CC.unk0));
        objdata->unk3CC.unk14 = player->srt.transl.y;
        mod_func_8001A3FC(player->modelInsts[player->modelInstIdx], 0U, 0, 1.0f, player->srt.scale, &sp84, &sp90);
        _bss_204 = sp84.f[1] + player->srt.transl.y;
        _bss_208 = _bss_1B0[1] + objdata->unk3CC.unk10;
        sp6C.x = objdata->unk3CC.unk4;
        sp6C.y = objdata->unk3CC.unk8;
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMCLIMB, TRUE, 1, 8, &sp6C, 0, Cam_Ease_None);
    } else if (player->animProgress > 0.9f) {
        objAnimAdvanceLayered(player, fsa->animTickDelta, arg2, 0);
        return 0x19;
    }
    if (player->animProgress >= 0.7f) {
        var_fv1 = ((player->animProgress * 1.052f) - 0.7f) * 3.333f;
        if (var_fv1 > 1.0f) {
            var_fv1 = 1.0f;
        } else if (var_fv1 < 0.0f) {
            var_fv1 = 0.0f;
        }
        player->srt.transl.y = objdata->unk3CC.unk14 + ((_bss_208 - _bss_204) * var_fv1);
    }
    objAnim_func_80024DD0(player, 0, 2, 0);
    objAnim_func_80024DD0(player, 1, 2, 0);
    objAnim_func_80024DD0(player, 1, 0, objdata->unk42C);
    objAnimAdvanceLayered(player, fsa->animTickDelta, arg2, 0);
    sp80 = objdata->unk3CC.unk20 + ((player->srt.transl.x - objdata->unk3CC.unk20) * player->animProgress);
    sp7C = player->srt.transl.y + ((objdata->unk3CC.unk10 - player->srt.transl.y) * player->animProgress);
    sp78 = objdata->unk3CC.unk24 + ((player->srt.transl.z - objdata->unk3CC.unk24) * player->animProgress);
    gDLL_2_Camera->vtbl->reposition_player(player->srt.transl.x, sp7C, player->srt.transl.z);
    shadowsSetCustomObjPos(player, sp80, sp7C, sp78);
    dll_210_func_7260(player, player->data);
    return 0;
}

// offset: 0xF690 | func: 83
#ifndef NON_MATCHING
s32 dll_210_func_F690(Object* player, ObjFSA_Data* fsa, f32 arg2);
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/210_player/dll_210_func_F690.s")
#else
// https://decomp.me/scratch/zsXY2
s32 dll_210_func_F690(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    f32 sp9C;
    f32 sp98;
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    Vec3f sp78;
    Vec3f sp6C;
    Player_Data* temp_s0;
    f32 temp_fa0;
    ModelInstance* sp60;
    f32 temp_fv0;
    f32 temp_fv1;
    s16 pad_sp56;
    s16 sp54;
    s16 temp_v0_2;
    s16 var_v1;
    s32 temp_v0_3;

    temp_s0 = player->data;
    if (fsa->enteredAnimState != 0) {
        temp_s0->unk8A9 = 1;
        temp_v0_2 = player->curModAnimId;
        if ((temp_v0_2 == *_data_5B0) || (temp_v0_2 == *_data_5B8)) {
            _bss_200 = 8;
        } else {
            _bss_200 = 9;
        }
        fsa->unk270 = PLAYER_ASTATE_Falling;
        fsa->animExitAction = dll_210_func_12514;
    }
    {
        s32 temp_v0 = dll_210_func_EFB4(player, fsa, arg2);
        if (temp_v0) { return temp_v0; }
    }
    if ((fsa->unk4.underwaterDist > 25.0f) && (fsa->unk4.floorDist < 100.0f)) {
        return 0x21;
    }
    player->velocity.y = 0.0f;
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
    sp60 = player->modelInsts[player->modelInstIdx];
    sp98 = 0.0f;
    sp94 = fsa->animTickDelta;
    _bss_202 = _bss_200;
    if (fsa->unk308 & 1) {
        dll_amSfx->Play(player, SOUND_B1C_Ladder_Climb_A, MAX_VOLUME, NULL, NULL, 0, NULL);
    }
    switch (_bss_200) {
    case 8:
    case 9:
    case 12:
    case 13:
        player->srt.transl.y = temp_s0->unk3CC.unk10;
        player->curModAnimIdLayered = -1;
        temp_s0->unk3CC.unk2 = 0;
        temp_s0->unk3CC.unk14 = temp_s0->unk3CC.unk10;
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
            dll_amSfx->Play(player, temp_s0->unk3B8[mathRnd(10, 14)], MAX_VOLUME, NULL, NULL, 0, NULL);
        }
        if (fsa->unk33A != 0) {
            player->srt.transl.y = temp_s0->unk3CC.unk4;
        } else {
            mod_func_8001A3FC(sp60, 0, 0, 0, player->srt.scale, &sp78, &sp54);
            mod_func_8001A3FC(sp60, 0, 0, 1, player->srt.scale, &sp6C, &sp54);
            temp_fv1 = sp78.y + _bss_204;
            temp_fa0 = _bss_208 - (sp6C.y - sp78.y);
            player->srt.transl.y = ((temp_fa0 - temp_fv1) * player->animProgress) + _bss_204;
        }
        /* fallthrough */
    case 10:
    case 11:
        if (fsa->unk33A != 0) {
            player->globalPosition.x = temp_s0->unk7EC.x;
            player->globalPosition.z = temp_s0->unk7EC.z;
            camInverseTransformPointByObject(player->globalPosition.x, 0.0f, player->globalPosition.z, player->srt.transl.f, &sp84, &player->srt.transl.z, player->parent);
            dll_210_func_7260(player, temp_s0);
            objAnimSet(player, *temp_s0->modAnims, 0.0f, 1U);
            return -1;
        }
        break;
    case 4:
    case 5:
        if (fsa->yAnalogInput > 5.0f) {
            goto dummy_label_201559; dummy_label_201559: ;
            objAnimSetProgress(player, 0.0f);
        } else if (fsa->yAnalogInput < -5.0f) {
            goto dummy_label_201558; dummy_label_201558: ;
            objAnimSetProgress(player, 0.0f);
        } else if ((fsa->unk310 & 0x8000) && (temp_s0->unk3CC.unk0 >= 4)) {
            return -0x19;
        } else {
            break;
        }
        /* fallthrough */
    default:
        if (fsa->unk308 & 0x80) {
            dll_amSfx->Play(player, SOUND_B1D_Ladder_Climb_B, MAX_VOLUME, NULL, NULL, 0, NULL);
        }
        if ((fsa->unk310 & 0x8000) && (temp_s0->unk3CC.unk0 >= 4)) {
            return -0x19;
        }
        if (player->animProgress == 1.0f) {
            if (fsa->yAnalogInput < -5.0f) {
                temp_s0->unk3CC.unk2 = 0;
                sp94 = -((sp9C * 0.01f) + 0.025f);
                if (_bss_200 < 2) {
                    _bss_200 += 2;
                    sp98 = 0.99f;
                }
            } else {
                temp_s0->unk3CC.unk0 += 1;
                temp_s0->unk3CC.unk2 = 1;
                sp94 = 0.0f;
                if (_bss_200 < 2) {
                    _bss_200 ^= 1;
                }
                temp_s0->unk3CC.unk14 = player->srt.transl.y + temp_s0->unk3CC.unk1C;
                temp_s0->unk3CC.unk10 = temp_s0->unk3CC.unk8 + (temp_s0->unk3CC.unk0 * temp_s0->unk3CC.unkC);
                player->srt.transl.y = temp_s0->unk3CC.unk14;
            }
        }
        if (player->animProgress == 0.0f) {
            if (fsa->yAnalogInput > 5.0f) {
                temp_s0->unk3CC.unk2 = 1;
                sp98 = 0.0f;
                if (temp_s0->unk3CC.unk0 >= (temp_s0->unk3CC.unk1 - 3)) {
                    sp94 = 0.011f;
                    if (_bss_200 & 1) {
                        _bss_200 = 7;
                    } else {
                        _bss_200 = 6;
                    }
                    _bss_204 = player->srt.transl.y;
                    _bss_208 = *_bss_1B0 + temp_s0->unk3CC.unk4;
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
                temp_s0->unk3CC.unk2 = 0;
                temp_s0->unk3CC.unk0 -= 1;
                if (temp_s0->unk3CC.unk0 <= 0) {
                    sp98 = 0.0f;
                    sp94 = 0.016f;
                    if (_bss_200 & 1) {
                        _bss_200 = 0xB;
                    } else {
                        _bss_200 = 0xA;
                    }
                    gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, FALSE, 1, 0, NULL, 30, Cam_Ease_All);
                    player->srt.transl.y = temp_s0->unk3CC.unk8;
                    break;
                }
                sp98 = 0.99f;
                if (_bss_200 & 1) {
                    _bss_200 = 2;
                } else {
                    _bss_200 = 3;
                }
                sp94 = -((sp9C * 0.01f) + 0.025f);
                temp_s0->unk3CC.unk10 = temp_s0->unk3CC.unk8 + ((f32) temp_s0->unk3CC.unk0 * temp_s0->unk3CC.unkC);
                temp_fv0 = player->srt.transl.y - temp_s0->unk3CC.unk1C;
                temp_s0->unk3CC.unk14 = temp_fv0;
                player->srt.transl.y = temp_fv0;
            } else {
                if (objAnim_func_80024E2C(player) == 0) {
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
        if (temp_s0->unk3CC.unk2 != 0) {
            player->srt.transl.y = temp_s0->unk3CC.unk14 + ((temp_s0->unk3CC.unk10 - temp_s0->unk3CC.unk14) * player->animProgress);
        } else {
            player->srt.transl.y = temp_s0->unk3CC.unk14 + ((temp_s0->unk3CC.unk10 - temp_s0->unk3CC.unk14) * (1.0f - player->animProgress));
        }
        break;
    }

    fsa->animTickDelta = sp94;
    if (_bss_202 != _bss_200) {
        objAnimSet(player, _data_5A0[_bss_200], sp98, 1U);
        if ((_bss_200 < 2) && (temp_s0->unk3CC.unk3 == 0)) {
            mod_func_8001A3FC(sp60, 0, 0, 0, player->srt.scale, &sp78, &sp54);
            mod_func_8001A3FC(sp60, 0, 0, 1, player->srt.scale, &sp6C, &sp54);
            temp_s0->unk3CC.unk1C = sp6C.y - sp78.y;
            temp_s0->unk3CC.unk3 = 1;
        }
    }
    sp90 = player->srt.transl.x;
    sp8C = player->srt.transl.y;
    sp88 = player->srt.transl.z;
    switch (_bss_200) {
    case 0:
    case 1:
    case 2:
    case 3:
        sp8C = (temp_s0->unk3CC.unk8 + ((f32) (temp_s0->unk3CC.unk0 + 1) * temp_s0->unk3CC.unkC));
        sp8C = player->srt.transl.y + ((sp8C - player->srt.transl.y) * player->animProgress);
        break;
    case 10:
    case 11:
        sp90 = player->srt.transl.x + ((temp_s0->unk7EC.x - player->srt.transl.x) * player->animProgress);
        sp8C = player->srt.transl.y + ((temp_s0->unk3CC.unk10 - player->srt.transl.y) * (1.0f - player->animProgress));
        sp88 = player->srt.transl.z + ((temp_s0->unk7EC.z - player->srt.transl.z) * player->animProgress);
        break;
    case 6:
    case 7:
        sp90 = player->srt.transl.x + ((temp_s0->unk7EC.x - player->srt.transl.x) * player->animProgress);
        sp8C = player->srt.transl.y + ((temp_s0->unk3CC.unk4 - player->srt.transl.y) * player->animProgress);
        sp88 = player->srt.transl.z + ((temp_s0->unk7EC.z - player->srt.transl.z) * player->animProgress);
        break;
    default:
        sp8C = player->srt.transl.y;
        break;
    }
    gDLL_2_Camera->vtbl->reposition_player(sp90, sp8C, sp88);
    shadowsSetCustomObjPos(player, sp90, sp8C, sp88);
    dll_210_func_7260(player, temp_s0);
    return 0;
}
#endif

// offset: 0x1034C | func: 84
#ifndef NON_MATCHING
s32 dll_210_func_1034C(Object* player, ObjFSA_Data* fsa, f32 arg2);
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/210_player/dll_210_func_1034C.s")
#else
// Matches but has static var
s32 dll_210_func_1034C(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    static f32 _bss_38;
    f32 sp6C;
    Player_Data* temp_s2;
    f32 temp_fv0;
    f32 temp_fv1;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 var_fv1;

    temp_s2 = player->data;
    if (fsa->enteredAnimState != 0) {
        _bss_38 = 0.0f;
        objAnimSet(player, 0x35, 0.0f, 1U);
        fsa->animTickDelta = 0.025f;
        temp_s2->unk3CC.unk1C = player->srt.transl.y;
        player->srt.transl.y = temp_s2->unk7EC.y;
        dll_210_func_7260(player, temp_s2);
        fsa->unk270 = PLAYER_ASTATE_Falling;
    }
    if (!(fsa->unk4.unk25C & 0x10) && (fsa->unk4.underwaterDist > 5.0f)) {
        return 0x20;
    }
    fsa->unk4.mode = 2;
    fsa->flags |= 0x200000;
    switch (player->curModAnimId) {
    case 0x35:
        if (fsa->unk33A != 0) {
            objAnimSet(player, 0x36, 0.0f, 0U);
            fsa->animTickDelta = 0.025f;
        }
        /* fallthrough */
    case 0x36:
        sp6C = -_bss_38 * 10.0f;
        if (fsa->unk308 & 1) {
            dll_amSfx->Play(player, SOUND_769_Whoosh_Ladder_Slide, MAX_VOLUME, NULL, NULL, 0, NULL);
        }
        var_fv1 = player->srt.transl.y - (temp_s2->unk3CC.unk8 + 32.0f);
        if (var_fv1 < 0.0f) {
            var_fv1 = 0.0f;
        }
        if (var_fv1 < sp6C) {
            temp_fv0 = SQ(_bss_38) / (2.0f * sp6C);
            temp_fv1 = -sqrtf(2.0f * (temp_fv0) * var_fv1);
            player->velocity.y = temp_fv1;
            if (temp_fv1 >= -0.01f) {
                objAnimSet(player, 0x37, 0.0f, 1U);
                gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, FALSE, 1, 0, NULL, 0, Cam_Ease_All);
                fsa->animTickDelta = 0.02f;
                temp_s2->unk3CC.unk1C = player->srt.transl.y;
                player->srt.transl.y = temp_s2->unk3CC.unk8;
                dll_210_func_7260(player, temp_s2);
                player->velocity.y = 0.0f;
            }
        } else {
            if (player->velocity.y > -3.0f) {
                player->velocity.y = player->velocity.y - (0.05f * arg2);
            }
            if (player->velocity.y < -3.0f) {
                player->velocity.y = -3.0f;
            }
            if (player->velocity.y < _bss_38) {
                _bss_38 = player->velocity.y;
            }
        }
        break;
    case 0x37:
        if (fsa->unk308 & 1) {
            dll_amSfx->Play(player, (u16) temp_s2->unk898[objAnim_func_80025CD4((s32) fsa->unk4.unk68.unk50[0])], MAX_VOLUME, NULL, NULL, 0, NULL);
        }
        if (fsa->unk33A != 0) {
            player->globalPosition.x = temp_s2->unk7EC.x;
            player->globalPosition.z = temp_s2->unk7EC.z;
            camInverseTransformPointByObject(player->globalPosition.x, 0.0f, player->globalPosition.z, player->srt.transl.f, &sp5C, &player->srt.transl.z, player->parent);
            dll_210_func_7260(player, temp_s2);
            objAnimSet(player, (s32) *temp_s2->modAnims, 0.0f, 1U);
            return 2;
        }
        break;
    }

    sp58 = player->srt.transl.x;
    sp54 = player->srt.transl.y;
    sp50 = player->srt.transl.z;
    switch (player->curModAnimId) {
        default:
            sp54 = player->srt.transl.y;
            break;
        case 0x35:
            sp54 = temp_s2->unk3CC.unk1C + ((player->srt.transl.y - temp_s2->unk3CC.unk1C) * player->animProgress);
            break;
        case 0x37:
            sp58 = player->srt.transl.x + ((temp_s2->unk7EC.x - player->srt.transl.x) * player->animProgress);
            sp54 = player->srt.transl.y + ((temp_s2->unk3CC.unk1C - player->srt.transl.y) * (1.0f - player->animProgress));
            sp50 = player->srt.transl.z + ((temp_s2->unk7EC.z - player->srt.transl.z) * player->animProgress);
            break;
    }
    gDLL_2_Camera->vtbl->reposition_player(sp58, sp54, sp50);
    shadowsSetCustomObjPos(player, sp58, sp54, sp50);
    return 0;
}
#endif

// offset: 0x10898 | func: 85
s32 dll_210_func_10898(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* temp_s1;
    f32 sp3C[2];

    temp_s1 = player->data;
    {
        s32 temp_v0 = dll_210_func_EFB4(player, fsa, arg2);
        if (temp_v0) { return temp_v0; }
    }
    player->velocity.y = 0.0f;
    if (fsa->enteredAnimState != 0) {
        fsa->animExitAction = dll_210_func_12514;
        fsa->unk270 = PLAYER_ASTATE_Falling;
    }
    if (player->curModAnimId == 0x41A) {
        if (fsa->unk33A != 0) {
            return -0x1C;
        }
    } else {
        sp3C[0] = temp_s1->unk430.unk4;
        sp3C[1] = temp_s1->unk430.unk8;
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMCLIMB, TRUE, 1, 8, &sp3C, 0, Cam_Ease_All);
        objAnimSet(player, 0x41A, 0.0f, 1U);
        player->srt.yaw = mathAtan2f(temp_s1->unk430.unk24.x, temp_s1->unk430.unk24.z);
        player->srt.transl.f[0] = temp_s1->unk430.unk44.x;
        player->srt.transl.f[1] = temp_s1->unk7EC.f[1];
        player->srt.transl.f[2] = temp_s1->unk430.unk44.z;
        fsa->animTickDelta = 0.035f;
    }
    return 0;
}

// offset: 0x10A0C | func: 86
s32 dll_210_func_10A0C(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    s32 sp8C;
    Player_Data* temp_s0;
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

    temp_s0 = player->data;
    {
        s32 temp_v0 = dll_210_func_EFB4(player, fsa, arg2);
        if (temp_v0) { return temp_v0; }
    }
    player->velocity.y = 0.0f;
    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_ASTATE_Wall_Clambering_Start;
        fsa->animExitAction = dll_210_func_12514;
        temp_s0->unk8A9 = 1;
    }
    sp8C = temp_s0->unk430.unk1;
    if (sp8C != 0) {
        fsa->animTickDelta = 0.01f;
    } else {
        fsa->animTickDelta = 0.0145f;
    }
    if ((fsa->unk4.underwaterDist > 25.0f) && (fsa->unk4.floorDist < 100.0f)) {
        return 0x21;
    }
    if (fsa->unk308 & 1) {
        dll_amSfx->Play(player, temp_s0->unk3B8[mathRnd(0xA, 0xE)], MAX_VOLUME, NULL, NULL, 0, NULL);
    }
    if (fsa->unk308 & 0x80) {
        sp5C = dll_amSfx->Play(player, _data_4D8[temp_s0->unk430.unk2], mathRnd(0x5A, MAX_VOLUME), NULL, NULL, 0, NULL);
        dll_amSfx->SetPitch(sp5C, ((f32) mathRnd(-0x64, 0x64) * 0.001f) + 1.0f);
    }
    if (fsa->enteredAnimState != 0) {
        fsa->unk278 = 0.0f;
        fsa->unk27C = 0.0f;
        player->srt.yaw = mathAtan2f(temp_s0->unk430.unk24.x, temp_s0->unk430.unk24.z);
        player->srt.transl.x = temp_s0->unk430.unk44.x;
        player->srt.transl.z = temp_s0->unk430.unk44.z;
        if (sp8C != 0) {
            var_v0 = _data_6F4;
        } else {
            var_v0 = _data_6F0;
        }
        var_v1 = 0x25;
        if (sp8C != 0) {
            var_v1 = 0x65;
        }
        temp_s0->unk430.unk5C = dll_210_func_8AE0(player, var_v0[0], var_v0[1], &temp_s0->unk430.unk50, &temp_s0->unk430.unk24, 0.0f, 0.0f, 2U, var_v1);
        mod_func_8001A3FC(player->modelInsts[player->modelInstIdx], 0U, 0, 1.0f, player->srt.scale, &sp70, &sp7C);
        temp_s0->unk430.unk18.y = 0.0f;
        temp_s0->unk430.unk18.x = sp70.y;
        temp_s0->unk430.unk18.z = 0.0f;
        sp54[0] = temp_s0->unk430.unk4;
        sp54[1] = temp_s0->unk430.unk8;
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMCLIMB, TRUE, 1, 8, &sp54, 0, Cam_Ease_None);
    } else if (fsa->unk33A != 0) {
        return 0x1D;
    }
    objAnim_func_80024DD0(player, 0, 1, temp_s0->unk430.unk5C);
    sp6C = player->srt.transl.x + (temp_s0->unk430.unk18.y * player->animProgress);
    sp68 = player->srt.transl.y + (temp_s0->unk430.unk18.x * player->animProgress);
    sp64 = player->srt.transl.z + (temp_s0->unk430.unk18.z * player->animProgress);
    gDLL_2_Camera->vtbl->reposition_player(player->srt.transl.x, sp68, player->srt.transl.z);
    shadowsSetCustomObjPos(player, sp6C, sp68, sp64);
    dll_210_func_7260(player, player->data);
    return 0;
}

// offset: 0x10E94 | func: 87
s32 dll_210_func_10E94(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    f32 sp124;
    Vec3f sp118;
    f32 sp114;
    f32 sp110;
    f32 sp10C;
    f32 sp108;
    Player_Data* temp_s0;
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
        fsa->unk270 = PLAYER_ASTATE_Falling;
        fsa->animExitAction = dll_210_func_12514;
    }
    if ((fsa->unk4.underwaterDist > 25.0f) && (fsa->unk4.floorDist < 100.0f)) {
        return 0x21;
    }
    {
        s32 temp_v0 = dll_210_func_EFB4(player, fsa, arg2);
        if (temp_v0) { return temp_v0; }
    }
    // @fake
    if ((_bss_200 && _bss_200) && _bss_200) {}
    player->velocity.y = 0.0f;
    spE0 = player->modelInsts[player->modelInstIdx];
    temp_s0 = player->data;
    sp124 = fsa->animTickDelta;
    _bss_202 = _bss_200;
    switch (_bss_200) {
    case 16:
        if (player->curModAnimId == 0x66) {
            temp_s0->unk430.unk5E = 0;
            _bss_200 = 0x16;
        } else {
            temp_s0->unk430.unk5E = 1;
            _bss_200 = 0x15;
        }
        player->srt.transl.f[1] = temp_s0->unk7EC.y;
        sp124 = 0.006f;
        /* fallthrough */
    case 21:
    case 22:
        temp_s0->unk430.unk18.f[1] = 0.0f;
        temp_s0->unk430.unk18.f[0] = 0.0f;
        temp_s0->unk430.unk18.f[2] = 0.0f;
        if (!(fsa->analogInputPower <= 0.1f)) {
            sp114 = player->animProgress;
            player->animProgress = 1.0f;
        } else {
            break;
        }
    default:
        if (player->animProgress == 1.0f) {
            spB0.f[0] = temp_s0->unk7EC.f[0] - (temp_s0->unk430.unk24.f[0] * 30.0f);
            spB0.y = temp_s0->unk7EC.y;
            spB0.f[2] = temp_s0->unk7EC.f[2] - (temp_s0->unk430.unk24.f[2] * 30.0f);
            if (trackGetLineIntersect(&temp_s0->unk7EC, &spB0, 0.0f, 3, &sp50, player, fsa->unk4.unk259, 3, 0xFFU, 0) != 0) {
                player->srt.transl.f[0] = spB0.f[0];
                player->srt.transl.f[2] = spB0.f[2];

                temp_s0->unk430.unk4 = sp50.unk38.f[1] + ((sp50.unk38.f[2] - sp50.unk38.f[1]) * sp50.unk48);
                temp_s0->unk430.unk8 = ((sp50.unk10 - sp50.unkC) * sp50.unk48) + sp50.unkC;

                temp_s0->unk430.unk24.x = sp50.unk1C.x;
                temp_s0->unk430.unk24.y = sp50.unk1C.y;
                temp_s0->unk430.unk24.z = sp50.unk1C.z;
                temp_s0->unk430.unk24.w = sp50.unk1C.w;

                temp_s0->unk430.unk34.x = -sp50.unk1C.z;
                temp_s0->unk430.unk34.y = 0.0f;
                temp_s0->unk430.unk34.z = sp50.unk1C.x;
                temp_s0->unk430.unk34.w = -((temp_s0->unk430.unk34.z * spB0.z) + ((spB0.x * temp_s0->unk430.unk34.x) + (spB0.y * temp_s0->unk430.unk34.y)));

                player->srt.yaw = mathAtan2f(temp_s0->unk430.unk24.x, temp_s0->unk430.unk24.z);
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
                player->srt.transl.f[1] = temp_s0->unk7EC.y;
            }
            if (fsa->analogInputPower > 0.1f) {
                _bss_200 = ((mathAtan2f(fsa->xAnalogInput, -fsa->yAnalogInput) + 0x1000) >> 0xD) & 7;
                _bss_202 = -1;
                if ((_bss_200 == 4) || (_bss_200 == 0)) {
                    temp_s0->unk430.unk5E ^= 1;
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
                if (temp_s0->unk430.unk5E != 0) {
                    _bss_200 += 8;
                }
                if (spD0 != 0) {
                    var_fa0 = _bss_1B0[12];
                    var_fv0 = temp_s0->unk430.unk4 - temp_s0->unk7EC.y;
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
                        temp_s0->unk430.unk5C = var_fv0 * 1023.0f;
                        temp_s0->unk430.unk18.f[0] = var_fv0;
                        return 0x1E;
                    }
                } else if (spCC != 0) {
                    var_fv0 = temp_s0->unk7EC.y - temp_s0->unk430.unk8;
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
                        temp_s0->unk430.unk5C = var_fv0 * 1023.0f;
                        temp_s0->unk430.unk18.f[0] = var_fv0;
                        return 0x1F;
                    }
                }
                objAnimSetLayered(player, _data_5BC[_bss_200], 0.0f, 1U);
                mod_func_8001A3FC(spE0, 1U, 0, 1.0f, player->srt.scale, &sp118, &spE8);
                player->curModAnimIdLayered = -1;
                temp_s0->unk430.unk18.y = -sp118.x * temp_s0->unk430.unk34.x;
                temp_s0->unk430.unk18.x = sp118.y;
                temp_s0->unk430.unk18.z = -sp118.x * temp_s0->unk430.unk34.z;
                if ((spD0 == 0) && (spCC == 0)) {
                    temp_s0->unk430.unk18.f[0] = 0.f;
                }
                if ((spC8 == 0) && (spC4 == 0)) {
                    temp_s0->unk430.unk18.f[1] = 0.f;
                    temp_s0->unk430.unk18.f[2] = 0.f;
                }
                spD4 = 0;
                temp_fa0 = temp_s0->unk430.unk34.f[2];
                temp_fa1 = temp_s0->unk430.unk34.f[0];
                if (sp118.f[0] < 0.f) {
                    spF4 = temp_fa1 * 7.0f;
                    spF0 = temp_fa0 * 7.0f;
                } else {
                    spF4 = -temp_fa1 * 7.0f;
                    spF0 = -temp_fa0 * 7.0f;
                }
                if ((spD0 != 0) || (spCC != 0)) {
                    spB0.f[1] = sp118.f[1] + temp_s0->unk7EC.y;
                    if (sp118.f[1] < 0/*.0f*/) {
                        spB0.f[1] -= 11.0f;
                    } else {
                        spB0.f[1] += 11.0f;
                    }
                    for (spE6 = 0; spE6 < 2; spE6++) {
                        if (spE6 != 0) {
                            spB0.f[0] = temp_s0->unk7EC.f[0] + spF4;
                            spB0.f[2] = temp_s0->unk7EC.f[2] + spF0;
                        } else {
                            spB0.f[0] = temp_s0->unk7EC.f[0] - spF4;
                            spB0.f[2] = temp_s0->unk7EC.f[2] - spF0;
                        }
                        spA4.f[0] = spB0.f[0] - (temp_s0->unk430.unk24.f[0] * 30.0f);
                        spA4.f[1] = spB0.f[1];
                        spA4.f[2] = spB0.f[2] - (temp_s0->unk430.unk24.f[2] * 30.0f);
                        if (trackGetLineIntersect(&spB0, &spA4, 0/*.0f*/, 3, NULL, player, fsa->unk4.unk259, 3, 0xFFU, 0) != 0) {
                            spD4 |= 1 << spE6;
                        }
                    }
                } else {
                    spD4 = 3;
                }
                if ((spC8 != 0) || (spC4 != 0)) {
                    spB0.f[0] = temp_s0->unk7EC.x + temp_s0->unk430.unk18.y + spF4;
                    spB0.f[2] = temp_s0->unk7EC.z + temp_s0->unk430.unk18.z + spF0;
                    for (spE6 = 0; spE6 < 2; spE6++) {
                        if (spE6 != 0) {
                            spB0.f[1] = temp_s0->unk7EC.y + 11.0f;
                        } else {
                            spB0.f[1] = temp_s0->unk7EC.y - 11.0f;
                        }
                        spA4.f[0] = spB0.f[0] - (temp_s0->unk430.unk24.f[0] * 30.0f);
                        spA4.f[1] = spB0.f[1];
                        spA4.f[2] = spB0.f[2] - (temp_s0->unk430.unk24.f[2] * 30.0f);
                        if (trackGetLineIntersect(&spB0, &spA4, 0.0f, 3, NULL, player, fsa->unk4.unk259, 3, 0xFFU, 0) != 0) {
                            spD4 |= 1 << (spE6 + 2);
                        }
                    }
                } else {
                    spD4 |= 0xC;
                }
                sp124 = 0.02f;
                if (spD4 != 0xF) {
                    temp_s0->unk430.unk18.f[1] = 0;
                    temp_s0->unk430.unk18.f[0] = 0;
                    temp_s0->unk430.unk18.f[2] = 0;
                    if ((_bss_200 == 4) || (_bss_200 == 0) || (((_bss_200 == 0xC) | (_bss_200 == 8)) != 0)) {
                        temp_s0->unk430.unk5E ^= 1;
                    }
                    if (temp_s0->unk430.unk5E != 0) {
                        _bss_200 = 0x15;
                    } else {
                        _bss_200 = 0x16;
                    }
                    if (player->curModAnimId == _data_5E4[1] || player->curModAnimId == _data_5E8[0]) {
                        _bss_202 = _bss_200;
                        player->animProgress = sp114;
                    }
                    sp124 = 0.006f;
                }
            } else {
                player->srt.transl.f[1] = temp_s0->unk7EC.y;
                sp124 = 0.006f;
                if (temp_s0->unk430.unk5E != 0) {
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
            spBC = dll_amSfx->Play(player, _data_4D8[temp_s0->unk430.unk2], mathRnd(0x5A, MAX_VOLUME), NULL, NULL, 0, NULL);
            dll_amSfx->SetPitch(spBC, (mathRnd(-0x64, 0x64) * 0.001f) + 1.0f);
        }
        break;
    }

    fsa->animTickDelta = sp124;
    if (_bss_202 != _bss_200) {
        objAnimSet(player, _data_5BC[_bss_200], 0.0f, 1U);
    }
    sp110 = player->srt.transl.x + (temp_s0->unk430.unk18.y * player->animProgress);
    sp10C = player->srt.transl.y + (temp_s0->unk430.unk18.x * player->animProgress);
    sp108 = player->srt.transl.z + (temp_s0->unk430.unk18.z * player->animProgress);
    gDLL_2_Camera->vtbl->reposition_player(sp110, sp10C, sp108);
    shadowsSetCustomObjPos(player, sp110, sp10C, sp108);
    dll_210_func_7260(player, player->data);
    return 0;
}

// offset: 0x11C60 | func: 88
s32 dll_210_func_11C60(Object* player, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objData;
    Vec3f jointCoords;
    f32 x;
    f32 y;
    f32 z;
    f32 tempY;
    s32 nextState;
    s16 pad;
    s16 sp48;
    u32 soundHandle;

    objData = player->data;

    if (fsa->unk308 & 0x80) {
        soundHandle = dll_amSfx->Play(player, _data_4D8[objData->unk430.unk2], mathRnd(0x5A, MAX_VOLUME), NULL, NULL, 0, NULL);
        dll_amSfx->SetPitch(soundHandle, (mathRnd(-100, 100) * 0.001f) + 1.0f);
    }

    if (fsa->enteredAnimState) {
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, FALSE, 1, 0, NULL, 60, Cam_Ease_All);
        dll_amSfx->Play(player, objData->unk3B8[mathRnd(10, 14)], MAX_VOLUME, NULL, NULL, 0, NULL);
        objAnimSet(player, _data_5DC[1], 0.0f, 1);
        objAnimSetBlend(player, _data_5E0[0], 0);
        fsa->animTickDelta = 0.012f;
        mod_func_8001A3FC(player->modelInsts[player->modelInstIdx], 0, 0, 1.0f, player->srt.scale, &jointCoords, &sp48);
        objData->unk430.unk18.y = jointCoords.f[2] * objData->unk430.unk24.x;
        objData->unk430.unk18.z = jointCoords.f[2] * objData->unk430.unk24.z;
        player->srt.transl.y = objData->unk430.unk4;
        fsa->unk270 = PLAYER_ASTATE_Wall_Clambering_Climb_Over;
        fsa->animExitAction = dll_210_func_12514;
    }

    {
        s32 nextState = dll_210_func_EFB4(player, fsa, updateRate);
        if (nextState) { return nextState; }
    }

    player->velocity.y = 0.0f;

    objAnim_func_80024DD0(player, 0, 1, objData->unk430.unk5C);
    if (player->animProgress > 0.99f) {
        player->globalPosition.x = objData->unk7EC.x;
        player->globalPosition.z = objData->unk7EC.z;
        camInverseTransformPointByObject(player->globalPosition.x, 0.0f, player->globalPosition.z, &player->srt.transl.x, &tempY, &player->srt.transl.z, player->parent);
        dll_210_func_7260(player, objData);
        objAnimSet(player, objData->modAnims[0], 0.0f, 1);
        return FSA_NEXTSTATE_ASYNC(PLAYER_ASTATE_Standing);
    }

    x = player->srt.transl.x + (objData->unk430.unk18.y * player->animProgress);
    y = player->srt.transl.y - (objData->unk430.unk18.x * (1.0f - player->animProgress));
    z = player->srt.transl.z + (objData->unk430.unk18.z * player->animProgress);
    gDLL_2_Camera->vtbl->reposition_player(x, y, z);
    shadowsSetCustomObjPos(player, x, y, z);
    dll_210_func_7260(player, objData);

    return 0;
}

// offset: 0x1209C | func: 89
s32 dll_210_func_1209C(Object* player, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objData;
    Vec3f jointCoords;
    f32 x;
    f32 y;
    f32 z;
    f32 tempY;
    s32 nextState;
    s16 pad;
    s16 sp48;
    u32 soundHandle;

    objData = player->data;

    if (!(fsa->unk4.unk25C & 0x10) && (fsa->unk4.underwaterDist > 5.0f)) {
        return FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_31);
    }

    if (fsa->unk308 & 1) {
        dll_amSfx->Play(player, objData->unk3B8[mathRnd(10, 14)], MAX_VOLUME, NULL, NULL, 0, NULL);
    }

    if (fsa->unk308 & 0x80) {
        soundHandle = dll_amSfx->Play(player, _data_4D8[objData->unk430.unk2], mathRnd(0x5A, MAX_VOLUME), NULL, NULL, 0, NULL);
        dll_amSfx->SetPitch(soundHandle, (mathRnd(-100, 100) * 0.001f) + 1.0f);
    }

    if (fsa->enteredAnimState) {
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, FALSE, 1, 0, NULL, 60, Cam_Ease_All);
        objAnimSet(player, _data_5E0[1], 0.0f, 1);
        objAnimSetBlend(player, _data_5E4[0], 0);
        fsa->animTickDelta = 0.015f;
        mod_func_8001A3FC(player->modelInsts[player->modelInstIdx], 0, 0, 1.0f, player->srt.scale, &jointCoords, &sp48);
        objData->unk430.unk18.y = jointCoords.f[2] * objData->unk430.unk24.x;
        objData->unk430.unk18.z = jointCoords.f[2] * objData->unk430.unk24.z;
        player->srt.transl.y = objData->unk430.unk8;
        fsa->unk270 = PLAYER_ASTATE_Wall_Clambering_Drop_Down;
        fsa->animExitAction = dll_210_func_12514;
    }

    {
        s32 nextState = dll_210_func_EFB4(player, fsa, updateRate);
        if (nextState != 0) { return nextState; }
    }

    player->velocity.y = 0.0f;

    objAnim_func_80024DD0(player, 0, 1, objData->unk430.unk5C);
    if (player->animProgress > 0.99f) {
        player->globalPosition.x = objData->unk7EC.x;
        player->globalPosition.z = objData->unk7EC.z;
        camInverseTransformPointByObject(player->globalPosition.x, 0.0f, player->globalPosition.z, &player->srt.transl.x, &tempY, &player->srt.transl.z, player->parent);
        dll_210_func_7260(player, objData);
        objAnimSet(player, objData->modAnims[0], 0.0f, 1);
        return FSA_NEXTSTATE_ASYNC(PLAYER_ASTATE_Standing);
    }

    x = player->srt.transl.x + (objData->unk430.unk18.y * player->animProgress);
    y = player->srt.transl.y - (objData->unk430.unk18.x * (1.0f - player->animProgress));
    z = player->srt.transl.z + (objData->unk430.unk18.z * player->animProgress);
    gDLL_2_Camera->vtbl->reposition_player(x, y, z);
    shadowsSetCustomObjPos(player, x, y, z);
    dll_210_func_7260(player, objData);

    return 0;
}

// offset: 0x12514 | func: 90
static void dll_210_func_12514(Object* player, ObjFSA_Data *fsa) {
    Player_Data *objdata = player->data;

    if ((objdata->unk818 > 0.0f) && (gDLL_2_Camera->vtbl->get_dll_ID() != DLL_ID_CAMNORMAL)) {
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, FALSE, 1, 0, NULL, 0, Cam_Ease_All);
    }
}

// offset: 0x125BC | func: 91
s32 dll_210_func_125BC(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    f32 temp_fs0;
    f32 temp_fs1;
    f32 f2;
    f32 f0;
    s32 i;
    DLL27_Data *temp_s3;

    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_ASTATE_31;
    }
    fsa->flags |= 0x200000;
    temp_s3 = &fsa->unk4;
    if (fsa->enteredAnimState != 0) {
        dll_amSfx->Play(player, SOUND_3D8_Water_Splash, MAX_VOLUME, NULL, NULL, 0, NULL);
        for (i = 0; i < 3; i++) {
            temp_fs0 = ((f32) mathRnd(-0x32, 0x32) / 10.0f) + player->srt.transl.x;
            temp_fs1 = ((f32) mathRnd(-0x32, 0x32) / 10.0f) + player->srt.transl.z;
            gDLL_24_Waterfx->vtbl->spawn_splash(temp_fs0, temp_s3->waterY, temp_fs1, 4.0f);
            gDLL_24_Waterfx->vtbl->spawn_circular_ripple(temp_fs0, temp_s3->waterY, temp_fs1, 0, 0.0f, 3);
        }
    }
    if (temp_s3->underwaterDist > 25.0f && temp_s3->floorDist < 100.0f) {
        return 0x21;
    }
    if (temp_s3->unk25C & 0x10) {
        return 2;
    }
    f0 = temp_s3->waterY - 6.0f;
    f2 = f0 - player->srt.transl.y;
    if (f2 > 25.0f) {
        f2 = 25.0f;
    }
    player->velocity.y += (f2 / 25.0f) * 0.13f * gUpdateRateF;
    player->velocity.y -= 0.1f * gUpdateRateF;
    player->velocity.y *= 0.96f;
    if (player->velocity.y > 1.4f) {
        player->velocity.y = 1.4f;
    }
    player->velocity.x *= 0.98f;
    player->velocity.z *= 0.98f;
    for (i = 0; i < 4; i++) {
        gDLL_17_partfx->vtbl->spawn(player, PARTICLE_202, NULL, PARTFXFLAG_NONE, -1, NULL);
    }
    return 0;
}

// offset: 0x128F4 | func: 92
static void dll_210_func_128F4(f32* velocityX, f32* velocityZ, f32 deltaT, Object* player) {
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
s32 dll_210_func_12BF0(Object* player, ObjFSA_Data* fsa, f32 arg2) {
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
    Player_Data* temp_s1;
    SRT sp50;

    temp_s1 = player->data;
    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_ASTATE_Swim_Treading_In_Place;
    }
    fsa->flags |= 0x200000;
    fsa->unk340 |= 2;
    if (fsa->enteredAnimState != 0) {
        temp_s1->unk880 = mathRnd(300, 600);
        temp_s1->unk88A = 0;
        objAnimSet(player, 0x412, 0.0f, 0U);
        fsa->animTickDelta = 0.015f;
        if (fsa->prevAnimState == PLAYER_ASTATE_31) {
            temp_s1->unk67C = 1;
        } else {
            temp_s1->unk67C = 0;
        }
        temp_s1->unk674 = 0.0f;
        temp_s1->unk678 = 0.0f;
        if (fsa->prevAnimState != PLAYER_ASTATE_Swim_Forward) {
            temp_s1->unk838 = 0.0f;
        }
    }
    temp_s0 = &fsa->unk4;
    temp_s1->unk838 += gUpdateRateF;
    if ((temp_s1->unk838 > 120.0f) && (temp_s1->flags & 0x80000)) {
        gDLL_3_Animation->vtbl->start_obj_sequence(0xB, player, -1);
    } else {
        if ((temp_s0->underwaterDist <= 0.0f) && (temp_s0->floorDist > 20.0f)) {
            return -0xD;
        }
        if ((temp_s0->underwaterDist < 23.0f) && (temp_s0->unk25C & 0x10)) {
            return -1;
        }
        spC4 = temp_s0->waterY - 6.0f;
        spC4 += mathSinfInterp(temp_s1->unk88A);
        temp_s1->unk88A += gUpdateRateF * 128.0f;
        var_fa0 = spC4 - player->srt.transl.f[1];
        if (var_fa0 > 25.0f) {
            var_fa0 = 25.0f;
        }
        player->velocity.f[1] += (var_fa0 / 25.0f) * 0.13f * gUpdateRateF;
        player->velocity.f[1] -= 0.1f * gUpdateRateF;
        player->velocity.f[1] *= 0.96f;
        if (player->velocity.f[1] > 1.4f) {
            player->velocity.f[1] = 1.4f;
        }
        if (fsa->analogInputPower > 0.1f) {
            player->srt.yaw += ((fsa->unk32A * arg2) / 24.0f) * 182.0f;
        }
        if (var_fa0 < 25.0f) {
            if (fsa->unk308 & 0x200) {
                sp50.transl.f[0] = player->srt.transl.f[0];
                sp50.transl.f[1] = 0.0f;
                sp50.transl.f[2] = player->srt.transl.f[2];
                sp50.yaw = player->srt.yaw;
                sp50.scale = 1.0f;
                sp50.pitch = 0;
                sp50.roll = 0;
                mathYprXyzMtx(&sp7C, &sp50);
                sp78 = (mathRnd(-0x14, 0x14) / 10.0f) + 5.0f;
                sp70 = (mathRnd(-0x14, 0x14) / 10.0f) + 2.0f;
                mathMtxXFMF(&sp7C, sp78, 0.0f, sp70, &sp78, &sp74, &sp70);
                gDLL_24_Waterfx->vtbl->spawn_circular_ripple(sp78, temp_s0->waterY, sp70, 0, 0.0f, 3);
                sp78 = (mathRnd(-0x14, 0x14) / 10.0f) + -5.0f;
                sp70 = (mathRnd(-0x14, 0x14) / 10.0f) + 2.0f;
                mathMtxXFMF(&sp7C, sp78, 0.0f, sp70, &sp78, &sp74, &sp70);
                gDLL_24_Waterfx->vtbl->spawn_circular_ripple(sp78, temp_s0->waterY, sp70, 0, 0.0f, 3);
            }
            if ((player->velocity.f[1] > -0.1f) && (player->velocity.f[1] < 0.1f)) {
                temp_s1->unk880 -= gUpdateRate;
                if (temp_s1->unk880 <= 0) {
                    if (mathRnd(0, 1)) {
                        dll_amSfx->Play(player, SOUND_3EC_Water_Wade_Slow_A, MAX_VOLUME, NULL, NULL, 0, NULL);
                    } else {
                        dll_amSfx->Play(player, SOUND_3ED_Water_Wade_Slow_B, MAX_VOLUME, NULL, NULL, 0, NULL);
                    }
                    temp_s1->unk880 = mathRnd(0x12C, 0x258);
                }
            }
        }
        if ((player->velocity.f[1] < 0.0f) && (temp_s1->unk67C != 0)) {
            for (i = 0; i < 4; i++) {
                gDLL_17_partfx->vtbl->spawn(player, 0x202, NULL, 0, -1, NULL);
            }
        } else {
            temp_s1->unk67C = 0U;
            for (i = 0; i < 2; i++) {
                gDLL_17_partfx->vtbl->spawn(player, 0x201, NULL, 0, -1, NULL);
            }
        }
        dll_210_func_128F4(&player->velocity.x, &player->velocity.z, arg2, player);
        player->velocity.f[0] *= 0.98f;
        player->velocity.f[2] *= 0.98f;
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
        fsa->speed += (((var_fv0 * 1.6f) - fsa->speed) / 24.0f) * arg2;
        if (fsa->speed > 1.65f) {
            fsa->speed = 1.65f;
        }
        if ((fsa->prevAnalogInputPower >= 0.42000002f) && (fsa->analogInputPower >= 0.42000002f) && (*_data_724 <= fsa->speed)) {
            return 0x22;
        }
    }

    return 0;
}

// offset: 0x13524 | func: 94
s32 dll_210_func_13524(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    f32 temp_fs0;
    f32 temp_fv0;
    f32 temp_fv1;
    f32 var_fs1;
    f32 var_fv0;
    f32 sp120;
    DLL27_Data* dll27data;
    Player_Data* objdata;
    f32 sp114;
    f32 sp110;
    f32 sp10C;
    MtxF spCC;
    s32 i;
    SRT spB0;
    Player_Data3B4 playerdata;

    objdata = player->data;
    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_ASTATE_Swim_Forward;
    }
    if ((fsa->unk4.underwaterDist < 24.0f) && (fsa->unk4.unk25C & 0x10)) {
        return -1;
    }
    if (dll_210_func_7E6C(player, objdata, fsa, &playerdata, arg2, 0x400) == 5) {
        _bss_200 = -1;
        return 0x13;
    }
    fsa->flags |= 0x200000;
    if (fsa->enteredAnimState != 0) {
        player->srt.yaw += fsa->unk32A * 0xB6;
        fsa->unk328 = 0;
        fsa->unk32A = 0;
        if (fsa->prevAnimState != PLAYER_ASTATE_Swim_Treading_In_Place) {
            objdata->unk838 = 0.0f;
        }
    }
    objdata->unk838 += gUpdateRateF;
    dll27data = &fsa->unk4;
    if ((objdata->unk838 > 120.0f) && (objdata->flags & 0x80000)) {
        gDLL_3_Animation->vtbl->start_obj_sequence(0xB, player, -1);
    } else {
        temp_fs0 = dll27data->waterY - 6.0f;
        temp_fs0 += mathSinfInterp(objdata->unk88A);
        objdata->unk88A += gUpdateRateF * 128.0f;
        sp120 = temp_fs0 - player->srt.transl.f[1];
        if (sp120 > 25.0f) {
            sp120 = 25.0f;
        }
        player->velocity.f[1] += (sp120 / 25.0f) * 0.13f * gUpdateRateF;
        player->velocity.f[1] -= 0.1f * gUpdateRateF;
        player->velocity.f[1] *= 0.96f;
        if (player->velocity.f[1] > 1.4f) {
            player->velocity.f[1] = 1.4f;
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
            player->srt.yaw = (s16) (s32) ((f32) player->srt.yaw + ((((f32) fsa->unk32A * arg2) / 28.0f) * 182.0f));
        } else {
            var_fs1 = -temp_fv1;
        }
        sp120 = sp120;
        dll_210_func_128F4(player->velocity.f, &player->velocity.f[2], arg2, player);
        temp_fs0 = mathSinfInterp(player->srt.yaw);
        temp_fv0 = mathCosfInterp(player->srt.yaw);
        fsa->unk27C = (player->velocity.f[0] * temp_fv0) - (player->velocity.f[2] * temp_fs0);
        fsa->unk278 = (-player->velocity.f[2] * temp_fv0) - (player->velocity.f[0] * temp_fs0);
        fsa->speed += ((var_fs1 - fsa->speed) / 25.0f) * arg2;
        fsa->unk278 += fsa->speed;
        fsa->unk278 *= 0.98f;
        fsa->unk27C *= 0.97f;
        if (fsa->speed < *_data_728) {
            return 0x21;
        }
        if (player->curModAnimId != 0x413) {
            objAnimSet(player, 0x413, 0.0f, 0U);
        }
        objGetAnimChange(player, fsa->speed, &fsa->animTickDelta);
        if (sp120 < 25.0f) {
            spB0.transl.f[0] = player->srt.transl.f[0];
            spB0.transl.f[1] = 0.0f;
            spB0.transl.f[2] = player->srt.transl.f[2];
            spB0.yaw = player->srt.yaw;
            spB0.scale = 1.0f;
            spB0.pitch = 0;
            spB0.roll = 0;
            mathYprXyzMtx(&spCC, &spB0);
            if (fsa->unk308 & 0x200) {
                for (i = 0; i < 2; i++) {
                    sp114 = (mathRnd(-0x14, 0x14) / 10.0f) + 10.0f;
                    sp10C = (mathRnd(-0x14, 0x14) / 10.0f) + -17.0f;
                    mathMtxXFMF(&spCC, sp114, 0.0f, sp10C, &sp114, &sp110, &sp10C);
                    gDLL_24_Waterfx->vtbl->spawn_circular_ripple(sp114, dll27data->waterY, sp10C, 0, 0.0f, 3);
                }
            }
            if (fsa->unk308 & 0x400) {
                for (i = 0; i < 2; i++) {
                    sp114 = (mathRnd(-0x14, 0x14) / 10.0f) + -10.0f;
                    sp10C = (mathRnd(-0x14, 0x14) / 10.0f) + -17.0f;
                    mathMtxXFMF(&spCC, sp114, 0.0f, sp10C, &sp114, &sp110, &sp10C);
                    gDLL_24_Waterfx->vtbl->spawn_circular_ripple(sp114, dll27data->waterY, sp10C, 0, 0.0f, 3);
                }
            }
        }
    }
    return 0;
}

// offset: 0x13D08 | func: 95
/**
  * PLAYER_ASTATE_Vehicle_Getting_On
  */
s32 dll_210_func_13D08(Object* player, ObjFSA_Data* fsa, f32 updateRate) {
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

    objdata = player->data;
    vehicle = objdata->vehicle;

    {
        s32 nextState = dll_210_func_EFB4(player, fsa, updateRate);
        if (nextState != 0) { return nextState; }
    }

    // @fake
    if (((!fsa) && (!fsa)) && (!fsa)) {}

    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_ASTATE_Vehicle_Getting_On;
    }

    func_800267A4(player);
    player->velocity.y = 0.0f;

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

        player->srt.yaw = vehicle->srt.yaw;
        objAnimSet(player, objdata->unk76C[animIdx], 0.0f, 4U);
        modelInstance = player->modelInsts[player->modelInstIdx];
        mod_func_8001A3FC(modelInstance, 0, 0, 0.0f, player->srt.scale, &sp74, &sp48);
        mod_func_8001A3FC(modelInstance, 0, 0, 1.0f, player->srt.scale, &sp68, &sp48);
        dll_vehicle(vehicle)->GetRiderPosition(vehicle, &goalX, &goalY, &goalZ);
        goalX -= player->srt.transl.f[0];
        goalY -= player->srt.transl.f[1];
        goalZ -= player->srt.transl.f[2];
        objdata->unk738.f[0] = player->srt.transl.f[0];
        objdata->unk738.f[1] = player->srt.transl.f[1];
        objdata->unk738.f[2] = player->srt.transl.f[2];
        objdata->unk744.f[0] = goalX;
        objdata->unk744.f[1] = goalY - sp68.f[1];
        objdata->unk744.f[2] = goalZ;
        player->srt.flags |= OBJFLAG_MANUAL_PREV_POSITIONS;
        player->shadow->flags |= OBJ_SHADOW_FLAG_FADE_OUT;
        fsa->animTickDelta = 0.022f;
    }

    player->srt.transl.f[0] = objdata->unk738.f[0] + (player->animProgress * objdata->unk744.x);
    player->srt.transl.f[1] = objdata->unk738.f[1] + (player->animProgress * objdata->unk744.y);
    player->srt.transl.f[2] = objdata->unk738.f[2] + (player->animProgress * objdata->unk744.z);
    dll_vehicle(vehicle)->GetCameraPosition(vehicle, &goalX, &goalY, &goalZ);

    //Linear interpolate the player's position onto the vehicle as the animation progresses
    pos.z = ((goalX - objdata->unk738.x) * player->animProgress) + objdata->unk738.x;
    pos.y = ((goalY - objdata->unk738.y) * player->animProgress) + objdata->unk738.y;
    pos.x = ((goalZ - objdata->unk738.z) * player->animProgress) + objdata->unk738.z;
    gDLL_2_Camera->vtbl->reposition_player(pos.z, pos.y, pos.x);

    if ((fsa->enteredAnimState == FALSE) && fsa->unk33A) {
        objAnimSet(player, objdata->unk76C[0], 0.0f, 1);
        dll_vehicle(vehicle)->SetMountState(vehicle, VEHICLE_Mounted);
        if (vehicle->id == OBJ_BWLog) {
            return FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_Log_Riding);
        } else {
            return FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_Vehicle_Riding);
        }
    }

    return 0;
}

// offset: 0x1426C | func: 96
s32 dll_210_func_1426C(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    if (mainGetBits(BIT_2D0) != 0) {
        return -1;
    }

    return 0;
}

// offset: 0x142C4 | func: 97
s32 dll_210_func_142C4(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* objData;
    Object* vehicle;
    f32 maxSpeed;
    f32 sp40;
    f32 tValueSpeed;
    s32 sp38;
    s32 sp34;
    s32 sp30;

    gDLL_2_Camera->vtbl->apply_highlight_flags(2);
    objData = player->data;
    fsa->unk4.mode = 0;
    fsa->animExitAction = dll_210_func_14B70;
    func_800267A4(player);
    vehicle = objData->vehicle;
    if (vehicle == NULL) {
        player->curModAnimIdLayered = -1;
        return 0;
    }
    if (fsa->enteredAnimState != 0) {
        if (objData->unk76C == NULL) {
            objData->unk76C = (s16 *)_data_158;
        }
        if (objData->unk770 & 2) {
            sp30 = 8;
            objAnimSetLayered(player, *objData->unk76C, 0.0f, 0);
            objAnimAdvanceLayered(player, 0.0f, 0, 0); // arg2 should be 0.0f
            objAnimSetLayered(player, objData->unk76C[1], 0.0f, 0xA);
            objAnimAdvanceLayered(player, 0.0f, 0, 0); // arg2 should be 0.0f
        }
        objAnimSet(player, *objData->unk76C, 0.0f, (u8)sp30);
        objAnimAdvance(player, 0.0f, 0.0f, NULL);
    }
    if (objData->unk770 & 4) {
        objAnimSetProgress(player, vehicle->animProgress);
        fsa->animTickDelta = 0;
    } else {
        tValueSpeed = dll_vehicle(vehicle)->Func16(vehicle, &maxSpeed);
        if (maxSpeed <= 1.0f) {
            fsa->animTickDelta = maxSpeed;
        } else {
            fsa->animTickDelta = ((tValueSpeed * 0.05f) + 0.01f);
        }
    }
    if (objData->unk770 & 1) {
        dll_vehicle(vehicle)->GetPlayerAnim(vehicle, &sp40, &sp34);
        sp38 = (sp40 * 1023.0f);
        if (sp38 < 0) {
            sp38 = -sp38;
        }
        if (sp34 != 0) {
            objAnimSetBlend(player, objData->unk76C[3], sp38);
            objAnimSetBlendLayered(player, objData->unk76C[5], sp38);
        } else {
            objAnimSetBlend(player, objData->unk76C[2], sp38);
            objAnimSetBlendLayered(player, objData->unk76C[4], sp38);
        }
    }
    if (objData->unk770 & 1) {
        objAnim_func_80024DD0(player, 0, 2, 0);
        objAnim_func_80024DD0(player, 1, 2, 0);
    }
    if (objData->unk770 & 2) {
        objAnim_func_80024DD0(player, 1, 0, tValueSpeed * 1023.0f);
        objAnimAdvanceLayered(player, fsa->animTickDelta, arg2, 0);
    }
    if (dll_vehicle(vehicle)->CanDismount(vehicle, player) != 0) {
        return 0x27;
    }
    return 0;
}

// offset: 0x146D8 | func: 98
/**
  * PLAYER_ASTATE_Log_Riding
  */
s32 dll_210_func_146D8(Object* player, ObjFSA_Data* fsa, f32 updateRate) {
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
    objdata = player->data;
    fsa->unk4.mode = 0;
    fsa->animExitAction = dll_210_func_14B70;
    func_800267A4(player);

    log = objdata->vehicle;
    if (log == NULL) {
        player->curModAnimIdLayered = -1;
        return 0;
    }

    log = objdata->vehicle;
    if (dll_vehicle(log)->CanDismount(log, player)) {
        seqJoint = objExpr_func_80034804(player, 9);
        if (seqJoint != NULL) {
            seqJoint->roll = 0;
            seqJoint->pitch = 0;
        }
        return FSA_NEXTSTATE_SYNC(38);
    }

    seqJoint = objExpr_func_80034804(player, 9);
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
    curModAnimId = player->curModAnimId;    
    switch (player->curModAnimId) {
    case 0x1B:
        fsa->animTickDelta = 0.007f;
        curModAnimId = objdata->unk76C[animIdx];
        if (curModAnimId == 0x1D) {
        }
        break;
    case 0x453:
    case 0x454:
        objAnimSetProgress(player, animProgress);
        if (animProgress == 1.0f) {
            curModAnimId = objdata->unk76C[0];
        }
        break;
    default:
        if (fsa->unk308 & 1) {
            soundHandle = dll_amSfx->Play(player, SOUND_A78_Water_Paddle, mathRnd(0x50, MAX_VOLUME), NULL, NULL, 0, NULL);
            dll_amSfx->SetPitch(soundHandle, (mathRnd(-15, 15) / 100.0f) + 1.0f);
        }
        if ((fsa->unk308 & 0x80) && (mathRnd(0, 0x64) >= 0x47)) {
            soundHandle = dll_amSfx->Play(player, objdata->unk3B8[mathRnd(10, 14)], mathRnd(0x50, MAX_VOLUME), NULL, NULL, 0, NULL);
            dll_amSfx->SetPitch(soundHandle, (mathRnd(-15, 15) / 100.0f) + 1.0f);
        }
        fsa->animTickDelta = 0.01f;
        if (fsa->unk33A != 0) {
            curModAnimId = objdata->unk76C[0];
        }
        break;
    }

    if (curModAnimId != player->curModAnimId) {
        objAnimSet(player, curModAnimId, 0.0f, 0);
    }

    return 0;
}

// offset: 0x14B70 | func: 99
static void dll_210_func_14B70(Object* player, ObjFSA_Data *fsa) {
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
s32 dll_210_func_14BE8(Object* player, ObjFSA_Data* fsa, f32 arg2) {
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
        fsa->unk270 = PLAYER_ASTATE_Vehicle_Getting_Off;
    }
    objdata = player->data;
    vehicle = objdata->vehicle;
    {
        s32 temp_v0 = dll_210_func_EFB4(player, fsa, arg2);
        if (temp_v0 != 0) { return temp_v0; }
    }
    func_800267A4(player);
    player->velocity.f[1] = 0.0f;
    if (fsa->enteredAnimState != 0) {
        dll_vehicle(vehicle)->GetRiderPosition(vehicle, &player->srt.transl.x, &player->srt.transl.y, &player->srt.transl.z);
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
        player->srt.yaw = vehicle->srt.yaw;
        player->srt.pitch = 0;
        player->srt.roll = 0;
        objAnimSet(player, objdata->unk76C[var_v0_2], 0.0f, 1U);
        sp50 = player->modelInsts[player->modelInstIdx];
        mod_func_8001A3FC(sp50, 0U, 0, 0.0f, player->srt.scale, &sp8C, &sp54.yaw);
        mod_func_8001A3FC(sp50, 0U, 0, 1.0f, player->srt.scale, &sp80, &sp54.yaw);
        sp54.yaw = player->srt.yaw;
        sp54.pitch = 0;
        sp54.roll = 0;
        mathRotateRPY(&sp54, sp80.f);
        sp80.f[0] += player->srt.transl.f[0];
        sp80.f[2] += player->srt.transl.f[2];
        player->srt.transl.f[1] -= sp8C.f[1];
        temp_fv0 = gDLL_27->vtbl->func_DF4(player, sp80.f[0], player->srt.transl.f[1], sp80.f[2], 20.0f);
        objdata->unk738.x = sp80.f[0];
        objdata->unk738.y = temp_fv0;
        objdata->unk738.z = sp80.f[2];
        objdata->unk744.y = player->srt.transl.f[1] - objdata->unk738.y;
        objdata->unk750 = dismountSide;
        player->srt.flags &= ~OBJFLAG_MANUAL_PREV_POSITIONS;
        player->curModAnimIdLayered = -1;
        fsa->animTickDelta = 0.016f;
    }
    temp_fv0 = (1.0f - player->animProgress);
    player->srt.transl.y = objdata->unk738.y + (objdata->unk744.y * temp_fv0);
    sp54.transl.x = temp_fv0;
    seqJointEarL = objExpr_func_80034804(player, 5);
    temp_fv0 = sp54.transl.x;
    // @fake
    seqJointEarL++;
    seqJointEarL--;
    if (seqJointEarL != NULL) {
        seqJointEarL->pitch = vehicle->srt.pitch * temp_fv0;
        seqJointEarL->roll = vehicle->srt.roll * temp_fv0;
    }
    dll_vehicle(vehicle)->GetCameraPosition(vehicle, &sp70, &sp74, &sp78);
    gDLL_2_Camera->vtbl->reposition_player(((objdata->unk738.x - sp70) * player->animProgress) + sp70, ((objdata->unk738.y - sp74) * player->animProgress) + sp74, temp= ((objdata->unk738.z - sp78) * player->animProgress) + sp78);
    if ((fsa->enteredAnimState == 0) && (fsa->unk33A != 0)) {
        if (seqJointEarL != NULL) {
            seqJointEarL->pitch = 0;
            seqJointEarL->roll = 0;
        }
        player->shadow->flags &= ~OBJ_SHADOW_FLAG_FADE_OUT;
        player->globalPosition.x = objdata->unk7EC.x;
        player->globalPosition.z = objdata->unk7EC.z;
        camInverseTransformPointByObject(player->globalPosition.x, 0.0f, player->globalPosition.z, player->srt.transl.f, &sp54.scale, &player->srt.transl.z, player->parent);
        if (objdata->unk750 == 1) {
            player->srt.yaw += 0x4000;
        } else {
            player->srt.yaw -= 0x4000;
        }
        objAnimSet(player, 0, 0.0f, 1U);
        objAnim_func_80024DD0(player, 0, 0, 0);
        dll_vehicle(vehicle)->SetMountState(vehicle, VEHICLE_NoRider);
        dll_210_func_7260(player, (Player_Data* ) objdata);
        func_8002674C(player);
        objdata->vehicle = 0;
        return -1;
    }
    return 0;
}

// offset: 0x151A0 | func: 101
s32 dll_210_func_151A0(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    CurveSetup* sp64;
    f32 var_fv0;
    s32 sp5C;
    s32 temp_v0_3;
    Player_Data* temp_s0;
    s32 v0;

    temp_s0 = player->data;
    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_ASTATE_Crawl;
    }
    {
        s32 temp_v0 = dll_210_func_EFB4(player, fsa, arg2);
        if (temp_v0 != 0) { return temp_v0; }
    }
    player->velocity.y = 0.0f;
    switch (player->curModAnimId) {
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
        objGetAnimChange(player, fsa->unk278, &fsa->animTickDelta);
        // incorrect cast?
        v0 = curves_func_800053B0(&temp_s0->unk4E8, fsa->unk278 / gUpdateRateF);
        fsa->unk278 = 0.0f;
        if (v0 != 0) {
            objAnimSet(player, 0x40F, 0.0f, 0U);
            gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, TRUE, 1, 0, NULL, 0, Cam_Ease_All);
        } else {
            player->srt.transl.f[0] = temp_s0->unk4E8.unk68.f[0];
            player->srt.transl.f[1] = temp_s0->unk4E8.unk68.f[1];
            player->srt.transl.f[2] = temp_s0->unk4E8.unk68.f[2];
            player->srt.yaw = mathAtan2f(-temp_s0->unk4E8.unk74, -temp_s0->unk4E8.unk7C);
            player->srt.pitch = mathAtan2f(temp_s0->unk4E8.unk78, sqrtf(SQ(temp_s0->unk4E8.unk74) + SQ(temp_s0->unk4E8.unk7C)));
        }
        break;
    case 0x40F:
        fsa->animTickDelta = 0.015f;
        gDLL_18_objfsa->vtbl->func7(player, fsa, arg2, 1);
        if (fsa->unk33A != 0) {
            return 2;
        }
        break;
    case 0x40E:
        fsa->animTickDelta = 0.015f;
        gDLL_18_objfsa->vtbl->func7(player, fsa, arg2, 1);
        curves_func_800053B0(&temp_s0->unk4E8, fsa->unk278 / gUpdateRateF);
        fsa->unk278 = 0.0f;
        player->srt.transl.f[0] = temp_s0->unk4E8.unk68.f[0];
        player->srt.transl.f[1] = temp_s0->unk4E8.unk68.f[1];
        player->srt.transl.f[2] = temp_s0->unk4E8.unk68.f[2];
        player->srt.yaw = mathAtan2f(temp_s0->unk4D8.x, temp_s0->unk4D8.z);
        player->srt.pitch = mathAtan2f(temp_s0->unk4D8.y, sqrtf(SQ(temp_s0->unk4D8.x) + SQ(temp_s0->unk4D8.z)));
        if (fsa->unk33A != 0) {
            objAnimSet(player, 0x40D, 0.0f, 0U);
        }
        break;
    default:
        sp5C = 0x1F;
        temp_v0_3 = gDLL_26_Curves->vtbl->func_1E4(player->srt.transl.f[0], player->srt.transl.f[1], player->srt.transl.f[2], &sp5C, 1, 0);
        if (temp_v0_3 != -1) {
            sp64 = gDLL_26_Curves->vtbl->FindByUID(temp_v0_3);
            player->srt.transl.f[0] = sp64->pos.x;
            player->srt.transl.f[1] = sp64->pos.y;
            player->srt.transl.f[2] = sp64->pos.z;
            player->srt.yaw = mathAtan2f(temp_s0->unk4D8.x, temp_s0->unk4D8.z);
            player->srt.pitch = mathAtan2f(temp_s0->unk4D8.y, sqrtf(SQ(temp_s0->unk4D8.x) + SQ(temp_s0->unk4D8.z)));
            temp_s0->unk4E8.numControlPoints = gDLL_26_Curves->vtbl->func_E40(sp64, &temp_s0->unk584, &temp_s0->unk5D4, &temp_s0->unk624, NULL);
            temp_s0->unk4E8.unk80 = 0;
            temp_s0->unk4E8.unk84 = &temp_s0->unk584;
            temp_s0->unk4E8.unk88 = &temp_s0->unk5D4;
            temp_s0->unk4E8.unk8C = &temp_s0->unk624;
            temp_s0->unk4E8.splineFunc = curvesHermite;
            temp_s0->unk4E8.splineConverterFunc = curvesHermiteConverter;
            curvesMove(&temp_s0->unk4E8);
        }
        objAnimSet(player, 0x40E, 0.0f, 0U);
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMCRAWL, TRUE, 0, 0, NULL, 40, Cam_Ease_All);
        break;
    }

    return 0;
}


// offset: 0x15744 | func: 102
s32 dll_210_func_15744(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* sp34;
    f32 var_fv0;
    f32 var_fv1;
    s32 var_a0;
    s32 var_v0;
    s32 var_v0_2;

    sp34 = player->data;
    if (fsa->enteredAnimState != 0) {
        fsa->unk270 = PLAYER_ASTATE_Push_Block_Away;
    }
    dll_210_func_A024(player, fsa);
    if (fsa->enteredAnimState != 0) {
        var_fv0 = sp34->unk680.unk0.x;
        var_a0 = 0;
        if (var_fv0 < 0.0f) {
            var_a0 = 1;
            var_fv0 = -var_fv0;
        }
        var_fv1 = sp34->unk680.unk0.z;
        var_v0_2 = 0;
        if (var_fv1 < 0.0f) {
            var_v0_2 = 1;
            var_fv1 = -var_fv1;
        }
        if (var_fv1 < var_fv0) {
            if (var_a0 != 0) {
                sp34->unk680.unk2E = 0;
            } else {
                sp34->unk680.unk2E = 1;
            }
        } else if (var_v0_2 != 0) {
            sp34->unk680.unk2E = 2;
        } else {
            sp34->unk680.unk2E = 3;
        }
        objAnimSet(player, 0x57, 0.0f, 0U);
        fsa->animTickDelta = 0.016f;
        dll_amSfx->Play(player, sp34->unk3B8[mathRnd(0, 3) + 15], MAX_VOLUME, NULL, NULL, 0, NULL);
    }
    if (fsa->unk33A != 0) {
        return -1;
    }
    return 0;
}

// offset: 0x158E0 | func: 103
s32 dll_210_func_158E0(Object* player, ObjFSA_Data* arg1, f32 arg2) {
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

    if (arg1->enteredAnimState != 0) {
        arg1->unk270 = PLAYER_ASTATE_Block_Pushing;
    }
    objdata = player->data;
    objdata->unk8BD |= 4;
    if (arg1->enteredAnimState != 0) {
        objdata->unk8A9 = 1;
        sp44.endThresholdDegrees = 0;
        sp44.playWhooshSound = TRUE;
        sp44.doIntersectCheck = TRUE;
        gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_ATTENTIONCAM, TRUE, 0, sizeof(sp44), &sp44, 0, Cam_Ease_All);
        arg1->flags |= 0x4000;
        arg1->animExitAction = dll_210_func_16204;
        arg1->unk278 = 0.0f;
    }
    arg1->unk27C = 0.0f;
    sp54 = -1;
    sp50 = objdata->unk680.unk2C;
    sp58 = objdata->unk680.unk28;
    switch (player->curModAnimId) {
    case 0x5E:
        arg1->animTickDelta = 0.035f;
        if (!(arg1->unk30C & 0x8000)) {
            arg1->animTickDelta = -0.035f;
        }
        gDLL_18_objfsa->vtbl->func7(player, arg1, arg2, 1);
        if ((player->animProgress < 0.1f) && (arg1->animTickDelta < 0.0f)) {
            return 2;
        }
        if (arg1->unk33A != 0) {
            if (player->animProgress == 1.0f) {
                objAnimSet(player, 0x5F, 0.0f, 0U);
                break;
            }
            return 2;
        }
    case 0x73:
        break;
    case 0x5F:
        temp_fv0_2 = arg1->yAnalogInput;
        arg1->animTickDelta = 0.01f;
        arg1->unk278 = 0.0f;
        if (temp_fv0_2 > 10.0f) {
            objdata->unk680.unk2C++;
            objAnimSet(player, 0x48, 0.0f, 0U);
        } else if (temp_fv0_2 < -10.0f) {
            objdata->unk680.unk2C--;
            objAnimSet(player, 0x62, 0.0f, 0U);
        }
        if (!(arg1->unk30C & 0x8000)) {
            objAnimSet(player, 0x5E, 0.99f, 0U);
        }
        break;
    case 0x48:
        arg1->animTickDelta = 0.024f;
        gDLL_18_objfsa->vtbl->func7(player, arg1, arg2, 0);
        if (arg1->unk33A != 0) {
            sp50++;
            sp54 = 0x4A;
        }
        break;
    case 0x62:
        arg1->animTickDelta = 0.015f;
        gDLL_18_objfsa->vtbl->func7(player, arg1, arg2, 1);
        if (arg1->unk33A != 0) {
            sp50--;
            sp54 = 0x63;
        }
        break;
    case 0x4A:
    case 0x4B:
        objdata->flags |= 0x200;
        arg1->animTickDelta = 0.02f;
        if (sp58 != NULL) {
            arg1->animTickDelta += mathSinfInterp(-player->srt.pitch) * 0.02f;
            var_a3 = 1;
        } else {
            arg1->unk278 = 0.0f;
            var_a3 = 0;
        }
        gDLL_18_objfsa->vtbl->func7(player, arg1, arg2, var_a3);
        if ((arg1->unk33A != 0) || (objdata->unk680.unk2D != 0)) {
            if ((arg1->yAnalogInput > 10.0f) && (objdata->unk680.unk2D == 0)) {
                if (player->curModAnimId == 0x4A) {
                    sp50++;
                    sp54 = 0x4B;
                } else {
                    sp50--;
                    sp54 = 0x4A;
                }
            } else {
                sp50 = 0;
                arg1->unk33A = 0;
                if (player->curModAnimId == 0x4A) {
                    sp54 = 0x4E;
                } else {
                    sp54 = 0x4D;
                }
            }
        }
        if (sp58 != NULL) {
            camTransformPointByObject(objdata->unk680.unk10.x, objdata->unk680.unk10.y, objdata->unk680.unk10.z, player->srt.transl.f, &sp64, &player->srt.transl.f[2], sp58);
            player->srt.transl.f[0] += objdata->unk680.unk0.x * 14.5f;
            player->srt.transl.f[2] += objdata->unk680.unk0.z * 14.5f;
            dll_210_func_7260(player, objdata);
            player->srt.pitch = arg1->unk4.relativeFloorPitchSmooth;
        }
        break;
    case 0x63:
    case 0x64:
        arg1->animTickDelta = 0.015f;
        if (sp58 != NULL) {
            arg1->animTickDelta += mathSinfInterp(player->srt.pitch) * 0.015f;
            var_a3 = 1;
        } else {
            arg1->unk278 = 0.0f;
            var_a3 = 0;
        }
        gDLL_18_objfsa->vtbl->func7(player, arg1, arg2, var_a3);
        if (arg1->unk33A != 0) {
            if (arg1->yAnalogInput < -10.0f) {
                if (player->curModAnimId == 0x63) {
                    sp50--;
                    sp54 = 0x64;
                } else {
                    sp50++;
                    sp54 = 0x63;
                }
            } else {
                sp50 = 0;
                arg1->unk33A = 0;
                sp54 = 0x65;
            }
        }
        if (sp58 != NULL) {
            camTransformPointByObject(objdata->unk680.unk10.x, objdata->unk680.unk10.y, objdata->unk680.unk10.z, player->srt.transl.f, &sp64, &player->srt.transl.f[2], sp58);
            player->srt.transl.f[0] += objdata->unk680.unk0.x * 9.0f;
            player->srt.transl.f[2] += objdata->unk680.unk0.z * 9.0f;
            dll_210_func_7260(player, objdata);
            player->srt.pitch = arg1->unk4.relativeFloorPitchSmooth;
        }
        break;
    case 0x4D:
    case 0x4E:
    case 0x65:
        arg1->animTickDelta = 0.028f;
        gDLL_18_objfsa->vtbl->func7(player, arg1, arg2, 1);
        if (arg1->unk33A != 0) {
            return 2;
        }
        break;
    default:
        objdata->unk680.unk2C = 0;
        player->srt.yaw = mathAtan2f(objdata->unk680.unk0.x, objdata->unk680.unk0.z);
        if (sp58 != NULL) {
            camTransformPointByObject(objdata->unk680.unk10.x, objdata->unk680.unk10.y, objdata->unk680.unk10.z, player->srt.transl.f, &sp64, &player->srt.transl.f[2], sp58);
            player->srt.transl.f[0] += objdata->unk680.unk0.x * 11.45f;
            player->srt.transl.f[2] += objdata->unk680.unk0.z * 11.45f;
            dll_210_func_7260(player, objdata);
        } else {
            player->srt.transl.f[0] = objdata->unk680.unk10.x + (objdata->unk680.unk0.x * 11.45f);
            player->srt.transl.f[2] = objdata->unk680.unk10.z + (objdata->unk680.unk0.z * 11.45f);
            dll_210_func_7260(player, objdata);
        }
        objAnimSet(player, 0x5E, 0.0f, 0U);
        break;
    }

    if (sp58 != NULL) {
        temp_v1 = ((DLL_Unknown *)sp58->dll)->vtbl->func[7].withFiveArgsCustom3(sp58, player, (s8) objdata->unk680.unk2C, &sp60, &sp5C);
        if (temp_v1 == 1) {
            player->srt.transl.f[0] = sp58->srt.transl.f[0] + sp60;
            player->srt.transl.f[2] = sp58->srt.transl.f[2] + sp5C;
            dll_210_func_7260(player, objdata);
        } else if (temp_v1 == 2) {
            objdata->unk680.unk2D = 1;
        }
    }
    if (sp54 != -1) {
        objdata->unk680.unk2C = sp50;
        objAnimSet(player, sp54, 0.0f, 0U);
    }
    return 0;
}

// offset: 0x16204 | func: 104
static void dll_210_func_16204(Object* player, ObjFSA_Data *fsa) {
    fsa->flags &= ~0x4000;
}

// offset: 0x16220 | func: 105
s32 dll_210_func_16220(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Object* temp_v0;
    Object* temp_v0_2;
    f32 var_fv0;
    Player_Data* objdata;

    objdata = self->data;
    func_800267A4(self);
    fsa->unk27C = 0.0f;
    fsa->animExitAction = dll_210_func_1660C;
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
        var_fv0 = (objdata->unk708->srt.transl.f[1] - self->srt.transl.f[1]) / 70.0f;
        if (var_fv0 > 0.2f) {
            var_fv0 += 0.4f;
        }
        objAnimSet(self, 0xC7, var_fv0, 0U);
        objdata->unk710 = 1.0f;
    }
    return 0;
}

// offset: 0x164DC | func: 106
s32 dll_210_func_164DC(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* sp24;

    sp24 = player->data;
    fsa->animExitAction = dll_210_func_1660C;
    fsa->unk27C = 0.0f;
    func_800267A4(player);
    sp24->unk8A9 = 1;
    if (player->curModAnimId == 0xC7) {
        fsa->animTickDelta = 0.02f;
        fsa->unk278 = 0.0f;
        sp24->unk708->srt.flags |= OBJFLAG_INVISIBLE;
        func_800267A4(sp24->unk708);
        if (player->animProgress > 0.8f) {
            sp24->unk708 = NULL;
            return 2;
        }
        sp24->unk708->srt.scale = sp24->unk708->def->scale * (1.0f - player->animProgress);
    } else {
        objAnimSet(player, 0xC7, 0.0f, 0U);
    }
    return 0;
}

// offset: 0x1660C | func: 107
static void dll_210_func_1660C(Object* player, ObjFSA_Data* fsa) {
    func_8002674C(player);
}

// offset: 0x16648 | func: 108
s32 dll_210_func_16648(Object* player, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = player->data;
    s32 pad;
    Vec3f sp7C;
    Vec3f sp70;
    f32 animTickDelta;
    f32 temp_fa1;
    f32 var_fv0;
    s16 pad_sp62;
    s16 sp60;
    ModelInstance* modelInstance = player->modelInsts[player->modelInstIdx];
    s32 pad2;
    Vec3f sp4C;
    u8 animArg;

    {
        s32 nextState = dll_210_func_EFB4(player, fsa, updateRate);
        if (nextState) { return nextState; }
    }

    // @fake
    if ((_bss_200 && _bss_200) && _bss_200) {}
    _bss_202 = _bss_200;
    animArg = 0;

    switch (_bss_200) {
    case 0:
        if (fsa->unk33A != 0) {
            player->globalPosition.x = objdata->unk7EC.x;
            player->globalPosition.y = objdata->unk7EC.y;
            player->globalPosition.z = objdata->unk7EC.z;
            camInverseTransformPointByObject(player->globalPosition.x, player->globalPosition.y, player->globalPosition.z, &player->srt.transl.x, &player->srt.transl.y, &player->srt.transl.z, player->parent);
            objAnimSet(player, _data_69C[1], 0.0f, 1);
            fsa->animTickDelta = 0.01f;
            _bss_202 = _bss_200 = 1;
            mod_func_8001A3FC(modelInstance, 0, 0, 0.0f, player->srt.scale, &sp7C, &sp60);
            player->srt.transl.y -= sp7C.f[1];
            temp_fa1 = (_bss_1B0[2] + (objdata->unk6B0.unk0.y - objdata->unk7EC.y));
            player->velocity.y = sqrtf(-temp_fa1 * -5.6f);
            player->velocity.y = sqrtf(-temp_fa1 * -0.34f);
            sp4C.f[0] = _bss_1F8[0] * objdata->unk6B0.unkC.x;
            sp4C.f[1] = _bss_1F8[0] * objdata->unk6B0.unkC.y;
            sp4C.f[2] = _bss_1F8[0] * objdata->unk6B0.unkC.z;
            sp70.f[0] = objdata->unk6B0.unk1C.x + sp4C.x;
            sp70.f[1] = objdata->unk6B0.unk1C.y + sp4C.y;
            sp70.f[2] = objdata->unk6B0.unk1C.z + sp4C.z;
            fsa->unk2EC.f[0] = sp70.f[0] - player->srt.transl.x;
            fsa->unk2EC.f[1] = 0.0f;
            fsa->unk2EC.f[2] = sp70.f[2] - player->srt.transl.z;
            _bss_204 = player->srt.transl.x;
            _bss_208 = player->srt.transl.z;
        } else {
            player->velocity.y = 0.0f;
            gDLL_18_objfsa->vtbl->func10(player, fsa, updateRate, 0.1f);
        }
        break;
    case 1:
        temp_fa1 = _bss_1B0[2] + objdata->unk6B0.unk0.y;
        player->velocity.y += -0.17f * updateRate;
        var_fv0 = (objdata->unk7EC.y - objdata->unk6B0.unk0.z) / (temp_fa1 - objdata->unk6B0.unk0.z);
        if (var_fv0 < 0.0f) {
            var_fv0 = 0.0f;
        } else if (var_fv0 > 1.0f) {
            var_fv0 = 1.0f;
        }
        player->srt.transl.x = (fsa->unk2EC.f[0] * var_fv0) + _bss_204;
        player->srt.transl.z = (fsa->unk2EC.f[2] * var_fv0) + _bss_208;
        if ((temp_fa1 - 1.0f) <= objdata->unk7EC.y) {
            if (objdata->unk848 == 0) {
                objdata->unk848 = dll_amSfx->Play(player, SOUND_768_Rope_Climb, MAX_VOLUME, NULL, NULL, 0, NULL);
                dll_amSfx->SetPitch(objdata->unk848, (mathRnd(-15, 15) / 100.0f) + 1.0f);
            }
            _bss_200 = 7;
            animArg = 1;
            animTickDelta = 0.035f;
            objAnimSet(player, 16, 0.0f, 1);
            fsa->animTickDelta = 0.035f;
            player->srt.transl.x = objdata->unk6B0.unk1C.x;
            player->srt.transl.y = objdata->unk6B0.unk1C.y;
            player->srt.transl.z = objdata->unk6B0.unk1C.z;
            player->velocity.y = 0.0f;
        }
        break;
    case 7:
    case 8:
        if (fsa->unk33A != 0) {
            player->globalPosition.x = objdata->unk7EC.x;
            player->globalPosition.y = objdata->unk7EC.y;
            player->globalPosition.z = objdata->unk7EC.z;
            camInverseTransformPointByObject(player->globalPosition.x, player->globalPosition.y, player->globalPosition.z, &player->srt.transl.x, &player->srt.transl.y, &player->srt.transl.z, player->parent);
            dll_210_func_7260(player, objdata);
            objAnimSet(player, _data_6C0[0], 0.0f, 1);
            return FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_Rope_Climb);
        }
        break;
    case 2:
        if (fsa->unk33A != 0) {
            if (fsa->yAnalogInput > 5.0f) {
                player->globalPosition.x = objdata->unk7EC.x;
                player->globalPosition.y = objdata->unk7EC.y;
                player->globalPosition.z = objdata->unk7EC.z;
                camInverseTransformPointByObject(player->globalPosition.x, player->globalPosition.y, player->globalPosition.z, &player->srt.transl.x, &player->srt.transl.y, &player->srt.transl.z, player->parent);
                dll_210_func_7260(player, objdata);
                objAnimSet(player, _data_6C0[0], 0.0f, 1);
                return FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_Rope_Climb);
            }
            if (fsa->yAnalogInput < -5.0f) {
                return FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_Rope_Climb_End);
            }
            _bss_200 = 3;
            animTickDelta = 0.008f;
        }
        break;
    case 3:
        if (fsa->yAnalogInput > 5.0f) {
            player->globalPosition.x = objdata->unk7EC.x;
            player->globalPosition.y = objdata->unk7EC.y;
            player->globalPosition.z = objdata->unk7EC.z;
            camInverseTransformPointByObject(player->globalPosition.x, player->globalPosition.y, player->globalPosition.z, &player->srt.transl.x, &player->srt.transl.y, &player->srt.transl.z, player->parent);
            dll_210_func_7260(player, objdata);
            objAnimSet(player, _data_6C0[0], 0.0f, 1);
            return FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_Rope_Climb);
        }
        if (fsa->yAnalogInput < -5.0f) {
            return FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_Rope_Climb_End);
        }
        break;
    default:
        _bss_200 = 0;
        animTickDelta = 0.029f;
        fsa->unk2F8 = objdata->unk6B0.unk54 - player->srt.yaw;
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
        objAnimSet(player, _data_69C[_bss_200], 0.0f, animArg);
        fsa->animTickDelta = animTickDelta;
    }

    dll_210_func_7260(player, objdata);

    return 0;
}

// offset: 0x16EB4 | func: 109
s32 dll_210_func_16EB4(Object* player, ObjFSA_Data* fsa, f32 updateRate) {
    f32 stickY;
    f32 animProgress;
    f32 animTickDelta;
    Vec3f sp80;
    Vec3f sp74;
    ModelInstance* modelInstance;
    Player_Data* objData;
    s16 pad_sp6A;
    s16 sp68;
    f32 x;
    f32 y;
    f32 z;
    Object* rope;
    s32 pad;

    objData = player->data;

    if (fsa->enteredAnimState) {
        if ((player->curModAnimId == _data_6C0[0]) || (player->curModAnimId == _data_6C8[0])) {
            _bss_200 = 8;
        } else {
            _bss_200 = 9;
        }

        // @fake
        if ((s32)&player->srt.transl.x) {}
        if ((s32)&player->srt.transl.y) {}
        if ((s32)&player->srt.transl.z) {}
    }

    {
        s32 nextState = dll_210_func_EFB4(player, fsa, updateRate);
        if (nextState) { return nextState; }
    }

    x = player->srt.transl.x;
    y = player->srt.transl.y;
    z = player->srt.transl.z;
    player->velocity.y = 0.0f;

    stickY = fsa->yAnalogInput / 60.0f;
    if (stickY < 0.0f) {
        stickY = -stickY;
    }
    if (stickY < 0.1f) {
        stickY = 0.1f;
    }
    // @fake
    if (!objData) {}
    if (stickY > 0.8f) {
        stickY = 0.8f;
    }

    modelInstance = player->modelInsts[player->modelInstIdx];
    animProgress = 0.0f;
    animTickDelta = fsa->animTickDelta;
    _bss_202 = _bss_200;

    switch (_bss_200) {
    case 8:
    case 9:
    case 12:
    case 13:
        rope = objData->unk6B0.unk38;
        dll_DFropenode(rope)->func8(rope, objData->unk6B0.unk48, &player->srt.transl.x, &player->srt.transl.y, &player->srt.transl.z);
        player->curModAnimIdLayered = -1;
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
        return FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_Rope_Climb_End);
    case 4:
    case 5:
        rope = objData->unk6B0.unk38;
        dll_DFropenode(rope)->func8(rope, objData->unk6B0.unk48, &player->srt.transl.x, &player->srt.transl.y, &player->srt.transl.z);
        if (fsa->yAnalogInput > 5.0f) {
            objAnimSetProgress(player, 0.0f);
        } else if (fsa->yAnalogInput < -5.0f) {
            objAnimSetProgress(player, 0.0f);
        } else if ((fsa->unk310 & A_BUTTON) && (mainGetBits(BIT_Player_Rope_Controls_No_Letting_Go) == FALSE)) {
            objAnimSet(player, 18, 0.0f, 1);
            fsa->animTickDelta = 0.2f;
            fsa->unk278 = 0.0f;
            player->velocity.y = 0.0f;
            return FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_Rope_Climb_End);
        } else {
            break;
        }
    default:
        if (player->animProgress == 0.0f) {
            if (fsa->yAnalogInput > 5.0f) {
                if (((objData->unk6B0.unk48 < 0.3f) && (objData->unk6B0.unk45 == 1)) || ((objData->unk6B0.unk48 > 6.7f) && (objData->unk6B0.unk45 == 0))) {
                    objAnimSet(player, 18, 0.0f, 1);
                    fsa->animTickDelta = 0.2f;
                    fsa->unk278 = 0.0f;
                    player->velocity.y = 0.0f;
                    return FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_Rope_Climb_End);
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
                pad_sp6A = objData->unk6B0.unk45;
                objData->unk6B0.unk45 = pad_sp6A == 0;
                objData->unk6B0.unk50 = -objData->unk6B0.unk50;
                player->srt.yaw += M_180_DEGREES;
                animProgress = 0.99f;
                animTickDelta = -((stickY * 0.013000001f) + 0.015f);
                if (_bss_200 & 1) {
                    _bss_200 = 2;
                } else {
                    _bss_200 = 3;
                }
            } else if (objAnim_func_80024E2C(player) == 0) {
                animTickDelta = 0.01f;
                if (((_bss_200 & 1) != FALSE) && (_bss_200 != 5)) {
                    _bss_200 = 5;
                } else if (((_bss_200 & 1) == FALSE) && (_bss_200 != 4)) {
                    _bss_200 = 4;
                }
                break;
            }
        }

        if (player->animProgress == 1.0f) {
            if (fsa->yAnalogInput < -5.0f) {
                pad_sp6A = objData->unk6B0.unk45;
                objData->unk6B0.unk45 = pad_sp6A == 0;
                objData->unk6B0.unk50 = -objData->unk6B0.unk50;
                player->srt.yaw += M_180_DEGREES;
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
                rope = objData->unk6B0.unk38;
                dll_DFropenode(rope)->func9(rope, &objData->unk6B0.unk4C, objData->unk6B0.unk50);
                objData->unk6B0.unk48 = objData->unk6B0.unk4C;
                player->animProgress = 0.0f;
            }
        }

        if (fsa->unk308 & 1) {
            objData->unk848 = dll_amSfx->Play(player, SOUND_768_Rope_Climb, mathRnd(0x32, MAX_VOLUME), NULL, NULL, 0, NULL);
            dll_amSfx->SetPitch(objData->unk848, (mathRnd(-15, 15) / 100.0f) + 1.0f);
        }

        if (animTickDelta < 0.0f) {
            animTickDelta = -((stickY * 0.013000001f) + 0.015f);
        } else if (animTickDelta > 0.0f) {
            animTickDelta = (stickY * 0.033999998f) + 0.015f;
        }

        rope = objData->unk6B0.unk38;
        dll_DFropenode(rope)->func8(rope, objData->unk6B0.unk48, &player->srt.transl.x, &player->srt.transl.y, &player->srt.transl.z);
        stickY = objData->unk6B0.unk4C;
        rope = objData->unk6B0.unk38;
        dll_DFropenode(rope)->func9(rope, &stickY, objData->unk6B0.unk50 * player->animProgress);
        rope = objData->unk6B0.unk38;
        dll_DFropenode(rope)->func8(rope, stickY, &x, &y, &z);
        rope = objData->unk6B0.unk38;
        dll_DFropenode(rope)->func10(rope, stickY, 1.0f);
        break;
    }

    gDLL_2_Camera->vtbl->reposition_player(x, y, z);
    fsa->animTickDelta = animTickDelta;

    if (_bss_202 != _bss_200) {
        objAnimSet(player, _data_6B0[_bss_200], animProgress, 1);
        if ((_bss_200 < 2) && (objData->unk6B0.unk46 == 0)) {
            mod_func_8001A3FC(modelInstance, 0, 0, 0.0f, player->srt.scale, &sp80, &sp68);
            mod_func_8001A3FC(modelInstance, 0, 0, 1.0f, player->srt.scale, &sp74, &sp68);
            objData->unk6B0.unk28.x = sp74.f[0] - sp80.f[0];
            objData->unk6B0.unk28.z = sp74.f[2] - sp80.f[2];
            objData->unk6B0.unk50 = sqrtf(SQ(objData->unk6B0.unk28.x) + SQ(objData->unk6B0.unk28.z));
            if (objData->unk6B0.unk45 == 1) {
                objData->unk6B0.unk50 = -objData->unk6B0.unk50;
            }
            objData->unk6B0.unk46 = 1;
        }
    }

    dll_210_func_7260(player, player->data);

    return 0;
}

// offset: 0x178A0 | func: 110
s32 dll_210_func_178A0(Object* player, ObjFSA_Data* fsa, f32 updateRate) {
    dll_210_func_7260(player, player->data);
    return FSA_NEXTSTATE_SYNC(PLAYER_ASTATE_Falling);
}

// offset: 0x178EC | func: 111
s32 dll_210_func_178EC(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* temp_s2;

    temp_s2 = player->data;
    if (fsa->enteredAnimState != 0) {
        objAnimSet(player, 0xEF, 0.0f, 1U);
        fsa->animTickDelta = 0.015f;
        fsa->unk278 = 0.0f;
        fsa->unk27C = 0.0f;
        player->velocity.f[0] = 0.0f;
        player->velocity.f[1] = 0.0f;
        player->velocity.f[2] = 0.0f;
    }
    if ((temp_s2->unk708 != NULL) && (player->animProgress > 0.66f)) {
        ((DLL_Unknown *)temp_s2->unk708->dll)->vtbl->func[7].withFiveArgsCustom2(
            temp_s2->unk708,
            player,
            2.0f * -mathSinfInterp(player->srt.yaw),
            0x40400000,
            2.0f * -mathCosfInterp(player->srt.yaw)
        );
        temp_s2->unk708->srt.flags &= ~OBJFLAG_INVISIBLE;
        func_8002674C(temp_s2->unk708);
        temp_s2->unk708 = NULL;
    }
    if (fsa->unk33A != 0) {
        gDLL_1_cmdmenu->vtbl->disable_buttons(0);
        return 2;
    }
    return 0;
}

// offset: 0x17A88 | func: 112
s32 dll_210_func_17A88(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    fsa->unk341 = 3;
    if (fsa->enteredAnimState != 0) {
        objAnimSet(player, 0x88, 0.25f, 0U);
    }

    fsa->animTickDelta = 0.01f;
    fsa->unk278 = 0.0f;
    gDLL_18_objfsa->vtbl->func7(player, fsa, arg2, 2);
    if (fsa->unk33A != 0) {
        return dll_210_func_A018() + 1;
    }
    return 0;
}

// offset: 0x17B5C | func: 113
s32 dll_210_func_17B5C(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    s32 var_v0;

    dll_210_func_A024(player, fsa);
    fsa->unk341 = 3;
    if (fsa->enteredAnimState != 0) {
        objAnimSet(player, 0x42F, 0.0f, 0U);
    }
    fsa->animTickDelta = 0.006f;
    if (fsa->unk33A != 0) {
        return dll_210_func_A018() + 1;
    }
    return 0;
}

// offset: 0x17C14 | func: 114
s32 dll_210_func_17C14(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Object* sp34;
    Player_Data* sp30;

    sp30 = player->data;
    fsa->unk341 = 3;
    if (fsa->enteredAnimState != 0) {
        func_80025F40(player, &sp34, NULL, NULL);
        player->srt.yaw = mathAtan2f(-sp34->velocity.f[0], -sp34->velocity.f[2]);
        objAnimSet(player, 0x407, 0.0f, 0U);
        fsa->animTickDelta = 0.015f;
    }
    switch (player->curModAnimId) {
    case 0x407:
        if (fsa->unk33A != 0) {
            if (sp30->stats->health <= 0) {
                return 0x35;
            }
            objAnimSet(player, 0x408, 0.0f, 0U);
            fsa->animTickDelta = 0.02f;
        }
        break;
    case 0x408:
        if (fsa->unk33A != 0) {
            return dll_210_func_A018() + 1;
        }
        break;
    }

    gDLL_18_objfsa->vtbl->func7(player, fsa, arg2, 1);
    return 0;
}

// offset: 0x17DA8 | func: 115
s32 dll_210_func_17DA8(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* sp24;

    sp24 = player->data;
    fsa->unk341 = 3;
    if (fsa->enteredAnimState != 0) {
        sp24 = sp24;
        objAnimSet(player, 0x44C, 0.0f, 0U);
        fsa->animTickDelta = 0.013f;
    }
    switch (player->curModAnimId) {
    case 0x44C:
        if (fsa->unk33A != 0) {
            if (sp24->stats->health <= 0) {
                return 0x35;
            }
            objAnimSet(player, 0x44D, 0.0f, 0U);
            fsa->animTickDelta = 0.02f;
        }
        break;
    case 0x44D:
        if (fsa->unk33A != 0) {
            return dll_210_func_A018() + 1;
        }
        break;
    }

    gDLL_18_objfsa->vtbl->func7(player, fsa, arg2, 1);
    return 0;
}

// offset: 0x17EF0 | func: 116
s32 dll_210_func_17EF0(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    if (fsa->enteredAnimState != 0) {
        dll_210_func_9F1C(player, 0);
        gDLL_3_Animation->vtbl->start_obj_sequence(8, player, -1);
    }
    fsa->unk341 = 3;
    fsa->unk278 = 0.0f;
    fsa->unk27C = 0.0f;
    return 0;
}

// offset: 0x17F90 | func: 117
s32 dll_210_func_17F90(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    s32 temp_v0;

    if (fsa->enteredAnimState != 0) {
        objAnimSet(player, 0x89, 0.0f, 0U);
        dll_210_func_A024(player, fsa);
    }
    fsa->animTickDelta = 0.012f;
    fsa->unk2B0 = 4.0f;
    gDLL_18_objfsa->vtbl->func16(player, fsa, arg2, 1.65f);
    gDLL_18_objfsa->vtbl->turn_to_target(player, fsa, arg2, 4);
    if (fsa->speed > 0.0f) {
        return 0x37;
    }
    temp_v0 = dll_210_func_18E10(player, fsa, arg2);
    if (temp_v0 != 0) {
        return temp_v0;
    }
    return 0;
}

// offset: 0x180D4 | func: 118
s32 dll_210_func_180D4(Object* player, ObjFSA_Data* fsa, f32 arg2) {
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
    while (player->curModAnimId != _data_128[sp56] && sp56 < 0xC) {
        sp56++;
    }
    if (sp56 >= 0xC) {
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
    player->velocity.x += ((sp50 - player->velocity.x) * arg2) / fsa->unk2B0;
    player->velocity.z += ((var_ft4 - player->velocity.z) * arg2) / fsa->unk2B0;
    fsa->speed = sqrtf(SQ(player->velocity.x) + SQ(player->velocity.z));
    if (fsa->speed < 0.04f) {
        fsa->speed = 0.0f;
        player->velocity.x = 0.0f;
        player->velocity.z = 0.0f;
    }
    sp48 = mathSinfInterp(player->srt.yaw);
    temp_fv0 = mathCosfInterp(player->srt.yaw);
    fsa->unk27C = (player->velocity.x * temp_fv0) - (player->velocity.z * sp48);
    fsa->unk278 = (-player->velocity.z * temp_fv0) - (player->velocity.x * sp48);
    gDLL_18_objfsa->vtbl->turn_to_target(player, fsa, arg2, 4);
    temp_t4 = (sp56 >> 1);
    if (fsa->speed < _data_748[temp_t4]) {
        if (sp56 == 4) {
            return 0x36;
        }
        sp56 -= 4;
    } else if (_data_748[temp_t4 + 1] <= fsa->speed) {
        if (sp56 == 0) {
            if (fsa->unk278 > 0.0f) {
                objAnimSet(player, _data_128[0], 0.0f, 0);
            } else {
                objAnimSet(player, _data_128[1], 0.0f, 0);
            }
        }
        sp56 += 4;
    }
    if (fsa->unk278 > 0.0f && player->curModAnimId != _data_128[sp56]) {
        objAnimSet(player, _data_128[sp56], player->animProgress, 0);
        fsa->unk33A = 0;
    } else if (fsa->unk278 < 0.0f && player->curModAnimId != _data_128[sp56 + 1]) {
        objAnimSet(player, _data_128[sp56 + 1], player->animProgress, 0);
        fsa->unk33A = 0;
    }
    if (objGetAnimChange(player, fsa->speed, &sp40) != 0) {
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
        objAnimSetBlend(player, _data_128[sp56 + 3], temp_v0);
    } else {
        objAnimSetBlend(player, _data_128[sp56 + 2], temp_v0);
    }
    temp_v0 = dll_210_func_18E10(player, fsa, arg2);
    if (temp_v0 != 0) {
        return temp_v0;
    }
    return 0;
}

// offset: 0x18630 | func: 119
s32 dll_210_func_18630(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    u8 sp47;
    Object* sp40;
    Player_Data* sp3C;

    sp3C = player->data;
    sp40 = player->linkedObject;
    fsa->unk341 = 1;
    if (fsa->enteredAnimState == 0) {
        sp47 = 0;
        if (fsa->animTickDelta > 0.0f) {
            if (!(fsa->unk34A & 1)) {
                if (sp3C->unk3B4[sp3C->unk8A1].unk24 < player->animProgress) {
                    dll_amSfx->Play(player, sp3C->unk3B4[sp3C->unk8A1].unk2C, MAX_VOLUME, NULL, NULL, 0, NULL);
                    fsa->unk34A |= 1;
                }
            }
            if (!(fsa->unk34A & 2) && ((&sp3C->unk3B4[sp3C->unk8A1])->unk28 < player->animProgress)) {
                dll_amSfx->Play(player, sp3C->unk3B8[mathRnd(0, 2)], MAX_VOLUME, NULL, NULL, 0, NULL);
                fsa->unk34A |= 2;
            }
        }
        if (sp3C->unk3B4[sp3C->unk8A1].unk9 >= 0) {
            if ((sp3C->unk3B4[sp3C->unk8A1].unk18 < player->animProgress) || ((fsa->animTickDelta < 0.0f) && (player->animProgress < _bss_1C))) {
                fsa->unk33E |= 2;
            }
            if (sp3C->unk3B4[sp3C->unk8A1].unk10 < player->animProgress) {
                fsa->unk33E |= 1;
            }
            if (sp3C->unk3B4[sp3C->unk8A1].unk14 < player->animProgress) {
                fsa->unk33E &= ~1;
            }
            if (fsa->unk310 & 0x8000) {
                if (fsa->unk33E & 1) {
                    fsa->unk33E |= 4;
                }
            }
            if ((fsa->unk33E & 4) && (fsa->unk33E & 2)) {
                sp3C->unk8A1 = (u8) (&sp3C->unk3B4[sp3C->unk8A1])->unk9;
                sp47 = 1;
            }
        }
    } else {
        if (sp40->controlNo == OBJCONTROL_Weapon) {
            ((DLL_IWeapon *)sp40->dll)->vtbl->func11(sp40);
        }
        sp47 = 1;
        sp3C->flags &= ~0x40;
        player->objhitInfo->unk61 = 0;
        dll_210_func_A024(player, fsa);
        fsa->animExitAction = dll_210_func_18DB0;
    }
    if (sp47 != 0) {
        player->unk5C = &sp3C->unk3B4[sp3C->unk8A1].unk34;
        if (sp3C->unk3B4[sp3C->unk8A1].unk0 != player->curModAnimId && sp3C->unk3B4[sp3C->unk8A1].unk2 != player->curModAnimId ) {
            objAnimSet(player, fsa->target != NULL ? sp3C->unk3B4[sp3C->unk8A1].unk0 : sp3C->unk3B4[sp3C->unk8A1].unk2, 0.0f, 0U);
        }
        fsa->unk33E &= ~0xEF;
        fsa->animTickDelta = (&sp3C->unk3B4[sp3C->unk8A1])->unkC;
        fsa->unk34A = 0;
        fsa->unk27C = 0.0f;
        if (fsa->target == NULL) {
            if (fsa->analogInputPower > 0.3f) {
                player->srt.yaw += fsa->unk32A * 0xB6;
                fsa->unk328 = 0;
                fsa->unk32A = 0;
            }
        } else {
            gDLL_18_objfsa->vtbl->turn_to_target(player, fsa, arg2, 2);
        }
        if (player->objhitInfo != NULL) {
            player->objhitInfo->unk61 = 0;
        }
        if (sp40->controlNo == OBJCONTROL_Weapon) {
            ((DLL_IWeapon *)sp40->dll)->vtbl->func12(sp40, 1);
            ((DLL_IWeapon *)sp40->dll)->vtbl->func13(sp40, sp3C->unk3B4[sp3C->unk8A1].unk30);
            ((DLL_IWeapon *)sp40->dll)->vtbl->func18(sp40, sp3C->unk3B4[sp3C->unk8A1].unk1C, sp3C->unk3B4[sp3C->unk8A1].unk20);
        }
    }
    player->objhitInfo->unk5F = sp3C->unk3B4[sp3C->unk8A1].unk4;
    player->objhitInfo->unk60 = sp3C->unk3B4[sp3C->unk8A1].unk8;
    gDLL_18_objfsa->vtbl->func7(player, fsa, arg2, 1);
    if (player->animProgress > 0.99f) {
        player->objhitInfo->unk61 = 0;
        if (fsa->target != NULL) {
            gDLL_18_objfsa->vtbl->func17(player, fsa);
            return 0x36;
        }
        return 2;
    }
    if ((player->animProgress > 0.7f) && (sp3C->unk3B4[sp3C->unk8A1].unk9 < 0) && (fsa->unk310 & 0x8000)) {
        player->objhitInfo->unk61 = 0;
        if (fsa->target != NULL) {
            gDLL_18_objfsa->vtbl->turn_to_target(player, fsa, arg2, 2);
            return 0x3C;
        }
        if (fsa->analogInputPower > 0.3f) {
            player->srt.yaw += fsa->unk32A * 0xB6;
            fsa->unk328 = 0;
            fsa->unk32A = 0;
        }
        return 0x3D;
    }
    return 0;
}

// offset: 0x18DB0 | func: 120
static void dll_210_func_18DB0(Object* player, ObjFSA_Data* fsa) {
    Object* temp_a2;

    temp_a2 = player->linkedObject;
    if (temp_a2->controlNo == OBJCONTROL_Weapon) {
        ((DLL_Unknown *)temp_a2->dll)->vtbl->func[12].withTwoArgsCustom(temp_a2, 0);
    }
}

// offset: 0x18E10 | func: 121
static s32 dll_210_func_18E10(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data *objdata = player->data;

    if (fsa->unk33D != 1) {
        return -1;
    }

    if (objdata->unk878 == 1 || objdata->unk878 == 2) {
        return 0;
    }

    if (fsa->unk310 & 0x8000) {
        return 0x3C;
    }

    if (fsa->unk310 & 0x4000) {
        return 0x3E;
    }

    return 0;
}

// offset: 0x18E80 | func: 122
static s32 dll_210_func_18E80(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    if (fsa->unk310 & 0x8000) {
        return 0x3D;
    }
    return 0;
}

// offset: 0x18EAC | func: 123
#ifndef NON_MATCHING
/*0x7C0*/ static DLL_IModgfx *_data_7C0 = NULL;

s32 dll_210_func_18EAC(Object* player, ObjFSA_Data* fsa, f32 arg2);
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/210_player/dll_210_func_18EAC.s")
#else
// Matches but requires these statics:
// dll_210_func_6DD8
// dll_210_func_1A9D4 (matched)
// dll_210_func_1DC48 (matched)
// dll_210_func_1DD94 (matched)
// dll_210_func_1AAD8 (matched)
// https://decomp.me/scratch/TtS1w
// also has function statics
s32 dll_210_func_18EAC(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    static f32 _bss_20;
    static f32 _bss_24;
    static f32 _bss_28;
    static f32 _bss_2C;
    static f32 _bss_30;
    static s8 _bss_34;
    static DLL_IModgfx *_data_7C0 = NULL;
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
    Player_Data* temp_s1;

    temp_s1 = player->data;
    if (fsa->enteredAnimState != 0) {
        if (fsa->target != NULL) {
            objAnimSet(player, 0x43E, 0.0f, 0);
            dll_210_func_6DD8(player, temp_s1, _bss_220);
            fsa->animTickDelta = 0.015f;
        } else if (temp_s1->unk8A8 != 0) {
            objAnimSet(player, 0x43D, 0.0f, 0);
            fsa->animTickDelta = 0.04f;
        } else {
            objAnimSet(player, 0x448, 0.0f, 0);
            if (player->id == OBJ_Krystal) {
                fsa->animTickDelta = 0.035f;
            } else {
                fsa->animTickDelta = 0.024f;
            }
        }
        fsa->animExitAction = dll_210_func_1AAD8;
        dll_210_func_A024(player, fsa);
        temp_s1->unk830 = 0.0f;
        temp_s1->unk82C = 0.0f;
        weapon = player->linkedObject;
        _bss_34 = 0;
        _bss_28 = _bss_30 = _bss_20 = _bss_2C = 0.0f;
        ((DLL_Unknown*)weapon->dll)->vtbl->func[14].withTwoArgs((s32)weapon, 0);
    }
    switch (player->curModAnimId) {
    case 0x43D: // entering aim (weapon already pulled out)
        if (fsa->unk33A != 0) {
            objAnimSet(player, 0x43E, 0.0f, 0);
            dll_210_func_6DD8(player, temp_s1, BIT_Spell_Projectile);
            dll_amSfx->Play(player, SOUND_BA4_Spell_Aim_Hum_Loop, MAX_VOLUME, &temp_s1->unk848, NULL, 0, NULL);
            fsa->animTickDelta = 0.015f;
        }
        break;
    case 0x449: // exiting aim
        if (fsa->unk33A != 0) {
            if (fsa->target != NULL) {
                return 0x36;
            }
            return -1;
        }
        break;
    case 0x448: // entering aim and pulling out weapon
        if ((player->animProgress > 0.4f) && (temp_s1->unk8A8 == 0)) {
            dll_amSfx->Play(player, temp_s1->unk3B8[4], MAX_VOLUME, NULL, NULL, 0, NULL);
            temp_s1->unk8A8 = 2U;
            temp_s1->unk8A9 = 2;
            weapon = player->linkedObject;
            ((DLL_Unknown*)weapon->dll)->vtbl->func[7].withOneS32OneF32((s32)weapon, 0.15f);
        }
        if (fsa->unk33A != 0) {
            objAnimSet(player, 0x43E, 0.0f, 0);
            dll_210_func_6DD8(player, temp_s1, BIT_Spell_Projectile);
            dll_amSfx->Play(player, SOUND_BA4_Spell_Aim_Hum_Loop, MAX_VOLUME, &temp_s1->unk848, NULL, 0, NULL);
            fsa->animTickDelta = 0.015f;
        }
        break;
    case 0x43E: // aiming
        if (fsa->target != NULL) {
            if (fsa->target->unk74 != NULL) {
                var_fv0 = ((f32 *)fsa->target->unk74)[3] - player->srt.transl.x;
                sp8C = ((f32 *)fsa->target->unk74)[4] - player->srt.transl.y;
                var_fv1 = ((f32 *)fsa->target->unk74)[5] - player->srt.transl.z;
            } else {
                var_fv0 = fsa->target->srt.transl.x - player->srt.transl.x;
                sp8C = fsa->target->srt.transl.y - player->srt.transl.y;
                var_fv1 = fsa->target->srt.transl.z - player->srt.transl.z;
            }
            var_fv0 = (s16) (mathAtan2f(sp8C, sqrtf(SQ(var_fv0) + SQ(var_fv1))) - 0x800) / 5461.0f;
            var_fv0 = var_fv0; // required to match?
            if (var_fv0 < -1.0f) {
                var_fv0 = -1.0f;
            } else if (var_fv0 > 1.0f) {
                var_fv0 = 1.0f;
            }
            var_fv1 = _bss_28;
            var_fv0 -= var_fv1;

            var_fv1 += (var_fv0) * 0.01f * arg2;
            _bss_28 = var_fv1;
        } else {
            if (_bss_220 == BIT_Spell_Grenade) {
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
            var_fa0 -= temp_s1->unk830;
            temp_s1->unk830 += var_fa0 * 0.1f * arg2;
            var_fv1 = fsa->xAnalogInput / 60.0f;
            if (var_fv1 < -1.0f) {
                var_fv1 = -1.0f;
            } else if (var_fv1 > 1.0f) {
                var_fv1 = 1.0f;
            }
            var_fv1 -= temp_s1->unk82C;
            temp_s1->unk82C += var_fv1 * 0.1f * arg2;
            if (temp_s1->unk82C > 0.0f) {
                var_fv1 = temp_s1->unk82C - 0.75f;
                if (var_fv1 < 0.0f) {
                    var_fv1 = 0.0f;
                }
            } else {
                var_fv1 = temp_s1->unk82C + 0.75f;
                if (var_fv1 > 0.0f) {
                    var_fv1 = 0.0f;
                }
            }
            player->srt.yaw = (player->srt.yaw + (var_fv1 * -1000.0f));
        }
        magic = (s32) temp_s1->stats->magic;
        weapon = player->linkedObject;
        fxTransform.scale = ((DLL_Unknown*)weapon->dll)->vtbl->func[16].withOneArgS32((s32)weapon);
        if ((temp_s1->unk766 & 0x8000) && (magic == 0)) {
            dll_amSfx->Play(player, SOUND_912_Object_Refused, MAX_VOLUME, NULL, NULL, 0, NULL);
        }
        if ((temp_s1->unk764 & 0x8000) && (magic != 0)) {
            // @fake
            if (_bss_34) {}
            if (_bss_34 != 0) {
                _bss_2C -= arg2;
                if (_bss_2C < 400.0f) {
                    _bss_2C = 400.0f;
                    _bss_34 ^= 1;
                }
            } else {
                _bss_2C += arg2;
                if (_bss_2C > 420.0f) {
                    _bss_2C = 420.0f;
                    _bss_34 ^= 1;
                }
            }
            if (_bss_220 != 0x5CE) { // 5ce = ice blast
                if ((_bss_2C >= 10.0f) && (temp_s1->unk848 == 0)) {
                    dll_amSfx->Play(player, SOUND_6AB_Electric_Arcing_Loop, 1U, &temp_s1->unk848, NULL, 0, NULL);
                    dll_amSfx->SetPitch(temp_s1->unk848, 0.5f);
                } else if (_bss_2C < 10.0f) {
                    if (temp_s1->unk848 != 0) {
                        dll_amSfx->Stop(temp_s1->unk848);
                        temp_s1->unk848 = 0U;
                    }
                }
                if (_bss_2C >= 420.0f) {
                    _bss_30 -= arg2;
                    if (_bss_30 <= 0.0f) {
                        dll_amSfx->Play(player, SOUND_6AD_Electric_Crackle, mathRnd(0x20, 0x60), NULL, NULL, 0, NULL);
                        _bss_30 = mathRnd(0x4B0, 0x708);
                    }
                } else if (_bss_2C < 0.0f) {
                    _bss_2C = 0.0f;
                }
                if (fxTransform.scale == 0.0f) {
                    if (_bss_2C > 120.0f) {
                        if (magic >= 3) {
                            weapon = player->linkedObject;
                            ((DLL_Unknown*)weapon->dll)->vtbl->func[14].withTwoArgs((s32)weapon, 1);
                            dll_amSfx->Play(player, SOUND_6AC_Electric_Zap, 0x60U, NULL, NULL, 0, NULL);
                        } else {
                            _bss_2C = 120.0f;
                        }
                    }
                } else if (fxTransform.scale == 1.0f) {
                    fsa->animTickDelta = 0.02f;
                    if (_bss_2C > 300.0f) {
                        if (magic >= 9) {
                            weapon = player->linkedObject;
                            ((DLL_Unknown*)weapon->dll)->vtbl->func[14].withTwoArgs((s32)weapon, 2);
                            dll_amSfx->Play(player, SOUND_6AC_Electric_Zap, MAX_VOLUME, NULL, NULL, 0, NULL);
                        } else {
                            _bss_2C = 300.0f;
                        }
                    }
                } else {
                    fsa->animTickDelta = 0.027f;
                }
                if (temp_s1->unk848 != 0) {
                    sp80 = ((_bss_2C / 420.0f) * 0.5f) + 0.5f;
                    if (sp80 > 1.0f) {
                        sp80 = 1.0f;
                    }
                    if (_bss_220 == BIT_Spell_Grenade) {
                        temp_ft5 = ((sp80 - 0.5f) * 127.0f);
                        diPrintf("throwdist %d\n", temp_ft5);
                        weapon = player->linkedObject;
                        ((DLL_Unknown*)weapon->dll)->vtbl->func[14].withTwoArgs((s32)weapon, temp_ft5);
                    }
                    dll_amSfx->SetPitch(temp_s1->unk848, sp80);
                    dll_amSfx->SetVol(temp_s1->unk848, 127.0f * sp80);
                }
                _bss_20 -= arg2;
                if (_bss_20 <= 0.0f) {
                    gDLL_17_partfx->vtbl->spawn(player->linkedObject, PARTICLE_3EC, &fxTransform, PARTFXFLAG_2, -1, NULL);
                    if (fxTransform.scale == 0.0f) {
                        _bss_20 = 8.0f;
                    } else if (fxTransform.scale == 1.0f) {
                        _bss_20 = 5.0f;
                    } else {
                        _bss_20 = 3.0f;
                    }
                }
            } else {
                if (_bss_220 == BIT_Spell_Ice_Blast) {
                    //Using Ice Blast Spell
                    if (temp_s1->unk848 == 0) {
                        dll_amSfx->Play(player->linkedObject, SOUND_95A_Frigid_Air_Loop, 1U, &temp_s1->unk848, NULL, 0, NULL);
                    }
                    if (*_bss_210 == 0) {
                        dll_210_func_1DC48(player);
                    }
                    if (_bss_210[3] == 0) {
                        _bss_210[3] = dll_210_func_1DD94(player, 0x249);
                    }
                    _bss_24 -= arg2;
                    if (_bss_24 <= 0.0f) {
                        if (_data_7C0 == NULL) {
                            _data_7C0 = dllLoad(DLL_ID_176, 1U);
                        }
                        if (_data_7C0 != NULL) {
                            _data_7C0->vtbl->Spawn(player->linkedObject, player->id == 0, 0, 0x10404, -1, 0);
                        }
                        _bss_24 = 35.0f;
                    }
                    if (*_bss_1AA == 0) {
                        var_fv0 = (*_data_7C4 - player->linkedObject->srt.pitch);
                        var_fv0 /= 3000.0f;
                        sp80 = 0.7f + var_fv0;
                        dll_amSfx->SetVol(temp_s1->unk848, (127.0f * sp80));
                        if (sp80 > 0.775f) {
                            sp80 = 0.775f;
                        } else if (sp80 < 0.625f) {
                            sp80 = 0.625f;
                        }
                        dll_amSfx->SetPitch(temp_s1->unk848, sp80);
                        *_data_7C4 = player->linkedObject->srt.pitch;
                    }
                    if (player->id == 0) {
                        fxTransform.pitch = -0x8000;
                    }
                    if (mathRnd(0, 2) == 0) {
                        gDLL_17_partfx->vtbl->spawn(player->linkedObject, PARTICLE_525, &fxTransform, PARTFXFLAG_1, -1, NULL);
                    }
                    if (mathRnd(0, 2) == 0) {
                        gDLL_17_partfx->vtbl->spawn(player->linkedObject, PARTICLE_526, &fxTransform, PARTFXFLAG_1, -1, NULL);
                    }
                    if (mathRnd(0, 2) == 0) {
                        gDLL_17_partfx->vtbl->spawn(player->linkedObject, PARTICLE_529, &fxTransform, PARTFXFLAG_1, -1, NULL);
                    }
                }
            }
        }
        if (temp_s1->unk830 > 0.0f) {
            objAnimSetBlend(player, 0x441, temp_s1->unk830 * 1023.0f);
        } else {
            objAnimSetBlend(player, 0x440, -temp_s1->unk830 * 1023.0f);
        }
        objExpr_func_80034804(player, 9)->yaw = temp_s1->unk82C * -10240.0f;
        temp_s1->flags &= ~0x400;
        if ((fsa->target == NULL) && (dll_210_func_1A9D4(player, &temp_s1->aimX, &temp_s1->aimY, &temp_s1->aimZ, temp_s1->unk82C, temp_s1->unk830) != 0)) {
            temp_s1->flags |= 0x400;
        }
        if ((((fsa->target != NULL) && !(temp_s1->unk764 & 0x8000)) || ((fsa->target == NULL) && (temp_s1->unk768 & 0x8000))) && (magic != 0) && (_bss_220 != BIT_Spell_Ice_Blast)) {
            gDLL_13_Expgfx->vtbl->func4(player->linkedObject);
            fxTransform.transl.x = player->linkedObject->srt.transl.x;
            fxTransform.transl.y = player->linkedObject->srt.transl.y;
            fxTransform.transl.z = player->linkedObject->srt.transl.z;
            for (sp9C = 0; sp9C < 0x14; sp9C++) {
                gDLL_17_partfx->vtbl->spawn(player->linkedObject, PARTICLE_3ED, &fxTransform, PARTFXFLAG_200000 | PARTFXFLAG_1, -1, NULL);
            }
            if (fxTransform.scale == 0.0f) {
                magic = 1;
            } else if (fxTransform.scale == 1.0f) {
                magic = 3;
            } else {
                magic = 9;
            }
            dll_210_add_magic(player, -magic);
            _bss_224(player, fsa, temp_s1->unk830);
            fsa->animTickDelta = 0.02f;
            objAnimSet(player, 0x43F, 0.0f, 0);
            if (temp_s1->unk830 > 0.0f) {
                objAnimSetBlend(player, 0x44B, temp_s1->unk830 * 1023.0f);
            } else {
                objAnimSetBlend(player, 0x44A, -temp_s1->unk830 * 1023.0f);
            }
            if (fxTransform.scale < 2.0f) {
                _bss_34 = 0;
            } else {
                _bss_34 = 2;
            }
            if (temp_s1->unk848 != 0) {
                dll_amSfx->Stop(temp_s1->unk848);
                temp_s1->unk848 = 0U;
            }
            weapon = player->linkedObject;
            _bss_30 = 0.0f;
            _bss_20 = 0.0f;
            _bss_2C = 0.0f;
            ((DLL_Unknown*)weapon->dll)->vtbl->func[14].withTwoArgs((s32)weapon, 0);
            temp_s1->flags &= ~0x400;
        } else if ((temp_s1->unk768 & 0x8000) && (magic != 0) && (_bss_220 == BIT_Spell_Ice_Blast)) {
            if (_data_7C0 != 0) {
                dllFree(_data_7C0);
            }
            _data_7C0 = 0;
            if (temp_s1->unk848 != 0) {
                dll_amSfx->Stop(temp_s1->unk848);
                temp_s1->unk848 = 0U;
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
        if (temp_s1->unk830 > 0.0f) {
            objAnimSetBlend(player, 0x44B, temp_s1->unk830 * 1023.0f);
        } else {
            objAnimSetBlend(player, 0x44A, -temp_s1->unk830 * 1023.0f);
        }
        temp_s1->flags &= ~0x400;
        if ((fsa->target == NULL) && (dll_210_func_1A9D4(player, &temp_s1->aimX, &temp_s1->aimY, &temp_s1->aimZ, temp_s1->unk82C, temp_s1->unk830) != 0)) {
            temp_s1->flags |= 0x400;
        }
        if (fsa->unk33A != 0) {
            _bss_34--;
            if (_bss_34 < 0 || _bss_220 == BIT_Spell_Grenade) {
                _bss_34 = 0;
                if (fsa->target != NULL) {
                    return 0x36;
                }
                objAnimSet(player, 0x43E, 0.0f, 0);
                if (temp_s1->unk830 > 0.0f) {
                    objAnimSetBlend(player, 0x441, temp_s1->unk830 * 1023.0f);
                } else {
                    objAnimSetBlend(player, 0x440, -temp_s1->unk830 * 1023.0f);
                }
                fsa->animTickDelta = 0.015f;
                dll_amSfx->Play(player, SOUND_BA4_Spell_Aim_Hum_Loop, MAX_VOLUME, &temp_s1->unk848, NULL, 0, NULL);
            } else {
                fxTransform.transl.x = player->linkedObject->srt.transl.x;
                fxTransform.transl.y = player->linkedObject->srt.transl.y;
                fxTransform.transl.z = player->linkedObject->srt.transl.z;
                for (sp9C = 0; sp9C < 0x14; sp9C++) {
                    gDLL_17_partfx->vtbl->spawn(player->linkedObject, PARTICLE_3ED, &fxTransform, PARTFXFLAG_200000 | PARTFXFLAG_1, -1, NULL);
                }
                _bss_224(player, fsa, temp_s1->unk830);
                fsa->animTickDelta = 0.02f;
                objAnimSet(player, 0x43F, 0.0f, 0);
            }
        }
        break;
    default:
        break;
    }

    if (fsa->target == NULL && ((temp_s1->flags & 0x400000 && temp_s1->unk766 & 0x4000) || !(temp_s1->flags & 0x401000)) && player->curModAnimId != 0x449) {
        objAnimSet(player, 0x449, 0.0f, 0);
        fsa->animTickDelta = 0.04f;
        camDLLID = gDLL_2_Camera->vtbl->get_dll_ID();
        if ((camDLLID != DLL_ID_CAMNORMAL) && (camDLLID != DLL_ID_CAMSEQ)) {
            gDLL_2_Camera->vtbl->change_camera_module(DLL_ID_CAMNORMAL, FALSE, 1, 0, NULL, 60, Cam_Ease_All & ~Cam_Ease_Yaw);
        }
    }
    if (fsa->target != NULL) {
        gDLL_18_objfsa->vtbl->turn_to_target(player, fsa, arg2, 4);
    }
    return 0;
}

// not part of dll_210_func_18EAC, keep outside of func after it's matched
static const char str1[] = "error\n";
static const char str2[] = " Light Created ";
static const char str3[] = " WARNING: Screen Overlay already used \n";
static const char str4[] = " WARNING: Screen Overlay already Killed \n";
#endif

/*0x7C4*/ static s16 _data_7C4[2] = { 0, 0 };
/*0x7C8*/ static u8 _data_7C8[] = { 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0xFF, 0x00, 0x00, 0x00 };
/*0x7D4*/ static u8 _data_7D4[] = { 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x08, 0x00, 0x00, 0x00 };

// offset: 0x1A9D4 | func: 124
s32 dll_210_func_1A9D4(Object* player, s32* arg1, s32* arg2, s32* arg3, f32 arg4, f32 arg5) {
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
void dll_210_func_1AAD8(Object* player, ObjFSA_Data *fsa) {
    Object* temp_a0;
    SeqJoint* seqJoint;
    s32 i;
    Player_Data* temp_s0;

    temp_s0 = player->data;
    temp_s0->unk87C = -1;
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
s32 dll_210_func_1AC3C(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* temp_s0;

    temp_s0 = player->data;
    if (temp_s0->unk87C == 0x2D) {
        return 0x3B;
    }

    if (fsa->unk33F == 2 && fsa->analogInputPower > 0.3f) {
        objAnimSet(player, temp_s0->unk3B4->unk0, 0.0f, 0U);
        temp_s0->unk8A1 = 0;
        return 0x38;
    }

    if (fsa->unk33F == 3 && fsa->analogInputPower > 0.3f) {
        objAnimSet(player, temp_s0->unk3B4[3].unk0, 0.0f, 0U);
        temp_s0->unk8A1 = 3;
        return 0x38;
    }

    if (fsa->unk33F == 1 && fsa->analogInputPower > 0.3f) {
        objAnimSet(player, temp_s0->unk3B4[1].unk0, 0.0f, 0U);
        temp_s0->unk8A1 = 1;
        return 0x38;
    }

    objAnimSet(player, temp_s0->unk3B4[1].unk0, 0.0f, 0U);
    temp_s0->unk8A1 = 1;
    return 0x38;
}

// offset: 0x1ADA4 | func: 127
// selects which melee attack to do
s32 dll_210_func_1ADA4(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    s32 pad[2];
    f32 sp4C;
    f32 temp_fv0;
    f32 range;
    Object* obj;
    u8 altAttack;
    u8 normalAttack;
    Vec3f vec;
    Player_Data* objdata = player->data;

    altAttack = 0;
    normalAttack = 1;
    // change melee attack selection logic depending on certain nearby objects
    range = 100.0f;
    obj = objGetNearestTypeTo(OBJTYPE_63, player, &range);
    if (obj != NULL) {
        vec.f[0] = obj->srt.transl.f[0] - player->srt.transl.f[0];
        vec.f[1] = obj->srt.transl.f[1] - player->srt.transl.f[1];
        vec.f[2] = obj->srt.transl.f[2] - player->srt.transl.f[2];
        vec.f[1] = 0.0f;
        vec3Normalize(&vec);
        sp4C = mathSinfInterp(player->srt.yaw);
        temp_fv0 = mathCosfInterp(player->srt.yaw);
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
        objAnimSet(player, objdata->unk3B4[altAttack].unk2, 0.0f, 0);
        objdata->unk8A1 = altAttack;
        return 0x38;
    } else {
        // do normal attack
        objAnimSet(player, objdata->unk3B4[normalAttack].unk2, 0.0f, 0);
        objdata->unk8A1 = normalAttack;
        return 0x38;
    }
}

// offset: 0x1AFF8 | func: 128
s32 dll_210_func_1AFF8(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* objdata;
    u8 temp_v0;

    objdata = player->data;
    if (fsa->unk33F == 3) {
        return 0x41;
    }
    if (fsa->unk33F == 4) {
        return 0x43;
    }
    if (fsa->unk33F == 2) {
        objAnimSet(player, objdata->unk3B4[5].unk0, 0.0f, 0U);
        objdata->unk8A1 = 5;
        return 0x38;
    }
    if (fsa->unk33F == 1) {
        return 0x40;
    }
    return 0x3F;
}

// offset: 0x1B0A8 | func: 129
s32 dll_210_func_1B0A8(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    if (fsa->enteredAnimState != 0) {
        objAnimSet(player, 0xF8, 0.0f, 0U);
        fsa->animTickDelta = 0.017f;
        dll_210_func_A024(player, fsa);
    }

    gDLL_18_objfsa->vtbl->turn_to_target(player, fsa, arg2, 1);
    gDLL_18_objfsa->vtbl->func7(player, fsa, arg2, 2);
    if (fsa->unk33A != 0) {
        return 0x4C;
    }

    if (player->animProgress > 0.8f) {
        if (fsa->unk310 & 0x4000) {
            return -0x3D;
        }
        if (fsa->unk310 & 0x8000) {
            return -0x3B;
        }
    }

    return 0;
}

// offset: 0x1B1E8 | func: 130
s32 dll_210_func_1B1E8(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* objdata;

    objdata = player->data;
    if (fsa->enteredAnimState != 0) {
        objdata->flags = (s32) (objdata->flags | 0x800);
        fsa->animExitAction = dll_210_func_1BAC8;
        objAnimSet(player, 0x94, 0.0f, 0U);
        fsa->animTickDelta = 0.021f;
        fsa->unk34A = 0;
        dll_210_func_A024(player, fsa);
    }
    gDLL_18_objfsa->vtbl->turn_to_target(player, fsa, arg2, 1);
    gDLL_18_objfsa->vtbl->func7(player, fsa, arg2, 2);
    if (fsa->unk308 & 1) {
        dll_amSfx->Play(player, objdata->unk3B8[5], MAX_VOLUME, NULL, NULL, 0, NULL);
    }
    if (!(fsa->unk34A & 1) && (player->animProgress > 0.2f)) {
        dll_amSfx->Play(player, objdata->unk3B8[7], MAX_VOLUME, NULL, NULL, 0, NULL);
        fsa->unk34A |= 1;
    }
    if (fsa->unk33A != 0) {
        return 0x4C;
    }
    if (player->animProgress > 0.85f) {
        if (fsa->unk310 & 0x4000) {
            return -0x3D;
        }
        if (fsa->unk310 & 0x8000) {
            return -0x3B;
        }
    }
    return 0;
}

// offset: 0x1B414 | func: 131
s32 dll_210_func_1B414(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* objdata;

    objdata = player->data;
    if (fsa->enteredAnimState != 0) {
        objdata->flags |= 0x800;
        fsa->animExitAction = dll_210_func_1BAC8;
        objAnimSet(player, 0x95, 0.0f, 0U);
        fsa->animTickDelta = 0.021f;
        fsa->unk34A = 0;
        dll_210_func_A024(player, fsa);
    }
    gDLL_18_objfsa->vtbl->turn_to_target(player, fsa, arg2, 1);
    gDLL_18_objfsa->vtbl->func7(player, fsa, arg2, 2);
    if (fsa->unk308 & 1) {
        dll_amSfx->Play(player, objdata->unk3B8[5], MAX_VOLUME, NULL, NULL, 0, NULL);
    }
    if (!(fsa->unk34A & 1) && (player->animProgress > 0.2f)) {
        dll_amSfx->Play(player, objdata->unk3B8[6], MAX_VOLUME, NULL, NULL, 0, NULL);
        fsa->unk34A |= 1;
    }
    if (fsa->unk33A != 0) {
        return 0x4C;
    }
    if (player->animProgress > 0.85f) {
        if (fsa->unk310 & 0x4000) {
            return -0x3D;
        }
        if (fsa->unk310 & 0x8000) {
            return -0x3B;
        }
    }
    return 0;
}

// offset: 0x1B640 | func: 132
s32 dll_210_func_1B640(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* objdata;

    objdata = player->data;
    if (fsa->enteredAnimState != 0) {
        objAnimSet(player, 0x96, 0.0f, 0U);
        fsa->animTickDelta = 0.025f;
        dll_210_func_A024(player, fsa);
    }
    gDLL_18_objfsa->vtbl->turn_to_target(player, fsa, arg2, 0x10);
    gDLL_18_objfsa->vtbl->func7(player, fsa, arg2, 1);
    if (!(fsa->unk34A & 1) && player->animProgress > 0.2f) {
        dll_amSfx->Play(player, objdata->unk3B8[6], MAX_VOLUME, NULL, NULL, 0, NULL);
        fsa->unk34A |= 1;
    }
    if (!(fsa->unk34A & 2) && player->animProgress > 0.7f) {
        dll_amSfx->Play(player, objdata->unk3B8[5], MAX_VOLUME, NULL, NULL, 0, NULL);
        fsa->unk34A |= 2;
    }
    if (fsa->unk33A != 0) {
        return 0x4C;
    }
    if (player->animProgress > 0.85f) {
        if (fsa->unk310 & 0x4000) {
            return -0x3D;
        }
        if (fsa->unk310 & 0x8000) {
            return -0x3B;
        }
    }
    return 0;
}

// offset: 0x1B878 | func: 133
s32 dll_210_func_1B878(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    Player_Data* objdata;

    objdata = player->data;
    if (fsa->enteredAnimState != 0) {
        objdata->flags |= 0x800;
        fsa->animExitAction = dll_210_func_1BAC8;
        objAnimSet(player, 0x97, 0.0f, 0U);
        fsa->animTickDelta = 0.018f;
        dll_210_func_A024(player, fsa);
    }
    gDLL_18_objfsa->vtbl->turn_to_target(player, fsa, arg2, 0x10);
    gDLL_18_objfsa->vtbl->func7(player, fsa, arg2, 1);
    if (!(fsa->unk34A & 1) && (player->animProgress > 0.2f)) {
        dll_amSfx->Play(player, objdata->unk3B8[7], MAX_VOLUME, NULL, NULL, 0, NULL);
        fsa->unk34A |= 1;
    }
    if (!(fsa->unk34A & 2) && (player->animProgress > 0.7f)) {
        dll_amSfx->Play(player, objdata->unk3B8[5], MAX_VOLUME, NULL, NULL, 0, NULL);
        fsa->unk34A |= 2;
    }

    if (fsa->unk33A != 0) {
        return 0x4C;
    }

    if (player->animProgress > 0.85f) {
        if (fsa->unk310 & 0x4000) {
            return -0x3D;
        }
        if (fsa->unk310 & 0x8000) {
            return -0x3B;
        }
    }
    return 0;
}

// offset: 0x1BAC8 | func: 134
static void dll_210_func_1BAC8(Object* player, ObjFSA_Data *fsa) {
    Player_Data* objdata = player->data;
    objdata->flags &= ~0x800;
}

// offset: 0x1BAE8 | func: 135
s32 dll_210_func_1BAE8(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    if (fsa->target == NULL) {
        return -1;
    }
    if (fsa->enteredAnimState != 0) {
        objAnimSet(player, 0x402, 0.0f, 0U);
        dll_210_func_A024(player, fsa);
    }
    fsa->animTickDelta = 0.012f;
    fsa->unk2B0 = 4.0f;
    gDLL_18_objfsa->vtbl->func16(player, fsa, arg2, 1.65f);
    gDLL_18_objfsa->vtbl->turn_to_target(player, fsa, arg2, 4);
    if (fsa->speed > 0.0f) {
        return 0x46;
    }
    return 0;
}

// offset: 0x1BC14 | func: 136
s32 dll_210_func_1BC14(Object* player, ObjFSA_Data *fsa, f32 arg2) {
    return 0;
}

// offset: 0x1BC2C | func: 137
s32 dll_210_func_1BC2C(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    u8 temp_t4;
    u8 i;

    if (fsa->target == NULL) {
        return -1;
    }

    for (i = 0; player->curModAnimId != _data_140[i] && i < 0xC; i++) {
    }

    if (i >= 0xC) {
        i = 0;
    }

    if (i & 1) {
        i--;
    }

    gDLL_18_objfsa->vtbl->func16(player, fsa, arg2, 1.65f);
    gDLL_18_objfsa->vtbl->turn_to_target(player, fsa, arg2, 4);
    temp_t4 = (i >> 1);
    if (fsa->speed < _data_760[temp_t4]) {
        if (i == 4) {
            return 0x44;
        }
        i -= 4;
    } else if (_data_760[temp_t4 + 1] <= fsa->speed) {
        if (i == 0) {
            if (fsa->unk278 > 0.0f) {
                objAnimSet(player, _data_140[0], 0.0f, 0U);
            } else {
                objAnimSet(player, _data_140[1], 0.0f, 0U);
            }
        }
        i += 4;
    }

    gDLL_18_objfsa->vtbl->func18(player, fsa, _data_140[i], _data_140[i + 1]);
    gDLL_18_objfsa->vtbl->func19(player, fsa, _data_140[i + 2], _data_140[i + 3]);
    return 0;
}

// offset: 0x1BEBC | func: 138
s32 dll_210_func_1BEBC(Object* player, ObjFSA_Data *arg1, f32 arg2) {
    Player_Data* objdata;

    if (arg1->enteredAnimState != 0) {
        player->shadow->flags |= OBJ_SHADOW_FLAG_FADE_OUT;
        arg1->animExitAction = dll_210_func_1BF8C;
    }
    gDLL_1_cmdmenu->vtbl->disable_buttons(L_CBUTTONS | R_CBUTTONS | D_CBUTTONS);
    objdata = player->data;
    objdata->flags &= ~2;
    if (player->curModAnimId != 0x300) {
        objAnimSet(player, 0x300, 0.0f, 0U);
    }
    arg1->animTickDelta = 0.005f;
    return 0;
}

// offset: 0x1BF8C | func: 139
static void dll_210_func_1BF8C(Object* player, ObjFSA_Data *fsa) {
    ObjectShadow* shadow;
    player->shadow->flags &= ~OBJ_SHADOW_FLAG_FADE_OUT;
}

// offset: 0x1BFAC | func: 140
s32 dll_210_func_1BFAC(Object* player, ObjFSA_Data* arg1, f32 arg2) {
    if (arg1->enteredAnimState != 0) {
        objAnimSet(player, 0xE, 0.0f, 0U);
        arg1->unk33A = 0;
    }

    arg1->animTickDelta = 0.009f;
    if (arg1->unk33A != 0) {
        return 0x49;
    }
    return 0;
}

// offset: 0x1C02C | func: 141
s32 dll_210_func_1C02C(Object* player, ObjFSA_Data* arg1, f32 arg2) {
    if (arg1->enteredAnimState != 0) {
        arg1->unk34B = 0;
    }
    arg1->unk34B++;
    if (arg1->unk33A != 0 && arg1->unk34B >= 0x1F) {
        return 2;
    }
    return 0;
}

// offset: 0x1C07C | func: 142
s32 dll_210_func_1C07C(Object* player, ObjFSA_Data* arg1, f32 arg2) {
    f32 var_fv0;
    Player_Data* objdata;

    objdata = player->data;
    arg1->flags |= 0x200000;
    if (objdata->unk808 == 0.0f) {
        return 0xE;
    }
    if (arg1->enteredAnimState != 0) {
        objAnimSet(player, 0x12, 0.0f, 1U);
    }
    var_fv0 = (objdata->unk808 + 1.0f) * 0.5f;
    CLAMP(var_fv0, 0.0f, 1.0f)
    var_fv0 = 1.0f - var_fv0;
    objAnimSetProgress(player, var_fv0);
    gDLL_18_objfsa->vtbl->func16(player, arg1, arg2, 1.0f);
    arg1->unk2B0 = 16.0f;
    arg1->animTickDelta = 0.01f;
    player->velocity.f[1] = objdata->unk808 * arg2;
    gDLL_18_objfsa->vtbl->func8(player, arg1, arg2, (f32) arg1->unk32A, 32.0f);
    return 0;
}

// offset: 0x1C230 | func: 143
s32 dll_210_func_1C230(Object* player, ObjFSA_Data* arg1, f32 arg2) {
    Player_Data* objdata;
    f32 var_fv0;
    Vec3f sp34;

    objdata = player->data;
    arg1->flags |= 0x200000;
    if (objdata->unk8A4 == 0) {
        return 0xE;
    }
    gDLL_18_objfsa->vtbl->func16(player, arg1, arg2, 1.0f);
    arg1->unk2B0 = 16.0f;
    if (objdata->unk820 != NULL) {
        sp34.f[0] = objdata->unk820->globalPosition.f[0] - player->globalPosition.f[0];
        sp34.f[1] = objdata->unk820->globalPosition.f[1] - player->globalPosition.f[1];
        sp34.f[2] = objdata->unk820->globalPosition.f[2] - player->globalPosition.f[2];
        player->velocity.f[0] += (sp34.f[0] / 3000.0f) * arg2;
        player->velocity.f[1] += (sp34.f[1] / 3000.0f) * arg2;
        player->velocity.f[2] += (sp34.f[2] / 3000.0f) * arg2;
    }
    if (arg1->enteredAnimState != 0) {
        objAnimSet(player, 0x12, 0.0f, 1U);
    }
    var_fv0 = player->velocity.y;
    CLAMP(var_fv0, 0.0f, 1.0f)
    var_fv0 = 1.0f - var_fv0;
    objAnimSetProgress(player, var_fv0);
    arg1->animTickDelta = 0.01f;
    gDLL_18_objfsa->vtbl->func8(player, arg1, arg2, (f32) arg1->unk32A, 32.0f);
    return 0;
}

// offset: 0x1C460 | func: 144
s32 dll_210_func_1C460(Object* player, ObjFSA_Data* fsa, f32 arg2) {
    if (fsa->enteredAnimState != 0) {
        objAnimSet(player, 0x89, 0.0f, 0U);
        fsa->unk33A = 0;
    }
    gDLL_18_objfsa->vtbl->turn_to_target(player, fsa, arg2, 4);
    fsa->animTickDelta = 0.0f;
    {
        s32 temp_v0 = dll_210_func_18E10(player, fsa, arg2);
        if (temp_v0 != 0) {
            return temp_v0;
        }
    }

    if (fsa->animStateTime >= 4) {
        gDLL_18_objfsa->vtbl->func17(player, fsa);
        return 0x36;
    }

    return 0;
}

// offset: 0x1C564 | func: 145
s32 dll_210_func_1C564(Object* player, ObjFSA_Data* arg1, f32 arg2) {
    if (arg1->enteredAnimState != 0) {
        objAnimSet(player, 0x89, 0.0f, 0U);
        arg1->unk33A = 0;
    }
    gDLL_18_objfsa->vtbl->turn_to_target(player, arg1, arg2, 4);
    gDLL_18_objfsa->vtbl->func17(player, arg1);
    return 0x36;
}

// offset: 0x1C620 | func: 146
/**
  * PLAYER_ASTATE_Hurt_Knocked_Down
  */
s32 dll_210_func_1C620(Object* player, ObjFSA_Data* fsa, f32 updateRate) {
    f32 lateralSpeed;
    s32 yawDiff;
    Player_Data* objdata;

    objdata = player->data;

    switch (player->curModAnimId) {
    case Player_MODANIM_450:
        fsa->animTickDelta = 0.02f;
        if ((player->velocity.y < 1.0f) && (fsa->unk4.unk25C & 0x10)) {
            //@bug: this accesses the sound array way out-of-bounds, and is probably intended to be SOUND_227_Thud
            dll_amSfx->Play(player, objdata->unk3B8[SOUND_227_Thud], MAX_VOLUME, NULL, NULL, 0, NULL);
            objAnimSet(player, Player_MODANIM_C3, 0.0f, 0);
        }
        lateralSpeed = SQ(player->velocity.x) + SQ(player->velocity.z);
        if (lateralSpeed > 1.0f) {
            yawDiff = mathAtan2f(player->velocity.x, player->velocity.z) - (player->srt.yaw & 0xFFFF);
            CIRCLE_WRAP(yawDiff)
            player->srt.yaw += (yawDiff * (s32) updateRate) >> 3;
        }
        break;
    case Player_MODANIM_C1:
        fsa->animTickDelta = 0.05f;
        if ((player->velocity.y < 1.0f) && (fsa->unk4.unk25C & 0x10)) {
            //@bug: this accesses the sound array way out-of-bounds, and is probably intended to just be SOUND_227_Thud
            dll_amSfx->Play(player, objdata->unk3B8[SOUND_227_Thud], MAX_VOLUME, NULL, NULL, 0, NULL);
            objAnimSet(player, Player_MODANIM_C3, 0.0f, 0);
        }
        lateralSpeed = SQ(player->velocity.x) + SQ(player->velocity.z);
        if (lateralSpeed > 1.0f) {
            yawDiff = mathAtan2f(player->velocity.x, player->velocity.z) - (player->srt.yaw & 0xFFFF);
            CIRCLE_WRAP(yawDiff)
            player->srt.yaw += (yawDiff * (s32) updateRate) >> 3;
        }
        break;
    case Player_MODANIM_C3:
        fsa->animTickDelta = 0.05f;
        if (fsa->unk33A) {
            if (objdata->stats->health > 0) {
                objAnimSet(player, Player_MODANIM_C5, 0.0f, 0);
            } else {
                dll_210_func_9F1C(player, FALSE);
                return FSA_NEXTSTATE_ASYNC(PLAYER_ASTATE_78);
            }
        }
        player->velocity.x = 0.0f;
        player->velocity.z = 0.0f;
        break;
    case Player_MODANIM_C5:
        fsa->animTickDelta = 0.01f;
        if (fsa->unk33A) {
            return FSA_NEXTSTATE_ASYNC(PLAYER_ASTATE_Standing);
        }
        break;
    default:
        objAnimSet(player, Player_MODANIM_C1, 0.0f, 0);
        break;
    }

    fsa->unk340 |= 2;

    player->velocity.x *= 0.96f;
    player->velocity.z *= 0.96f;

    return 0;
}

// offset: 0x1C9D8 | func: 147
s32 dll_210_func_1C9D8(Object* player, ObjFSA_Data* fsa, f32 updateRate) {
    Player_Data* objdata = player->data;

    fsa->unk341 = 3;
    
    if (objdata->stats->health > 0) {
        objAnimSet(player, Player_MODANIM_C5, 0.0f, 0);
        return FSA_NEXTSTATE_ASYNC(PLAYER_ASTATE_Hurt_Knocked_Down);
    }

    return 0;
}

// offset: 0x1CA44 | func: 148
s32 dll_210_func_1CA44(Object* player, ObjFSA_Data* arg1, f32 arg2) {
    Player_Data* objdata;
    s32 var_v0;

    objdata = player->data;
    arg1->unk341 = 3;
    if (arg1->enteredAnimState != 0) {
        objAnimSet(player, 0xA2, 0.0f, 0U);
        arg1->unk33A = 0;
    }
    arg1->unk27C = 0.0f;
    arg1->animTickDelta = 0.025f;
    gDLL_18_objfsa->vtbl->func7(player, arg1, arg2, 3);
    var_v0 = 0;
    if (arg1->unk33A != 0) {
        if (objdata->stats->health <= 0) {
            return 0x35;
        }
        return dll_210_func_A018() + 1;
    }
    return 0;
}


// offset: 0x1CB3C | func: 149
s32 dll_210_func_1CB3C(Object* player, ObjFSA_Data* arg1, f32 arg2) {
    Player_Data* objdata;

    objdata = player->data;
    arg1->unk341 = 3;
    if (arg1->enteredAnimState != 0) {
        objAnimSet(player, 0xA3, 0.0f, 0U);
        arg1->unk33A = 0;
    }
    arg1->unk27C = 0.0f;
    arg1->animTickDelta = 0.025f;
    gDLL_18_objfsa->vtbl->func7(player, arg1, arg2, 3);
    if (arg1->unk33A != 0) {
        if (objdata->stats->health <= 0) {
            return 0x35;
        }

        return dll_210_func_A018() + 1;
    }

    return 0;
}

// offset: 0x1CC34 | func: 150
s32 dll_210_func_1CC34(Object* player, ObjFSA_Data *fsa, f32 arg2) {
    return 0;
}

// offset: 0x1CC4C | func: 151 | export: 7
Object *dll_210_get_vehicle(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->vehicle;
}

// offset: 0x1CC5C | func: 152 | export: 69
void dll_210_func_1CC5C(Object* player, s32 arg1) {
    Player_Data* objdata = player->data;

    if (arg1 != 0) {
        objdata->flags |= 0x200000;
    } else {
        objdata->flags &= ~0x200000;
    }
}

// offset: 0x1CC94 | func: 153 | export: 68
void dll_210_func_1CC94(Object* player) {
    Player_Data* objdata = player->data;
    objdata->flags &= ~2;
}

// offset: 0x1CCB0 | func: 154 | export: 50
s32 dll_210_func_1CCB0(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->unk87C;
}

// offset: 0x1CCC0 | func: 155 | export: 51
void dll_210_func_1CCC0(Object* player, s32 arg1) {
    dll_210_func_6DD8(player, player->data, arg1);
}

// offset: 0x1CD04 | func: 156 | export: 22
void dll_210_set_health(Object* player, s32 health) {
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
void dll_210_set_health_max(Object* player, s32 healthMax) {
    Player_Data* objdata = player->data;

    if (healthMax < 0) {
        healthMax = 0;
    } else if (healthMax > MAX_HEALTH) {
        healthMax = MAX_HEALTH;
    }

    objdata->stats->healthMax = healthMax;
}

// offset: 0x1CD6C | func: 158 | export: 24
void dll_210_add_health(Object* player, s32 amount) {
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
void dll_210_increase_health_max(Object* player, s32 amount) {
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
s8 dll_210_get_health(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->stats->health;
}

// offset: 0x1CDF8 | func: 161 | export: 27
s8 dll_210_get_health_max(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->stats->healthMax;
}

// offset: 0x1CE0C | func: 162 | export: 13
void dll_210_set_magic_max(Object* player, s32 magicMax) {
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
void dll_210_increase_magic_max(Object* player, s32 amount) {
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
s16 dll_210_get_magic_max(Object* player) {
    Player_Data* objdata;

    objdata = player->data;
    if (objdata->unk8BB == 0) {
        return 0;
    }
    return objdata->stats->magicMax;
}

// offset: 0x1CEB4 | func: 165 | export: 12
void dll_210_set_magic(Object* player, s32 amount) {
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
void dll_210_add_magic(Object* player, s32 amount) {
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
s16 dll_210_get_magic(Object* player) {
    Player_Data* objdata;

    objdata = player->data;
    if (objdata->unk8BB == 0) {
        return 0;
    }

    return objdata->stats->magic;
}

// offset: 0x1CFCC | func: 168 | export: 70
s8 dll_210_func_1CFCC(Object* player) {
    Player_Data* objdata = player->data;
    
    if (objdata->unk0.unk4.unk25C & 0x10) {
        return objdata->unk0.unk4.unk68.unk50[0];
    }

    return -1;
}

// offset: 0x1CFF4 | func: 169 | export: 62
void dll_210_func_1CFF4(Object* player, s16* arg1, s16* arg2) {
    Player_Data* objdata;

    objdata = player->data;
    *arg1 = objdata->unk82C * 10240.0f;
    *arg2 = objdata->unk830 * 14336.0f;
}

// offset: 0x1D04C | func: 170 | export: 18
void dll_210_set_scarabs(Object* player, s32 scarabs) {
    Player_Data* objdata = player->data;

    if (scarabs < 0) {
        scarabs = 0;
    } else if (scarabs > MAX_SCARABS) {
        scarabs = MAX_SCARABS;
    }

    objdata->stats->scarabs = scarabs;
}

// offset: 0x1D07C | func: 171 | export: 19
void dll_210_add_scarab(Object* player, s32 amount) {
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
u16 dll_210_get_scarabs(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->stats->scarabs;
}

// offset: 0x1D13C | func: 173 | export: 21
/**
  * Returns the largest Scarab size recently collected, and resets the recent Scarab record to 0.
  * 
  * Used to cause the Scarab UI to spin upon collection, etc.
  */
s8 dll_210_get_scarabs_largest_recently_collected(Object* player) {
    Player_Data* objdata = player->data;
    s8 previous;

    previous = objdata->stats->scarabsLargestRecent;
    objdata->stats->scarabsLargestRecent = 0;
    return previous;
}

// offset: 0x1D154 | func: 174 | export: 28
void dll_210_func_1D154(Object* player, s32 arg1) {
    Player_Data* objdata = player->data;
    objdata->unk8A9 = arg1 ? 4 : 2;
}

// offset: 0x1D178 | func: 175 | export: 29
void dll_210_func_1D178(Object* player, s32 arg1) {
    Player_Data* objdata = player->data;
    objdata->unk8A9 = arg1 ? 1 : 0;
}

// offset: 0x1D198 | func: 176 | export: 30
s32 dll_210_func_1D198(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->unk8A9 == 2;
}

// offset: 0x1D1B0 | func: 177 | export: 31
void dll_210_func_1D1B0(Object* player, s32 arg1) {
    Player_Data* objdata = player->data;
    objdata->unk8A9 = arg1;
}

// offset: 0x1D1C0 | func: 178 | export: 32
u8 dll_210_func_1D1C0(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->unk8A9;
}

// offset: 0x1D1D0 | func: 179 | export: 78
Object* dll_210_func_1D1D0(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->fishingnet;
}

// offset: 0x1D1E0 | func: 180 | export: 79
f32 dll_210_func_1D1E0(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->unk7FC;
}

// offset: 0x1D1F0 | func: 181 | export: 8
s32 dll_210_func_1D1F0(Object* player, Object** arg1) {
    Player_Data* objdata = player->data;
    *arg1 = objdata->unk708;
    return objdata->unk708 != NULL;
}

// offset: 0x1D210 | func: 182 | export: 9
void dll_210_func_1D210(Object* player, Object *arg1) {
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
s32 dll_210_func_1D288(Object* player, Object** arg1) {
    Player_Data* objdata = player->data;
    *arg1 = objdata->unk868;
    return objdata->unk868 != 0;
}

// offset: 0x1D2A8 | func: 184 | export: 11
s32 dll_210_func_1D2A8(Object* player, Object* arg1) {
    Player_Data* sp24;
    Object* var_v1;

    sp24 = player->data;
    if (arg1 != NULL) {
        sp24->unk868 = arg1;
        gDLL_18_objfsa->vtbl->set_anim_state(player, &sp24->unk0, PLAYER_ASTATE_Picking_Up);
    } else {
        var_v1 = sp24->unk868;
        if (var_v1 != NULL) {
            var_v1->unkE0 = 0;
            sp24->unk868 = NULL;
            sp24->unk870 = 0;
            gDLL_18_objfsa->vtbl->set_anim_state(player, &sp24->unk0, PLAYER_ASTATE_Standing);
        }
    }

    var_v1 = sp24->unk868;
    return var_v1 != NULL;
}

// offset: 0x1D368 | func: 185 | export: 36
u8 dll_210_func_1D368(Object* player, f32* arg1) {
    Player_Data* objdata = player->data;

    *arg1 = objdata->unk800;
    return objdata->unk8B7;
}

// offset: 0x1D380 | func: 186 | export: 37
void dll_210_func_1D380(Object* player, s32 arg1) {
    Player_Data* objdata = player->data;
    objdata->unk8B7 = arg1;
}

// offset: 0x1D390 | func: 187 | export: 38
/** Get Krazoa Spirit bit value (spirit index provided as mask, e.g. 4th spirit queried via 0x8) */
s32 dll_210_get_spirit_bits(Object* player, s32 mask) {
    Player_Data* objdata = player->data;
    return objdata->spirits & mask;
}

// offset: 0x1D3A4 | func: 188 | export: 39
/** Set Krazoa Spirit bit value (spirit index provided as mask, e.g. 4th spirit edited via 0x8) */
void dll_210_set_spirit_bits(Object* player, s32 mask, s32 value) {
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
s32 dll_210_func_1D40C(Object* player, u32 spellIndex) {
    Player_Data* objdata = player->data;
    if (spellIndex >= ARRAYCOUNT(_data_4E0)) {
        return 0;
    }
    return objdata->unk8BB & (1 << spellIndex);
}

// offset: 0x1D438 | func: 190 | export: 41
/** set_magic_spell_gamebit? */
void dll_210_func_1D438(Object* player, UNK_TYPE_32 spellIndex, UNK_TYPE_32 obtained) {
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
s32 dll_210_func_1D4C8(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->unk354.blinkState == BLINK_Animate;
}

// offset: 0x1D4E0 | func: 192 | export: 33
void dll_210_func_1D4E0(Object* player, s32 arg1) {
    Player_Data* objdata;

    objdata = player->data;
    if (arg1 != 0) {
        gDLL_18_objfsa->vtbl->set_anim_state(player, &objdata->unk0, PLAYER_ASTATE_68);
        objdata->flags |= 1;
    } else {
        gDLL_18_objfsa->vtbl->set_anim_state(player, &objdata->unk0, PLAYER_ASTATE_Standing);
        objdata->flags &= ~1;
    }
}

// offset: 0x1D588 | func: 193 | export: 35
s32 dll_210_func_1D588(s32 player) {
    return 1;
}

// offset: 0x1D598 | func: 194 | export: 34
s32 dll_210_func_1D598(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->flags & 1;
}

// offset: 0x1D5B0 | func: 195 | export: 42
u8 dll_210_func_1D5B0(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->unk8B8;
}

// offset: 0x1D5C0 | func: 196 | export: 43
/** is_swimming? */
int dll_210_func_1D5C0(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->unk0.animState == PLAYER_ASTATE_Swim_Treading_In_Place || 
           objdata->unk0.animState == PLAYER_ASTATE_Swim_Forward;
}

// offset: 0x1D5E8 | func: 197 | export: 47
u8 dll_210_func_1D5E8(Object* player, Object* pushblock, u8* arg2) {
    Player_Data* objdata = player->data;
    ObjFSA_Data* fsa = player->data;

    *arg2 = objdata->unk680.unk2E;
    return (fsa->animState == PLAYER_ASTATE_Push_Block_Away && objdata->unk680.unk28 == pushblock);
}

// offset: 0x1D620 | func: 198 | export: 60
s32 dll_210_func_1D620(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->unk0.unk4.unk25C & 0x10;
}

// offset: 0x1D638 | func: 199 | export: 61
void dll_210_func_1D638(Object* player, s32 arg1) {
    Player_Data* objdata = player->data;

    if (arg1 != 0) {
        objdata->flags |= 0x10;
        return;
    }
    objdata->flags &= ~0x10;
}

// offset: 0x1D668 | func: 200 | export: 58
void dll_210_func_1D668(Object* player, f32 arg1) {
    Player_Data* objdata = player->data;
    objdata->unk808 = arg1;
}

// offset: 0x1D680 | func: 201 | export: 59
void dll_210_func_1D680(Object* player, u8 arg1, f32 arg2, f32 arg3, Object *arg4) {
    Player_Data* objdata;

    objdata = player->data;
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
void dll_210_func_1D6E0(Object* player, Vec3f* arg1, SRT* arg2, UNK_TYPE_32 arg3) {
    Player_Data* objdata;

    objdata = player->data;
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
void *dll_210_func_1D754(Object* player) {
    Player_Data* objdata = player->data;
    objdata->unk854 = 0;
    return 0;
}

// offset: 0x1D768 | func: 204 | export: 53
Object *dll_210_func_1D768(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->unk0.target;
}

// offset: 0x1D778 | func: 205 | export: 54
HeadAnimation *dll_210_func_1D778(Object* player) {
    Player_Data* objdata = player->data;
    return &objdata->unk354;
}

// offset: 0x1D788 | func: 206 | export: 56
f32 dll_210_func_1D788(Object* player) {
    Player_Data* objdata = player->data;
    return objdata->unk0.unk278;
}

// offset: 0x1D798 | func: 207 | export: 55
void dll_210_func_1D798(Object* player, f32 arg1, void** arg2, s8* arg3, Vec3f** arg4) {
    Player_Data* objdata2 = player->data;

    *arg3 = 0x7F;
    *arg2 = objdata2->unk89C;
    *arg4 = &objdata2->unk39C;
}

// offset: 0x1D7C4 | func: 208 | export: 57
DLL27_Data *dll_210_func_1D7C4(Object* player) {
  Player_Data* objdata;
  objdata = player->data;
  return &objdata->unk0.unk4;
}

// offset: 0x1D7D4 | func: 209 | export: 72
void dll_210_func_1D7D4(Object* player, s16 arg1) {
    Player_Data* objdata = player->data;
    objdata->unk886 = arg1;
}

// offset: 0x1D7F0 | func: 210 | export: 73
void dll_210_func_1D7F0(s32 arg0, f32 arg1, f32 arg2) {
    _data_C[0] = arg1;
    _data_C[1] = arg2;
}

// offset: 0x1D820 | func: 211 | export: 74
s16 dll_210_func_1D820(s32 player) {
    s16 var_v1;

    if (_data_14 == 0) {
        var_v1 = _data_18;
    } else {
        var_v1 = -1;
    }
    return var_v1;
}

// offset: 0x1D85C | func: 212 | export: 75
s32 dll_210_func_1D85C(s32 player, s32 arg1) {
    _data_14 = arg1;
    return 0;
}

// offset: 0x1D880 | func: 213 | export: 77
//While aiming with the Projectile Spell
s32 dll_210_func_1D880(Object* player, s32* arg1, s32* arg2) {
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
void dll_210_func_1D8B8(Object* player) {
    Player_Data* objdata = player->data;

    objdata->unk8BE = 1;
    objdata->unk840 = -0.2f;
    objdata->unk844 = 0.0f;
}

// offset: 0x1D8EC | func: 215
void dll_210_func_1D8EC(Object* player, Player_Data* arg1, s32 arg2) {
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
static void dll_210_func_1DAB0(Object* player) {
    ObjSetup* temp_v0;

    temp_v0 = objAllocSetup(0x24, 0x43B);
    temp_v0->objId = 0x43B;
    temp_v0->quarterSize = 9;
    temp_v0->loadFlags = 2;
    temp_v0->byte6 = 0xFF;
    temp_v0->byte5 = 1;
    temp_v0->fadeDistance = 0xFF;
    temp_v0->x = player->srt.transl.f[0];
    temp_v0->y = player->srt.transl.f[1] + 15.0f;
    temp_v0->z = player->srt.transl.f[2];
    objSetupObject(temp_v0, 5U, -1, -1, player->parent);
}

// offset: 0x1DB6C | func: 217
void dll_210_func_1DB6C(Object* player, f32 arg1) {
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
void dll_210_func_1DC48(Object* player) {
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
Object *dll_210_func_1DD94(Object* player, s32 arg1) {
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
static void dll_210_func_1DE50(Object *player, UNK_TYPE_32 *arg1, s32 arg2) { }

// offset: 0x1DE64 | func: 221
static void dll_210_func_1DE64(UNK_TYPE_32 *player) { }
