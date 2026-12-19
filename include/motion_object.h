#ifndef DBZ3_MOTION_OBJECT_H
#define DBZ3_MOTION_OBJECT_H

#include <stddef.h>
#include <stdint.h>

#include "character_motion_scale.h"
#include "motion_resource_index_state.h"

typedef struct MotionFactoryDescriptor {
    uint8_t unknown_00[0x10];
    int32_t element_count;
    uint32_t parameter_record_source_address;
    uint32_t unknown_18;
    uint32_t entry_table_address;
} MotionFactoryDescriptor;

typedef struct MotionFactoryEntry {
    char name[0x20];
} MotionFactoryEntry;

typedef struct MotionObjectParameterSet {
    uint32_t encoded_channel_selector; /* upper/lower 16-bit selectors */
    uint32_t unknown_04;
    float current_frame;
    float previous_frame;
    uint32_t records_address;
} MotionObjectParameterSet;

typedef struct MotionVector4 {
    float x;
    float y;
    float z;
    float w;
} MotionVector4;

typedef struct MotionQuaternion {
    float x;
    float y;
    float z;
    float w;
} MotionQuaternion;

typedef struct MotionTransformParameterRecord {
    MotionQuaternion rotation;      /* +0x00 */
    MotionVector4 translation;      /* +0x10 */
    MotionVector4 scale;            /* +0x20 */
    uint32_t auxiliary_words[4];    /* +0x30 */
} MotionTransformParameterRecord;

typedef struct MotionMatrixRecord {
    float matrix[16];               /* +0x00 */
    MotionQuaternion rotation;      /* +0x40 */
    MotionVector4 translation;      /* +0x50 */
    MotionVector4 scale;            /* +0x60 */
    uint32_t unknown_70[4];         /* +0x70 */
} MotionMatrixRecord;

/* Transform-tree record fields used by 0x001D53D0 and the chain solvers. */
typedef struct MotionFactoryTransformEntry {
    MotionQuaternion rotation;          /* +0x00 */
    MotionVector4 translation;           /* +0x10 */
    uint8_t unknown_20_to_37[0x18];
    struct MotionFactoryTransformEntry *hierarchy_child; /* +0x38 */
    struct MotionFactoryTransformEntry *next_sibling;    /* +0x3c */
    struct MotionFactoryTransformEntry *chain_child;     /* +0x40 */
    uint32_t unknown_44;
    int16_t transform_slot;              /* +0x48 */
    uint8_t unknown_4a[6];
} MotionFactoryTransformEntry;

/*
 * Observed prefix of the variable-sized amMotion object. The pointer list at
 * +0x08 is provisioned for the 0x100 entries that fit before +0x408; remaining
 * fields use names tied to their offsets until their meanings are known.
 */
typedef struct MotionObject {
    uint32_t pending_resource_address;          /* +0x000 */
    uint32_t factory_descriptor_address;        /* +0x004 */
    uint32_t element_matrix_addresses[0x100];   /* +0x008 */
    uint32_t source_matrix_region_address;      /* +0x408 */
    uint32_t lookup_result_40c;                 /* +0x40c */
    int32_t lookup_sentinel_410;                /* +0x410 */
    uint32_t initialized_word_414;              /* +0x414 */
    int32_t element_count;                      /* +0x418 */
    MotionObjectParameterSet parameters_41c;     /* +0x41c */
    uint32_t unknown_430[3];                    /* +0x430 */
    MotionObjectParameterSet parameters_43c;     /* +0x43c */
    uint32_t unknown_450[3];                    /* +0x450 */
    uint32_t matrix_region_main;                /* +0x45c */
    uint32_t optional_matrix_region_460;        /* +0x460 */
    uint32_t transformed_matrix_region;         /* +0x464 */
    uint32_t transformed_matrix_region_end;     /* +0x468 */
    uint32_t unknown_46c[16];                   /* +0x46c */
    int32_t sentinel_4ac;                       /* +0x4ac */
    uint8_t unknown_fixed_storage[0x2000];      /* +0x4b0..+0x24af */
} MotionObject;

/* Compile-time checks for offsets measured in the target instruction stream. */
typedef char MotionFactoryDescriptor_count_offset_must_be_0x10[
    (offsetof(MotionFactoryDescriptor, element_count) == 0x10) ? 1 : -1];
typedef char MotionFactoryDescriptor_source_records_offset_must_be_0x14[
    (offsetof(MotionFactoryDescriptor, parameter_record_source_address) == 0x14) ? 1 : -1];
typedef char MotionFactoryDescriptor_entry_table_offset_must_be_0x1c[
    (offsetof(MotionFactoryDescriptor, entry_table_address) == 0x1c) ? 1 : -1];
