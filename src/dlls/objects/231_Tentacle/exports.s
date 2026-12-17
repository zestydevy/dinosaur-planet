.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword Tentacle_ctor
.dword Tentacle_dtor

# export table
/*0*/ .dword Tentacle_obj_Setup
/*1*/ .dword Tentacle_obj_Control
/*2*/ .dword Tentacle_obj_Update
/*3*/ .dword Tentacle_obj_Print
/*4*/ .dword Tentacle_obj_Free
/*5*/ .dword Tentacle_obj_GetModelFlags
/*6*/ .dword Tentacle_obj_GetDataSize
