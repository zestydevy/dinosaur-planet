.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword dll_190_ctor
.dword dll_190_dtor

# export table
/*0*/ .dword dll_190_projgfx_Spawn
