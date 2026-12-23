#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_002fe7a0 (.L002FEBA8). */

s32 acquire_render_record_buffer(s32, f32);
void apply_render_position_vector(const f32 *);
void enqueue_render_graph_record(s32, s32);
M2C_UNK load_default_render_state_record();
void pop_render_state_record(void);
void prepare_and_render_timeline_record(void *, f32);
void push_render_state_record(const void *);
void render_record_if_active(void *);
extern f32 D_00458A90[];
extern f32 D_00458A94[];
typedef union { s128 aligned; f32 value[4]; } TimelinePosition;
extern TimelinePosition D_00458C00;
extern f32 D_004703BC;
typedef struct {
  u8 archive_header[0x1C];
  void **tracks;
} TimelineArchive;

typedef struct {
  u8 prefix[0x30];
  f32 x;
  f32 y;
} TimelineViewport;

typedef struct {
  u8 prefix[0x30];
  TimelineArchive *archive;
  u8 other[0x10];
  TimelineViewport *viewport;
} TimelineContext;

extern TimelineContext *D_00470974;

static inline void *timeline_entry(TimelineArchive *archive, s32 index)
{
  return archive->tracks[index];
}

static inline u8 *acquire_timeline_buffer(TimelineArchive *archive, s32 index, f32 time)
{
  return (u8 *)(u32) acquire_render_record_buffer((s32)(u32) timeline_entry(archive, index), time);
}

typedef struct {
  u8 header[0x18];
  s16 atlas_index;
  u8 other[0x26];
  f32 offset_x;
  f32 offset_y;
  f32 width;
  f32 height;
  u8 tail[0x10];
} TimelineRenderRecord;

static inline void copy_timeline_record_parameters(void *destination, const void *source)
{
  TimelineRenderRecord *to = destination;
  const TimelineRenderRecord *from = source;
  to->atlas_index = from->atlas_index;
  to->offset_x = from->offset_x;
  to->offset_y = from->offset_y;
  to->width = from->width;
  to->height = from->height;
}

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x40, 0x44, 0x48, 0x4c, 0x50, 0x54, 0x58, 0x5c, 0x60, 0x64, 0x68, 0x6c, 0x70, 0x74], gap at: 0x8. */
typedef struct {
  s32 frame;
  s8 mode;
  u8 unknown5;
  u8 enabled;
  u8 unknown7;
  s16 primary;
  s16 secondary;
  f32 x;
  f32 y;
} TimelineRow;

static inline void render_timeline_overlay(TimelineArchive *archive, const TimelineRow *row, s32 primary)
{
  s32 base_address = acquire_render_record_buffer((s32)(u32) timeline_entry(archive, primary), 0.0f);
  s32 ordinal = 0;
  do
  {
    s32 track = (s32)(u32) archive->tracks[0xC4 + ordinal];
    u8 *record = (u8 *)(u32) acquire_render_record_buffer(track, (f32) row->frame * D_004703BC);
    copy_timeline_record_parameters(record, (const void *)(u32) base_address);
    render_record_if_active(record);
    enqueue_render_graph_record((s32)(u32) record, 1);
    ++ordinal;
  }
  while (ordinal < 3);
  enqueue_render_graph_record(base_address, 1);
}

void FUN_002fe7a0(TimelineRow *arg0)
{
  TimelinePosition position;
  TimelineArchive *temp_s0;
  s32 temp_s3;
  s32 temp_s2;
  s32 temp_a1;
  u8 *temp_s1;
  u8 *temp_s1_2;
  u8 *temp_v0_2;
  u8 *temp_v0_3;
  TimelineViewport *viewport;
  TimelineContext *context;
  TimelineRow *row;
  position = D_00458C00;
  position.value[0] = arg0->x;
  position.value[1] = arg0->y;
  context = D_00470974;
  temp_s0 = context->archive;
  viewport = context->viewport;
  position.value[0] += *D_00458A90;
  position.value[1] += *D_00458A94;
  *((f32 *)&position.value[0]) = (f32)(*((f32 *)&position.value[0]) - viewport->x);
  position.value[1] -= viewport->y;
  row = arg0;
  if (position.value[0] < -100.0f || !(position.value[0] <= 1000.0f))
    return;
  {
      push_render_state_record(0);
      load_default_render_state_record(0);
      apply_render_position_vector(&position.value[0]);
      temp_s3 = row->primary + 0x41;
      temp_a1 = row->secondary;
      temp_s2 = temp_a1 + 0x39;
      switch (row->mode)
      {
        case 0:
          if (temp_a1 >= 0)
        {
          render_timeline_overlay(temp_s0, row, temp_s3);
        }
        else
        {
          temp_s1 = acquire_timeline_buffer(temp_s0, 0xA9, (f32) row->frame * D_004703BC);
          temp_v0_2 = acquire_timeline_buffer(temp_s0, temp_s3, 0.0f);
          copy_timeline_record_parameters(temp_s1, temp_v0_2);
          render_record_if_active(temp_s1);
          enqueue_render_graph_record((s32)(u32) temp_v0_2, 1);
          enqueue_render_graph_record((s32)(u32) temp_s1, 1);
        }
          break;

        case 3:
          temp_s1_2 = acquire_timeline_buffer(temp_s0, 0xAA, 0.5f * ((f32) row->frame * D_004703BC));
          temp_v0_3 = acquire_timeline_buffer(temp_s0, temp_s3, 0.0f);
          copy_timeline_record_parameters(temp_s1_2, temp_v0_3);
          render_record_if_active(temp_s1_2);
          enqueue_render_graph_record((s32)(u32) temp_v0_3, 1);
          enqueue_render_graph_record((s32)(u32) temp_s1_2, 1);
          break;

        case 1:
        case 2:
          if (temp_a1 >= 0)
          {
            prepare_and_render_timeline_record(timeline_entry(temp_s0, temp_s3), 0.0f);
            prepare_and_render_timeline_record(timeline_entry(temp_s0, temp_s2), 0.0f);
          }
          else
          {
            prepare_and_render_timeline_record(timeline_entry(temp_s0, temp_s3), 0.0f);
          }
          break;

        case 5:
        {
          f32 rest_frame;
          if (temp_a1 >= 0)
          {
            rest_frame = 0.0f;
            prepare_and_render_timeline_record(timeline_entry(temp_s0, temp_s3), rest_frame);
            prepare_and_render_timeline_record(timeline_entry(temp_s0, temp_s2), rest_frame);
          }
          else
          {
            rest_frame = 0.0f;
            prepare_and_render_timeline_record(timeline_entry(temp_s0, temp_s3), rest_frame);
          }
          prepare_and_render_timeline_record(timeline_entry(temp_s0, 0xA7), rest_frame);
          break;
        }

      }

      pop_render_state_record();
  }
}






