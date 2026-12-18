#ifndef _DLLS_735_H
#define _DLLS_735_H

#include "PR/ultratypes.h"
#include "game/objects/object.h"
#include "dll_def.h"

DLL_INTERFACE(DLL_735_DRbullet) {
    /*:*/ DLL_INTERFACE_BASE(DLL_IObject);
    /*7*/ s32 (*check_if_recycleable)(Object* self);
    /*8*/ void (*recycle)(Object* self, SRT* pFired, SRT* pTarget, f32 speed);
    /*9*/ void (*free_if_inactive)(Object* self);
    /*10*/ void (*set_explode_state)(Object* self);
};

#endif
