.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword SPShopKeeper_ctor
.dword SPShopKeeper_dtor

# export table
/*0*/ .dword SPShopKeeper_obj_Setup
/*1*/ .dword SPShopKeeper_obj_Control
/*2*/ .dword SPShopKeeper_obj_Update
/*3*/ .dword SPShopKeeper_obj_Print
/*4*/ .dword SPShopKeeper_obj_Free
/*5*/ .dword SPShopKeeper_obj_GetModelFlags
/*6*/ .dword SPShopKeeper_obj_GetDataSize
