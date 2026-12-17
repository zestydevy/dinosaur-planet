.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword SPDrape_ctor
.dword SPDrape_dtor

# export table
/*0*/ .dword SPDrape_obj_Setup
/*1*/ .dword SPDrape_obj_Control
/*2*/ .dword SPDrape_obj_Update
/*3*/ .dword SPDrape_obj_Print
/*4*/ .dword SPDrape_obj_Free
/*5*/ .dword SPDrape_obj_GetModelFlags
/*6*/ .dword SPDrape_obj_GetDataSize
