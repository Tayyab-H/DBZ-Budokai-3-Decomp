/* Behavior reconstructions for the amMotion object size/factory path. */
#include <stdint.h>
#include <string.h>

extern float sqrtf(float value);

#include "motion_object.h"
#include "string_match.h"

int32_t find_motion_factory_entry(const MotionFactoryDescriptor *factory,
                                  const char *name);


/* Target 0x0013C720. Names whose first byte is 'X' are skipped on either
 * side. Only a positive underscore-boundary comparison copies a matrix. */
void copy_motion_matrices_by_name(MotionObject *destination,
                                  const MotionObject *source);


void initialize_motion_parameter_records(void *object,
                                         MotionObjectParameterSet *parameter_set);


extern void blend_motion_vector(MotionVector4 *destination,
                                const MotionVector4 *source,
                                float weight);


/*
 * Readable behavior model for the operation performed by targets 0x00142100
 * and 0x00142120. The target wrapper and hidden-register worker are retained
 * instruction-for-instruction in motion_object_vu.c; this pointer-based model
 * is used by neighboring C reconstructions that need the same matrix effect.
 */
extern void apply_quaternion_transform_to_vu_matrix_model(
    const MotionQuaternion *rotation,
    const MotionVector4 *translation);


/* Target 0x00142370: normalize to memory or compose into the current VU matrix. */
void normalize_motion_quaternion(MotionQuaternion *destination,
                                 const MotionQuaternion *source);


/* Target 0x001423F0: shortest-arc interpolation, to memory or current VU matrix. */
void lerp_motion_quaternion_shortest_arc(
    float weight,
    MotionQuaternion *destination,
    const MotionQuaternion *first,
    const MotionQuaternion *second);


/*
 * Target 0x00141CF0 builds the 3x3 rotation rows from x/y/z/w quaternion
 * components. A null matrix destination means the rows and optional
 * translation are loaded into the VU matrix registers instead.
 */
void write_motion_matrix_from_quaternion(float *destination,
                                         const MotionQuaternion *rotation,
                                         const MotionVector4 *translation);


void apply_motion_object_blend(MotionObject *object,
                               float parameter_blend,
                               float apply_weight);


/* Target 0x001A5350. Apply selector/value changes cached by the track sampler. */
void apply_motion_track_sample_to_object(
    MotionResourceIndexState *sample_state, float interpolation_weight);


uint32_t motion_object_storage_size(void *motion_descriptor,
                                    uint32_t options);


void *create_motion_object(void *motion_resource,
                           uint32_t options,
                           void *storage)
{
    uint32_t resource_address = (uint32_t)(uintptr_t)motion_resource;
    uint32_t object_address;
    uint32_t factory_table_address;
    uint32_t factory_address;

    g_pending_motion_resource_address = resource_address;
    object_address = *(uint32_t *)(uintptr_t)resource_address;
    factory_table_address = *(uint32_t *)(uintptr_t)(object_address + 0x1cu);
    factory_address = *(uint32_t *)(uintptr_t)factory_table_address;

    return initialize_motion_object(
        (MotionFactoryDescriptor *)(uintptr_t)factory_address,
        options,
        (MotionObject *)storage);
}
