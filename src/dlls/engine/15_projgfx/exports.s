.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword projgfx_ctor
.dword projgfx_dtor

# export table
/*0*/ .dword projgfx_Func0
/*1*/ .dword projgfx_Func1
/*2*/ .dword projgfx_Func2
/*3*/ .dword projgfx_Func3
/*4*/ .dword projgfx_Func4
/*5*/ .dword projgfx_Func5
/*6*/ .dword projgfx_Func6
/*7*/ .dword projgfx_Func7
