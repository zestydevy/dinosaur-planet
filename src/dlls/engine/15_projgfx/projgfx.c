#include "common.h"
#include "dlls/engine/14_modgfx.h"
#include "dlls/engine/15_projgfx.h"
#include "sys/gfx/projgfx.h"
#include "sys/gfx/modgfx.h"
#include "sys/curves.h"
#include "game/objects/setups/41_InvHit.h"

typedef struct {
    DLTri* unk0;
    DLTri* unk4;
    u8 pad8[0xA8 - 0x8];
    Vtx_t* unkA8;
    Object* unkAC;
    Object* unkB0;
    Object* unkB4;
    Texture* unkB8;
    LightAction* unkBC;
    f32* unkC0;
    f32* unkC4;
    f32* unkC8;
    f32* unkCC;
    f32* unkD0;
    f32* unkD4;
    f32 unkD8;
    f32 unkDC;
    f32 unkE0;
    f32 unkE4;
    f32 unkE8;
    SRT unkEC;
    f32 unk104;
    f32 unk108;
    Vec3f unk10C;
    f32 unk118;
    s32 unk11C;
    s32 unk120;
    s32 unk124;
    s32 unk128;
    s16 unk12C;
    s16 unk12E;
    s16 unk130;
    s16 unk132;
    s16 unk134;
    s16 unk136;
    s16 unk138;
    s16 unk13A;
    s16 unk13C;
    s16 unk13E;
    s16 unk140;
    s16 unk142;
    s16 unk144;
    s16 unk146;
    s16 unk148; // maybe some sort of id?
    s16 unk14A;
    DLTri* unk14C;
    s8 unk150;
    s8 unk151;
    u8 unk152;
    u8 unk153;
    u8 unk154;
    u8 unk155;
    u8 unk156;
    u8 unk157;
    u8 unk158; // dll id / type
    u8 unk159;
    u8 unk15A;
    u8 unk15B;
    u8 unk15C;
} Projgfx_Bss0;

