#include "render_record_queue.h"

#include <stdint.h>
#include <string.h>

#include "render_state_stack.h"
#include "render_state_helpers.h"
#include "render_node_graph.h"

extern void *allocate_16byte_aligned_block(uint32_t size);

extern int enqueue_dma_transfer(uint32_t queue_id, uint32_t channel,
                                uint32_t direction, uint32_t mode,
                                uint32_t tadr, uint32_t madr,
                                uint32_t qwc, uint32_t channel_register_0x80);
extern void update_render_animation_node(RenderRecordNode *node);
extern void build_render_record_from_timeline(void *timeline,
                                             void *output_record,
                                             float value);
extern void sample_render_track_a(float value, void *track, void *output,
                                 int32_t previous_index);
extern void sample_render_track_b(float value, void *track, void *output,
                                 int32_t previous_index);
extern void sample_render_track_c(float value, void *track, void *output,
                                 int32_t previous_index);
extern void sample_render_track_d(float value, void *track, void *output,
                                 int32_t previous_index);
static void copy_render_track_record(void *destination_pointer,
                                     const void *source_pointer);

typedef struct RenderRecordHeader {
    uint8_t bytes_00_03[4];
    uint32_t flags;
    uint8_t bytes_08_17[0x10];
    int16_t signed_mode;
} RenderRecordHeader;

extern volatile uint32_t *render_queue_count(void);


extern RenderQueueEntry *volatile *render_queue_pointer(void);


void append_render_queue_record(void *record);


void collect_render_queue_records(RenderRecordNode *node);


void render_record_if_active(void *record);


void prepare_and_render_timeline_record(void *timeline, float value);


typedef struct RenderAnimationSegment {
    uint32_t flags;
    void *track_a;
    void *track_b;
    void *effect;
    uint32_t words_10_17[2];
    struct RenderAnimationSegment *next;
    int32_t duration;
    float values_20_2c[4];
} RenderAnimationSegment;

typedef struct RenderAnimationEventTrack {
    uint32_t flags;
    int16_t key_count;
    int16_t end_time;
    void *key_data;
    void *event_records;
} RenderAnimationEventTrack;

typedef void (*RenderAnimationEventCallback)(void *event_arguments);

extern RenderAnimationSegment *render_segment_at_time(
    RenderAnimationSegment *segment, float *value);


extern float normalize_render_track_time(float value, const uint8_t *track,
                                         uint32_t flags_mask,
                                         uint32_t end_time_offset);


extern asm void interpolate_render_vector4(float fraction,
                                           float output[4],
                                           const float start[4],
                                           const float end[4]);


extern asm float render_track_curve(float fraction, float control);


extern asm float render_track_curve_axis(float fraction, float control);


extern asm void interpolate_render_scalar(float fraction,
                                          float *output,
                                          const float *start,
                                          const float *end);


extern uint8_t render_interpolated_byte(float fraction, uint8_t start,
                                        uint8_t end);


/* Target 0x002273B0. Blend the vector with one easing field, the four
 * adjacent byte channels with a second easing field, and copy the trailing
 * four-byte tag from the first record. */
void interpolate_render_track_record(float fraction, void *output_pointer,
                                     const void *start_pointer,
                                     const void *end_pointer);


/* Target 0x002270B0. Key records are four bytes apart; the signed frame is
 * the first halfword. A cached index selects the local walk, while -1 selects
 * the target's shrinking-step search. */
int32_t find_render_track_key_index(float value, void *key_data,
                                    int32_t key_count,
                                    int32_t previous_index);


extern int32_t render_track_key_index(float value, void *track_pointer,
                                      uint32_t loaded_word_offset,
                                      uint32_t flags_mask,
                                      uint32_t end_time_offset,
                                      uint32_t key_count_offset,
                                      uint32_t key_data_offset,
                                      int32_t previous_index);


void sample_render_track_b(float value, void *track_pointer, void *output,
                           int32_t previous_index);


extern void initialize_missing_render_track_a(void *output_pointer);


void sample_render_track_a(float value, void *track_pointer, void *output,
                           int32_t previous_index);


extern void copy_render_track_record(void *destination_pointer,
                                     const void *source_pointer);


extern void initialize_missing_render_track_d(void *output_pointer);


void sample_render_track_d(float value, void *track_pointer, void *output,
                           int32_t previous_index);


