#include "m2c_prelude.h"
#include "resource_translation_context.h"
void FUN_00209c50(void);
void FUN_00209d70(const void *);
void FUN_00215500(s32);
void dispatch_descriptor_record_phase_callbacks(void *);
void save_vu_matrix_and_load_optional(const void *);

extern u8 *D_0046FDCC;
extern u8 *D_0046FDD0;
extern s32 D_00470238;
extern u8 *D_00470570;
void FUN_00216d20(void)
{
    u8 *scene;
    if (*(s8 *)(D_00470570 + 0x8975) == 1)
        return;
    scene = D_0046FDD0;
    if (*(void **)(scene + 0x1a0) || *(void **)(scene + 0x1a4))
    {
        save_vu_matrix_and_load_optional(D_00470570 + 0x60);
        FUN_00209d70(*(void **)(D_00470570 + 0x260));
        /* VU0 macro code */
        asm volatile {
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
        scene = D_0046FDD0;
        if (*(void **)(scene + 0x1a0))
        {
            u8 *slots = scene + 0x188;
            u8 *actor = D_00470570 + 0x830;
            u8 *position;
            if (*(void **)scene)
            {
                D_00470238 = 0;
                set_resource_translation_context(*(void **)scene, 0x03001000u);
            }
            save_vu_matrix_and_load_optional(0);
            position = actor + (*(u32 *)(slots + 0x10) * 16u) + 0x650;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(position)
                vmulax.xyzw acc, vf28, vf1x
                vmadday.xyzw acc, vf29, vf1y
                vmaddaz.xyzw acc, vf30, vf1z
                vmaddw.xyzw vf31, vf31, vf0w
            }
            dispatch_descriptor_record_phase_callbacks(*(void **)(slots + 0x18));
            /* VU0 macro code */
            asm volatile {
                vmove.xyzw vf28, vf24
                vmove.xyzw vf29, vf25
                vmove.xyzw vf30, vf26
                vmove.xyzw vf31, vf27
            }
            if (*(s32 *)(*(u8 **)(slots + 0x18) + 0x38) < 0)
                *(void **)(slots + 0x18) = 0;
        }
        scene = D_0046FDD0;
        if (*(void **)(scene + 0x1a4))
        {
            u8 *slots = scene + 0x188;
            u8 *actor = D_00470570 + 0x2850;
            u8 *position;
            if (*(void **)scene)
            {
                D_00470238 = 0;
                set_resource_translation_context(*(void **)scene, 0x03001000u);
            }
            save_vu_matrix_and_load_optional(0);
            position = actor + (*(u32 *)(slots + 0x14) * 16u) + 0x650;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(position)
                vmulax.xyzw acc, vf28, vf1x
                vmadday.xyzw acc, vf29, vf1y
                vmaddaz.xyzw acc, vf30, vf1z
                vmaddw.xyzw vf31, vf31, vf0w
            }
            dispatch_descriptor_record_phase_callbacks(*(void **)(slots + 0x1c));
            /* VU0 macro code */
            asm volatile {
                vmove.xyzw vf28, vf24
                vmove.xyzw vf29, vf25
                vmove.xyzw vf30, vf26
                vmove.xyzw vf31, vf27
            }
            if (*(s32 *)(*(u8 **)(slots + 0x1c) + 0x38) < 0)
                *(void **)(slots + 0x1c) = 0;
        }
        FUN_00209c50();
    }
    if (*(s32 *)(D_0046FDCC + 0x8c))
        FUN_00215500(0x10);
}
