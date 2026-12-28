.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword dll_195_ctor
.dword dll_195_dtor

# export table
/*0*/ .dword dll_195_projgfx_Spawn
