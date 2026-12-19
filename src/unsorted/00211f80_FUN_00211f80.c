#include "m2c_prelude.h"

typedef union Vec {
    s128 value;
    f32 lanes[4];
} Vec;

typedef struct Workspace {
    Vec cross;
    Vec axis;
} Workspace;

extern const Vec D_0044B920[];
extern s32 D_00470238;
extern void set_resource_translation_context(u8 *resource, s32 slot);
extern void set_descriptor_context_pointer(void *context);
extern void FUN_00209ca0(u8 *position, u8 *axis, u8 *cross);
extern void dispatch_descriptor_record_phase_callbacks(u8 *phase);
extern s32 pop_vu_register_states(u32 count);
extern void FUN_00209c50(void);

void FUN_00211f80(u8 *record)
{
    Workspace work;
    const Vec *source = D_0044B920;
    Vec *destination = &work.axis;
    u8 *payload;

    *destination = *source;
    payload = record + 0x20;
    if (*(u8 **)(record + 0x10) != 0) {
        u8 *resource;
        void *context;

        D_00470238 = 0;
        resource = *(u8 **)(payload + 0x20);
        if (resource != 0)
            set_resource_translation_context(resource, *(s32 *)(payload + 0x28));
        context = *(void **)(payload + 0x24);
        if (context != 0)
            set_descriptor_context_pointer(context);
        {
            Vec *cross = &work.cross;
            const Vec *axis = &work.axis;
            u8 *direction = payload + 0x10;
            /* Original VU0 cross product for the local basis. */
            asm volatile {
                lqc2 vf1, 0(axis)
                lqc2 vf2, 0(direction)
                vopmula.xyz ACC, vf1, vf2
                vopmsub.xyz vf1, vf2, vf1
                sqc2 vf1, 0(cross)
            }
        }
        FUN_00209ca0(payload, (u8 *)&work.axis, (u8 *)&work.cross);
        dispatch_descriptor_record_phase_callbacks(*(u8 **)(record + 0x10));
        pop_vu_register_states(1);
        FUN_00209c50();
    }
}
