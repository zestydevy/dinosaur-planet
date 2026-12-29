.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword BWAlphaAnim_ctor
.dword BWAlphaAnim_dtor

# export table
/*0*/ .dword BWAlphaAnim_obj_Setup
/*1*/ .dword BWAlphaAnim_obj_Control
/*2*/ .dword BWAlphaAnim_obj_Update
/*3*/ .dword BWAlphaAnim_obj_Print
/*4*/ .dword BWAlphaAnim_obj_Free
/*5*/ .dword BWAlphaAnim_obj_GetModelFlags
/*6*/ .dword BWAlphaAnim_obj_GetDataSize
