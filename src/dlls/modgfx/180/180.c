#include "sys/math.h"
#include "game/objects/object.h"
#include "dlls/engine/14_modgfx.h"
#include "sys/gfx/textable.h"
#include "sys/rand.h"
#include "dll.h"

/*0x0*/ static s16 data_0[] = {
    0, 600, 600, 15, 31, 600, 0, 600, 0, 0, -600, 0, 600, 15, 0, 600,
    0, -600, 31, 0, -600, 0, 600, 31, 0, 0, 600, -600, 31, 0
};
/*0x3C*/ static s16 data_3C[] = {
    0, 1, 2, 0, 2, 4, 0, 5, 4, 5, 4, 3, 0, 3, 5, 0,
    1, 3, 1, 2, 4, 1, 3, 4, 0, 0, 1, 2, 3, 0
};
/*0x78*/ static s16 data_78[] = { 0, 1, 2, 3, 4, 5 };
/*0x84*/ static s16 data_84 = 0;
/*0x88*/ static s16 data_88[] = { 0, 170, 0, 0, 0, 0, 0, 0 };

// offset: 0x0 | ctor
void dll_180_ctor(void* dll) { }

// offset: 0xC | dtor
void dll_180_dtor(void* dll) { }

// offset: 0x18 | func: 0 | export: 0
s32 dll_180_modgfx_Spawn(Object* obj, s32 type, SRT* transform, u32 flags, s32 arg4, s16* data) {
    u8 temp_s2;
    u8 temp_s3_2;
    u8 var_t2;
    s32 var_s6;
    ModelInstance* temp_s3 = obj->modelInsts[obj->modelInstIdx];
    Texture* spC8 = NULL;
    BlockShape* currentShape;
    SRT spAC;
    s32 i;
    s16 spA0[3] = { 5, 20, 0 };
    Block* temp_v0_2;
    BlockVertex* sp98;
    BlockShape* shapes;
    Model* temp_s0;
    s32 sp8C;
    Vec3f sp80;

    if (data != NULL) {
        spA0[0] = data[0];
        spA0[1] = data[1];
        spA0[2] = data[2];
    }

    if (obj == NULL) {
        STUBBED_PRINTF("!!!! This modgfx needs an owner object\n");
        return -1;
    }

    if (transform == NULL) {
        transform = &spAC;
    }

    if (transform->scale == 0/*.0f*/) {
        transform->scale = 1.0f;
    }

    spAC.transl.x = 0.0f;
    spAC.transl.y = 0.0f;
    spAC.transl.z = 0.0f;
    spAC.scale = transform->scale;
    spAC.roll = 0;
    dll_modgfx->Func12(obj, type, 6U, 1, 0);
    dll_modgfx->Func18(data_88);
    dll_modgfx->Func20(flags);
    var_s6 = mathRnd(spA0[0], spA0[1]);
    if (type == 0xC) {
        var_s6 = mathRnd(2, 6);
    } else if (type == 0xD) {
        var_s6 = mathRnd(2, 6);
    }

    temp_s0 = temp_s3->model;
    if (temp_s0->textureCount == 0) {
        return -1;
    }

    if (type == 0) {
        spC8 = temp_s0->materials[mathRnd(0, temp_s0->textureCount - 1)].texture;
        sp98 = (BlockVertex*) temp_s0->vertices;
    } else {
        temp_v0_2 = mapGetBlockByIndex(mapWorldCoordsToBlockIndex(obj->srt.transl.x, obj->srt.transl.f[1], obj->srt.transl.f[2]));
        if (temp_v0_2 != NULL) {
            shapes = temp_v0_2->shapes;
            for (var_s6 = 0; var_s6 < temp_v0_2->shapeCount; var_s6++) {
                currentShape = shapes + var_s6;
                if (type == currentShape->animatorID) {
                    currentShape->flags |= 0x200000;
                    sp8C = currentShape->materialIndex;
                }
            }
            spC8 = temp_v0_2->materials[sp8C].texture;
            sp98 = temp_v0_2->vertices;
        }
    }

    while (var_s6 != 0) {
        temp_s3_2 = mathRnd(0, 25);
        temp_s2 = mathRnd(0, 25);
        for (i = 0; i < 6; i++) {
            data_0[i * 5 + 3] = mathRnd(-5, 5) + temp_s3_2;
            data_0[i * 5 + 4] = mathRnd(-5, 5) + temp_s2;
        }
        dll_modgfx->Func13();
        dll_modgfx->Func14(8, sp98->cn[0], sp98->cn[1], sp98->cn[2], 6, data_78);
        data_84 = mathRnd(0, 5);
        var_t2 = mathRnd(0, 0xFF);
        dll_modgfx->Func14(8, var_t2, var_t2, var_t2, 1, &data_84);
        dll_modgfx->Func14(2, mathRnd(1, 3) * transform->scale, mathRnd(1, 3) * transform->scale, mathRnd(1, 3) * transform->scale, 6, data_78);
        dll_modgfx->Func15();
        dll_modgfx->Func14(0x80000000, 0.0f, -0.07f, 0.0f, 0, NULL);
        if (spA0[2] != 0) {
            dll_modgfx->Func14(0x100, 0.0f, mathRnd(-10, 10) * 300.0f, mathRnd(-10, 10) * 300.0f, 6, data_78);
        } else {
            dll_modgfx->Func14(0x100, 0.0f, mathRnd(-10, 10) * 500.0f, mathRnd(-10, 10) * 500.0f, 6, data_78);
        }
        sp80.f[0] = 0.0f;
        sp80.f[1] = mathRnd(0, transform->scale * 300/*.0f*/) + (transform->scale * 300.0f);
        sp80.f[2] = 0.0f;
        spAC.pitch = mathRnd(0, 9102);
        spAC.yaw = mathRnd(0, 0xFFFF);
        mathRotateRPY(&spAC, sp80.f);
        dll_modgfx->Func14(0x400000, sp80.f[0], sp80.f[1], sp80.f[2], 0, NULL);
        dll_modgfx->Func14(4, 0.0f, 0.0f, 0.0f, 6, data_78);
        dll_modgfx->Func19(transform, data_0, 6, data_3C, 8, 0, spC8);
        var_s6 -= 1;
    }

    spAC.roll = 0x2A;
    for (var_s6 = 5; var_s6 != 0; var_s6--) {
        gDLL_17_partfx->vtbl->spawn(obj, 5, &spAC, 1U, -1, NULL);
    }

    return dll_modgfx->Func21();
}
