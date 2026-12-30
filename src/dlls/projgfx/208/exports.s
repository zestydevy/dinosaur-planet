.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword dll_208_ctor
.dword dll_208_dtor

# export table
/*0*/ .dword dll_208_projgfx_Spawn
