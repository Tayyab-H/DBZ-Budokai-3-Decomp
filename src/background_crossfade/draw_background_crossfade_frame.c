#include "m2c_prelude.h"
#include "projection_scale.h"
#include <stddef.h>
typedef struct tcb_record DrawBackgroundCrossfade;

typedef struct BackgroundCrossfadeState {
  s32 track_index;
  u32 event_context;
  f32 cursor;
  u32 reserved0C;
  f32 onset;
  f32 duration;
  u32 elapsed_frames;
  u32 reserved1C;
} BackgroundCrossfadeState;

struct tcb_record {
  u8 scheduler_header[0x30];
  BackgroundCrossfadeState crossfade;
};
typedef char BackgroundCrossfadeTcbSizeCheck[(sizeof(DrawBackgroundCrossfade) == 0x50) ? 1 : -1];


void FUN_0012e100(ViewTransformRecord *, const void *, s32, f32);
M2C_UNK FUN_0012f2c0();
M2C_UNK FUN_0012fbf0();
M2C_UNK FUN_0012ffc0();
u32 FUN_001303e0(const void *, u32);
void *FUN_001308a0(u32, u32, u32, const u64 *);
M2C_UNK FUN_00133b50();
M2C_UNK FUN_001a87a0();
void FUN_002cf910(const void *, f32, f32);
u8 *allocate_pool_block(s32, u32, const char *, s32);
void configure_view_projection_state(void *, f32, f32);
s32 enqueue_dma_transfer(u32, u32, u32, u32, u32, u32, u32, u32);
void *get_collision_mode_dependent_scene_value(void);
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
M2C_UNK queue_zbuf_register_update();
void release_pool_block(u8 *);
void retire_tcb_record(DrawBackgroundCrossfade *);
M2C_UNK save_vu_matrix_and_load_optional();
f32 sinf_0011f4c0(f32);
M2C_UNK transform_four_vectors_with_two_global_matrices();
s32 update_render_state_token_pair(s32, u32);
extern M2C_UNK D_003F0800[];
typedef union CrossfadeQuad {
  s128 quad;
  struct {
    u32 prefix[3];
    f32 alpha;
  } fields;
} CrossfadeQuad;
extern CrossfadeQuad D_0044B520;
typedef struct CrossfadeRenderParams {
  u32 flags;
  s16 x, y, z, w;
  u32 packed_a, packed_b;
} CrossfadeRenderParams;
typedef char CrossfadeRenderParamsSizeCheck[(sizeof(CrossfadeRenderParams) == 0x14) ? 1 : -1];
extern CrossfadeRenderParams D_0044B530;
typedef union CrossfadeRenderBlock {
  CrossfadeRenderParams params;
  s128 aligned_prefix;
} CrossfadeRenderBlock;

typedef struct CrossfadeTrackSet CrossfadeTrackSet;

typedef struct CrossfadeEvent {
  u8 reserved00[0x10];
  s128 vector;
  u32 enabled, event_kind;
  u8 reserved28[8];
  u32 flags;
  CrossfadeTrackSet *scene_source;
  u32 track_index;
  f32 begin;
  f32 last_frame;
  f32 scale;
} CrossfadeEvent;
typedef char CrossfadeEventLayoutCheck[
  sizeof(CrossfadeEvent) == 0x50 &&
  offsetof(CrossfadeEvent, scene_source) == 0x34 &&
  offsetof(CrossfadeEvent, last_frame) == 0x40 ? 1 : -1];

void FUN_001a8770(s32, CrossfadeEvent *);
extern char D_00469878[];
extern f32 D_0047040C;
extern f32 D_00470410;
extern f32 D_0047042C;
extern f32 D_00470430;
extern u32 D_00470478;
extern u32 D_00470494;
typedef struct CrossfadeTrackChannels {
  const void *position_keys;
  const void *reference_keys;
  const void *rotation_keys;
  const void *fov_keys;
} CrossfadeTrackChannels;

typedef struct CrossfadeTrackSlot {
  u32 channel_flags;
  u32 reserved04;
  s32 frame_count;
  const CrossfadeTrackChannels *channels;
} CrossfadeTrackSlot;

