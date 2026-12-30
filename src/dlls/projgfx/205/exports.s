.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword dll_205_ctor
.dword dll_205_dtor

# export table
/*0*/ .dword dll_205_projgfx_Spawn
