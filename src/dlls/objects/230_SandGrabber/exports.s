.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword SandGrabber_ctor
.dword SandGrabber_dtor

# export table
/*0*/ .dword SandGrabber_obj_Setup
/*1*/ .dword SandGrabber_obj_Control
/*2*/ .dword SandGrabber_obj_Update
/*3*/ .dword SandGrabber_obj_Print
/*4*/ .dword SandGrabber_obj_Free
/*5*/ .dword SandGrabber_obj_GetModelFlags
/*6*/ .dword SandGrabber_obj_GetDataSize
