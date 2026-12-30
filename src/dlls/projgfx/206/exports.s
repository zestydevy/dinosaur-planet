.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword dll_206_ctor
.dword dll_206_dtor

# export table
/*0*/ .dword dll_206_projgfx_Spawn