/* Target 0x00228AC0. Walks linked duration segments while the current
 * duration is at or before the requested time, subtracting each duration.
 * The selected segment's track pointer at +8 is then passed to the D sampler. */
void sample_render_track_d_from_segment_chain(float value, void *segment_pointer, void *output, int32_t previous_index)
{
  uint8_t *segment = (uint8_t *) segment_pointer;
  uint8_t *next = (uint8_t *) ((uintptr_t) (*((uint32_t *) ((void *) (segment + 0x18u)))));
  if (next != 0)
  {
    do
    {
      const int32_t duration = *((int32_t *) ((void *) (segment + 0x1cu)));
      const float duration_as_float = (float) duration;
      if (duration_as_float <= value)
      {
        segment = next;
        next = (uint8_t *) ((uintptr_t) (*((uint32_t *) ((void *) (segment + 0x18u)))));
        value = value - duration_as_float;
      }
      else
      {
        break;
      }
    }
    while (next != 0);
  }
  sample_render_track_d(value, (void *) ((uintptr_t) (*((uint32_t *) ((void *) (segment + 0x08u))))), output, previous_index);
}




/* Target 0x00229440. Like the C/D adapters, this preserves the output and
 * cached index while selecting a linked duration segment for track B. */
void sample_render_track_b_from_segment_chain(float value,
                                              void *segment_pointer,
                                              void *output,
                                              int32_t previous_index);


extern asm void interpolate_render_vector3(float fraction,
                                           float output[4],
                                           const float start[4],
                                           const float end[4]);


extern float render_track_c_ease(float fraction, float control);


extern float render_track_c_catmull_component(float previous,
                                              float current,
                                              float next,
                                              float next_next,
                                              float weight_previous,
                                              float weight_current,
                                              float weight_next,
                                              float weight_next_next);


extern void interpolate_render_track_c_catmull(float fraction,
                                                void *output_pointer,
                                                const uint8_t *previous,
                                                const uint8_t *current,
                                                const uint8_t *next,
                                                const uint8_t *next_next);


/* Target 0x0022A0A0. This sampler reads 0x20-byte key values but writes only
 * the leading vector. Mode 1 eases between XYZ vectors while retaining the
 * current vector's W lane; mode 2 uses four-point Catmull-Rom interpolation
 * and explicitly writes W=1. */
void sample_render_track_c(float value, void *track_pointer, void *output,
                           int32_t previous_index);


/* Target 0x00229800. This tail-call adapter preserves the caller's output
 * pointer and cached key index while selecting a linked duration segment. */
void sample_render_track_c_from_segment_chain(float value,
                                              void *segment_pointer,
                                              void *output,
                                              int32_t previous_index);


extern void dispatch_render_animation_event(RenderAnimationEventTrack *track,
                                            int32_t event_index);


extern void dispatch_render_animation_events(RenderAnimationEventTrack *track,
                                             int32_t previous_index,
                                             int32_t current_index);


typedef void (*RenderRecordBuildCallback)(void *timeline, void *output_record,
                                          void *sample_a, void *sample_b,
                                          void *sample_c, void *sample_d);

void build_render_record_from_timeline(void *timeline, void *output_record,
                                       float value);


void update_render_animation_node(RenderRecordNode *node);


void sort_render_queue_by_integer_key(RenderQueueEntry *first,
                                      RenderQueueEntry *last);


void flush_render_queue_records(void);


void collect_and_render_records_for_node(RenderRecordNode *node);


void set_render_dispatch_mode(uint32_t mode);


void flush_pending_render_dma_chain(void);


void set_render_record_value(RenderRecordNode *node, float value,
                             uint32_t update_descendants);


void advance_render_animation_node(RenderRecordNode *node, float delta);


extern int animation_track_finished(const uint8_t *track,
                                    uint32_t loaded_word_offset,
                                    uint32_t active_flag,
                                    uint32_t end_time_offset,
                                    float value);


uint32_t query_render_animation_mask(void *timeline, float value);


/* Target 0x0022C1D0. Visit the +8 source child first, then this node's
 * timeline under a saved render state, then its +4 child. Only the outermost
 * call sorts and dispatches the accumulated render-record queue. */
void build_and_dispatch_render_records_from_source_graph(
    const RenderGraphSourceNode *source, float value,
    int32_t dispatch_after_children);

