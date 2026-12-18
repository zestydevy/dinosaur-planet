.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword DRLaserTurret_ctor
.dword DRLaserTurret_dtor

# export table
/*0*/ .dword DRLaserTurret_obj_Setup
/*1*/ .dword DRLaserTurret_obj_Control
/*2*/ .dword DRLaserTurret_obj_Update
/*3*/ .dword DRLaserTurret_obj_Print
/*4*/ .dword DRLaserTurret_obj_Free
/*5*/ .dword DRLaserTurret_obj_GetModelFlags
/*6*/ .dword DRLaserTurret_obj_GetDataSize
