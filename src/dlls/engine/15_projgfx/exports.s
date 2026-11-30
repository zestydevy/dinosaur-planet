.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword dll_15_ctor
.dword dll_15_dtor

# export table
/*0*/ .dword dll_15_Func0
/*1*/ .dword dll_15_Func1
/*2*/ .dword dll_15_Func2
/*3*/ .dword dll_15_Func3
/*4*/ .dword dll_15_Func4
/*5*/ .dword dll_15_Func5
/*6*/ .dword dll_15_Func6
/*7*/ .dword dll_15_Func7
