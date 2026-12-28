.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword dll_199_ctor
.dword dll_199_dtor

# export table
/*0*/ .dword dll_199_projgfx_Spawn
