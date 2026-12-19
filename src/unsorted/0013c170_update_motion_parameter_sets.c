#include "motion_object.h"

#include <math.h>
#include <stdint.h>
#include <string.h>

extern void apply_quaternion_sandwich_with_optional_offset(
    float result[4], const float value[4], const float rotation[4],
    const float *offset);

extern uint32_t resolve_motion_channel_address(
    const MotionObject *object,
    uint32_t encoded_channel_selector);


extern void apply_motion_parameter_weight(
    MotionObject *object,
    MotionObjectParameterSet *parameter_set,
    uint32_t channel_address);


extern uint32_t read_word_at(uint32_t address);


extern uint32_t motion_track_pointer(uint32_t track_table,
                                     int32_t track_index,
                                     uint32_t entry_stride,
                                     uint32_t pointer_offset);


extern int32_t motion_segment_time(const unsigned char *track,
                                   int32_t index,
                                   uint32_t entry_stride,
                                   uint32_t time_width);


extern int32_t find_motion_track_segment(float frame,
                                         const void *track_pointer,
                                         int32_t cached_index,
                                         uint32_t entry_stride,
                                         uint32_t time_width);


/* Targets 0x0013DA60 and 0x0013DBF0. A cached index walks locally; -1 uses
 * the same shrinking-step search as the other motion keyframe finders. */
int32_t find_motion_short_track_segment(float frame, const void *track,
                                        int32_t cached_index);


int32_t find_motion_word_track_segment(float frame, const void *track,
                                       int32_t cached_index);


extern void restore_factory_quaternion(uint32_t output_address,
                                       uint32_t source_address);


extern void restore_factory_scale(uint32_t output_address,
                                  uint32_t source_address);


extern void interpolate_motion_vector_track(uint32_t output_address,
                                            uint32_t track_address,
                                            uint32_t key_address,
                                            float frame);


extern void interpolate_endpoint_translation(
    MotionObject *object,
    uint32_t output_address,
    uint32_t track_address,
    float fraction);


/* Target 0x0013CE50. For each mapped element, select the last key from the
 * optional animation tracks; absent tracks fall back to factory defaults
 * unless update mode 1 requests that the current output be preserved. */
void sample_motion_parameter_endpoint(
    MotionObject *object,
    MotionObjectParameterSet *parameter_set);


/* Target 0x0013D360. Sample the active key interval for each mapped element,
 * retaining the three key cursors in the output record for the next update. */
void sample_motion_parameter_in_range(
    MotionObject *object,
    MotionObjectParameterSet *parameter_set);


/* Target 0x0013C170: update populated parameter sets in stored order. The
 * target global address is supplied through the eventual linker map. */
void update_motion_parameter_sets(MotionObject *object, uint32_t mode)
{
  g_motion_parameter_update_mode = mode;
  if (object->parameters_41c.records_address != 0)
  {
    process_motion_parameter_set(object, &object->parameters_41c);
  }
  if (object->parameters_43c.records_address != 0)
  {
    process_motion_parameter_set(object, &object->parameters_43c);
  }
}


/* Target 0x0013CC40: only refreshes a set when its frame changed, then applies
 * the optional object/channel weight adjustment for update mode zero. */
void process_motion_parameter_set(MotionObject *object,
                                  MotionObjectParameterSet *parameter_set);

