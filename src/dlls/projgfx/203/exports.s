.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword dll_203_ctor
.dword dll_203_dtor

# export table
/*0*/ .dword dll_203_projgfx_Spawn