/*0x0*/ static u32 data_0[] = {
    0xfc121603, 0xfffffff8, 0xfc121603, 0xfffffff8
};
/*0x10*/ static u32 data_10[] = {
    0xef182c00, 0x03024000, 0xef182c00, 0x00112008, 0xef182c00, 0x00112230, 0xef182c00, 0x00112038, 
    0xef182c00, 0x00104240, 0xef182c00, 0x001041c8, 0xef182c00, 0x00104a50, 0xef182c00, 0x001049d8, 
    0xef182c00, 0xcb024000, 0xef182c00, 0xc8112008, 0xef182c00, 0xc8112230, 0xef182c00, 0xc8112038, 
    0xef182c00, 0xc8104240, 0xef182c00, 0xc81041c8, 0xef182c00, 0xc8104a50, 0xef182c00, 0xc81049d8
};
/*0x90*/ static u32 data_90[] = {
    0xef182c00, 0x03024000, 0xef182c00, 0x00112008, 0xef182c00, 0x00112230, 0xef182c00, 0x00112038, 
    0xef182c00, 0x00104340, 0xef182c00, 0x00104340, 0xef182c00, 0x00104b50, 0xef182c00, 0x00104b50, 
    0xef182c00, 0xcb024000, 0xef182c00, 0xc8112008, 0xef182c00, 0xc8112230, 0xef182c00, 0xc8112038, 
    0xef182c00, 0xc8104340, 0xef182c00, 0xc8104340, 0xef182c00, 0xc8104b50, 0xef182c00, 0xc8104b50
};
/*0x110*/ static u32 data_110[] = {
    0xfc41ffff, 0xfffff638, 0xfc41ffff, 0xfffff638
};
/*0x120*/ static u32 data_120[] = {
    0xef180c00, 0x03024000, 0xef180c00, 0x00112008, 0xef180c00, 0x00112230, 0xef180c00, 0x00112038, 
    0xef180c00, 0x00104240, 0xef180c00, 0x001041c8, 0xef180c00, 0x00104a50, 0xef180c00, 0x001049d8, 
    0xef180c00, 0xcb024000, 0xef180c00, 0xc8112008, 0xef180c00, 0xc8112230, 0xef180c00, 0xc8112038, 
    0xef180c00, 0xc8104240, 0xef180c00, 0xc81041c8, 0xef180c00, 0xc8104a50, 0xef180c00, 0xc81049d8
};
/*0x1A0*/ static u32 data_1A0[] = {
    0xfc121803, 0xff0fffff, 0xfc121803, 0xff0fffff
};
/*0x1B0*/ static u32 data_1B0[] = {
    0xef182c00, 0x00104240, 0xef182c00, 0x001041c8, 0xef182c00, 0x00104a50, 0xef182c00, 0x001049d8, 
    0xef182c00, 0x00104240, 0xef182c00, 0x001041c8, 0xef182c00, 0x00104a50, 0xef182c00, 0x001049d8, 
    0xef182c00, 0x00104240, 0xef182c00, 0x001041c8, 0xef182c00, 0x00104a50, 0xef182c00, 0x001049d8, 
    0xef182c00, 0x00104240, 0xef182c00, 0x001041c8, 0xef182c00, 0x00104a50, 0xef182c00, 0x001049d8
};
/*0x230*/ static u32 data_230[] = {
    0xfc41c683, 0xff8fffff, 0xfc41c683, 0xff8fffff
};
/*0x240*/ static u32 data_240[] = {
    0xef080c00, 0x0c184240, 0xef080c00, 0x005461c8, 0xef080c00, 0x00546a70, 0xef080c00, 0x005469f8, 
    0xef080c00, 0x00504240, 0xef080c00, 0x005041c8, 0xef080c00, 0x00504a50, 0xef080c00, 0x005049d8, 
    0xef080c00, 0x0c184240, 0xef080c00, 0x005461c8, 0xef080c00, 0x00546a70, 0xef080c00, 0x005469f8, 
    0xef080c00, 0x00504240, 0xef080c00, 0x005041c8, 0xef080c00, 0x00504a50, 0xef080c00, 0x005049d8
};
/*0x2C0*/ static u32 data_2C0[] = {
    0xfc12160b, 0xfffffff8, 0xfc12160b, 0xfffffff8
};
/*0x2D0*/ static u32 data_2D0[] = {
    0xef182c00, 0x03024000, 0xef182c00, 0x00112008, 0xef182c00, 0x00112230, 0xef182c00, 0x00112038, 
    0xef182c00, 0x00104240, 0xef182c00, 0x001041c8, 0xef182c00, 0x00104a50, 0xef182c00, 0x001049d8
};
/*0x310*/ static u32 data_310[] = {
    0xfc45ffff, 0xfffff638, 0xfc45ffff, 0xfffff638
};
/*0x320*/ static u32 data_320[] = {
    0xef180c00, 0x03024000, 0xef180c00, 0x00112008, 0xef180c00, 0x00112230, 0xef180c00, 0x00112038, 
    0xef180c00, 0x00104240, 0xef180c00, 0x001041c8, 0xef180c00, 0x00104a50, 0xef180c00, 0x001049d8
};
/*0x360*/ static u32 data_360[] = {
    0xfc12166b, 0xf0fffe38, 0xfc12166b, 0xf0fffe38
};
/*0x370*/ static u32 data_370[] = {
    0xef182c00, 0x03024000, 0xef182c00, 0x00112008, 0xef182c00, 0x00112230, 0xef182c00, 0x00112038, 
    0xef182c00, 0x00104240, 0xef182c00, 0x001041c8, 0xef182c00, 0x00104a50, 0xef182c00, 0x001049d8
};
/*0x3B0*/ static u32 data_3B0[] = {
    0xfc35ffff, 0x4ffc7638, 0xfc35ffff, 0x4ffc7638
};
/*0x3C0*/ static u32 data_3C0[] = {
    0xef180c00, 0x03024000, 0xef180c00, 0x00112008, 0xef180c00, 0x00112230, 0xef180c00, 0x00112038, 
    0xef180c00, 0x00104240, 0xef180c00, 0x001041c8, 0xef180c00, 0x00104a50, 0xef180c00, 0x001049d8
};
/*0x400*/ static u32 data_400[] = {
    0xfc26a04d, 0x11409249, 0xfc26a004, 0x1f0c93ff
};
/*0x410*/ static u32 data_410[] = {
    0xef192c00, 0x03024000, 0xef192c00, 0x00112008, 0xef192c00, 0x00112230, 0xef192c00, 0x00112038, 
    0xef192c00, 0x00104240, 0xef192c00, 0x001041c8, 0xef192c00, 0x00104a50, 0xef192c00, 0x001049d8, 
    0xef192c00, 0xcb024000, 0xef192c00, 0xc8112008, 0xef192c00, 0xc8112230, 0xef192c00, 0xc8112038, 
    0xef192c00, 0xc8104240, 0xef192c00, 0xc81041c8, 0xef192c00, 0xc8104a50, 0xef192c00, 0xc81049d8
};
/*0x490*/ static u32 data_490[] = {
    0xfc22aa04, 0x1f0c93ff, 0xfc22aa04, 0x1f0c93ff
};
/*0x4A0*/ static u32 data_4A0[] = {
    0xef182c00, 0x03024000, 0xef182c00, 0x00112008, 0xef182c00, 0x00112230, 0xef182c00, 0x00112038, 
    0xef182c00, 0x00104240, 0xef182c00, 0x001041c8, 0xef182c00, 0x00104a50, 0xef182c00, 0x001049d8, 
    0xef182c00, 0xcb024000, 0xef182c00, 0xc8112008, 0xef182c00, 0xc8112230, 0xef182c00, 0xc8112038, 
    0xef182c00, 0xc8104240, 0xef182c00, 0xc81041c8, 0xef182c00, 0xc8104a50, 0xef182c00, 0xc81049d8
};
/*0x520*/ static u32 data_520[] = {
    0xfc22aa04, 0x1f1093ff, 0xfc22aa04, 0x1f1093ff
};
/*0x530*/ static u32 data_530[] = {
    0xfc25a804, 0x1f0c93ff, 0xfc25a804, 0x1f0c93ff
};
/*0x540*/ static u32 data_540[] = {
    0xfc25a803, 0x1f0c93ff, 0xfc25a803, 0x1f0c93ff
};
/*0x550*/ static u32 data_550[] = {
    0xfc119623, 0xff2fffff, 0xfc1196ac, 0xf0fffe38
};
/*0x560*/ static u32 data_560[] = {
    0xfc367ea0, 0x5f0ef3ff, 0xfc367ea0, 0x5f0ef3ff
};
/*0x570*/ static u32 data_570[] = {
    0xef082c00, 0x00504240, 0xef082c00, 0x005041c8, 0xef082c00, 0x00553078, 0xef082c00, 0x005045d8, 
    0xef082c00, 0x00504240, 0xef082c00, 0x005041c8, 0xef082c00, 0x00553078, 0xef082c00, 0x005045d8, 
    0xef182c00, 0xc8104240, 0xef182c00, 0xc81041c8, 0xef182c00, 0xc8113078, 0xef182c00, 0xc81045d8, 
    0xef182c00, 0xc8104240, 0xef182c00, 0xc81041c8, 0xef182c00, 0xc81045f8, 0xef182c00, 0xc81045d8
};
/*0x5F0*/ static u32 data_5F0[] = {
    0xef080c00, 0x00504240, 0xef080c00, 0x005041c8, 0xef080c00, 0x00553078, 0xef080c00, 0x005045d8, 
    0xef080c00, 0x00504240, 0xef080c00, 0x005041c8, 0xef080c00, 0x00553078, 0xef080c00, 0x005045d8, 
    0xef180c00, 0xc8104240, 0xef180c00, 0xc81041c8, 0xef180c00, 0xc8113078, 0xef180c00, 0xc81045d8, 
    0xef180c00, 0xc8104240, 0xef180c00, 0xc81041c8, 0xef180c00, 0xc81045f8, 0xef180c00, 0xc81045d8
};
/*0x670*/ static u32 data_670[] = {
    0xef082c80, 0x00504240, 0xef082c80, 0x005041c8, 0xef082c80, 0x00553078, 0xef082c80, 0x00504b50, 
    0xef082c80, 0x00504240, 0xef082c80, 0x005041c8, 0xef082c80, 0x00553078, 0xef082c80, 0x00504b50, 
    0xef182c80, 0xc8104240, 0xef182c80, 0xc81041c8, 0xef182c80, 0xc8113078, 0xef182c80, 0xc8104b50, 
    0xef182c80, 0xc8104240, 0xef182c80, 0xc81041c8, 0xef182c80, 0xc81045f8, 0xef182c80, 0xc8104b50
};
/*0x6F0*/ static u32 data_6F0[] = {
    0xfc22aa04, 0x1f0c93ff, 0xfc22aa04, 0x1f0c93ff
};
/*0x700*/ static u32 data_700[] = {
    0xef182c00, 0x00104240, 0xef182c00, 0x001041c8, 0xef182c00, 0x00113078, 0xef182c00, 0x001045d8, 
    0xef182c00, 0x00104240, 0xef182c00, 0x001041c8, 0xef182c00, 0x001045f8, 0xef182c00, 0x001045d8, 
    0xef182c00, 0xc8104240, 0xef182c00, 0xc81041c8, 0xef182c00, 0xc8113078, 0xef182c00, 0xc81045d8, 
    0xef182c00, 0xc8104240, 0xef182c00, 0xc81041c8, 0xef182c00, 0xc81045f8, 0xef182c00, 0xc81045d8
};
/*0x780*/ static u32 data_780[] = {
    0xef180c00, 0x00104240, 0xef180c00, 0x001041c8, 0xef180c00, 0x00113078, 0xef180c00, 0x001045d8, 
    0xef180c00, 0x00104240, 0xef180c00, 0x001041c8, 0xef180c00, 0x001045f8, 0xef180c00, 0x001045d8, 
    0xef180c00, 0xc8104240, 0xef180c00, 0xc81041c8, 0xef180c00, 0xc8113078, 0xef180c00, 0xc81045d8, 
    0xef180c00, 0xc8104240, 0xef180c00, 0xc81041c8, 0xef180c00, 0xc81045f8, 0xef180c00, 0xc81045d8
};
/*0x800*/ static u32 data_800[] = {
    0xfc121603, 0xfffffff8, 0xfc121603, 0xfffffff8
};
/*0x810*/ static u32 data_810[] = {
    0xef182c00, 0x00112e10, 0xef182c00, 0x00112d18, 0xef182c00, 0x00112e10, 0xef182c00, 0x00112d18, 
    0xef182c00, 0x00104e50, 0xef182c00, 0x00104dd8, 0xef182c00, 0x00104e50, 0xef182c00, 0x00104dd8, 
    0xef182c00, 0xc8112e10, 0xef182c00, 0xc8112d18, 0xef182c00, 0xc8112e10, 0xef182c00, 0xc8112d18, 
    0xef182c00, 0xc8104e50, 0xef182c00, 0xc8104dd8, 0xef182c00, 0xc8104e50, 0xef182c00, 0xc8104dd8
};
/*0x890*/ static u32 data_890[] = {
    0xfc121603, 0xfffffff8, 0xfc121603, 0xfffffff8
};
/*0x8A0*/ static u32 data_8A0[] = {
    0xef182c00, 0x00104240, 0xef182c00, 0x001041c8, 0xef182c00, 0x00111338, 0xef182c00, 0x00111038, 
    0xef182c00, 0x00104240, 0xef182c00, 0x001041c8, 0xef182c00, 0x00111338, 0xef182c00, 0x00111038, 
    0xef182c00, 0xc8104240, 0xef182c00, 0xc81041c8, 0xef182c00, 0xc8111338, 0xef182c00, 0xc8111038, 
    0xef182c00, 0xc8104240, 0xef182c00, 0xc81041c8, 0xef182c00, 0xc8111338, 0xef182c00, 0xc8111038
};
/*0x920*/ static u32 data_920[] = {
    0xef182c00, 0xc8104240, 0xef182c00, 0xc81041c8, 0xef182c00, 0xc8113078, 0xef182c00, 0xc8105858, 
    0xef182c00, 0xc8104240, 0xef182c00, 0xc81041c8, 0xef182c00, 0xc8113078, 0xef182c00, 0xc8105858
};
/*0x960*/ static u32 data_960[] = {
    0xfc121803, 0xff0fffff, 0xfc121803, 0xff0fffff
};
/*0x970*/ static u32 data_970[] = {
    0xef182c00, 0x00104e50, 0xef182c00, 0x00104dd8, 0xef182c00, 0x00104e50, 0xef182c00, 0x00104dd8, 
    0xef182c00, 0x00104b50, 0xef182c00, 0x00104b50, 0xef182c00, 0x00104b50, 0xef182c00, 0x00104b50, 
    0xef182c00, 0x00104e50, 0xef182c00, 0x00104dd8, 0xef182c00, 0x00104e50, 0xef182c00, 0x00104dd8, 
    0xef182c00, 0x00104b50, 0xef182c00, 0x00104b50, 0xef182c00, 0x00104b50, 0xef182c00, 0x00104b50
};
/*0x9F0*/ static u32 data_9F0[] = {
    0xfc26a004, 0x1f1093ff, 0xfc26a004, 0x1f1093ff
};
/*0xA00*/ static u32 data_A00[] = {
    0xef192c00, 0x00104e50, 0xef192c00, 0x00104dd8, 0xef192c00, 0x00104e50, 0xef192c00, 0x00104dd8, 
    0xef192c00, 0x00104a50, 0xef192c00, 0x001049d8, 0xef192c00, 0x00104a50, 0xef192c00, 0x001049d8, 
    0xef192c00, 0x00104e50, 0xef192c00, 0x00104dd8, 0xef192c00, 0x00104e50, 0xef192c00, 0x00104dd8, 
    0xef192c00, 0x00104a50, 0xef192c00, 0x001049d8, 0xef192c00, 0x00104a50, 0xef192c00, 0x001049d8
};
/*0xA80*/ static u32 data_A80[] = {
    0xfc121603, 0xff0fffff, 0xfc121603, 0xff0fffff
};
/*0xA90*/ static u32 data_A90[] = {
    0xef182c00, 0x03024000, 0xef182c00, 0x00112248, 0xef182c00, 0x00112230, 0xef182c00, 0x00112278, 
    0xef182c00, 0x00104240, 0xef182c00, 0x001041c8, 0xef182c00, 0x00104a50, 0xef182c00, 0x001049d8, 
    0xef182c00, 0xcb024000, 0xef182c00, 0xc8112248, 0xef182c00, 0xc8112230, 0xef182c00, 0xc8112278, 
    0xef182c00, 0xc8104240, 0xef182c00, 0xc81041c8, 0xef182c00, 0xc8104a50, 0xef182c00, 0xc81049d8
};
/*0xB10*/ static u32 data_B10[] = {
    0xfc26a004, 0x1f0c93ff, 0xfc26a004, 0x1f0c93ff
};
/*0xB20*/ static u32 data_B20[] = {
    0xef192c00, 0x03024000, 0xef192c00, 0x00112248, 0xef192c00, 0x00112230, 0xef192c00, 0x00112278, 
    0xef192c00, 0x00104240, 0xef192c00, 0x001041c8, 0xef192c00, 0x00104a50, 0xef192c00, 0x001049d8, 
    0xef192c00, 0xcb024000, 0xef192c00, 0xc8112248, 0xef192c00, 0xc8112230, 0xef192c00, 0xc8112278, 
    0xef192c00, 0xc8104240, 0xef192c00, 0xc81041c8, 0xef192c00, 0xc8104a50, 0xef192c00, 0xc81049d8
};
/*0xBA0*/ static u32 data_BA0[] = {
    0xfc55fe04, 0x1ffcfdfe, 0xfc55fe04, 0x1ffcfdfe
};
/*0xBB0*/ static u32 data_BB0[] = {
    0xef182c00, 0x03024000, 0xef182c00, 0x00112008, 0xef182c00, 0x00112230, 0xef182c00, 0x00112038, 
    0xef182c00, 0x00104240, 0xef182c00, 0x001041c8, 0xef182c00, 0x00104a50, 0xef182c00, 0x001049d8, 
    0xef182c00, 0x03024000, 0xef182c00, 0x00112008, 0xef182c00, 0x00112230, 0xef182c00, 0x00112038, 
    0xef182c00, 0x00104240, 0xef182c00, 0x001041c8, 0xef182c00, 0x00104a50, 0xef182c00, 0x001049d8
};
/*0xC30*/ static u32 data_C30 = (u32)&data_0;
/*0xC34*/ static u32 data_C34[] = {
    (u32)&data_10, 0x0000000f, 0x00000000
};
/*0xC40*/ static u32 data_C40 = (u32)&data_1A0;
/*0xC44*/ static u32 data_C44[] = {
    (u32)&data_1B0, 0x00000007, 0x00000004
};
/*0xC50*/ static u32 data_C50 = (u32)&data_2C0;
/*0xC54*/ static u32 data_C54[] = {
    (u32)&data_2D0, 0x00000007, 0x00000000
};
/*0xC60*/ static u32 data_C60 = (u32)&data_360;
/*0xC64*/ static u32 data_C64[] = {
    (u32)&data_370, 0x00000007, 0x00000000
};
/*0xC70*/ static u32 data_C70 = (u32)&data_490;
/*0xC74*/ static u32 data_C74[] = {
    (u32)&data_4A0, 0x0000000f, 0x00000000
};
/*0xC80*/ static u32 data_C80 = (u32)&data_520;
/*0xC84*/ static u32 data_C84[] = {
    (u32)&data_4A0, 0x00000007, 0x00000004
};
/*0xC90*/ static u32 data_C90 = (u32)&data_530;
/*0xC94*/ static u32 data_C94[] = {
    (u32)&data_4A0, 0x00000007, 0x00000000
};
/*0xCA0*/ static u32 data_CA0 = (u32)&data_540;
/*0xCA4*/ static u32 data_CA4[] = {
    (u32)&data_4A0, 0x00000007, 0x00000000
};
/*0xCB0*/ static u32 data_CB0 = (u32)&data_800;
/*0xCB4*/ static u32 data_CB4[] = {
    (u32)&data_810, 0x0000000f, 0x00000002
};
/*0xCC0*/ static u32 data_CC0 = (u32)&data_800;
/*0xCC4*/ static u32 data_CC4[] = {
    (u32)&data_810, 0x0000000f, 0x00000002
};
/*0xCD0*/ static u32 data_CD0 = (u32)&data_800;
/*0xCD4*/ static u32 data_CD4[] = {
    (u32)&data_810, 0x0000000f, 0x00000002
};
/*0xCE0*/ static u32 data_CE0 = (u32)&data_800;
/*0xCE4*/ static u32 data_CE4[] = {
    (u32)&data_810, 0x0000000f, 0x00000002
};
/*0xCF0*/ static u32 data_CF0 = (u32)&data_490;
/*0xCF4*/ static u32 data_CF4[] = {
    (u32)&data_810, 0x0000000f, 0x00000002
};
/*0xD00*/ static u32 data_D00 = (u32)&data_520;
/*0xD04*/ static u32 data_D04[] = {
    (u32)&data_810, 0x0000000f, 0x00000006
};
/*0xD10*/ static u32 data_D10 = (u32)&data_530;
/*0xD14*/ static u32 data_D14[] = {
    (u32)&data_810, 0x0000000f, 0x00000002
};
/*0xD20*/ static u32 data_D20 = (u32)&data_540;
/*0xD24*/ static u32 data_D24[] = {
    (u32)&data_810, 0x0000000f, 0x00000002
};
/*0xD30*/ static u32 data_D30 = (u32)&data_890;
/*0xD34*/ static u32 data_D34[] = {
    (u32)&data_8A0, 0x0000000f, 0x00000000
};
/*0xD40*/ static u32 data_D40 = (u32)&data_890;
/*0xD44*/ static u32 data_D44[] = {
    (u32)&data_8A0, 0x0000000f, 0x00000000
};
/*0xD50*/ static u32 data_D50 = (u32)&data_890;
/*0xD54*/ static u32 data_D54[] = {
    (u32)&data_8A0, 0x0000000f, 0x00000000
};
/*0xD60*/ static u32 data_D60 = (u32)&data_890;
/*0xD64*/ static u32 data_D64[] = {
    (u32)&data_8A0, 0x0000000f, 0x00000000
};
/*0xD70*/ static u32 data_D70 = (u32)&data_490;
/*0xD74*/ static u32 data_D74[] = {
    (u32)&data_920, 0x00000007, 0x00000000
};
/*0xD80*/ static u32 data_D80 = (u32)&data_520;
/*0xD84*/ static u32 data_D84[] = {
    (u32)&data_920, 0x00000007, 0x00000004
};
/*0xD90*/ static u32 data_D90 = (u32)&data_530;
/*0xD94*/ static u32 data_D94[] = {
    (u32)&data_920, 0x00000007, 0x00000000
};
/*0xDA0*/ static u32 data_DA0 = (u32)&data_540;
/*0xDA4*/ static u32 data_DA4[] = {
    (u32)&data_920, 0x00000007, 0x00000000
};
/*0xDB0*/ static u32 data_DB0 = (u32)&data_A80;
/*0xDB4*/ static u32 data_DB4[] = {
    (u32)&data_A90, 0x0000000f, 0x00000000
};
/*0xDC0*/ static u32 data_DC0 = (u32)&data_1A0;
/*0xDC4*/ static u32 data_DC4[] = {
    (u32)&data_A90, 0x0000000f, 0x00000004
};
/*0xDD0*/ static u32 data_DD0 = (u32)&data_2C0;
/*0xDD4*/ static u32 data_DD4[] = {
    (u32)&data_A90, 0x0000000f, 0x00000000
};
/*0xDE0*/ static u32 data_DE0 = (u32)&data_360;
/*0xDE4*/ static u32 data_DE4[] = {
    (u32)&data_A90, 0x0000000f, 0x00000000
};
/*0xDF0*/ static u32 data_DF0 = (u32)&data_490;
/*0xDF4*/ static u32 data_DF4[] = {
    (u32)&data_A90, 0x0000000f, 0x00000000
};
/*0xE00*/ static u32 data_E00 = (u32)&data_520;
/*0xE04*/ static u32 data_E04[] = {
    (u32)&data_A90, 0x0000000f, 0x00000004
};
/*0xE10*/ static u32 data_E10 = (u32)&data_530;
/*0xE14*/ static u32 data_E14[] = {
    (u32)&data_A90, 0x0000000f, 0x00000000
};
/*0xE20*/ static u32 data_E20 = (u32)&data_540;
/*0xE24*/ static u32 data_E24[] = {
    (u32)&data_A90, 0x0000000f, 0x00000000
};
/*0xE30*/ static u32 data_E30 = (u32)&data_400;
/*0xE34*/ static u32 data_E34[] = {
    (u32)&data_410, 0x0000000f, 0x00000000
};
/*0xE40*/ static u32 data_E40 = (u32)&data_B10;
/*0xE44*/ static u32 data_E44[] = {
    (u32)&data_B20, 0x00000007, 0x00000000
};
/*0xE50*/ static u32 data_E50 = (u32)&data_960;
/*0xE54*/ static u32 data_E54[] = {
    (u32)&data_970, 0x00000007, 0x00000002
};
/*0xE60*/ static u32 data_E60 = (u32)&data_9F0;
/*0xE64*/ static u32 data_E64[] = {
    (u32)&data_A00, 0x00000007, 0x00000002
};
/*0xE70*/ static u32 data_E70 = (u32)&data_BA0;
/*0xE74*/ static u32 data_E74[] = {
    (u32)&data_BB0, 0x0000000b, 0x00000000
};
/*0xE80*/ static u32 data_E80 = (u32)&data_0;
/*0xE84*/ static u32 data_E84[] = {
    (u32)&data_90, 0x0000000f, 0x00000000
};
/*0xE90*/ static u32 data_E90 = (u32)&data_110;
/*0xE94*/ static u32 data_E94[] = {
    (u32)&data_120, 0x0000000f, 0x00000000
};
/*0xEA0*/ static u32 data_EA0 = (u32)&data_230;
/*0xEA4*/ static u32 data_EA4[] = {
    (u32)&data_240, 0x00000007, 0x00000004
};
/*0xEB0*/ static u32 data_EB0 = (u32)&data_310;
/*0xEB4*/ static u32 data_EB4[] = {
    (u32)&data_320, 0x00000007, 0x00000000
};
/*0xEC0*/ static u32 data_EC0 = (u32)&data_3B0;
/*0xEC4*/ static u32 data_EC4[] = {
    (u32)&data_3C0, 0x00000007, 0x00000000
};
/*0xED0*/ static u32 data_ED0 = (u32)&data_110;
/*0xED4*/ static u32 data_ED4[] = {
    (u32)&data_120, 0x0000000f, 0x00000000
};
/*0xEE0*/ static u32 data_EE0 = (u32)&data_230;
/*0xEE4*/ static u32 data_EE4[] = {
    (u32)&data_240, 0x00000007, 0x00000004
};
/*0xEF0*/ static u32 data_EF0 = (u32)&data_310;
/*0xEF4*/ static u32 data_EF4[] = {
    (u32)&data_320, 0x00000007, 0x00000000
};
/*0xF00*/ static u32 data_F00 = (u32)&data_3B0;
/*0xF04*/ static u32 data_F04[] = {
    (u32)&data_3C0, 0x00000007, 0x00000000
};
/*0xF10*/ static u32 data_F10 = (u32)&data_550;
/*0xF14*/ static u32 data_F14[] = {
    (u32)&data_570, 0x0000000f, 0x00000000
};
/*0xF20*/ static u32 data_F20 = (u32)&data_6F0;
/*0xF24*/ static u32 data_F24[] = {
    (u32)&data_700, 0x0000000f, 0x00000000
};
/*0xF30*/ static u32 data_F30 = (u32)&data_550;
/*0xF34*/ static u32 data_F34[] = {
    (u32)&data_5F0, 0x0000000f, 0x00000000
};
/*0xF40*/ static u32 data_F40 = (u32)&data_6F0;
/*0xF44*/ static u32 data_F44[] = {
    (u32)&data_780, 0x0000000f, 0x00000000
};
/*0xF50*/ static u32 data_F50 = (u32)&data_560;
/*0xF54*/ static u32 data_F54[] = {
    (u32)&data_570, 0x0000000f, 0x00000000
};
/*0xF60*/ static u32 data_F60 = (u32)&data_560;
/*0xF64*/ static u32 data_F64[] = {
    (u32)&data_670, 0x0000000f, 0x00000000, 0xf5101000, 0x00014050, 0xf2000000, 0x0007c07c, 0xf5100900, 
    0x01010441, 0xf2000000, 0x0103c03c, 0xf5100540, 0x0200c832, 0xf2000000, 0x0201c01c, 0xf5100350, 
    0x03008c23, 0xf2000000, 0x0300c00c, 0xf5101000, 0x00080050, 0xf2000000, 0x0007c07c, 0xf5100900, 
    0x01080441, 0xf2000000, 0x0103c03c, 0xf5100540, 0x02080832, 0xf2000000, 0x0201c01c, 0xf5100350, 
    0x03080c23, 0xf2000000, 0x0300c00c, 0xf5101000, 0x00014200, 0xf2000000, 0x0007c07c, 0xf5100900, 
    0x01010601, 0xf2000000, 0x0103c03c, 0xf5100540, 0x0200ca02, 0xf2000000, 0x0201c01c, 0xf5100350, 
    0x03008e03, 0xf2000000, 0x0300c00c, 0xf5100400, 0x00018050, 0xf2000000, 0x0007c07c, 0xf5100280, 
    0x01414441, 0xf2000000, 0x0103c03c, 0xf51002a0, 0x02810832, 0xf2000000, 0x0201c01c, 0xf51002a8, 
    0x03c0cc23, 0xf2000000, 0x0300c00c, 0xf5100400, 0x00080050, 0xf2000000, 0x0007c07c, 0xf5100280, 
    0x01480441, 0xf2000000, 0x0103c03c, 0xf51002a0, 0x02880832, 0xf2000000, 0x0201c01c, 0xf51002a8, 
    0x03c80c23, 0xf2000000, 0x0300c00c, 0xf5100400, 0x00018200, 0xf2000000, 0x0007c07c, 0xf5100280, 
    0x01414601, 0xf2000000, 0x0103c03c, 0xf51002a0, 0x02810a02, 0xf2000000, 0x0201c01c, 0xf51002a8, 
    0x03c0ce03, 0xf2000000, 0x0300c00c, 0xf5180800, 0x00010040, 0xf5180440, 0x0100c431, 0xf5180250, 
    0x02008822, 0xf5180254, 0x03008822, 0xf2000000, 0x0003c03c, 0xf2000000, 0x0001c01c, 0xf2000000, 
    0x0000c00c, 0xf2000000, 0x0000c00c, 0x00040500, 0x05010105, 0x06010602, 0x02060702, 0x07030307, 
    0x04030400, 0x9696ffc8, 0x96ff96ff, 0x96ffff96, 0xff969600
};
/*0x1158*/ static u8 data_1158[] = {
    0, 1, 3, 0, 3, 2,
    0, 1, 3, 0, 3, 2,
    0, 1, 5, 0, 5, 4,
    2, 3, 7, 2, 7, 6,
    0, 3, 4, 0, 4, 1,
    1, 4, 5, 1, 5, 2,
    2, 5, 3, 2, 3, 0,
    0, 4, 3, 0, 3, 1,
    1, 3, 6, 1, 6, 2,
    2, 6, 7, 2, 7, 3,
    3, 7, 4, 3, 4, 0,
    0, 6, 7, 0, 7, 1,
    1, 7, 8, 1, 8, 2,
    2, 8, 9, 2, 9, 3,
    3, 9, 10, 3, 10, 4,
    4, 10, 11, 4, 11, 5,
    5, 11, 6, 5, 6, 0,
    0, 1, 5, 0, 5, 4,
    2, 3, 7, 2, 7, 6
};
/*0x11CC*/ static u8 data_11CC[] = { 2, 2, 4, 6, 8, 12, 4, 0 };
/*0x11D4*/ static u8 data_11D4[] = { 0, 2, 4, 8, 14, 22, 4, 0 };
/*0x11DC*/ static f32 data_11DC[] = {
    -1.0f, 0.0f, 0.0f,
    1.0f, 0.0f, 0.0f,
    0.0f, -1.0f, 0.0f,
    0.0f, 1.0f, 0.0f,
    -1.0f, 0.0f, 0.0f,
    1.0f, 0.0f, 0.0f,
    0.0f, -1.0f, 0.0f,
    0.0f, 1.0f, 0.0f,
    -0.433f, -0.25f, 0.0f,
    0.433f, -0.25f, 0.0f,
    0.0f, 1.0f, 0.0f,
    -0.707f, -0.707f, 0.0f,
    0.707f, -0.707f, 0.0f,
    0.707f, 0.707f, 0.0f,
    -0.707f, 0.707f, 0.0f,
    0.0f, -1.0f, 0.0f,
    0.866f, -0.5f, 0.0f,
    0.866f, 0.5f, 0.0f,
    0.0f, 1.0f, 0.0f,
    -0.866f, 0.5f, 0.0f,
    -0.866f, -0.5f, 0.0f,
    -1.0f, 0.0f, 0.0f,
    1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, -1.0f,
    0.0f, 0.0f, 1.0f,
};
/*0x1308*/ static u8 data_1308[] = { 2, 2, 4, 3, 4, 6, 4, 0 };
/*0x1310*/ static u8 data_1310[] = { 0, 2, 4, 8, 11, 15, 21, 0, 0, 0, 0, 0 };
/*0x131C*/ static u8 data_131C = 0; // @bug: should be s16
/*0x1320*/ static u8 data_1320 = 0;
/*0x1324*/ static u8 data_1324 = 0;
/*0x1328*/ static u8 data_1328 = 0;
/*0x132C*/ static u32 data_132C = 0;

