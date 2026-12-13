.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword dll_189_ctor
.dword dll_189_dtor

# export table
/*0*/ .dword dll_189_projgfx_Spawn