typedef char MotionFactoryDescriptor_size_must_be_0x20[
    (sizeof(MotionFactoryDescriptor) == 0x20) ? 1 : -1];
typedef char MotionFactoryEntry_size_must_be_0x20[
    (sizeof(MotionFactoryEntry) == 0x20) ? 1 : -1];
typedef char MotionObjectParameterSet_records_offset_must_be_0x10[
    (offsetof(MotionObjectParameterSet, records_address) == 0x10) ? 1 : -1];
typedef char MotionObjectParameterSet_size_must_be_0x14[
    (sizeof(MotionObjectParameterSet) == 0x14) ? 1 : -1];
typedef char MotionTransformParameterRecord_size_must_be_0x40[
    (sizeof(MotionTransformParameterRecord) == 0x40) ? 1 : -1];
typedef char MotionMatrixRecord_size_must_be_0x80[
    (sizeof(MotionMatrixRecord) == 0x80) ? 1 : -1];
typedef char MotionFactoryTransformEntry_size_must_be_0x50[
    (sizeof(MotionFactoryTransformEntry) == 0x50) ? 1 : -1];
typedef char MotionFactoryTransformEntry_child_offset_must_be_0x38[
    (offsetof(MotionFactoryTransformEntry, hierarchy_child) == 0x38) ? 1 : -1];
typedef char MotionFactoryTransformEntry_chain_child_offset_must_be_0x40[
    (offsetof(MotionFactoryTransformEntry, chain_child) == 0x40) ? 1 : -1];
typedef char MotionFactoryTransformEntry_slot_offset_must_be_0x48[
    (offsetof(MotionFactoryTransformEntry, transform_slot) == 0x48) ? 1 : -1];
typedef char MotionObject_matrix_input_offset_must_be_0x408[
    (offsetof(MotionObject, source_matrix_region_address) == 0x408) ? 1 : -1];
typedef char MotionObject_first_parameter_set_must_be_at_0x41c[
    (offsetof(MotionObject, parameters_41c) == 0x41c) ? 1 : -1];
typedef char MotionObject_second_parameter_set_must_be_at_0x43c[
    (offsetof(MotionObject, parameters_43c) == 0x43c) ? 1 : -1];
typedef char MotionObject_primary_matrices_offset_must_be_0x45c[
    (offsetof(MotionObject, matrix_region_main) == 0x45c) ? 1 : -1];
typedef char MotionObject_vu_output_offset_must_be_0x464[
    (offsetof(MotionObject, transformed_matrix_region) == 0x464) ? 1 : -1];
typedef char MotionObject_base_size_must_be_0x24b0[
    (sizeof(MotionObject) == 0x24b0) ? 1 : -1];

/* Target global at 0x00470304, consumed and cleared by 0x0013BD20. */
extern uint32_t g_pending_motion_resource_address;
/* Target global at 0x00470308, used by parameter-track update workers. */
extern volatile uint32_t g_motion_parameter_update_mode;
/* Target globals set/read by 0x0013CC40 and its sampling workers. */
extern volatile uint32_t g_motion_current_channel_address; /* 0x004702EC */
extern const float *volatile g_motion_sine_quarter_table; /* pointer at 0x0046FD0C */
extern const float g_motion_parameter_rotation_reference[4]; /* 0x003F0840 */
extern volatile uint32_t g_motion_selected_record_pointer_address; /* 0x004705C0 */
extern volatile uint32_t g_motion_selected_matrix_address; /* 0x004705D0 */
/* Target string at 0x0045F530; its bytes are WAIST followed by NUL. */
extern const char g_motion_object_lookup_key[];

/* Target entry 0x0013BC70. */
uint32_t motion_object_storage_size(void *motion_descriptor,
                                    uint32_t options);

/* Target entry 0x0013BCF0; storage may be null for pool allocation. */
void *create_motion_object(void *motion_resource,
                           uint32_t options,
                           void *storage);

/* Target entry 0x0013BD20. */
void *initialize_motion_object(MotionFactoryDescriptor *factory,
                               uint32_t options,
                               MotionObject *storage);

/* VU register transfer shims used by the optional transform pass. */
void load_motion_matrix_into_vu(const void *source);
void store_motion_matrix_from_vu(void *destination);

/* Target entry 0x0013C5E0; finds a factory entry by its underscore-bounded name. */
int32_t find_motion_factory_entry(const MotionFactoryDescriptor *factory,
                                  const char *name);

/* Target entry 0x0013C720; copy matched 0x80-byte matrix records by name. */
void copy_motion_matrices_by_name(MotionObject *destination,
                                  const MotionObject *source);

