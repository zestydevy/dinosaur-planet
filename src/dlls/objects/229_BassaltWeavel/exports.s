.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword BassaltWeavel_ctor
.dword BassaltWeavel_dtor

# export table
/*0*/ .dword BassaltWeavel_obj_Setup
/*1*/ .dword BassaltWeavel_obj_Control
/*2*/ .dword BassaltWeavel_obj_Update
/*3*/ .dword BassaltWeavel_obj_Print
/*4*/ .dword BassaltWeavel_obj_Free
/*5*/ .dword BassaltWeavel_obj_GetModelFlags
/*6*/ .dword BassaltWeavel_obj_GetDataSize
/*7*/ .dword BassaltWeavel_Func_1FD8
/*8*/ .dword BassaltWeavel_Func_1FEC
