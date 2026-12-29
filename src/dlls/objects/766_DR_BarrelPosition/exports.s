.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword DRBarrelPosition_ctor
.dword DRBarrelPosition_dtor

# export table
/*0*/ .dword DRBarrelPosition_obj_Setup
/*1*/ .dword DRBarrelPosition_obj_Control
/*2*/ .dword DRBarrelPosition_obj_Update
/*3*/ .dword DRBarrelPosition_obj_Print
/*4*/ .dword DRBarrelPosition_obj_Free
/*5*/ .dword DRBarrelPosition_obj_GetModelFlags
/*6*/ .dword DRBarrelPosition_obj_GetDataSize