/*0x0*/ static Projgfx_Bss0 *bss_0[30];

static void projgfx_func_344C(u8 arg0, s32 arg1);
static void projgfx_func_3BC8(f32* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4, f32* arg5, f32* arg6, f32* arg7, f32* arg8, s32 arg9);
static s32 projgfx_func_3B60(void);
static void projgfx_func_3774(Projgfx_Bss0* arg0, s32 arg1, SRT* arg2);

// offset: 0x0 | ctor
void projgfx_ctor(void* dll) {
    s32 i;
    for (i = 0; i < ARRAYCOUNT_S(bss_0); i++) {
        bss_0[i] = NULL;
    }
}

// offset: 0x50 | dtor
void projgfx_dtor(void* dll) {
    projgfx_func_344C(0, 1);
}

// offset: 0x98 | func: 0 | export: 0
void projgfx_Func0(void) {
    s32 i;

    projgfx_func_344C(0, 1);
    for (i = 0; i < ARRAYCOUNT_S(bss_0); i++) {
        bss_0[i] = NULL;
    }
}

// offset: 0x114 | func: 1 | export: 1
s16 projgfx_Func1(ProjgfxStruct* arg0, Object* arg1, UNK_TYPE_32 arg2) {
    u32 temp_v1_2;
    s32 sp120;
    s32 sp11C;
    DLTri* var_v1;
    Vtx_t* var_s0_2;
    f32 var_fs0;
    f32 var_fs1;
    f32 var_fs2;
    s16 sp106;
    s16 sp104;
    s16 sp102;
    s16 sp100;
    s32 temp_fp;
    s32 spF8;
    s32 temp_v0;
    s32 var_s1_i;
    s32 var_a0;
    s32 var_a1;
    s32 var_s0;
    SRT spCC;
    s32 var_s2;
    s32 var_s4;
    s32 temp_v1;
    s32 var_v0;
    s32 var_a3;
    f32 spA0[6] = { -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };
    f32 sp94[3];

    temp_v0 = projgfx_func_3B60();
    if (temp_v0 == -1) {
        STUBBED_PRINTF("no free magic effects\n");
        return -1;
    }
    data_132C++;
    bss_0[temp_v0] = NULL;
    bss_0[temp_v0] = mmAlloc(sizeof(Projgfx_Bss0), ALLOC_TAG_PROJGFX_COL, ALLOC_NAME("pgfx:mlist"));
    if (bss_0[temp_v0] == NULL) {
        STUBBED_PRINTF("warning in projgfx dll no spare memory available\n");
        return -1;
    }

    data_131C++;
    if (data_131C > 20000) {
        data_131C = 0;
    }

    bss_0[temp_v0]->unk148 = data_131C;
    bss_0[temp_v0]->unkB0 = arg0->unk0;
    bss_0[temp_v0]->unkB4 = arg1;
    bss_0[temp_v0]->unk15C = arg0->unk78;
    bss_0[temp_v0]->unk124 = arg0->unk48;
    bss_0[temp_v0]->unk128 = arg0->unk4C;
    bss_0[temp_v0]->unkEC.transl.x = arg0->unk4.transl.x;
    bss_0[temp_v0]->unkEC.transl.f[1] = arg0->unk4.transl.f[1];
    bss_0[temp_v0]->unkEC.transl.f[2] = arg0->unk4.transl.f[2];
    bss_0[temp_v0]->unkEC.scale = arg0->unk4.scale;
    bss_0[temp_v0]->unkEC.roll = arg0->unk4.roll;
    bss_0[temp_v0]->unkEC.pitch = arg0->unk4.pitch;
    bss_0[temp_v0]->unkEC.yaw = arg0->unk4.yaw;
    bss_0[temp_v0]->unk10C.x = arg0->unk20.x;
    bss_0[temp_v0]->unk10C.f[1] = arg0->unk20.f[1];
    bss_0[temp_v0]->unk10C.f[2] = arg0->unk20.f[2];
    bss_0[temp_v0]->unk134 = arg0->unk54;
    bss_0[temp_v0]->unk136 = arg0->unk56;
    bss_0[temp_v0]->unk138 = arg0->unk58;
    bss_0[temp_v0]->unk15B = arg0->unk66;
    bss_0[temp_v0]->unkE4 = 0.0f;
    if (arg0->unk67 != 0) {
        bss_0[temp_v0]->unkE8 = arg0->unk67 / 60.0f;
    } else {
        bss_0[temp_v0]->unkE8 = 0/*.0f*/;
    }
    bss_0[temp_v0]->unk118 = arg0->unk3C;
    bss_0[temp_v0]->unk154 = arg0->unk6B;
    if (bss_0[temp_v0]->unk154 < 3) {
        bss_0[temp_v0]->unk154 = 3;
    }
    spF8 = bss_0[temp_v0]->unk154;
    bss_0[temp_v0]->unk153 = arg0->unk6A - 3;
    bss_0[temp_v0]->unk13E = arg0->unk50;
    if (bss_0[temp_v0]->unk13E == 0) {
        bss_0[temp_v0]->unk13E = 1;
    }
    bss_0[temp_v0]->unkB8 = texLoadTexture(arg0->unk5E);
    bss_0[temp_v0]->unkB8->animSpeed = arg0->unk67;
    bss_0[temp_v0]->unk13A = spF8 * bss_0[temp_v0]->unk153 * data_11CC[bss_0[temp_v0]->unk15B];
    bss_0[temp_v0]->unk13C = spF8 * (bss_0[temp_v0]->unk153 + 1) * data_1308[bss_0[temp_v0]->unk15B];
    bss_0[temp_v0]->unk155 = arg0->unk65;
    bss_0[temp_v0]->unkE0 = arg0->unk40;
    bss_0[temp_v0]->unk156 = arg0->unk6C;
    bss_0[temp_v0]->unk157 = arg0->unk6D;
    bss_0[temp_v0]->unk104 = 0.0f;
    bss_0[temp_v0]->unk108 = 0.0f;
    bss_0[temp_v0]->unk152 = 0;
    bss_0[temp_v0]->unk120 = 0;
    bss_0[temp_v0]->unk12C = 0;
    bss_0[temp_v0]->unk11C = 0;
    bss_0[temp_v0]->unkD8 = 0.0f;
    bss_0[temp_v0]->unkDC = 0.0f;
    bss_0[temp_v0]->unkAC = NULL;
    bss_0[temp_v0]->unk140 = 0;
    bss_0[temp_v0]->unk142 = bss_0[temp_v0]->unkB8->width - 1;
    bss_0[temp_v0]->unk144 = 0;
    bss_0[temp_v0]->unk146 = bss_0[temp_v0]->unkB8->height - 1;
    bss_0[temp_v0]->unk150 = arg0->unk5A;
    bss_0[temp_v0]->unk151 = arg0->unk5C;
    if (bss_0[temp_v0]->unk124 & 0x1000) {
        bss_0[temp_v0]->unk12E = bss_0[temp_v0]->unkEC.roll;
        bss_0[temp_v0]->unk130 = bss_0[temp_v0]->unkEC.pitch;
        bss_0[temp_v0]->unk132 = bss_0[temp_v0]->unkEC.yaw;
        bss_0[temp_v0]->unkEC.roll = 0;
        bss_0[temp_v0]->unkEC.pitch = 0;
        bss_0[temp_v0]->unkEC.yaw = 0;
    }
    bss_0[temp_v0]->unkC0 = NULL;
    bss_0[temp_v0]->unkC4 = NULL;
    bss_0[temp_v0]->unkC8 = NULL;
    bss_0[temp_v0]->unkCC = NULL;
    bss_0[temp_v0]->unkD0 = 0;
    bss_0[temp_v0]->unkD4 = NULL;
    bss_0[temp_v0]->unkA8 = NULL;
    bss_0[temp_v0]->unk0 = NULL;
    bss_0[temp_v0]->unk4 = NULL;
    bss_0[temp_v0]->unk14C = NULL;
    var_v0 = (bss_0[temp_v0]->unk13A) << 4 << 1;
    var_v0 += (bss_0[temp_v0]->unk13C << 4);
    // FAKE 0,
    temp_v1 = bss_0[temp_v0]->unk153 * (0, spF8);
    temp_v1 = (temp_v1 + 1) * 4;
    var_v0 += temp_v1;
    var_v0 += temp_v1;
    var_v0 += temp_v1;
    var_v0 += temp_v1;
    var_v0 += temp_v1;
    var_v0 += temp_v1;
    temp_v1_2 = (u32)mmAlloc(var_v0 + 0x28, ALLOC_TAG_PROJGFX_COL, ALLOC_NAME("pgfx:mempos"));
    if (temp_v1_2 == NULL) {
        STUBBED_PRINTF("warning in projgfx dll no spare memory available\n");
        return -1;
    }
    bss_0[temp_v0]->unk14C = (DLTri*) temp_v1_2;
    bss_0[temp_v0]->unk0 = (DLTri*) temp_v1_2;
    temp_v1_2 += bss_0[temp_v0]->unk13A * sizeof(DLTri);
    bss_0[temp_v0]->unk4 = (DLTri*) temp_v1_2;
    temp_v1_2 += bss_0[temp_v0]->unk13A * sizeof(Vtx_t);
    bss_0[temp_v0]->unkA8 = (Vtx_t*) temp_v1_2;
    temp_v1_2 += bss_0[temp_v0]->unk13C * sizeof(Vtx_t);
    bss_0[temp_v0]->unkC0 = (f32* ) temp_v1_2;
    temp_v1_2 += ((spF8 * bss_0[temp_v0]->unk153 + 1) * sizeof(f32));
    bss_0[temp_v0]->unkC4 = (f32*) temp_v1_2;
    temp_v1_2 += ((spF8 * bss_0[temp_v0]->unk153 + 1) * sizeof(f32));
    bss_0[temp_v0]->unkC8 = (f32*) temp_v1_2;
    temp_v1_2 += ((spF8 * bss_0[temp_v0]->unk153 + 1) * sizeof(f32));
    bss_0[temp_v0]->unkCC = (f32*) temp_v1_2;
    temp_v1_2 += ((spF8 * bss_0[temp_v0]->unk153 + 1) * sizeof(f32));
    bss_0[temp_v0]->unkD0 = (f32*) temp_v1_2;
    temp_v1_2 += ((spF8 * bss_0[temp_v0]->unk153 + 1) * sizeof(f32));
    bss_0[temp_v0]->unkD4 = (f32*) temp_v1_2;
    for (sp120 = 0, var_s0 = 0; sp120 < bss_0[temp_v0]->unk153; sp120++, var_s0 += spF8) {
        if (bss_0[temp_v0]->unk124 & 0x04000000) {
            curves_func_80005E60(
                &arg0->unk1C[sp120],
                &arg0->unk1C[arg0->unk6A + sp120],
                &arg0->unk1C[(arg0->unk6A * 2) + sp120],
                &bss_0[temp_v0]->unkC0[var_s0],
                &bss_0[temp_v0]->unkC4[var_s0],
                &bss_0[temp_v0]->unkC8[var_s0],
                &bss_0[temp_v0]->unkCC[var_s0],
                &bss_0[temp_v0]->unkD0[var_s0],
                &bss_0[temp_v0]->unkD4[var_s0],
                spF8,
                curvesBSplineConverter
            );
        } else if (bss_0[temp_v0]->unk124 & 0x08000000) {
            projgfx_func_3BC8(
                &arg0->unk1C[sp120],
                &arg0->unk1C[arg0->unk6A + sp120],
                &arg0->unk1C[(arg0->unk6A * 2) + sp120],
                &bss_0[temp_v0]->unkC0[var_s0],
                &bss_0[temp_v0]->unkC4[var_s0],
                &bss_0[temp_v0]->unkC8[var_s0],
                &bss_0[temp_v0]->unkCC[var_s0],
                &bss_0[temp_v0]->unkD0[var_s0],
                &bss_0[temp_v0]->unkD4[var_s0],
                spF8
            );
        } else {
            curves_func_80005E60(
                &arg0->unk1C[sp120],
                &arg0->unk1C[arg0->unk6A + sp120],
                &arg0->unk1C[(arg0->unk6A * 2) + sp120],
                &bss_0[temp_v0]->unkC0[var_s0],
                &bss_0[temp_v0]->unkC4[var_s0],
                &bss_0[temp_v0]->unkC8[var_s0],
                &bss_0[temp_v0]->unkCC[var_s0],
                &bss_0[temp_v0]->unkD0[var_s0],
                &bss_0[temp_v0]->unkD4[var_s0],
                spF8,
                curvesCatmullRomConverter
            );
        }
    }

    var_s2 = bss_0[temp_v0]->unk153 * spF8;
    if (bss_0[temp_v0]->unkC0[var_s2] == 0.0f) {
        bss_0[temp_v0]->unkC0[var_s2] = 1.0f;
    }

    var_a0 = 0;
    if (bss_0[temp_v0]->unkC4[var_s2] == 0.0f) {
        bss_0[temp_v0]->unkC4[var_s2] = 1.0f;
    }

    if (bss_0[temp_v0]->unkC8[var_s2] == 0.0f) {
        bss_0[temp_v0]->unkC8[var_s2] = 1.0f;
    }
    var_v1 = bss_0[temp_v0]->unk0;
    for (sp120 = 0; sp120 < spF8; sp120++) {
        var_a3 = data_11D4[bss_0[temp_v0]->unk15B] * 3;
        for (var_s2 = 0; var_s2 < data_11CC[bss_0[temp_v0]->unk15B] / 2; var_s2++) {
            var_v1->v0 = data_1158[var_a3 + 0] + var_a0;
            var_v1->v1 = data_1158[var_a3 + 1] + var_a0;
            var_v1->v2 = data_1158[var_a3 + 2] + var_a0;
            var_v1->unk0 = 0;
            var_v1++;
            var_v1->v0 = data_1158[var_a3 + 3] + var_a0;
            var_v1->v1 = data_1158[var_a3 + 4] + var_a0;
            var_v1->v2 = data_1158[var_a3 + 5] + var_a0;
            var_v1->unk0 = 0;
            var_v1++;
            var_a3 += 6;
        }
        var_a0 += data_1308[bss_0[temp_v0]->unk15B];
    }
    sp106 = bss_0[temp_v0]->unk140;
    sp104 = bss_0[temp_v0]->unk142;
    sp102 = bss_0[temp_v0]->unk144;
    sp100 = bss_0[temp_v0]->unk146;
    spA0[0] *= arg0->unk44;
    spA0[1] *= arg0->unk44;
    spA0[2] *= arg0->unk44;
    for (sp120 = 0; sp120 <= 0; sp120++) {
        var_s0_2 = bss_0[temp_v0]->unkA8;
        var_fs0 = 0.0f;
        var_s4 = 0;
        // FAKE 0,
        var_fs1 = 1.0f / ((bss_0[temp_v0]->unk153 * spF8) + 1);
        for (sp11C = 0; sp11C < ((bss_0[temp_v0]->unk153 * spF8) + 1); sp11C++) {
            var_s1_i = data_1310[bss_0[temp_v0]->unk15B] * 3;
            temp_fp = mathAtan2f(bss_0[temp_v0]->unkCC[var_s4], bss_0[temp_v0]->unkD4[var_s4]);
            for (var_s2 = 0; var_s2 < data_1308[bss_0[temp_v0]->unk15B]; var_s0_2++, var_s2++) {
                sp94[0] = data_11DC[var_s1_i + (var_s2 * 3) + 0] * arg0->unk44;
                sp94[1] = data_11DC[var_s1_i + (var_s2 * 3) + 1] * arg0->unk44;
                sp94[2] = data_11DC[var_s1_i + (var_s2 * 3) + 2] * arg0->unk44;
                if (bss_0[temp_v0]->unk15B < 4) {
                    spCC.yaw = temp_fp;
                } else {
                    spCC.yaw = 0;
                }
                spCC.pitch = 0;
                spCC.roll = 0;
                mathRotateRPY(&spCC, sp94);
                if (sp11C % 2) {
                    var_s0_2->tc[0] = sp104 << 5;
                } else {
                    var_s0_2->tc[0] = sp106 << 5;
                }
                if (var_s2 % 2) {
                    var_s0_2->tc[1] = sp100 << 5;
                } else {
                    var_s0_2->tc[1] = sp102 << 5;
                }
                var_s0_2->ob[0] = bss_0[temp_v0]->unkC0[var_s4] + sp94[0];
                var_s0_2->ob[1] = bss_0[temp_v0]->unkC4[var_s4] + sp94[1];
                var_s0_2->ob[2] = bss_0[temp_v0]->unkC8[var_s4] + sp94[2];
                var_s0_2->cn[0] = (s16) arg0->unk70 + (var_fs0 * (arg0->unk74 - arg0->unk70));
                var_s0_2->cn[1] = (s16) arg0->unk71 + (var_fs0 * (arg0->unk75 - arg0->unk71));
                var_s0_2->cn[2] = (s16) arg0->unk72 + (var_fs0 * (arg0->unk76 - arg0->unk72));
                var_s0_2->cn[3] = 0;
            }
            var_s4++;
            var_fs0 += var_fs1;
        }
    }

    if ((bss_0[temp_v0]->unk124 & 0x8000) && (data_1324 == 0)) {
        spCC.scale = 1.0f;
        spCC.roll = 0;
        spCC.pitch = 0;
        spCC.yaw = 0;
        if (bss_0[temp_v0]->unk124 & 1) {
            var_fs0 = bss_0[temp_v0]->unkB0->globalPosition.x + bss_0[temp_v0]->unkEC.transl.x;
            var_fs1 = bss_0[temp_v0]->unkB0->globalPosition.f[1] + bss_0[temp_v0]->unkEC.transl.f[1];
            var_fs2 = bss_0[temp_v0]->unkB0->globalPosition.f[2] + bss_0[temp_v0]->unkEC.transl.f[2];
        } else {
            var_fs0 = bss_0[temp_v0]->unkEC.transl.x;
            var_fs1 = bss_0[temp_v0]->unkEC.transl.f[1];
            var_fs2 = bss_0[temp_v0]->unkEC.transl.f[2];
        }
        var_s4 = 0;
        for (sp11C = 0; sp11C < ((spF8 * bss_0[temp_v0]->unk153) - 2); sp11C += 3) {
            spCC.transl.f[0] = bss_0[temp_v0]->unkC0[var_s4] + var_fs0;
            spCC.transl.f[1] = bss_0[temp_v0]->unkC4[var_s4] + var_fs1;
            spCC.transl.f[2] = bss_0[temp_v0]->unkC8[var_s4] + var_fs2;
            for (sp120 = 0; sp120 < bss_0[temp_v0]->unk157; sp120++) {
                if (bss_0[temp_v0]->unkB0 != NULL) {
                    gDLL_17_partfx->vtbl->spawn(bss_0[temp_v0]->unkB0, bss_0[temp_v0]->unk156, &spCC, 0x200001U, -1, NULL);
                }
            }
            var_s4 += 3;
        }
    } else if ((bss_0[temp_v0]->unk124 & 0x20000) && (data_1324 == 0)) {
        spCC.scale = 1.0f;
        spCC.roll = 0;
        spCC.pitch = 0;
        spCC.yaw = 0;
        if ((bss_0[temp_v0]->unk124 & 1) && bss_0[temp_v0]->unkB0 != NULL) {
            var_fs0 = bss_0[temp_v0]->unkB0->globalPosition.x + bss_0[temp_v0]->unkEC.transl.x;
            var_fs1 = bss_0[temp_v0]->unkB0->globalPosition.f[1] + bss_0[temp_v0]->unkEC.transl.f[1];
            var_fs2 = bss_0[temp_v0]->unkB0->globalPosition.f[2] + bss_0[temp_v0]->unkEC.transl.f[2];
        } else {
            var_fs0 = bss_0[temp_v0]->unkEC.transl.x;
            var_fs1 = bss_0[temp_v0]->unkEC.transl.f[1];
            var_fs2 = bss_0[temp_v0]->unkEC.transl.f[2];
        }

        spCC.transl.f[0] = *bss_0[temp_v0]->unkC0 + var_fs0;
        spCC.transl.f[1] = *bss_0[temp_v0]->unkC4 + var_fs1;
        spCC.transl.f[2] = *bss_0[temp_v0]->unkC8 + var_fs2;
        for (sp120 = 0; sp120 < bss_0[temp_v0]->unk157; sp120++) {
            if (bss_0[temp_v0]->unkB0 != NULL) {
                gDLL_17_partfx->vtbl->spawn(bss_0[temp_v0]->unkB0, bss_0[temp_v0]->unk156, &spCC, 0x200001U, -1, NULL);
            }
        }
    }
    bss_0[temp_v0]->unkBC = NULL;
    if (bss_0[temp_v0]->unk124 & 0x40000) {
        projgfx_func_3774(bss_0[temp_v0], 0, &bss_0[temp_v0]->unkEC);
    }
    bss_0[temp_v0]->unk14A = arg0->unk60;
    bss_0[temp_v0]->unk158 = arg0->unk6E;
    bss_0[temp_v0]->unk159 = arg0->unk6F;
    bss_0[temp_v0]->unk15A = 0;
    if (bss_0[temp_v0]->unk124 & 0x80000) {
        gDLL_6_AMSFX->vtbl->Play(NULL, bss_0[temp_v0]->unk14A, 0x7FU, NULL, NULL, 0, NULL);
    }
    return bss_0[temp_v0]->unk148;
}

