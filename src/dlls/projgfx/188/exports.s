.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword dll_188_ctor
.dword dll_188_dtor

# export table
/*0*/ .dword dll_188_projgfx_Spawn
