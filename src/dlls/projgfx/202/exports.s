.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword dll_202_ctor
.dword dll_202_dtor

# export table
/*0*/ .dword dll_202_projgfx_Spawn
