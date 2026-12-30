.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword dll_201_ctor
.dword dll_201_dtor

# export table
/*0*/ .dword dll_201_projgfx_Spawn
