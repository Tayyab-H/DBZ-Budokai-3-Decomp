#ifndef DBZ3_TRANSFORM_RECORD_POOL_H
#define DBZ3_TRANSFORM_RECORD_POOL_H

#include "motion_object.h"

#include <stdint.h>

typedef struct TransformRecord50 {
    MotionVector4 position;         /* +0x00 */
    MotionVector4 output_vector;     /* +0x10 */
    MotionVector4 color_vector;      /* +0x20 */
    int16_t selection_mode;          /* +0x30 */
    uint16_t flags;                 /* +0x32 */
    float fade_start;               /* +0x34 */
    float fade_end;                 /* +0x38 */
    uint32_t unknown_3c;
    float sort_value;               /* +0x40 */
    float alpha;                    /* +0x44 */
    struct TransformRecord50 *next; /* +0x48 */
    struct TransformRecord50 *previous; /* +0x4c */
} TransformRecord50;

typedef struct TransformSelectionQuery {
    MotionVector4 position;          /* +0x00 */
    float distance_bias;             /* +0x10 */
    float unknown_14;                /* +0x14 */
} TransformSelectionQuery;

/* Target 0x00139A80: select up to three records and fill the 0x80-byte
 * position/color vector block consumed by the scene renderer. */
void build_transform_scene_matrix_vectors(void *output,
                                          const TransformSelectionQuery *query,
                                          uint16_t filter_mask);

/* Target 0x0013A690: update a record's alpha and sort value, then report
 * whether it remains eligible for the current query. */
int update_transform_record_selection(TransformRecord50 *record,
                                      const TransformSelectionQuery *query);

/* Target 0x001398E0, 0x00139950, and 0x00139A00. */
void initialize_transform_record_pool(void);
TransformRecord50 *allocate_transform_record(void);
void release_transform_record(TransformRecord50 *record);

#endif
