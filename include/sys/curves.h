#ifndef _SYS_CURVES_H__
#define _SYS_CURVES_H__

#include "game/objects/object.h"
#include "sys/math.h"

typedef f32 (*SplineFunc)(f32* spline, f32 t, f32* rate);
typedef void (*SplineConverterFunc)(f32* in, f32* out);

// Note: This is a curve-specific version of the base ObjSetup struct, with additions
typedef struct {
/*00*/ s16 objId;
/*02*/ u8 quarterSize;
/*03*/ u8 unk3; // tricky walk group (curve types 0x24, 0x26)
/*04*/ union {
	struct {
	/*04*/ s8 unk4;
	/*05*/ s8 unk5;
	/*06*/ s8 unk6;
	/*07*/ s8 unk7;
	} base_type26;
    struct {
	/*04*/ u8 linkWalkGroups[4]; // walk groups that each link passes through or is located in
	} base_type24;
	struct {
	/*04*/ u16 unk4; // kyte flight group
	/*06*/ s8 unk6;
	/*07*/ s8 unk7;
	} base_type22;
    s8 unk4_s8[4];
    u8 unk4_u8[4];
};
/*08*/ Vec3f pos;
/*14*/ u32 uID;
/*18*/ s8 unk18; // "Loc id" ? see cfguardian.c
/*19*/ s8 curveType; // "CURVETYPE in default.dol"  2) KTrex, 3) RedEye, 1A) camera?, 1B) camera?, 1D) ThornTail, 1F) crawlSpace, 22) Kyte, 24) Tricky
/*1A*/ s8 unk1A;
/*1B*/ s8 unk1B;
/*1C*/ s32 links[4]; // "links" in default.dol
// TODO: struct split here?
/*2C*/ s8 unk2C; //yaw?
/*2D*/ s8 unk2D;
/*2E*/ u8 unk2E; 
/*2E*/ s8 unk2F; 
// TODO: some of this depends on the curve type
/*30*/ union {
    struct {
        /*30*/ u8 _unk30; 
        /*31*/ u8 unk31;
    } type0; // CFtreasRobo
    struct {
        /*30*/ u8 _unk30; 
        /*31*/ u8 unk31;
    } type2; // CFTreasSharpy
    struct {
        /*30*/ s32 pad30;
        /*34*/ s16 unk34;
        /*36*/ s16 unk36;
        /*38*/ s16 unk38;
    } type8;
    struct {
        s32 pad30;
        s16 unk34;
    } type15;
    struct {
        u8 _unk30[0x34 - 0x30];
        u8 unk34;
    } type1D;
    struct {
        /*30*/ u8 _unk30[0x34 - 0x30];
        /*34*/ s16 linkDist[4];
    } type1E; // EWTrobotpatrolB
    struct {
        /*30*/ s16 activeBit; // gameBit
        /*32*/ s16 usedBit; // gameBit
    } type22; // kyte
    struct {
        /*30*/ s16 activeBit; // gameBit
        /*32*/ s16 usedBit; // gameBit
    } type24; // tricky
    struct {
        /*30*/ s8 unk30; 
        /*31*/ s8 unk31;
        /*32*/ s8 unk32;
        /*33*/ s8 unk33;
        /*34*/ s8 unk34[4][4];
    } type26;
    struct {
        /*30*/ u8 unk30; 
        /*31*/ u8 unk31;
        /*32*/ u8 unk32;
        /*33*/ u8 unk33;
        /*34*/ u8 unk34;
    } unk;
    struct {
        /*30*/ u8 unk30;
        /*31*/ u8 unk31;
        /*32*/ u8 unk32;
        /*33*/ u8 unk33;
        /*34*/ s16 unk34;
        /*36*/ s16 unk36;
        /*38*/ s16 unk38;
        /*3A*/ s8 unk3A;
        /*3B*/ u8 unk3B; //flags
    } campath;
};
} CurveSetup;

// size: 0x9C
typedef struct {
/*00*/ f32 unk0; // lerp t-value from 0 to 1?
/*04*/ f32 unk4;
/*08*/ f32 unk8;
/*0C*/ f32 unkC;
/*10*/ s32 unk10;
/*14*/ f32 unk14[20];
/*64*/ f32 unk64;
/*68*/ Vec3f unk68; //lerp_result_x?
/*74*/ f32 unk74; //curve tangent x
/*78*/ f32 unk78; //curve tangent y
/*7C*/ f32 unk7C; //curve tangent z
/*80*/ s32 unk80;
/*84*/ f32* unk84;
/*88*/ f32* unk88;
/*8C*/ f32* unk8C;
/*90*/ s32 numControlPoints;
/*94*/ SplineFunc splineFunc;
/*98*/ SplineConverterFunc splineConverterFunc;
} CurvesStruct;

typedef struct Unk80006784 {
    f32 unk0[6];
} Unk80006784;

typedef struct Unk80006908 {
    Vec4f unk0;
    Vec4f unk10;
    f32 unk20;
} Unk80006908;

f32 curvesBSpline(f32* spline, f32 t, f32* rate);
void curvesBSplineConverter(f32* in, f32* out);
f32 curvesHermite(f32* spline, f32 t, f32* rate);
void curvesHermiteConverter(f32* in, f32* out);
f32 curvesBezier(f32* spline, f32 t, f32* rate);
void curvesBezierConverter(f32* in, f32* out);
f32 curvesCatmullRom(f32* s, f32 t, f32* rate);
void curvesCatmullRomConverter(f32* in, f32* out);
f32 curvesLinear(f32* s, f32 t, f32* rate);
void curvesLinearConverter(f32* in, f32* out);

void curvesMove(CurvesStruct *arg0);
void curvesSetupMoveNetworkCurve(CurvesStruct *arg0);
f32 curves_func_80006E04(Unk80006784 *, f32);
f32 curves_func_80006CFC(Unk80006784 *, f32, f32);
s32 curves_func_800053B0(CurvesStruct* arg0, f32 arg1);
void curves_func_8000598C(f32* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4, f32* arg5, s32 arg6, SplineConverterFunc arg7);
void curves_func_80005E60(f32 *arg0, f32 *arg1, f32* arg2, f32* arg3, f32 *arg4, f32 *arg5, f32 *arg6, f32 *arg7, f32 *arg8, s32 arg9, void (*arg10)(f32*, f32*, f32*, f32*));

#endif
