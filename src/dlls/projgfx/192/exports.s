.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword dll_192_ctor
.dword dll_192_dtor

# export table
/*0*/ .dword dll_192_projgfx_Spawn
