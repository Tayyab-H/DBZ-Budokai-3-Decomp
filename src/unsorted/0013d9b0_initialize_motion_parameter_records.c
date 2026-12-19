#include "m2c_prelude.h"
#include "motion_object.h"
void initialize_motion_parameter_records(void *object, MotionObjectParameterSet *parameter_set)
{
    const volatile MotionObject *motion = (const volatile MotionObject *)object;
    const volatile MotionFactoryDescriptor *base =
        (const volatile MotionFactoryDescriptor *)(u32)motion->factory_descriptor_address;
    s32 count = base->element_count;
    s32 i = 0;
    goto test;
    next_record:
    {
        u32 d_stride = (u32)i << 6;
        u8 *target = (u8 *)(((const volatile MotionObjectParameterSet *)parameter_set)->records_address + d_stride);
        const u8 *source;
        u8 *lane;
        { const volatile MotionFactoryDescriptor *factory = (const volatile MotionFactoryDescriptor *)(u32)motion->factory_descriptor_address; u32 s_stride = (u32)i * 0x50u; lane = (u8 *)(factory->parameter_record_source_address + s_stride); }
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(lane)
            sqc2 vf1, 0(target)
        }
        lane = target + 0x10;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(lane)
        }
        { const volatile MotionFactoryDescriptor *factory = (const volatile MotionFactoryDescriptor *)(u32)motion->factory_descriptor_address; u32 s_stride = (u32)i * 0x50u; source = (const u8 *)(factory->parameter_record_source_address + s_stride) + 0x20u; }
        lane = target + 0x20;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(lane)
        }
        *((u32 *)(target + 0x30)) = 0xffffffffu;
        *((u32 *)(target + 0x34)) = 0xffffffffu;
        *((u32 *)(target + 0x38)) = 0xffffffffu;
        ++i;
    }
    test:
    if (i < count) goto next_record;
}
