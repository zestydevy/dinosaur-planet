.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword dll_196_ctor
.dword dll_196_dtor

# export table
/*0*/ .dword dll_196_projgfx_Spawn
