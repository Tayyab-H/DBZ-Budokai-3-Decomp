#include "m2c_prelude.h"
typedef union Vector { f32 v[4]; u128 quad; } Vector;
typedef struct ResourceRenderFields {
    u8 pad[0x20]; const void *resource; u8 unknown[4]; s32 selector;
} ResourceRenderFields;
extern void FUN_00209c50(void);
extern void FUN_00209d70(void *);
extern void copy_vu_matrix_stack_top_or_load(void *);
extern void dispatch_descriptor_record_phase_callbacks(u8 *);
extern s32 pop_vu_register_states(u32);
extern s32 push_vu_register_state(const void *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32,f32 *,const f32 *);
extern void set_resource_translation_context(const void *,s32);
extern s32 D_00470238;
extern u8 *D_00470570;
void FUN_00215eb0(u8 *arg) {
    f32 midpoint[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    s16 actor_index=*(s16 *)(arg+0x1C);
    u8 *fields=arg+0x20;
    u8 *actor=(u8 *)((u32)D_00470570+(u32)(actor_index*0x2020)+0x830u);
    if(*(u8 **)(arg+0x10)) {
        D_00470238=0;
        { const void *context=*(void **)(fields+0x20);
        if(context) set_resource_translation_context(context,*(s32 *)(fields+0x28)); }
        push_vu_register_state(0);
        {
            u8 *out;
            u8 *first;
            u8 *peer=*(u8 **)(actor+0x1354);
            f32 half=0.5f;
            u32 half_bits;
            u8 *second;
            first=actor+0x650;
            out=(u8 *)&midpoint;
            second=peer+0x650;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1,0(first)
                lqc2 vf2,0(second)
                mfc1 half_bits,half
                qmtc2 half_bits,vf3
                vsub.xyz vf2,vf2,vf1
                vaddax.xyz acc,vf1,vf0x
                vmaddx.xyz vf1,vf2,vf3x
                sqc2 vf1,0(out)
            }
        }
        {
            u8 *out=(u8 *)&delta;
            u8 *mid=(u8 *)&midpoint;
            u8 *camera=*(u8 **)(D_00470570+0x264);
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1,0(camera)
                lqc2 vf2,0(mid)
                vsub.xyz vf1,vf1,vf2
                sqc2 vf1,0(out)
            }
        }
        scale_normalize_xyz_copy_and_return_length(-100.0f,delta,delta);
        {
            u8 *out=(u8 *)&midpoint;
            u8 *mid=(u8 *)&midpoint;
            u8 *direction=(u8 *)&delta;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1,0(mid)
                lqc2 vf2,0(direction)
                vadd.xyz vf1,vf1,vf2
                sqc2 vf1,0(out)
            }
        }
        {
            u8 *matrix=D_00470570+0x60;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf28,0(matrix)
                lqc2 vf29,0x10(matrix)
                lqc2 vf30,0x20(matrix)
                lqc2 vf31,0x30(matrix)
            }
        }
        {
            u8 *camera=*(u8 **)(D_00470570+0x264);
            u8 *out=(u8 *)&offset;
            u8 *mid=(u8 *)&midpoint;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1,0(camera)
                lqc2 vf2,0(mid)
                vsub.xyz vf1,vf1,vf2
                sqc2 vf1,0(out)
            }
        }
        FUN_00209d70(&offset);
        copy_vu_matrix_stack_top_or_load(0);
        {
            u8 *mid=(u8 *)&midpoint;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1,0(mid)
                vmulax.xyzw acc,vf28,vf1x
                vmadday.xyzw acc,vf29,vf1y
                vmaddaz.xyzw acc,vf30,vf1z
                vmaddw.xyzw vf31,vf31,vf0w
            }
        }
        dispatch_descriptor_record_phase_callbacks(*(u8 **)(arg+0x10));
        FUN_00209c50();
        pop_vu_register_states(1);
    }
}