/* Targets 0x0012F020/0x0012EFF0 and the motion-region wrappers 0x0013C6A0/E0. */
uint32_t *copy_64_byte_blocks(uint32_t *destination,
                              const uint32_t *source,
                              int32_t block_count);
uint32_t *copy_64_byte_blocks_thunk(uint32_t *destination,
                                    const uint32_t *source,
                                    int32_t block_count);
void copy_motion_primary_to_alternate(MotionObject *object);
void copy_motion_alternate_to_primary(MotionObject *object);

/* Target 0x0029D1E0; resolve each name from a context's factory at +0x04. */
void map_motion_factory_names_to_indices(int16_t *destination_indices,
                                         int32_t count,
                                         const void *factory_context,
                                         const char *const *names);

/* Target entry 0x0013D9B0; initializes count 0x40-byte parameter records. */
void initialize_motion_parameter_records(void *object,
                                         MotionObjectParameterSet *parameter_set);

/* Target entry 0x0013C1E0; blends parameter sets and rebuilds matrix records. */
void apply_motion_object_blend(MotionObject *object,
                               float parameter_blend,
                               float apply_weight);
/* Target 0x001A5350; applies changed selector/value history to its motion object. */
void apply_motion_track_sample_to_object(
    MotionResourceIndexState *sample_state, float interpolation_weight);

/* Target entry 0x0013C170; sets update mode and processes populated sets. */
void update_motion_parameter_sets(MotionObject *object, uint32_t mode);
void process_motion_parameter_set(MotionObject *object,
                                  MotionObjectParameterSet *parameter_set);
void sample_motion_parameter_endpoint(MotionObject *object,
                                      MotionObjectParameterSet *parameter_set);
void sample_motion_parameter_in_range(MotionObject *object,
                                      MotionObjectParameterSet *parameter_set);
/* Target 0x0012E830: lookup sine for a 16-bit full-turn phase. */
float lookup_motion_phase_sine(uint32_t phase);
/* Target 0x001415F0: convert three unsigned 16-bit turn angles to xyzw. */
void motion_short_angles_to_quaternion(MotionQuaternion *destination,
                                       uint16_t first_angle,
                                       uint16_t second_angle,
                                       uint16_t third_angle);
/* Target 0x001414D0: float-radian counterpart to the short-angle converter. */
void motion_float_angles_to_quaternion(float first_angle,
                                       float second_angle,
                                       float third_angle,
                                       MotionQuaternion *destination);
int32_t find_motion_short_track_segment(float frame, const void *track,
                                        int32_t cached_index);
int32_t find_motion_word_track_segment(float frame, const void *track,
                                       int32_t cached_index);

/* Shared transform helpers used by the motion update path. */
void normalize_motion_quaternion(MotionQuaternion *destination,
                                 const MotionQuaternion *source);
void motion_quaternion_to_euler_angles(float *first_angle,
                                       float *second_angle,
                                       float *third_angle,
                                       const MotionQuaternion *rotation);
/* Target 0x00141920; outputs signed words scaled by 32768/pi per radian. */
void motion_quaternion_to_angle_triplet(int32_t *angle_0,
                                        int32_t *angle_1,
                                        int32_t *angle_2,
                                        const MotionQuaternion *rotation);
/* Target 0x00141C80; axis input is consumed without normalization. */
void motion_axis_angle_to_quaternion(float angle,
                                     MotionQuaternion *destination,
                                     const MotionVector4 *axis);
/* Target 0x00141E70; a null matrix selects VU registers vf28-vf31. */
void motion_matrix_to_quaternion(MotionQuaternion *destination,
                                 const float *matrix);
/* Target 0x001D54A0; iteratively adjusts a transform chain toward a point. */
void solve_motion_chain_point_constraint(MotionObject *object,
                                         int32_t chain_index,
                                         const MotionVector4 *target_point,
                                         int32_t mode);
/* Target 0x001D5900; applies one half-angle rotation and refreshes chain state. */
void apply_motion_chain_point_rotation(MotionObject *object,
                                       int32_t chain_index,
                                       const MotionVector4 *target_point);
/* Target 0x001D53D0; rebuilds matrices by walking child/sibling transform links. */
void rebuild_motion_chain_matrices(MotionFactoryTransformEntry *root);
/* Target 0x00142100; applies a quaternion/translation to VU vf28..vf31. */
void apply_quaternion_transform_to_vu_matrix(
    const MotionQuaternion *rotation,
    const MotionVector4 *translation);
void lerp_motion_quaternion_shortest_arc(
    float weight,
    MotionQuaternion *destination,
    const MotionQuaternion *first,
    const MotionQuaternion *second);
void write_motion_matrix_from_quaternion(float *destination,
                                         const MotionQuaternion *rotation,
                                         const MotionVector4 *translation);

#endif