// offset: 0x1464 | func: 2 | export: 2
void projgfx_Func2(s32 updateRate, Object* arg1) {
    InvHit_Setup* temp_v0;
    Vtx_t* var_v0_2;
    s32 i2;
    s32 var_v1;
    DLL_IModgfx* modgfxDll;
    f32 var_fa0;
    s16 temp_a0;
    s16 var_t1;
    s16 var_a2;
    s16 var_a3;
    s16 var_t2;
    s32 var_s2;
    SRT sp88;
    s32 var_t0;
    s32 i;
    DLL_IProjgfx* projgfxDll;

    for (i = 0; i < 30; i++) {
        i2 = i;
        if (bss_0[i2] != NULL && bss_0[i2]->unk148 > -1 && (arg1 == NULL || arg1 == bss_0[i2]->unkB4)) {
            bss_0[i2]->unk142 += bss_0[i2]->unk150;
            if (bss_0[i2]->unk142 >= ((bss_0[i2]->unkB8->width * 2) - 1)) {
                bss_0[i2]->unk142 = bss_0[i2]->unkB8->width - 1;
            } else if (bss_0[i2]->unk142 <= 1) {
                bss_0[i2]->unk142 = bss_0[i2]->unkB8->width - 1;
            }

            bss_0[i2]->unk140 = (bss_0[i2]->unk142 - bss_0[i2]->unkB8->width) + 1;
            bss_0[i2]->unk146 += bss_0[i2]->unk151;
            if (bss_0[i2]->unk146 >= ((bss_0[i2]->unkB8->height * 2) - 1)) {
                bss_0[i2]->unk146 = bss_0[i2]->unkB8->height - 1;
            } else if (bss_0[i2]->unk146 <= 0) {
                bss_0[i2]->unk146 = bss_0[i2]->unkB8->height - 1;
            }

            bss_0[i2]->unk144 = (bss_0[i2]->unk146 - bss_0[i2]->unkB8->height) + 1;
            var_t1 = 1;
            var_t2 = 0;
            var_a2 = bss_0[i2]->unk140;
            var_a3 = bss_0[i2]->unk142;
            temp_a0 = bss_0[i2]->unk144;
            var_v0_2 = bss_0[i2]->unkA8;
            for (var_t0 = 0; var_t0 < bss_0[i2]->unk153 * data_1308[bss_0[i2]->unk15B]; var_t0++) {
                for (var_v1 = 0; var_v1 < data_1308[bss_0[i2]->unk15B]; var_v1++) {
                    if (var_v1 % 2) {
                        var_v0_2->tc[1] = var_a2 << 5;
                    } else {
                        var_v0_2->tc[1] = var_a3 << 5;
                    }
                    if (var_t0 % 2) {
                        var_v0_2->tc[0] = ((bss_0[i2]->unkB8->width * var_t0) + temp_a0) << 5;
                    } else {
                        var_v0_2->tc[0] = ((bss_0[i2]->unkB8->width * var_t0) + temp_a0) << 5;
                    }
                    var_v0_2++;
                }
            }

            if (bss_0[i2]->unk124 & 0x1000) {
                bss_0[i2]->unkEC.roll += bss_0[i2]->unk12E;
                bss_0[i2]->unkEC.pitch += bss_0[i2]->unk130;
                bss_0[i2]->unkEC.yaw += bss_0[i2]->unk132;
            }

            var_v0_2 = bss_0[i2]->unkA8;
            for (var_t0 = 0; var_t0 < (s16)bss_0[i2]->unkDC; var_t0++) {
                if (data_1320 == 0) {
                    for (var_v1 = 0; var_v1 < data_1308[bss_0[i2]->unk15B]; var_v1++) {
                        var_v0_2->cn[3] = 0;
                        // from default.dol
                        if (((var_v0_2 - bss_0[i2]->unkA8) / sizeof(Vtx) >= 48)) {
                            STUBBED_PRINTF("ERRROR 3 %d \n", ((var_v0_2 - bss_0[i2]->unkA8) / sizeof(Vtx)));
                        }
                        var_v0_2++;
                    }
                }
            }

            var_v0_2 = bss_0[i2]->unkA8;
            var_v0_2 += (s16) (bss_0[i2]->unkDC * data_1308[bss_0[i2]->unk15B]);
            for (var_t0 = 0; var_t0 < ((s16) (bss_0[i2]->unkD8 - bss_0[i2]->unkDC) * data_1308[bss_0[i2]->unk15B]); var_t0 += data_1308[bss_0[i2]->unk15B]) {
                if (bss_0[i2]->unk124 & 0x80) {
                    for (var_v1 = 0; var_v1 < data_1308[bss_0[i2]->unk15B]; var_v1++) {
                        // from default.dol
                        if (((var_v0_2 - bss_0[i2]->unkA8) / sizeof(Vtx) >= 48)) {
                            STUBBED_PRINTF("ERRROR 1 %d\n", ((var_v0_2 - bss_0[i2]->unkA8) / sizeof(Vtx)));
                        }
                        if (var_t1 != 0) {
                            var_v0_2->cn[3] = 0xFF;
                        }
                        var_v0_2++;
                        var_t1 = 1 - var_t1;
                    }
                } else {
                    for (var_v1 = 0; var_v1 < data_1308[bss_0[i2]->unk15B]; var_v1++, var_t2++) {
                        // from default.dol
                        if (((var_v0_2 - bss_0[i2]->unkA8) / sizeof(Vtx) >= 48)) {
                            STUBBED_PRINTF("ERRROR 2 %d  a1 %f a2 %f\n", 
                                ((var_v0_2 - bss_0[i2]->unkA8) / sizeof(Vtx)),
                                bss_0[i2]->unkD8,
                                bss_0[i2]->unkDC);
                        }
                        var_v0_2->cn[3] = 0xFF;
                        var_v0_2++;
                    }
                }
            }
            var_v0_2 = bss_0[i2]->unkA8;
            var_v0_2 += (s16)bss_0[i2]->unkD8 * data_1308[bss_0[i2]->unk15B];
            var_fa0 = bss_0[i2]->unkD8 - (s16)bss_0[i2]->unkD8;
            for (var_v1 = 0; var_v1 < data_1308[bss_0[i2]->unk15B]; var_v1++) {
                var_v0_2->cn[3] = (s16) (255.0f * var_fa0);
                var_v0_2++;
            }
            var_v0_2 = bss_0[i2]->unkA8;
            var_v0_2 += (s16)bss_0[i2]->unkDC * data_1308[bss_0[i2]->unk15B];
            var_fa0 = bss_0[i2]->unkDC - (s16)bss_0[i2]->unkDC;
            for (var_v1 = 0; var_v1 < data_1308[bss_0[i2]->unk15B]; var_v1++) {
                var_v0_2->cn[3] = 0xFF - (s16) (255.0f * var_fa0);
                var_v0_2++;
            }
            var_v0_2 = bss_0[i2]->unkA8;
            for (var_v1 = 0; var_v1 < data_1308[bss_0[i2]->unk15B]; var_v1++) {
                var_v0_2->cn[3] = 0;
                var_v0_2++;
            }
            var_v0_2 = bss_0[i2]->unkA8;
            var_v0_2 += data_1308[bss_0[i2]->unk15B] * 9;
            for (var_v1 = 0; var_v1 < data_1308[bss_0[i2]->unk15B]; var_v1++) {
                var_v0_2->cn[3] = 0;
                var_v0_2++;
            }
            sp88.scale = 1.0f;
            sp88.roll = 0;
            sp88.yaw = 0;
            sp88.pitch = 0;
            if (bss_0[i2]->unk155 <= bss_0[i2]->unkD8) {
                if (((bss_0[i2]->unk13C / data_1308[bss_0[i2]->unk15B]) != 0 && bss_0[i2]->unk15A == 0) <= bss_0[i2]->unkD8) {
                    bss_0[i2]->unk15A = 1;
                    if (bss_0[i2]->unk124 & 1) {
                        sp88.transl.f[0] = bss_0[i2]->unkEC.transl.f[0] + bss_0[i2]->unkC0[bss_0[i2]->unk154 * bss_0[i2]->unk153];
                        sp88.transl.f[1] = bss_0[i2]->unkEC.transl.f[1] + bss_0[i2]->unkC4[bss_0[i2]->unk154 * bss_0[i2]->unk153];
                        sp88.transl.f[2] = bss_0[i2]->unkEC.transl.f[2] + bss_0[i2]->unkC8[bss_0[i2]->unk154 * bss_0[i2]->unk153];
                    } else {
                        sp88.transl.f[0] = bss_0[i2]->unkEC.transl.f[0] + bss_0[i2]->unkB0->globalPosition.f[0] + bss_0[i2]->unkC0[bss_0[i2]->unk154 * bss_0[i2]->unk153 - 1];
                        sp88.transl.f[1] = bss_0[i2]->unkEC.transl.f[1] + bss_0[i2]->unkB0->globalPosition.f[1] + bss_0[i2]->unkC4[bss_0[i2]->unk154 * bss_0[i2]->unk153 - 1];
                        sp88.transl.f[2] = bss_0[i2]->unkEC.transl.f[2] + bss_0[i2]->unkB0->globalPosition.f[2] + bss_0[i2]->unkC8[bss_0[i2]->unk154 * bss_0[i2]->unk153 - 1];
                    }

                    if (bss_0[i2]->unkB0 != NULL) {
                        sp88.yaw = bss_0[i2]->unkB0->srt.yaw;
                        sp88.pitch = bss_0[i2]->unkB0->srt.pitch;
                        sp88.roll = bss_0[i2]->unkB0->srt.roll;
                    } else {
                        sp88.yaw = bss_0[i2]->unkEC.yaw;
                        sp88.pitch = bss_0[i2]->unkEC.pitch;
                        sp88.roll = bss_0[i2]->unkEC.roll;
                    }

                    if ((bss_0[i2]->unk124 & 0x4000) && (data_1324 == 0)) {
                        for (var_s2 = 0; var_s2 < bss_0[i2]->unk157; var_s2++) {
                            if (bss_0[i2]->unkB0 != NULL) {
                                gDLL_17_partfx->vtbl->spawn(bss_0[i2]->unkB0, bss_0[i2]->unk156, &sp88, 0x200001U, -1, NULL);
                            }
                        }
                    }

                    if ((bss_0[i2]->unk124 & 0x200000) && (data_1328 == 0)) {
                        modgfxDll = dllLoad((bss_0[i2]->unk158 + 0x1000), 1U);
                        for (var_s2 = 0; var_s2 < bss_0[i2]->unk159; var_s2++) {
                            modgfxDll->vtbl->Spawn(NULL, bss_0[i2]->unk158, &sp88, 1, -1, NULL);
                        }

                        dllFree(modgfxDll);
                    } else if ((bss_0[i2]->unk124 & 0x20000000) && (data_1328 == 0)) {
                        projgfxDll = dllLoad((bss_0[i2]->unk158 + 0x2000), 1U);
                        for (var_s2 = 0; var_s2 < bss_0[i2]->unk159; var_s2++) {
                            projgfxDll->vtbl->Spawn(NULL, 0, &sp88, 1, -1, bss_0[i2]->unk158, NULL);
                        }

                        dllFree(projgfxDll);
                    }

                    if ((bss_0[i2]->unk124 & 0x400000) && (data_1328 == 0)) {
                        if ((bss_0[i2]->unkAC != NULL) && (bss_0[i2]->unkAC != NULL)) {
                            bss_0[i2]->unkAC->globalPosition.f[0] = sp88.transl.f[0];
                            bss_0[i2]->unkAC->globalPosition.f[1] = sp88.transl.f[1];
                            bss_0[i2]->unkAC->globalPosition.f[2] = sp88.transl.f[2];
                            bss_0[i2]->unkAC->srt.transl.f[0] = sp88.transl.f[0];
                            bss_0[i2]->unkAC->srt.transl.f[1] = sp88.transl.f[1];
                            bss_0[i2]->unkAC->srt.transl.f[2] = sp88.transl.f[2];
                        }
                    }

                    sp88.yaw = 0;
                    sp88.pitch = 0;
                    sp88.roll = 0;
                    if ((bss_0[i2]->unk124 & 0x800000) && (data_1320 == 0)) {
                        temp_v0 = objAllocSetup(sizeof(InvHit_Setup), OBJ_InvHit);
                        temp_v0->base.x = sp88.transl.f[0];
                        temp_v0->base.y = sp88.transl.f[1];
                        temp_v0->base.z = sp88.transl.f[2];
                        temp_v0->unk18 = 0x23;
                        temp_v0->unk19 = bss_0[i2]->unk15C;
                        objSetupObject(&temp_v0->base, 5U, -1, -1, NULL);
                    }
                }

                if ((bss_0[i2]->unk13C / data_1308[bss_0[i2]->unk15B]) <= bss_0[i2]->unkDC) {
                    bss_0[i2]->unkDC = 0.0f;
                    bss_0[i2]->unkD8 = 0.0f;
                    bss_0[i2]->unk15A = 0;
                    bss_0[i2]->unk13E--;
                    if (bss_0[i2]->unk13E <= 0) {
                        projgfx_func_344C(bss_0[i2]->unk148, 0);
                        continue;
                    }
                }

                bss_0[i2]->unkDC += bss_0[i2]->unkE0;
                if (bss_0[i2]->unk13C / data_1308[bss_0[i2]->unk15B] < bss_0[i2]->unkDC) {
                    bss_0[i2]->unkDC = bss_0[i2]->unk13C / data_1308[bss_0[i2]->unk15B];
                }
                if (bss_0[i2]->unkD8 < bss_0[i2]->unk13C / data_1308[bss_0[i2]->unk15B]) {
                    bss_0[i2]->unkD8 += bss_0[i2]->unkE0;
                }
                if (bss_0[i2]->unk13C / data_1308[bss_0[i2]->unk15B] < bss_0[i2]->unkD8) {
                    bss_0[i2]->unkD8 = bss_0[i2]->unk13C / data_1308[bss_0[i2]->unk15B];
                }
            } else {
                bss_0[i2]->unkD8 += bss_0[i2]->unkE0;
                if ((bss_0[i2]->unk13C / data_1308[bss_0[i2]->unk15B]) < bss_0[i2]->unkD8) {
                    bss_0[i2]->unkD8 = bss_0[i2]->unk13C / data_1308[bss_0[i2]->unk15B];
                }
            }

            if ((data_1324 == 0) && ((bss_0[i2]->unk124 & 0x10000) || (bss_0[i2]->unk124 & 0x400000) || (bss_0[i2]->unk124 & 0x10000000))) {
                if (bss_0[i2]->unkD8 >= 1.0f) {
                    if ((bss_0[i2]->unkD8 - bss_0[i2]->unkE0) <= (bss_0[i2]->unk13C / data_1308[bss_0[i2]->unk15B])) {
                        if (bss_0[i2]->unk124 & 1) {
                            sp88.transl.f[0] = bss_0[i2]->unkEC.transl.f[0] + bss_0[i2]->unkC0[(s16) (bss_0[i2]->unkD8 - bss_0[i2]->unkE0)];
                            sp88.transl.f[1] = bss_0[i2]->unkEC.transl.f[1] + bss_0[i2]->unkC4[(s16) (bss_0[i2]->unkD8 - bss_0[i2]->unkE0)];
                            sp88.transl.f[2] = bss_0[i2]->unkEC.transl.f[2] + bss_0[i2]->unkC8[(s16) (bss_0[i2]->unkD8 - bss_0[i2]->unkE0)];
                        } else {
                            sp88.transl.f[0] = bss_0[i2]->unkEC.transl.f[0] + bss_0[i2]->unkB0->globalPosition.f[0] + bss_0[i2]->unkC0[(s16) bss_0[i2]->unkD8];
                            sp88.transl.f[1] = bss_0[i2]->unkEC.transl.f[1] + bss_0[i2]->unkB0->globalPosition.f[1] + bss_0[i2]->unkC4[(s16) bss_0[i2]->unkD8];
                            sp88.transl.f[2] = bss_0[i2]->unkEC.transl.f[2] + bss_0[i2]->unkB0->globalPosition.f[2] + bss_0[i2]->unkC8[(s16) bss_0[i2]->unkD8];
                        }
                        if ((bss_0[i2]->unk124 & 0x400000) || (bss_0[i2]->unk124 & 0x10000000)) {
                            if ((bss_0[i2]->unkD8 - bss_0[i2]->unkE0) < 1.0f) {
                                temp_v0 = objAllocSetup(sizeof(InvHit_Setup), OBJ_InvHit);
                                temp_v0->unk19 = 0x10;
                                temp_v0->unk18 = 0x1E;
                                temp_v0->base.x = sp88.transl.f[0];
                                temp_v0->base.y = sp88.transl.f[1];
                                temp_v0->base.z = sp88.transl.f[2];
                                if (bss_0[i2]->unk124 & 0x400000) {
                                    temp_v0->unk1A = 6;
                                } else if (bss_0[i2]->unk124 & 0x10000000) {
                                    temp_v0->unk1A = 5;
                                }
                                bss_0[i2]->unkAC = objSetupObject(&temp_v0->base, 5U, -1, -1, NULL);
                            } else if (bss_0[i2]->unkAC != NULL) {
                                bss_0[i2]->unkAC->globalPosition.f[0] = sp88.transl.f[0];
                                bss_0[i2]->unkAC->globalPosition.f[1] = sp88.transl.f[1];
                                bss_0[i2]->unkAC->globalPosition.f[2] = sp88.transl.f[2];
                                bss_0[i2]->unkAC->srt.transl.f[0] = sp88.transl.f[0];
                                bss_0[i2]->unkAC->srt.transl.f[1] = sp88.transl.f[1];
                                bss_0[i2]->unkAC->srt.transl.f[2] = sp88.transl.f[2];
                            }
                            if (bss_0[i2]->unkAC != NULL) {
                                if (bss_0[i2]->unk124 & 0x400000) {
                                    if (bss_0[i2]->unkAC->unkDC == 0xFF) {
                                        objFreeObject(bss_0[i2]->unkAC);
                                        bss_0[i2]->unkAC = NULL;
                                        bss_0[i2]->unk124 ^= 0x400000;
                                    }
                                } else if ((bss_0[i2]->unk124 & 0x10000000) && (bss_0[i2]->unkAC->unkDC == 0xFF)) {
                                    objFreeObject(bss_0[i2]->unkAC);
                                    bss_0[i2]->unkAC = NULL;
                                    bss_0[i2]->unk124 ^= 0x10000000;
                                }
                            }
                        }
                        if (bss_0[i2]->unk124 & 1) {
                            sp88.transl.f[0] = bss_0[i2]->unkEC.transl.f[0] + bss_0[i2]->unkC0[(s16)bss_0[i2]->unkD8 - 1];
                            sp88.transl.f[1] = bss_0[i2]->unkEC.transl.f[1] + bss_0[i2]->unkC4[(s16)bss_0[i2]->unkD8 - 1];
                            sp88.transl.f[2] = bss_0[i2]->unkEC.transl.f[2] + bss_0[i2]->unkC8[(s16)bss_0[i2]->unkD8 - 1];
                        } else {
                            sp88.transl.f[0] = bss_0[i2]->unkEC.transl.f[0] + bss_0[i2]->unkB0->globalPosition.f[0] + bss_0[i2]->unkC0[(s16)bss_0[i2]->unkD8 - 1];
                            sp88.transl.f[1] = bss_0[i2]->unkEC.transl.f[1] + bss_0[i2]->unkB0->globalPosition.f[1] + bss_0[i2]->unkC4[(s16)bss_0[i2]->unkD8 - 1];
                            sp88.transl.f[2] = bss_0[i2]->unkEC.transl.f[2] + bss_0[i2]->unkB0->globalPosition.f[2] + bss_0[i2]->unkC8[(s16)bss_0[i2]->unkD8 - 1];
                        }
                        if (bss_0[i2]->unk124 & 0x10000) {
                            sp88.scale = 1.0f;
                            sp88.roll = 0;
                            sp88.pitch = 0;
                            sp88.yaw = 0;
                            for (var_s2 = 0; var_s2 < bss_0[i2]->unk157; var_s2++) {
                                gDLL_17_partfx->vtbl->spawn(bss_0[i2]->unkB0, bss_0[i2]->unk156, &sp88, 0x200001U, -1, NULL);
                            }
                        }
                    }
                }
            }

            if (bss_0[i2]->unk124 & 0x40000) {
                if ((bss_0[i2]->unkD8 >= 1.0f) && (bss_0[i2]->unkD8 < (bss_0[i2]->unk13C / data_1308[bss_0[i2]->unk15B]))) {
                    sp88.transl.f[0] = bss_0[i2]->unkC0[(s16)bss_0[i2]->unkD8 - 1];
                    sp88.transl.f[1] = bss_0[i2]->unkC4[(s16)bss_0[i2]->unkD8 - 1];
                    sp88.transl.f[2] = bss_0[i2]->unkC8[(s16)bss_0[i2]->unkD8 - 1];
                    sp88.scale = 1.0f;
                    sp88.roll = 0;
                    sp88.pitch = 0;
                    sp88.yaw = 0;
                    projgfx_func_3774(bss_0[i2], 1, &sp88);
                }
            }
        }
    }
}

