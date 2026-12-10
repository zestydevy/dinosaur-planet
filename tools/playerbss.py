# Prints the offsets of DLL 210 .bss variables from the currently rebuilt DLL file.
# The .text section of the rebuilt DLL cannot contain reorderings (otherwise this script will not work)!

from io import BufferedReader
from pathlib import Path

import spimdisasm

from dino.dll import DLL
from dino.dll_analysis import analyze_dll
from dino.dll_syms_txt import DLLSymsTxt

with open("build/bin/assets/dlls/210.dll", "rb") as dll_file:
    dll_file: BufferedReader
    number = int(Path(dll_file.name).name.split(".")[0], base=0)
    data = dll_file.read()
    dll = DLL.parse(data)

    symbol_files: list[DLLSymsTxt] = []
    analyzed_dll = analyze_dll(dll, number, data, symbol_files, bss_size=0x1_0000)

funcs: dict[int, spimdisasm.mips.symbols.SymbolFunction] = {}
for func in analyzed_dll.text.symbolList:
    if not func.isFunction():
        continue
    assert(isinstance(func, spimdisasm.mips.symbols.SymbolFunction))

    funcs[func.vram] = func

bss_map: dict[int, int] = {}

def get_bss_var(func_vram: int, instr_vram: int, expected: int):
    func = funcs[func_vram]
    instr = func.instructions[(instr_vram - func_vram) // 4]
    #print(instr.disassemble())

    bss_map[expected] = instr.getImmediate()

##### func-locals
get_bss_var(0x81004910, 0x81004E44, expected=0x0)
get_bss_var(0x81004910, 0x81004D5C, expected=0x2)
# dummy types 2
get_bss_var(0x8100C3D0, 0x8100C5AC, expected=0x4)
get_bss_var(0x8100C3D0, 0x8100C5F0, expected=0x8)
get_bss_var(0x8100C3D0, 0x8100C60C, expected=0x14)
# dummy types 3
get_bss_var(0x81018630, 0x81018834, expected=0x1C)
get_bss_var(0x81018EAC, 0x81019C24, expected=0x20)
get_bss_var(0x81018EAC, 0x81019DAC, expected=0x24)
get_bss_var(0x81018EAC, 0x81019390, expected=0x28)
get_bss_var(0x81018EAC, 0x81019688, expected=0x2C)
get_bss_var(0x81018EAC, 0x81019818, expected=0x30)
get_bss_var(0x81018EAC, 0x8101900C, expected=0x34)
get_bss_var(0x8101034C, 0x810103A8, expected=0x38) # ?
get_bss_var(0x81009E00, 0x81009E18, expected=0x3C) # ?
# dummy types 1
get_bss_var(0x8100363C, 0x81003934, expected=0x40)

##### non-func-locals
get_bss_var(0x81000000, 0x81000010, expected=0x58)
get_bss_var(0x81000000, 0x810003EC, expected=0x19C)
get_bss_var(0x81000444, 0x810006C8, expected=0x1A0)
get_bss_var(0x81000444, 0x810004EC, expected=0x1A4)
get_bss_var(0x810044A4, 0x8100459C, expected=0x1A8)
get_bss_var(0x81000934, 0x81000CD0, expected=0x1AA)
get_bss_var(0x81004910, 0x810049BC, expected=0x1AC)
get_bss_var(0x8100A058, 0x8100A124, expected=0x1B0)
get_bss_var(0x8100A058, 0x8100A1E0, expected=0x1F8)
get_bss_var(0x8100BA38, 0x8100BCD0, expected=0x200)
get_bss_var(0x8100E14C, 0x8100E200, expected=0x202)
get_bss_var(0x8100E14C, 0x8100E404, expected=0x204)
get_bss_var(0x8100E14C, 0x8100E410, expected=0x208)
get_bss_var(0x81000934, 0x81000ACC, expected=0x20C)
get_bss_var(0x8101AAD8, 0x8101ABD4, expected=0x210)
get_bss_var(0x81000444, 0x81000910, expected=0x220)
get_bss_var(0x81000444, 0x81000920, expected=0x224)

bss_vars = [(e[0], e[1]) for e in bss_map.items()]
bss_vars.sort(key=lambda x: x[1])

for var in bss_vars:
    print(f"0x{var[1]:X}: ".ljust(10) + f"_bss_{var[0]:X}")
