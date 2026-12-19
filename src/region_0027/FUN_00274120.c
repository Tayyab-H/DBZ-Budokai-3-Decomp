#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_00274120 (.L00274838). */

typedef struct {
    s32 id, type, value;
    s16 timeline, route;
    u32 render_flags;
} InventoryEntry;
typedef struct { f32 x, y, z, w; } InventoryRenderPosition;
/* These two imports use the layout types in their respective defining units. */
typedef struct { unsigned __int128 a, b; } DefaultRenderStatePair;
typedef struct { InventoryRenderPosition d, e; } DefaultRenderStateTail;
typedef struct { InventoryRenderPosition a; DefaultRenderStatePair pair; DefaultRenderStateTail tail; } Record;
typedef struct { unsigned __int128 b, c; } RenderStatePair;
typedef struct { InventoryRenderPosition a; RenderStatePair pair; InventoryRenderPosition d, e; } RenderStateRecord;

s32 FUN_0026d480(s32);
void FUN_002735d0(void);
void FUN_00273af0(InventoryEntry *, s32);
void FUN_002c0470(u32, s32);
void FUN_002c0490(void *, s64);
s32 acquire_render_record_buffer(s32, f32);
void apply_render_effect(void *, s32, s32, s32, f32);
void apply_render_position_vector(const void *);
void build_and_dispatch_render_records_from_source_graph(void *, s32, f32);
void enqueue_render_graph_record(s32, s32);
void load_default_render_state_record(Record *);
void pop_render_state_record(void);
void prepare_and_render_timeline_record(void *, f32);
void push_render_state_record(const RenderStateRecord *);
u32 query_render_animation_mask(void *, f32);
void queue_zbuf_register_update(s32, s32);
void render_record_if_active(void *);
void sample_render_effect_position(void *, void *, s32, f32);
void sample_render_track_c_from_segment_chain(f32, void *, void *, s32);
void set_resource_translation_context(u8 *, s32);
typedef struct { s32 ids[5]; } InventoryModeTimelines;
typedef union { InventoryRenderPosition vector; s128 aligned_quad; } InventoryAlignedPosition;
typedef struct { InventoryAlignedPosition first, second; } InventorySampledPosition;
typedef union { InventoryModeTimelines rows; InventoryAlignedPosition alignment; } InventoryAlignedTimelines;
typedef char verify_inventory_mode_slot[(sizeof(InventoryAlignedTimelines) == 32 && sizeof(struct { u8 pad; InventoryAlignedTimelines aligned; }) == 48) ? 1 : -1];
typedef char verify_inventory_vector_extent[(sizeof(InventoryAlignedPosition) == 16 && sizeof(InventorySampledPosition) == 32 && sizeof(struct { u8 pad; InventoryAlignedPosition aligned; }) == 32) ? 1 : -1];
extern const InventoryModeTimelines D_00453210;
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_00470808;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x40, 0x44, 0x48, 0x4c, 0x50, 0x54, 0x58, 0x5c, 0x60, 0x64, 0x68, 0x6c, 0x70, 0x74, 0x78, 0x7c, 0x80, 0x84], gap at: 0x8. */
typedef struct { f32 x, y, z, alpha; } InventoryRenderScale;

static inline void draw_inventory_selection(s32 timeline)
{
  u8 *record = (u8 *)(u32)acquire_render_record_buffer(timeline, 0.0f);
  InventoryRenderScale *scale = (InventoryRenderScale *)(record + 0x50);
  f32 alpha = scale->alpha;
  scale->x = 1.0f;
  scale->y = 1.0f;
  scale->z = 1.0f;
  scale->alpha = alpha;
  render_record_if_active(record);
  enqueue_render_graph_record((s32)(u32)record, 1);
}