// offset: 0x2BE4 | func: 3 | export: 3
void projgfx_Func3(void) {
}


// offset: 0x2BEC | func: 4 | export: 4
void projgfx_Func4(Object* arg0) {
    s32 i;

    for (i = 0; i < ARRAYCOUNT_S(bss_0); i++) {
        if ((bss_0[i] != NULL) && (arg0 == bss_0[i]->unkB0)) {
            projgfx_func_344C(bss_0[i]->unk148, 0);
        }
    }
}

// offset: 0x2C7C | func: 5 | export: 5
s32 projgfx_Func5(Gfx** gdl, Mtx** arg1, Vtx** arg2, s32 arg3) {
    s32 pad[1];
    s32 i2;
    DLTri* var_s1;
    Vtx_t* temp_s4;
    s32 j;
    s32 var_s0;
    s32 var_s7;
    s32 i;
    SRT spD0;
    SRT spB8;
    s32 spB4;
    Vec3f spA8;
    s32 spA4;
    s32 spA0;

    spA4 = 0;
    spA0 = 0;
    // FAKE
    if (gdl) {}

    for (i = 0; i < ARRAYCOUNT_S(bss_0); i++) {
        i2 = i;
        if (bss_0[i2] == NULL || bss_0[i2]->unk148 < 0) {
            continue;
        }

        if (spA4 == 0) {
            gSPGeometryMode(*gdl, 0xFFFFFF, G_SHADING_SMOOTH | G_SHADE | G_ZBUFFER);
            spA4 = 1;
            dlApplyGeometryMode(gdl);
            dlSetEnvColor(gdl, 0xFF, 0xFF, 0xFF, 0xFF);
            dlSetPrimColor(gdl, 0xFF, 0xFF, 0xFF, 0xFF);
        }

        if (
            ((arg3 != 3) || (bss_0[i2]->unk128 & 1)) && 
            ((arg3 != 2) || (bss_0[i2]->unk128 & 2)) && 
            ((arg3 != 1) || (bss_0[i2]->unk128 & 4)) && 
            ((arg3 != 0) || (!(bss_0[i2]->unk128 & 1) && !(bss_0[i2]->unk128 & 2) && !(bss_0[i2]->unk128 & 4)))
        ) {
            spA8.f[0] = 0.0f;
            spA8.f[1] = 0.0f;
            spA8.f[2] = 0.0f;
            spB4 = bss_0[i2]->unk154;
            if (bss_0[i2]->unk124 & 0x40) {
                if (bss_0[i2]->unk128 & 8) {
                    gDPSetOtherMode(
                        *gdl,
                        G_AD_PATTERN | G_CD_NOISE | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE | G_TL_TILE | G_TD_CLAMP | G_TP_PERSP | G_CYC_2CYCLE | G_PM_NPRIMITIVE,
                        G_AC_NONE | G_ZS_PIXEL | G_RM_FOG_SHADE_A | G_RM_CLD_SURF2
                    );
                    dlApplyOtherMode(gdl);
                    gDPSetCombineMode(*gdl, G_CC_MODULATEIA, G_CC_MODULATEIA_PRIM2);
                    dlApplyCombine(gdl);
                } else {
                    gDPSetOtherMode(
                        *gdl,
                        G_AD_PATTERN | G_CD_NOISE | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE | G_TL_TILE | G_TD_CLAMP | G_TP_PERSP | G_CYC_2CYCLE | G_PM_NPRIMITIVE,
                        G_AC_NONE | G_ZS_PIXEL | G_RM_NOOP | G_RM_CLD_SURF2
                    );
                    dlApplyOtherMode(gdl);
                    gDPSetCombineMode(*gdl, G_CC_MODULATEIA, G_CC_MODULATEIA_PRIM2);
                    dlApplyCombine(gdl);
                }
            } else if (bss_0[i2]->unk128 & 8) {
                gDPSetOtherMode(
                    *gdl,
                    G_AD_PATTERN | G_CD_NOISE | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE | G_TL_TILE | G_TD_CLAMP | G_TP_PERSP | G_CYC_2CYCLE | G_PM_NPRIMITIVE,
                    G_AC_NONE | G_ZS_PIXEL | G_RM_FOG_SHADE_A | G_RM_ZB_CLD_SURF2
                );
                dlApplyOtherMode(gdl);
                gDPSetCombineMode(*gdl, G_CC_MODULATEIA, G_CC_MODULATEIA_PRIM2);
                dlApplyCombine(gdl);
            } else {
                gDPSetOtherMode(
                    *gdl,
                    G_AD_PATTERN | G_CD_NOISE | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE | G_TL_TILE | G_TD_CLAMP | G_TP_PERSP | G_CYC_2CYCLE | G_PM_NPRIMITIVE,
                    G_AC_NONE | G_ZS_PIXEL | G_RM_NOOP | G_RM_ZB_CLD_SURF2
                );
                dlApplyOtherMode(gdl);
                gDPSetCombineMode(*gdl, G_CC_MODULATEIA, G_CC_MODULATEIA_PRIM2);
                dlApplyCombine(gdl);
            }
            texAnimateTexture(bss_0[i2]->unkB8, &spA0, &bss_0[i2]->unk11C);
            texDPTextures(gdl, bss_0[i2]->unkB8, NULL, 0, bss_0[i2]->unk11C << 8, 0, 0);
            if (!(bss_0[i2]->unk124 & 1) && (bss_0[i2]->unk124 & 0x100)) {
                spA8.f[0] = bss_0[i2]->unkEC.transl.f[0];
                spA8.f[1] = bss_0[i2]->unkEC.transl.f[1];
                spA8.f[2] = bss_0[i2]->unkEC.transl.f[2];
                spD0.transl.f[0] = 0.0f;
                spD0.transl.f[1] = 0.0f;
                spD0.transl.f[2] = 0.0f;
                spD0.scale = 1.0f;
                spD0.roll = bss_0[i2]->unkEC.roll;
                spD0.pitch = bss_0[i2]->unkEC.pitch;
                spD0.yaw = bss_0[i2]->unkEC.yaw;
            }
            if ((bss_0[i2]->unk124 & 1)) {
                spB8.transl.f[0] = bss_0[i2]->unkEC.transl.f[0];
                spB8.transl.f[1] = bss_0[i2]->unkEC.transl.f[1];
                spB8.transl.f[2] = bss_0[i2]->unkEC.transl.f[2];
                spB8.scale = 1.0f;
                spB8.roll = 0;
                spB8.pitch = 0;
                spB8.yaw = 0;
                camSetupObjectSRTMatrix(gdl, arg1, &spB8, 1.0f, 0/*.0f*/, NULL);
            } else {
                if ((bss_0[i2]->unk124 & 2) && bss_0[i2]->unkB0 != NULL) {
                    spD0.transl.f[0] = bss_0[i2]->unkB0->globalPosition.f[0] + spA8.f[0];
                    spD0.transl.f[1] = bss_0[i2]->unkB0->globalPosition.f[1] + spA8.f[1];
                    spD0.transl.f[2] = bss_0[i2]->unkB0->globalPosition.f[2] + spA8.f[2];
                    spD0.scale = 1.0f;
                    if (bss_0[i2]->unk124 & 0x100) {
                        spD0.roll = bss_0[i2]->unkEC.roll;
                        spD0.pitch = bss_0[i2]->unkEC.pitch;
                        spD0.yaw = bss_0[i2]->unkEC.yaw;
                    } else if (bss_0[i2]->unk124 & 0x2000) {
                        spD0.roll = bss_0[i2]->unk134 + bss_0[i2]->unkEC.roll;
                        spD0.pitch = bss_0[i2]->unk136 + bss_0[i2]->unkEC.pitch;
                        spD0.yaw = bss_0[i2]->unk138 + bss_0[i2]->unkEC.yaw;
                        spD0.transl.f[0] += bss_0[i2]->unkEC.transl.f[0];
                        spD0.transl.f[1] += bss_0[i2]->unkEC.transl.f[1];
                        spD0.transl.f[2] += bss_0[i2]->unkEC.transl.f[2];
                    } else {
                        spD0.roll = 0;
                        spD0.pitch = 0;
                        spD0.yaw = 0;
                    }
                    camSetupObjectSRTMatrix(gdl, arg1, &spD0, 1.0f, 0/*.0f*/, NULL);
                } else if (bss_0[i2]->unk124 & 4) {
                    if (bss_0[i2]->unkB0 != NULL) {
                        spD0.transl.f[0] = bss_0[i2]->unkB0->globalPosition.f[0] + spA8.f[0];
                        spD0.transl.f[1] = bss_0[i2]->unkB0->globalPosition.f[1] + spA8.f[1];
                        spD0.transl.f[2] = bss_0[i2]->unkB0->globalPosition.f[2] + spA8.f[2];
                        spD0.scale = 1.0f;
                        spD0.roll = bss_0[i2]->unkB0->srt.roll;
                        spD0.pitch = bss_0[i2]->unkB0->srt.pitch;
                        spD0.yaw = bss_0[i2]->unkB0->srt.yaw;
                        camSetupObjectSRTMatrix(gdl, arg1, &spD0, 1.0f, 0/*.0f*/, NULL);
                    }
                }
            }
            var_s7 = 0;
            temp_s4 = bss_0[i2]->unkA8;
            for (j = 0; j < bss_0[i2]->unk153; j++) {
                var_s1 = bss_0[i2]->unk0;
                gSPVertex((*gdl)++, OS_PHYSICAL_TO_K0(&temp_s4[var_s7]), data_1308[bss_0[i2]->unk15B] * (spB4 + 1), 0);
                for (var_s0 = data_11CC[bss_0[i2]->unk15B] * spB4; var_s0 > 16; var_s0 -= 16) {
                    dlTriangles(gdl, var_s1, 16);
                    var_s1 += 16;
                }
                dlTriangles(gdl, var_s1, var_s0);
                var_s7 += spB4 * data_1308[bss_0[i2]->unk15B];
            }
        }
    }

    return 0;
}

