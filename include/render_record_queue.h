#ifndef DBZ3_RENDER_RECORD_QUEUE_H
#define DBZ3_RENDER_RECORD_QUEUE_H

#include <stddef.h>
#include <stdint.h>

#ifndef DBZ3_ADDR_RENDER_RECORD_QUEUE_COUNT
#define DBZ3_ADDR_RENDER_RECORD_QUEUE_COUNT 0x004706BCu
#endif

#ifndef DBZ3_ADDR_RENDER_RECORD_QUEUE
#define DBZ3_ADDR_RENDER_RECORD_QUEUE 0x004706C0u
#endif

#ifndef DBZ3_ADDR_RENDER_DISPATCH_MODE
#define DBZ3_ADDR_RENDER_DISPATCH_MODE 0x00470288u
#endif

#ifndef DBZ3_ADDR_PENDING_RENDER_DMA_VALUE
#define DBZ3_ADDR_PENDING_RENDER_DMA_VALUE 0x0047028Cu
#endif

#ifndef DBZ3_ADDR_RENDER_DMA_TAG_WRITE_POINTER
#define DBZ3_ADDR_RENDER_DMA_TAG_WRITE_POINTER 0x00470228u
#endif

#ifndef DBZ3_ADDR_RENDER_ANIMATION_TIME_SCALE
#define DBZ3_ADDR_RENDER_ANIMATION_TIME_SCALE 0x00470710u
#endif

typedef struct RenderRecordNode {
    void *context_00;
    uint32_t flags_04;
    int32_t update_mask_08;
    uint32_t update_modes_0c;
    float value_10;
    int32_t cached_track_index_14;
    int32_t cached_track_index_18;
    int32_t cached_track_index_1c;
    int32_t cached_track_index_20;
    int32_t cached_track_index_24;
    struct RenderRecordNode *link_28;
    struct RenderRecordNode *link_2c;
    void *record_30;
    uint8_t bytes_34_3f[0x0c];
} RenderRecordNode;

typedef char RenderRecordNode_size_is_0x40[
    (sizeof(RenderRecordNode) == 0x40) ? 1 : -1];
typedef char RenderRecordNode_link_28_at_0x28[
    (offsetof(RenderRecordNode, link_28) == 0x28) ? 1 : -1];
typedef char RenderRecordNode_record_30_at_0x30[
    (offsetof(RenderRecordNode, record_30) == 0x30) ? 1 : -1];

typedef struct RenderQueueEntry {
    void *record;
    float sort_value;
} RenderQueueEntry;

void append_render_queue_record(void *record);
void collect_render_queue_records(RenderRecordNode *node);
void render_record_if_active(void *record);
void prepare_and_render_timeline_record(void *timeline, float value);
void build_render_record_from_timeline(void *timeline,
                                       void *output_record, float value);
void compose_render_record_from_samples(void *output_record,
                                       const void *track_c_vector,
                                       const void *track_d_record,
                                       const float *track_a_values,
                                       const void *track_b_record);
void apply_render_effect(float value, void *effect,
                         const void *track_c_vector,
                         const void *track_d_record,
                         const float *track_a_values);
void sample_render_track_d_from_segment_chain(float value, void *segment,
                                              void *output,
                                              int32_t previous_index);
void sample_render_track_c_from_segment_chain(float value, void *segment,
                                              void *output,
                                              int32_t previous_index);
void sample_render_track_b_from_segment_chain(float value, void *segment,
                                              void *output,
                                              int32_t previous_index);
void sort_render_queue_by_integer_key(RenderQueueEntry *first,
                                      RenderQueueEntry *last);
void flush_render_queue_records(void);
void collect_and_render_records_for_node(RenderRecordNode *node);
void set_render_dispatch_mode(uint32_t mode);
void flush_pending_render_dma_chain(void);
void set_render_record_value(RenderRecordNode *node, float value,
                             uint32_t update_descendants);
void advance_render_animation_node(RenderRecordNode *node, float delta);
uint32_t query_render_animation_mask(void *timeline, float value);

/* The wrapper's signed selector is established; the two renderer bodies are
 * separate targets whose detailed behavior is still being reconstructed. */
void render_record_negative_mode(void *record);
void render_record_nonnegative_mode(void *record);

#endif
