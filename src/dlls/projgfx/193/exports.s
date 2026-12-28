.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword dll_193_ctor
.dword dll_193_dtor

# export table
/*0*/ .dword dll_193_projgfx_Spawn