// offset: 0x344C | func: 6
static void projgfx_func_344C(u8 arg0, s32 arg1) {
    s32 i;
    SRT sp54;

    for (i = 0; i < ARRAYCOUNT_S(bss_0); i++) {
        if ((bss_0[i] != NULL) && ((arg0 == bss_0[i]->unk148) || (arg1 != 0))) {
            if (bss_0[i]->unkBC != NULL) {
                bss_0[i]->unkBC->flags = 0x42;
                bss_0[i]->unkBC->id = 0;
                bss_0[i]->unkBC->type = 0;
                if (bss_0[i]->unk124 & 1) {
                    gDLL_11_Newlfx->vtbl->DoAction(bss_0[i]->unkB0, bss_0[i]->unkB0, bss_0[i]->unkBC, 0, 0, &sp54);
                } else {
                    gDLL_11_Newlfx->vtbl->DoAction(NULL, NULL, bss_0[i]->unkBC, 0, 0, &sp54);
                }
                mmFree(bss_0[i]->unkBC);
            }
            if (bss_0[i]->unkAC != NULL) {
                objFreeObject(bss_0[i]->unkAC);
            }
            mmFree(bss_0[i]->unk14C);
            bss_0[i]->unk14C = 0;
            if (bss_0[i]->unkB8 != NULL) {
                texFreeTexture(bss_0[i]->unkB8);
            }
            bss_0[i]->unkB8 = 0;
            mmFree(bss_0[i]);
            bss_0[i] = NULL;
            data_132C -= 1;
        }
    }
}


