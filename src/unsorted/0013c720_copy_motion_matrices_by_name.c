#include "m2c_prelude.h"
#include "motion_object.h"
extern s32 strings_match_at_underscore_boundary(const char *,const char *);
extern void *memcpy_00125740(void *,const void *,u32);
static inline const char *entry_name(const volatile MotionObject *object, s32 index)
{
    const volatile MotionFactoryDescriptor *f =
        (const volatile MotionFactoryDescriptor *)(u32)object->factory_descriptor_address;
    u32 offset = (u32)index << 5;
    return (const char *)(f->entry_table_address + offset);
}
void copy_motion_matrices_by_name(MotionObject *destination, const MotionObject *source)
{
    const volatile MotionObject *to = (const volatile MotionObject *)destination;
    const volatile MotionObject *from = (const volatile MotionObject *)source;
    s32 from_index = 0;
    s32 to_index;
    s32 comparison;
    goto source_test;
source_next:
    comparison = 0;
    to_index = 0;
    goto target_test;
target_next:
    if (*(const signed char *)entry_name(from, from_index) == 'X')
        goto skip_target;
    if (*(const signed char *)entry_name(to, to_index) == 'X')
        goto skip_target;
    {
        const char *from_name = entry_name(from, from_index);
        const char *to_name = entry_name(to, to_index);
        comparison = strings_match_at_underscore_boundary(from_name, to_name);
    }
    if (comparison > 0) goto target_found;
skip_target:
    ++to_index;
target_test:
    if (to_index < to->element_count) goto target_next;
target_found:
    if (comparison > 0) {
        u32 to_offset = (u32)to_index << 7;
        void *dst = (void *)(to->matrix_region_main + to_offset);
        u32 from_offset = (u32)from_index << 7;
        const void *src = (const void *)(from->matrix_region_main + from_offset);
        memcpy_00125740(dst, src, 0x80);
    }
    ++from_index;
source_test:
    if (from_index < from->element_count) goto source_next;
}
