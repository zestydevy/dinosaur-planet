.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword dll_200_ctor
.dword dll_200_dtor

# export table
/*0*/ .dword dll_200_projgfx_Spawn