// offset: 0x3654 | func: 7 | export: 6
s16 projgfx_Func6(s16 arg0, f32 arg1) {
    s32 found;
    s32 i;

    i = 0;
    found = FALSE;
    for (; i < ARRAYCOUNT_S(bss_0) - 1; i++) {
        if (bss_0[i] != NULL && (arg0 == bss_0[i]->unk148)) {
            bss_0[i]->unk118 = arg1;
            found = TRUE;
        }
    }

    if (found != FALSE) {
        return arg0;
    }

    return -1;
}

// offset: 0x3748 | func: 8 | export: 7
s32 projgfx_Func7(UNK_TYPE_32 arg0, Vec3f* arg1, Vec3f* arg2, UNK_TYPE_32 arg3) {
    arg2->f[0] = arg1->f[0];
    arg2->f[1] = arg1->f[1];
    arg2->f[2] = arg1->f[2];
    return 0;
}

// offset: 0x3774 | func: 9
static void projgfx_func_3774(Projgfx_Bss0* arg0, s32 arg1, SRT* arg2) {
    Object* var_s1;

    if (arg0->unkB0 != NULL) {
        var_s1 = arg0->unkB0;
    } else {
        var_s1 = NULL;
    }

    if (arg1 == 0) {
        arg0->unkBC = NULL;
        arg0->unkBC = mmAlloc(sizeof(LightAction), ALLOC_TAG_LFX_COL, ALLOC_NAME("pgfx:mlight1"));
        if (arg0->unkBC == NULL) {
            STUBBED_PRINTF("warning in projgfx dll no spare memory available\n");
            return;
        }

        arg0->unkBC->flags = 0x11;
        if (arg0->unk124 & 1) {
            arg0->unkBC->flags = 0x41;
        }
        arg0->unkBC->flags2 = 0;
        arg0->unkBC->id = 0;
        arg0->unkBC->r1 = 0;
        arg0->unkBC->g1 = 0;
        arg0->unkBC->b1 = 0;
        arg0->unkBC->r2 = 0x9B;
        arg0->unkBC->g2 = 0x7D;
        arg0->unkBC->b2 = 0xFF;
        arg0->unkBC->slot = 0xFFFE;
        arg0->unkBC->type = 0;
        arg0->unkBC->unk1c = 1;
        arg0->unkBC->timer = 0;
        arg0->unkBC->unk2 = 0;
        arg0->unkBC->x = 0;
        arg0->unkBC->y = 0;
        arg0->unkBC->z = 0;
        arg0->unkBC->unka = 0x15;
        arg0->unkBC->unkC = -0x3D;
        arg0->unkBC->max = 0xFF;
        arg0->unkBC->min = 0;
        arg0->unkBC->maxRange = 0xC8;
        arg0->unkBC->minRange = 0x8C;
        arg0->unkBC->unk21 = 0;
        if (arg0->unk124 & 1) {
            gDLL_11_Newlfx->vtbl->DoAction(NULL, NULL, arg0->unkBC, 0, 0, arg2);
        } else {
            gDLL_11_Newlfx->vtbl->DoAction(var_s1, var_s1, arg0->unkBC, 0, 0, NULL);
        }

        return;
    }

    if (arg1 == 1) {
        arg0->unkBC->x = arg2->transl.f[0];
        arg0->unkBC->y = arg2->transl.f[1];
        arg0->unkBC->z = arg2->transl.f[2];
        arg0->unkBC->type = 0;
        arg0->unkBC->flags2 = 8;
        if (arg0->unk124 & 1) {
            arg0->unkBC->flags = 0x41;
            gDLL_11_Newlfx->vtbl->DoAction(NULL, NULL, arg0->unkBC, 0, 0, arg2);
        } else {
            arg0->unkBC->flags = 1;
            gDLL_11_Newlfx->vtbl->DoAction(var_s1, var_s1, arg0->unkBC, 0, 0, NULL);
        }
        arg0->unkBC->flags2 ^= 8;
        return;
    }

    if (arg1 == 2) {
        arg0->unkBC->flags = 2;
        arg0->unkBC->id = 0;
        arg0->unkBC->type = 0;
        arg0->unkBC->slot = (u16) var_s1->unkD6;
        if (arg0->unk124 & 1) {
            gDLL_11_Newlfx->vtbl->DoAction(NULL, NULL, arg0->unkBC, 0, 0, arg2);
        } else {
            gDLL_11_Newlfx->vtbl->DoAction(var_s1, var_s1, arg0->unkBC, 0, 0, NULL);
        }
        mmFree(arg0->unkBC);
        arg0->unkBC = NULL;
    }
}