void FUN_00274120(void)
{
  InventorySampledPosition sampled_track_c;
  InventorySampledPosition parent_translation;
  InventoryAlignedTimelines mode_timelines;
  InventorySampledPosition entry_translation;
  InventoryAlignedPosition overlay_translation;
  f32 temp_f20;
  s32 temp_a0;
  s32 temp_s6;
  s8 var_a0;
  s32 var_s1;
  s32 var_s0_2;
  s32 current_input;
  s32 var_s5;
  s32 var_s4;
  s32 var_s3;
  s32 var_s4_2;
  u8 *temp_s0;
  u8 *temp_s0_2;
  u8 *optional_a;
  u8 *optional_b;
  u8 *overlay_record;
  u8 *temp_s3;
  f32 new_var7;
  u8 *temp_v0;
  u8 *temp_v0_7;
  u8 *temp_v0_9;
  u8 *temp_v1;
  f32 new_var6;
  u8 *temp_s2;
  u8 *var_s0;
  FUN_002735d0();
  temp_a0 = *((s32 *) (((s8 *) D_00470808) + 0x2C));
  D_00470704 = temp_a0;
  D_0047070C = 0x11401200;
  D_00470708 = 0;
  set_resource_translation_context((u8 *)(u32)temp_a0, 0x11401200);
  D_00470238 = 0;
  queue_zbuf_register_update(0, 1);
  temp_s2 = *((u8 **) (((s8 *) D_00470808) + 0x28));
  push_render_state_record(0);
  load_default_render_state_record(0);
  build_and_dispatch_render_records_from_source_graph(((void **)*(u8 **)(temp_s2 + 0x14))[*(const s32 *)(D_00470808 + 0x1CC)], 1, (f32)*(const s32 *)(D_00470808 + 0x1D4) * D_004703BC);
  new_var7 = (f32)*(const s32 *)(D_00470808 + 0x204);
  temp_s0 = D_00470808 + 0x1FC;
  prepare_and_render_timeline_record(((void **)*(u8 **)(temp_s2 + 0x1C))[*(const s32 *)temp_s0], new_var7 * D_004703BC);
  temp_s6 = (s32)(u32)((void **)*(u8 **)(temp_s2 + 0x1C))[*(const s32 *)temp_s0];
  if (query_render_animation_mask((void *)(u32)temp_s6, ((f32) (*((s32 *) (((s8 *) temp_s0) + 8)))) * D_004703BC) == 0xFF)
  {
    sample_render_track_c_from_segment_chain(0.0f, *(void **)(*(u8 **)(temp_s2 + 0x1C) + 0x144), &sampled_track_c, 0);
    FUN_002c0470(*(const u32 *)(D_00470808 + 0x24), (s32)(u32)&sampled_track_c);
    FUN_002c0490(*(void **)(D_00470808 + 0x24), (s64)*(const s16 *)(temp_s0 + 0x10));
  }
  else
  {
    FUN_002c0490(*(void **)(D_00470808 + 0x24), (s64)-1);
  }
  temp_s0_2 = D_00470808 + 0x22C;
  prepare_and_render_timeline_record(((void **)*(u8 **)(temp_s2 + 0x1C))[*(const s32 *)temp_s0_2], (f32)*(const s32 *)(temp_s0_2 + 8) * D_004703BC);
  push_render_state_record(0);
  sample_render_effect_position(*(void **)(*(u8 **)(*(u8 **)(temp_s2 + 0x1C) + 0x5C) + 0xC), &parent_translation, 0, 0.0f);
  parent_translation.first.vector.x = -parent_translation.first.vector.x;
  parent_translation.first.vector.y = -parent_translation.first.vector.y;
  parent_translation.first.vector.z = 0.0f;
  apply_render_position_vector(&parent_translation.first.vector);
  apply_render_effect(*(void **)(((u8 **)*(u8 **)(temp_s2 + 0x1C))[*(const s32 *)temp_s0_2] + 0xC), 0, 0, 0, (f32)*(const s32 *)(temp_s0_2 + 8) * D_004703BC);
  if ((*((s32 *) (((s8 *) D_00470808) + 0x60))) == 0)
  {
    var_s0 = *(u8 **)(*(u8 **)(*(u8 **)(temp_s2 + 0x14) + 0xC) + 4);
    if (var_s0 != ((void *) 0))
    {
      do
      {
        {
          InventoryRenderScale *scale;
          temp_v0 = (u8 *)(u32)acquire_render_record_buffer(*(const s32 *)(var_s0 + 0x10), 0.0f);
          scale = (InventoryRenderScale *)(temp_v0 + 0x50);
          new_var6 = scale->alpha;
          scale->x = 1.0f;
          scale->y = 1.0f;
          scale->z = 1.0f;
          scale->alpha = new_var6;
          render_record_if_active(temp_v0);
          enqueue_render_graph_record((s32)(u32)temp_v0, 1);
        }
        var_s0 = *((u8 **) (((s8 *) var_s0) + 8));
      }
      while (var_s0 != ((void *) 0));
    }
  }
  else
  {
    build_and_dispatch_render_records_from_source_graph(*((u8 **) (((s8 *) (*((u8 **) (((s8 *) temp_s2) + 0x14)))) + 0xC)), 1, 0.0f);
  }
  if ((*((s32 *) (((s8 *) D_00470808) + 0x60))) == 1)
  {
    draw_inventory_selection(*(const s32 *)(*(u8 **)(temp_s2 + 0x1C) + 0x20));
  }
  else
  {
    prepare_and_render_timeline_record(*((u8 **) (((s8 *) (*((u8 **) (temp_s2 + 0x1C)))) + 0x20)), 0.0f);
  }
  if ((*((s32 *) (((s8 *) D_00470808) + 0x60))) == 2)
  {
    draw_inventory_selection(*(const s32 *)(*(u8 **)(temp_s2 + 0x1C) + 0x24));
  }
  else
  {
    prepare_and_render_timeline_record(*((u8 **) (((s8 *) (*((u8 **) (temp_s2 + 0x1C)))) + 0x24)), 0.0f);
  }
  if ((*((s32 *) (((s8 *) D_00470808) + 0x60))) == 3)
  {
    draw_inventory_selection(*(const s32 *)(*(u8 **)(temp_s2 + 0x1C) + 0x28));
  }
  else
  {
    prepare_and_render_timeline_record(*((u8 **) (((s8 *) (*((u8 **) (temp_s2 + 0x1C)))) + 0x28)), 0.0f);
  }
  if ((*((s32 *) (((s8 *) D_00470808) + 0x60))) == 4)
  {
    draw_inventory_selection(*(const s32 *)(*(u8 **)(temp_s2 + 0x1C) + 0x2C));
  }
  else
  {
    prepare_and_render_timeline_record(*((u8 **) (((s8 *) (*((u8 **) (((s8 *) temp_s2) + 0x1C)))) + 0x2C)), 0.0f);
  }
  prepare_and_render_timeline_record(*(void **)(*(u8 **)(temp_s2 + 0x1C) + 0x54), (f32)*(const s32 *)(D_00470808 + 0x60));
  mode_timelines.rows = D_00453210;
  prepare_and_render_timeline_record(((void **)*(u8 **)(temp_s2 + 0x1C))[mode_timelines.rows.ids[*(const s32 *)(D_00470808 + 0x60)]], 0.0f);
  optional_a = D_00470808 + 0x25C;
  if (*(const s32 *)(optional_a + 0xC) == 0)
  {
    prepare_and_render_timeline_record(((void **)*(u8 **)(temp_s2 + 0x1C))[*(const s32 *)optional_a], (f32)*(const s32 *)(optional_a + 8) * D_004703BC);
  }
  optional_b = D_00470808 + 0x28C;
  if (*(const s32 *)(optional_b + 0xC) == 0)
  {
    prepare_and_render_timeline_record(((void **)*(u8 **)(temp_s2 + 0x1C))[*(const s32 *)optional_b], (f32)*(const s32 *)(optional_b + 8) * D_004703BC);
  }
  push_render_state_record(0);
  temp_v1 = ((u8 **)(D_00470808 + 0x1B8))[*(const s32 *)(D_00470808 + 0x68)];
  var_a0 = 0;
  if (temp_v1 != ((void *) 0))
  {
    if ((*((s32 *) (((s8 *) temp_v1) + 0x10))) & 1)
    {
      var_a0 = 1;
    }
    if ((*((s32 *) (((s8 *) temp_v1) + 8))) < 0)
    {
      var_a0 = 1;
    }
  }
  apply_render_effect(*(void **)(*(u8 **)(*(u8 **)(temp_s2 + 0x1C) + 0x78) + 0xC), 0, 0, 0, (f32)var_a0);
  prepare_and_render_timeline_record(*((u8 **) (((s8 *) (*((u8 **) (((s8 *) temp_s2) + 0x1C)))) + 0x74)), *((s32 *) (((s8 *) D_00470808) + 0x68)));
  pop_render_state_record();
  var_s4 = 1;
  var_s3 = 4;
  loop_34:
  if ((*((s32 *) (((s8 *) (D_00470808 + var_s3)) + 0x1B4))) != 0)
  {
    sample_render_effect_position(*(void **)(*(u8 **)(*(u8 **)(temp_s2 + 0x1C) + 0x74) + 0xC), &entry_translation, 0, 0.0f);
    entry_translation.first.vector.x = -entry_translation.first.vector.x;
    entry_translation.first.vector.y = -entry_translation.first.vector.y;
    entry_translation.first.vector.z = 0.0f;
    push_render_state_record(0);
    apply_render_position_vector(&entry_translation.first.vector);
    apply_render_effect(*(void **)(*(u8 **)(*(u8 **)(temp_s2 + 0x1C) + 0x74) + 0xC), 0, 0, 0, (f32)(var_s4 - 1));
    FUN_00273af0(*(InventoryEntry **)(D_00470808 + var_s3 + 0x1B4), var_s4 - 1 == *(const s32 *)(D_00470808 + 0x68));
    pop_render_state_record();
    ++var_s4;
    var_s3 += 4;
    if (var_s4 >= 5)
    {
    }
    else
    {
      goto loop_34;
    }
  }

  pop_render_state_record();
  temp_s3 = D_00470808 + 0x3AC;
  if (*(const s32 *)temp_s3 != 0)
  {
    current_input = *(const s32 *)(D_00470808 + 0x50);
    if (current_input == 0)
    {
      var_s1 = 0x40;
      var_s0_2 = 0x44;
      var_s5 = 0x42;
      var_s4_2 = 0x47;
    }
    else
    {
      var_s1 = 0x40;
      var_s0_2 = 0x4B;
      var_s5 = 0x49;
      var_s4_2 = 0x4D;
    }
  }
  else
  {
    current_input = *(const s32 *)(D_00470808 + 0x50);
    if (current_input == 0)
    {
      var_s1 = 0x3F;
      var_s0_2 = 0x43;
      var_s5 = 0x41;
      var_s4_2 = 0x45;
    }
    else
    {
      var_s1 = 0x3F;
      var_s0_2 = 0x4A;
      var_s5 = 0x48;
      var_s4_2 = 0x4C;
    }
  }
  temp_s6 = FUN_0026d480(current_input);
  {
    u8 *overlay_table = *(u8 **)(temp_s2 + 0x1C);
    temp_f20 = ((f32)temp_s6) / 100.0f;
    temp_v0_7 = (u8 *)(u32)acquire_render_record_buffer(*(const s32 *)(overlay_table + 0x11C), 0.0f);
  }
  overlay_translation.vector.x = -*(const f32 *)(temp_v0_7 + 0x20);
  overlay_translation.vector.y = -*(const f32 *)(temp_v0_7 + 0x24);
  overlay_translation.vector.w = 1.0f;
  overlay_translation.vector.z = 0.0f;
  enqueue_render_graph_record((s32)(u32)temp_v0_7, 1);
  overlay_record = (u8 *)(u32)acquire_render_record_buffer((s32)(u32)(((s32 *)*(u8 **)(temp_s2 + 0x1C))[var_s4_2]), (f32)*(const s32 *)(temp_s3 + 8) * D_004703BC);
  render_record_if_active(overlay_record);
  prepare_and_render_timeline_record(((void **)*(u8 **)(temp_s2 + 0x1C))[var_s1], (f32)*(const s32 *)(temp_s3 + 8) * D_004703BC);
  temp_v0_9 = (u8 *)(u32)acquire_render_record_buffer((s32)(u32)(((s32 *)*(u8 **)(temp_s2 + 0x1C))[var_s0_2]), (f32)*(const s32 *)(temp_s3 + 8) * D_004703BC);
  *((f32 *) (((s8 *) temp_v0_9) + 0x38)) = (f32) ((*((f32 *) (((s8 *) temp_v0_9) + 0x38))) * temp_f20);
  *((f32 *) (((s8 *) temp_v0_9) + 0x48)) = (f32) ((*((f32 *) (((s8 *) temp_v0_9) + 0x48))) * temp_f20);
  render_record_if_active(temp_v0_9);
  enqueue_render_graph_record((s32)(u32)temp_v0_9, 1);
  prepare_and_render_timeline_record((void *)(u32)((s32 *)*(u8 **)(temp_s2 + 0x1C))[var_s5], (f32)*(const s32 *)(temp_s3 + 8) * D_004703BC);
  push_render_state_record(0);
  apply_render_position_vector(&overlay_translation.vector);
  apply_render_position_vector(overlay_record + 0x20);
  enqueue_render_graph_record((s32)(u32)overlay_record, 1);
  build_and_dispatch_render_records_from_source_graph(*(void **)(*(u8 **)(temp_s2 + 0x14) + 0x24), 1, (f32)temp_s6);
  pop_render_state_record();
  pop_render_state_record();
  queue_zbuf_register_update(0, 0);
}
















