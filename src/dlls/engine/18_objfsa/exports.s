.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword objfsa_ctor
.dword objfsa_dtor

# export table
/*0*/ .dword objfsa_Init
/*1*/ .dword objfsa_Tick
/*2*/ .dword objfsa_Func_5E0
/*3*/ .dword objfsa_Func_75C
/*4*/ .dword objfsa_SetState
/*5*/ .dword objfsa_Func_1F64
/*6*/ .dword objfsa_Func_20CC
/*7*/ .dword objfsa_Func_C84
/*8*/ .dword objfsa_Func_E60
/*9*/ .dword objfsa_Func_ED4
/*10*/ .dword objfsa_Func_F78
/*11*/ .dword objfsa_TurnToTarget
/*12*/ .dword objfsa_Func_1120
/*13*/ .dword objfsa_Func_11BC
/*14*/ .dword objfsa_Func_1280
/*15*/ .dword objfsa_Func_12F4
/*16*/ .dword objfsa_Func_13F4
/*17*/ .dword objfsa_Func_15D0
/*18*/ .dword objfsa_Func_1600
/*19*/ .dword objfsa_Func_162C
/*20*/ .dword objfsa_SpawnModgfx
/*21*/ .dword objfsa_SpawnParticles
/*22*/ .dword objfsa_Func_13E4