// offset: 0x3B60 | func: 10
static s32 projgfx_func_3B60(void) {
    s32 stop;
    s32 i;

    i = 0;
    stop = FALSE;
    while (i < ARRAYCOUNT_S(bss_0) && stop == FALSE) {
        if (bss_0[i] == NULL) {
            stop = TRUE;
        }
        i++;
    }

    i--;

    if (stop == FALSE) {
        return -1;
    }

    return i;
}

// offset: 0x3BC8 | func: 11
static void projgfx_func_3BC8(f32* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4, f32* arg5, f32* arg6, f32* arg7, f32* arg8, s32 arg9) {
    f32 var_fv0;
    f32 var_fv1;
    s32 i;

    var_fv0 = 1.0f / (arg9 - 1);
    var_fv1 = 0.0f;
    for (i = 0; i < arg9; i++) {
        arg3[i] = arg0[1] + ((arg0[2] - arg0[1]) * var_fv1);
        arg4[i] = arg1[1] + ((arg1[2] - arg1[1]) * var_fv1);
        arg5[i] = arg2[1] + ((arg2[2] - arg2[1]) * var_fv1);
        arg6[i] = 0.0f;
        arg7[i] = 0.0f;
        arg8[i] = 0.0f;
        var_fv1 += var_fv0;
    }
}
