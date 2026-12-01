#!/usr/bin/env python3

import argparse

from progress import get_all_dll_progress

def print_nonmatching_dlls(reverse: bool, sort_by_num: bool):
    dlls = get_all_dll_progress()
    
    dlls = [
        {
            "dll": d, 
            "ratio": d.matching_bytes / d.total_bytes if d.total_bytes != 0 else 0
        } for d in dlls
    ]

    if sort_by_num:
        dlls.sort(key=lambda x: x["dll"].number, reverse=reverse)
    else:
        dlls.sort(key=lambda x: (x["ratio"], -x["dll"].number if reverse else x["dll"].number), reverse=reverse)
    dlls = [d for d in dlls if d["ratio"] != 1.0]
    
    dll_engine = []
    dll_modgfx = []
    dll_projgfx = []
    dll_objects = []
    subcategories = [
        {"name": "Engine", "dlls": dll_engine},
        {"name": "Modgfx", "dlls": dll_modgfx},
        {"name": "Projgfx", "dlls": dll_projgfx},
        {"name": "Objects", "dlls": dll_objects},
    ]
    
    for dll in dlls:
        if dll['dll'].number >= 210:
            subcategory = dll_objects
        elif dll['dll'].number >= (185 + 1):
            subcategory = dll_projgfx
        elif dll['dll'].number >= (103 + 1):
            subcategory = dll_modgfx
        else:
            subcategory = dll_engine
    
        subcategory.append(dll)
    
    for subcategory in subcategories:
        if len(subcategory["dlls"]) > 0:
            print(f"{subcategory['name']}:")
            for dll in subcategory["dlls"]:
                line = " "
                line += f" {dll['dll'].number}:".ljust(5)
                line += f" {dll['ratio'] * 100:.2f}%".ljust(10)
                line += f" {dll['dll'].matching_funcs}/{dll['dll'].total_funcs} funcs".ljust(15)
                line += f" {dll['dll'].matching_bytes / 1024:.2f}/{dll['dll'].total_bytes / 1024:.2f} KiB"
                print(line)

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Lists all nonmatching DLLs.")
    parser.add_argument("-d", "--descending", action="store_true", help="Sort by progress descending (default ascending).", default=False)
    parser.add_argument("--by-num", dest="by_num", action="store_true", help="Sort by DLL number instead of progress.", default=False)

    args = parser.parse_args()

    print_nonmatching_dlls(reverse=args.descending, sort_by_num=args.by_num)
    