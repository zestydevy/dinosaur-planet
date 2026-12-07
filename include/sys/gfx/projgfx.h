#ifndef _SYS_GFX_PROJGFX_H
#define _SYS_GFX_PROJGFX_H

#include "dll_def.h"
#include "sys/objects.h"

DLL_INTERFACE(DLL_IProjgfx) {
    /*:*/ DLL_INTERFACE_BASE(DLL);
    /*0*/ s32 (*Spawn)(struct Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s32 arg5, void* data); // last arg might always be SRT*?
};

#endif
