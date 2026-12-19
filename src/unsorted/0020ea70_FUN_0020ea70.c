#include "m2c_prelude.h"
#include "vu_matrix_state.h"
#include <stddef.h>

typedef union ViewVector {
    u128 alignment;
    f32 lane[4];
} ViewVector;

typedef struct EffectSlot {
    ViewVector position;
    ViewVector offset;
    u8 reserved_020[0x20];
    f32 transform[4][4];
    u8 reserved_080[0x20B8];
    f32 view_distance;
    f32 reserved_213C;
} EffectSlot;

typedef char EffectLayout[(sizeof(EffectSlot) == 0x2140 &&
    offsetof(EffectSlot, transform) == 0x40 &&
    offsetof(EffectSlot, view_distance) == 0x2138) ? 1 : -1];

typedef struct Workspace {
    ViewVector delta;
    ViewVector position;
    ViewVector unit;
} Workspace;

extern EffectSlot D_00568C90[];
extern u8 *D_00470570;
extern f32 normalize_vector3_in_place(f32 vector[4]);
extern void scale_vector4(f32 scale, f32 destination[4], const f32 source[4]);

void FUN_0020ea70(s32 slot)
{
    Workspace work;
    EffectSlot *entry = (EffectSlot *)((u32)D_00568C90 + (u32)slot * 0x2140u);

    {
        const u8 *view = *(u8 **)(D_00470570 + 0x264);
        ViewVector *destination = &work.delta;
        const u8 *second = view + 0x10;
        /* Original VU0 subtraction of the active view vectors. */
        asm volatile {
            lqc2 vf1, 0(second)
            lqc2 vf2, 0(view)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(destination)
        }
    }
    {
        ViewVector *destination = &work.unit;
        const ViewVector *source = &work.delta;
        /* Original VU0 copy into the vector to be normalized. */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(destination)
        }
    }
    normalize_vector3_in_place(work.unit.lane);
    scale_vector4(entry->view_distance, work.unit.lane, work.unit.lane);

    {
        const u8 *view = *(u8 **)(D_00470570 + 0x264);
        ViewVector *position = &work.position;
        const ViewVector *unit = &work.unit;
        /* Original VU0 view-relative position. */
        asm volatile {
            lqc2 vf1, 0(view)
            lqc2 vf2, 0(unit)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(position)
        }
    }
    {
        ViewVector *destination = &work.position;
        const ViewVector *position = &work.position;
        const ViewVector *offset = &entry->offset;
        /* Original VU0 addition of the effect's local offset. */
        asm volatile {
            lqc2 vf1, 0(position)
            lqc2 vf2, 0(offset)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(destination)
        }
    }
    {
        const ViewVector *position = &work.position;
        /* Original VU0 copy to the effect's position. */
        asm volatile {
            lqc2 vf1, 0(position)
            sqc2 vf1, 0(entry)
        }
    }
    save_vu_matrix_and_load_optional(entry->transform);
    {
        const ViewVector *position = &work.position;
        /* Original VU0 loading of the current translation. */
        asm volatile {
            lqc2 vf31, 0(position)
        }
    }
    {
        f32 (*matrix)[4] = entry->transform;
        /* Original VU0 transform update and restoration of the caller basis. */
        asm volatile {
            sqc2 vf28, 0(matrix)
            sqc2 vf29, 0x10(matrix)
            sqc2 vf30, 0x20(matrix)
            sqc2 vf31, 0x30(matrix)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
    }
}
