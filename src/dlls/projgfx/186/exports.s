.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword dll_186_ctor
.dword dll_186_dtor

# export table
/*0*/ .dword dll_186_projgfx_Spawn