struct CrossfadeTrackSet {
  u8 reserved00[0x14];
  CrossfadeTrackSlot *slots;
};
extern u8 *D_00470570;
typedef struct RenderListNode RenderListNode;
typedef void (*RenderListDraw)(RenderListNode *);
struct RenderListNode {
  u8 reserved00[0x14];
  RenderListDraw draw;
  u8 reserved18[8];
  u32 flags;
  RenderListNode *next;
};
extern u8 *D_0051CB94[];
extern M2C_UNK D_0051CC20[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x40, 0x44], gap at: 0x8. */
void draw_background_crossfade_frame(DrawBackgroundCrossfade *arg0)
{
  CrossfadeEvent sp100;
  ViewTransformRecord spC0;
  CrossfadeQuad spB0;
  s128 sp70[4];
  CrossfadeRenderBlock sp50;
  s32 sp144;
  u64 sp158;
  f32 temp_f1;
  f32 temp_f1_2;
  f32 temp_f20;
  f32 temp_f20_2;
  f32 temp_f2;
  BackgroundCrossfadeState *fade;
  u8 *temp_v0;
  CrossfadeEvent *scene_event;
  RenderListNode *node;
  u32 crossfade_render_state;
  s32 saved_render_state;
  void *temp_s1_2;
  u8 *initial_scene_state;
  f32 elapsed;
  arg0->crossfade.elapsed_frames += 1u;
  elapsed = (f32)(s32)arg0->crossfade.elapsed_frames;
  fade = &arg0->crossfade;
  initial_scene_state = D_00470570;
  temp_f2 = *(f32 *)(initial_scene_state + 0x88F0);
  temp_f20 = elapsed * temp_f2;
  if (!(temp_f20 < fade->onset))
  {
    if (0.0f == fade->cursor)
    {
      u8 *vu_ptr0 = (u8 *)&sp100.vector;
      fade->cursor = *(f32 *)(initial_scene_state + 0x1DC) - temp_f2;
      sp100.enabled = 1;
      sp100.event_kind = 7;
      sp100.track_index = fade->event_context;
      sp100.begin = 0.0f;
      sp100.scale = 1.0f;
      sp100.flags = 0;
      sp100.scene_source = ((CrossfadeEvent *)(D_00470570 + 0x200))->scene_source;
      {
        /* VU0 macro code */
asm volatile {
sqc2 vf0, 0(vu_ptr0)
}
      }
      FUN_001a8770(1, &sp100);
    }
    *((s8 *) (((s8 *) D_00470570) + 0x8975)) = 1;
    if (!(temp_f20 <= (fade->onset + fade->duration)))
    {
      retire_tcb_record(arg0);
    }
    scene_event = (CrossfadeEvent *)(D_00470570 + 0x200);
    scene_event->scene_source = get_collision_mode_dependent_scene_value();
    temp_f20_2 = sinf_0011f4c0(3.1415927f * (((temp_f20 - fade->onset) / fade->duration) / 2.0f));
    crossfade_render_state = 0x30000u;
    spB0 = D_0044B520;
    sp50.params = D_0044B530;
    sp50.params.packed_a = D_00470494 >> 13;
    sp50.params.packed_b = D_00470478 >> 13;
    sp50.params.x = (s16)D_0047040C;
    sp50.params.y = (s16)D_00470410;
    sp50.params.z = (s16)D_0047042C;
    sp50.params.w = (s16)D_00470430;
    FUN_001303e0(&sp50.params, 0);
    FUN_00133b50(0, 0);
    FUN_001303e0((void *) 0, 0);
    FUN_00133b50(0, 0);
    push_vu_register_state(0);
    {
      u8 *vu_ptr0 = (u8 *) (&(*D_003F0800));
      /* VU0 macro code */
asm volatile {
lqc2 vf28, 0(vu_ptr0)
lqc2 vf29, 0x10(vu_ptr0)
lqc2 vf30, 0x20(vu_ptr0)
lqc2 vf31, 0x30(vu_ptr0)
}
    }
    temp_f1 = (f32)scene_event->scene_source->slots[fade->track_index].frame_count - 1.0f;
    if (!(fade->cursor <= temp_f1))
    {
      fade->cursor = temp_f1;
    }
    FUN_0012e100(&spC0, scene_event->scene_source, fade->track_index, fade->cursor);
    fade->cursor += *(f32 *)(D_00470570 + 0x88F0);
    save_vu_matrix_and_load_optional(0);
    compute_projection_scale_and_apply_view((ProjectionScaleOutput *)D_00470570, &spC0, 480.0f);
    {
      u8 *vu_ptr0 = (u8 *)sp70;
      /* VU0 macro code */
asm volatile {
sqc2 vf28, 0(vu_ptr0)
sqc2 vf29, 0x10(vu_ptr0)
sqc2 vf30, 0x20(vu_ptr0)
sqc2 vf31, 0x30(vu_ptr0)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
    }
    configure_view_projection_state(D_00470570, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(sp70);
    node = (RenderListNode *)D_0051CB94[0];
    queue_zbuf_register_update(2, 0);
    goto check_first_pass;
    first_pass:
    {
      RenderListDraw draw = node->draw;
      if (draw != 0 && !(node->flags & 0x880F))
        draw(node);
      node = node->next;
    }
    check_first_pass:
    if (node != (RenderListNode *)D_0051CC20)
      goto first_pass;

    FUN_0012f2c0();
    queue_zbuf_register_update(2, 1);
    node = (RenderListNode *)D_0051CB94[0];
    goto check_second_pass;
    second_pass:
    {
      RenderListDraw draw = node->draw;
      if (draw != 0 && (node->flags & 0x800))
        draw(node);
      node = node->next;
    }
    check_second_pass:
    if (node != (RenderListNode *)D_0051CC20)
      goto second_pass;

    queue_zbuf_register_update(2, 0);
    temp_f1_2 = 4.0f * (D_0047040C * D_00470410);
    sp144 = (u32)temp_f1_2;
    temp_v0 = allocate_pool_block((s32)sp144, 0, D_00469878, 0x39D);
    FUN_0012fbf0(temp_v0, 0, 0, 1);
    FUN_00133b50(0, 0);
    FUN_001303e0(&sp50.params, 0);
    FUN_00133b50(0, 0);
    {
      u8 *vu_ptr0 = (u8 *) (&(*D_003F0800));
      /* VU0 macro code */
asm volatile {
lqc2 vf28, 0(vu_ptr0)
lqc2 vf29, 0x10(vu_ptr0)
lqc2 vf30, 0x20(vu_ptr0)
lqc2 vf31, 0x30(vu_ptr0)
}
    }
    FUN_001a87a0();
    configure_view_projection_state(D_00470570, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(D_00470570 + 0x60);
    node = (RenderListNode *)D_0051CB94[0];
    queue_zbuf_register_update(2, 0);
    goto check_third_pass;
    third_pass:
    {
      RenderListDraw draw = node->draw;
      if (draw != 0 && !(node->flags & 0x880F))
        draw(node);
      node = node->next;
    }
    check_third_pass:
    if (node != (RenderListNode *)D_0051CC20)
      goto third_pass;

    FUN_0012f2c0();
    queue_zbuf_register_update(2, 1);
    node = (RenderListNode *)D_0051CB94[0];
    goto check_fourth_pass;
    fourth_pass:
    {
      RenderListDraw draw = node->draw;
      if (draw != 0 && (node->flags & 0x800))
        draw(node);
      node = node->next;
    }
    check_fourth_pass:
    if (node != (RenderListNode *)D_0051CC20)
      goto fourth_pass;

    queue_zbuf_register_update(2, 0);
    pop_vu_register_states(1);
    sp158 = 0x80;
    temp_s1_2 = FUN_001308a0(0, 0, 0, &sp158);
    FUN_001303e0((void *) 0, 0);
    FUN_0012ffc0(temp_v0, 0, 0);
    saved_render_state = update_render_state_token_pair(2, crossfade_render_state);
    queue_zbuf_register_update(2, 1);
    spB0.fields.alpha = temp_f20_2;
    enqueue_dma_transfer(0u, 1u, 1u, 0u, 0u, (u32)(uintptr_t)temp_s1_2 & 0x0FFFFFFFu, 6u, 0u);
    FUN_002cf910(&spB0, 0.0f, 0.0f);
    update_render_state_token_pair(2, (u32)saved_render_state);
    queue_zbuf_register_update(2, 0);
    release_pool_block(temp_v0);
  }
}










