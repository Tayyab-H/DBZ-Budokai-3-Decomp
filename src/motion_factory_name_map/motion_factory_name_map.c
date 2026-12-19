#include "motion_object.h"

/* Target 0x0029D1E0. The target reloads the factory pointer from context +4
 * for every entry in the name list and stores each lookup as a signed halfword. */
void map_motion_factory_names_to_indices(int16_t *destination_indices,
                                         int32_t count,
                                         const void *factory_context,
                                         const char *const *names)
{
    const uint8_t *context = (const uint8_t *)factory_context;
    int32_t index;

    for (index = 0; index < count; ++index) {
        const MotionFactoryDescriptor *factory =
            *(const MotionFactoryDescriptor *const *)(context + 4u);

        destination_indices[index] =
            (int16_t)find_motion_factory_entry(factory, names[index]);
    }
}
