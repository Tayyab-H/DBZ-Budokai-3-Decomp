#include "m2c_prelude.h"
#include <stddef.h>

typedef union { u128 aligned; f32 lane[4]; } RigPoint;
typedef struct { RigPoint col[4]; } RigMatrix;
typedef struct {
    u8 pad00[0x48];
    s16 index;
} RigBone;
typedef struct {
    u8 pad00[0x40];
    RigBone *bone;
} RigNodeResource;
typedef struct RigNode RigNode;
struct RigNode {
    RigMatrix world;
    RigMatrix local;
    u8 pad80[0xA0];
    RigNode *previous;
    RigNode *next;
    RigNodeResource *resource;
};
typedef struct {
    u8 pad00[0x408];
    u32 matrix_address;
} RigMotion;
typedef struct {
    RigPoint point;
    u8 pad10[0x20 - sizeof(RigPoint)];
} RigSample;
typedef struct {
    u8 pad00[0x1E];
    s16 count;
    u8 pad20[0x60];
    RigSample samples[];
} RigSettings;
typedef struct {
    RigMotion *motion;
    RigNode *node;
    u8 pad08[4];
    RigSettings *settings;
    RigPoint positions[8];
    s16 matrix_indices[8];
} RigDriver;

typedef char RigLayouts[(sizeof(RigPoint) == 0x10 &&
    sizeof(RigSample) == 0x20 && offsetof(RigSettings, samples) == 0x80 &&
    offsetof(RigNode, previous) == 0x120 && offsetof(RigNode, resource) == 0x128 &&
    offsetof(RigDriver, matrix_indices) == 0x90 && offsetof(RigMotion, matrix_address) == 0x408) ? 1 : -1];

extern RigDriver *volatile D_00470594;
extern RigSettings *volatile D_00470598;
extern RigNode *volatile D_0047059C;
extern RigNodeResource *volatile D_004705A0;
extern RigMotion *volatile D_004705B0;
extern RigMatrix *volatile D_004705B4;
extern RigMatrix *volatile D_004705B8;
extern RigMatrix *D_0046FDA0;
extern RigMatrix *D_0046FDB0;
extern void save_vu_matrix_and_load_optional(const void *);
extern void transform_vectors_with_vu_matrix(const void *);
extern void FUN_001d33e0(void);

void FUN_001d3b60(void *context)
{
    RigDriver *driver = (RigDriver *)context;
    RigDriver *render;
    RigSettings *settings;
    RigMotion *motion;
    const RigPoint *sample;
    s32 i;
    D_00470594 = driver;
    i = 0;
    {
        RigSettings *settings_input = driver->settings;
        RigMotion *motion_input;
        RigNode *node_input;
        render = D_00470594;
        D_00470598 = settings_input;
        motion_input = driver->motion;
        settings = D_00470598;
        D_004705B0 = motion_input;
        node_input = driver->node;
        motion = D_004705B0;
        D_0047059C = node_input;
    }
    while (i < settings->count) {
        RigPoint *position;
        sample = &settings->samples[i].point;
        save_vu_matrix_and_load_optional(NULL);
        /* A missing optional bone is -1 in retail; the 0x40-byte span
         * before the matrix bank is inside the same motion allocation. */
        transform_vectors_with_vu_matrix((const void *)(motion->matrix_address +
            (u32)render->matrix_indices[i] * sizeof(RigMatrix)));
        position = (RigPoint *)((u8 *)render + (u32)i * 0x10 + 0x10);
        /* VU0: transform the sample with the current matrix, then restore it. */
        asm volatile {
            lqc2 vf1, 0(sample)
            vmulax.xyzw ACC, vf28, vf1
            vmadday.xyzw ACC, vf29, vf1
            vmaddaz.xyzw ACC, vf30, vf1
            vmaddw.xyzw vf1, vf31, vf0
            sqc2 vf1, 0(position)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
        ++i;
    }
    do {
        RigNode *node = D_0047059C;
        D_004705A0 = node->resource;
        D_004705B4 = &node->local;
        /* Retail carries the next node's address bias even at the tail. */
        D_004705B8 = (RigMatrix *)((u32)node->next + 0x40u);
        if (node->previous != NULL) {
            RigMatrix *destination;
            const RigMatrix *source;
            source = D_0046FDA0;
            destination = D_0046FDB0;
            /* VU0: copy the supplied base transform. */
            asm volatile {
                lqc2 vf1, 0(source)
                lqc2 vf2, 0x10(source)
                lqc2 vf3, 0x20(source)
                lqc2 vf4, 0x30(source)
                sqc2 vf1, 0(destination)
                sqc2 vf2, 0x10(destination)
                sqc2 vf3, 0x20(destination)
                sqc2 vf4, 0x30(destination)
            }
        } else {
            RigNodeResource *res;
            const RigMotion *rig;
            RigMatrix *destination;
            save_vu_matrix_and_load_optional(NULL);
            res = D_004705A0;
            rig = D_004705B0;
            transform_vectors_with_vu_matrix((const void *)(rig->matrix_address +
                (u32)res->bone->index * sizeof(RigMatrix)));
            destination = D_0046FDB0;
            /* VU0: write the selected bone matrix and restore the saved registers. */
            asm volatile {
                sqc2 vf28, 0(destination)
                sqc2 vf29, 0x10(destination)
                sqc2 vf30, 0x20(destination)
                sqc2 vf31, 0x30(destination)
                vmove.xyzw vf28, vf24
                vmove.xyzw vf29, vf25
                vmove.xyzw vf30, vf26
                vmove.xyzw vf31, vf27
            }
        }
        FUN_001d33e0();
        D_0047059C = D_0047059C->next;
    } while (D_0047059C);
}
