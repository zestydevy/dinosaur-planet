.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword SPScarab_ctor
.dword SPScarab_dtor

# export table
/*0*/ .dword SPScarab_obj_Setup
/*1*/ .dword SPScarab_obj_Control
/*2*/ .dword SPScarab_obj_Update
/*3*/ .dword SPScarab_obj_Print
/*4*/ .dword SPScarab_obj_Free
/*5*/ .dword SPScarab_obj_GetModelFlags
/*6*/ .dword SPScarab_obj_GetDataSize
