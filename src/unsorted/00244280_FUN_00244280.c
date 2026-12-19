#include "m2c_prelude.h"
#include "resource_translation_context.h"
#include "vector_math.h"
#include "vu_matrix_state.h"

typedef union SceneVec {
    u128 align;
    f32 lane[4];
} SceneVec;

typedef struct SideEffectBank {
    u8 reserved00[0x40];
    u8 *descriptor;
    u8 reserved44[0x43C];
} SideEffectBank;

typedef struct SideResourceRows {
    u8 reserved00[8];
    s32 index;
    u8 reserved0C[8];
    const void *header[1];
} SideResourceRows;

extern u8 *D_0046FE4C;
extern u8 *volatile D_00470570;
extern s32 D_00470238;
extern s32 FUN_00243dc0(s32);
extern void FUN_00209d70(const void *);
extern void FUN_00209c50(void);
extern void dispatch_descriptor_record_phase_callbacks(u8 *);

void FUN_00244280(void)
{
    SceneVec view_delta;
    SceneVec point;
    SceneVec direction;
    u8 *actor;
    s32 side;
    u8 *bank;

    side = 0;
    goto test;
render:
    {
        u8 *base = (u8 *)&((SideEffectBank *)D_0046FE4C)[side];
        bank = base + 0x10;
        if (*(u8 **)(base + 0x40)) {
            const SideResourceRows *rows =
                (const SideResourceRows *)(u32)FUN_00243dc0(side);
            s32 id = rows->index;
            u8 *scene;
            const u8 *matrix;

            {
                u32 base = (u32)side * 0x600u + 0x03004000;
                const void *header = ((const void *const *)((const u8 *)rows + 0x14))[id];
                D_00470238 = 0;
                set_resource_translation_context(header, base);
            }
            scene = D_00470570;
            actor = scene + (u32)side * 0x2020u + 0x830;
            {
                SceneVec *out = &direction;
                const SceneVec *view = *(const SceneVec **)(scene + 0x264);
                const u8 *position = actor + 0x650;
                /* Original VU0 actor-to-view direction. */
                asm volatile {
                    lqc2 vf1, 0(view)
                    lqc2 vf2, 0(position)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            scale_normalize_xyz_copy_and_return_length(-2.0f, direction.lane, direction.lane);
            {
                SceneVec *out = &point;
                const u8 *position = actor + 0x650;
                const SceneVec *delta = &direction;
                /* Original VU0 application of the scaled direction. */
                asm volatile {
                    lqc2 vf1, 0(position)
                    lqc2 vf2, 0(delta)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            push_vu_register_state(0);
            matrix = D_00470570 + 0x60;
            /* Original VU0 load of the scene matrix. */
            asm volatile {
                lqc2 vf28, 0(matrix)
                lqc2 vf29, 0x10(matrix)
                lqc2 vf30, 0x20(matrix)
                lqc2 vf31, 0x30(matrix)
            }
            {
                SceneVec *out = &view_delta;
                const SceneVec *from = &point;
                const SceneVec *view = *(const SceneVec **)(D_00470570 + 0x264);
                /* Original VU0 view-to-draw-point delta. */
                asm volatile {
                    lqc2 vf1, 0(view)
                    lqc2 vf2, 0(from)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
            }
            FUN_00209d70(&view_delta);
            copy_vu_matrix_stack_top_or_load(0);
            {
                const SceneVec *position = &point;
                /* Original VU0 translation of the active scene matrix. */
                asm volatile {
                    lqc2 vf1, 0(position)
                    vmulax.xyzw acc, vf28, vf1x
                    vmadday.xyzw acc, vf29, vf1y
                    vmaddaz.xyzw acc, vf30, vf1z
                    vmaddw.xyzw vf31, vf31, vf0w
                }
            }
            dispatch_descriptor_record_phase_callbacks(*(u8 **)(bank + 0x30));
            pop_vu_register_states(1);
            FUN_00209c50();
        }
        ++side;
    }
test:
    if (side < 2)
        goto render;
}
