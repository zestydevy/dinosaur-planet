.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword dll_204_ctor
.dword dll_204_dtor

# export table
/*0*/ .dword dll_204_projgfx_Spawn
