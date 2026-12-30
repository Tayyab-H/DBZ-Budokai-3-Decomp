#include "m2c_prelude.h"
#include <stddef.h>
#include <stdint.h>
#include "character_model_resource.h"
#include "resource_mapping.h"

typedef struct CharacterAnimationEvent CharacterAnimationEvent;
typedef struct CharacterAnimationEvent_a1 CharacterAnimationEvent_a1;

typedef struct {
  u8 *p;
  u32 n;
} AnimationEffectArgument;

void FUN_001df830(u8 *, s32);
void FUN_002470b0(s32, AnimationEffectArgument);
void configure_character_animation_event(s32, s32, s32);
void dispatch_character_animation_action(void *, s32);
void dispatch_character_animation_event_action(u8 *, s32);
void dispatch_character_animation_resource_event(u8 *, s32);
void *set_collision_scene_event_ids(s16, const s16 *, s32);
/* Retail caller passes two inputs plus the single-precision frame argument.
 * The exact source declaration at 001D0A20 retains two unused integer formals. */
void update_character_animation_event_records(CharacterAnimationEvent *, CharacterAnimationEvent_a1 *, f32);
void update_character_animation_motion_state(u8 *, f32);
extern u8 *D_00470570;

#define BYTE(p, off) (*(s8 *)((u8 *)(p) + (off)))
#define HALF(p, off) (*(s16 *)((u8 *)(p) + (off)))
#define WORD(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define FLOAT(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define POINTER(p, off) (*(u8 **)((u8 *)(p) + (off)))

typedef struct { s32 a; s32 b; s32 c; s32 d; } Ent;
typedef struct { u8 pad[0x14]; s32 count; Ent *ents; } Track;

typedef struct {
  CharacterMotionMatrixBinding binding;
  MotionResourceIndexState motion_resource_index_state;
  u8 tail[0x30];
} CharacterResourceCacheRecord;

static inline s32 has_animation_sequence(const CharacterResourceCacheRecord *m, s32 v)
{
  const MotionResourceIndexState *index_state = &m->motion_resource_index_state;
  s32 idx = v & 0xFFFF;
  s32 t = (v >> 16) - 1;
  Track *tr;
  if (t < 0) return 0;
  if (t >= 16) return 0;
  tr = (Track *)(uintptr_t)index_state->group_addresses[t];
  if (tr == 0) return 0;
  if (idx >= 0 && idx < tr->count && tr->ents[idx].b > 0) return 1;
  return 0;
}

struct CharacterAnimationEvent {
  u8 prefix[0x1AE];
  s8 secondary_mode;
  s8 primary_mode;
  s8 selected_mode;
  u8 pad_1B1[7];
  f32 mode_scale;
  u8 pad_1BC[8];
  s16 masks;
  s16 pad_1C6;
  s16 action_count;
  s16 action_ids[7];
  s16 command_count;
  s16 command_id;
  s16 cue_count;
  s16 cue_ids[7];
  s16 additional_cue_count;
  s16 additional_cue_ids[7];
  s16 effect_count;
  s16 effect_ids[7];
  u8 pad_20C[0x20];
  s16 collision_count;
  s16 collision_ids[7];
  s16 resource_active;
  s16 resource_id;
  s16 motion_active;
  s16 motion_id;
  f32 tail_244;
  s32 initially_selected_event;
  u8 pad_24C[4];
};

typedef struct { u8 prefix[0x20]; s32 mode_count; } MotionModeDescriptor;
typedef struct { s32 channel; s32 companion; } MotionChannel;
/* Allocator 001C9AF0 reserves 128 pairs for normal model-cache descriptors.
 * header.subrecord_count is distinct from the source mode_count. */
typedef struct { ResourceDescriptorHeader header; MotionChannel channels[]; } MotionTable;
typedef struct {
  u8 pad_000[0xCAC];
  s16 frame_status;
  u8 pad_CAE[0x6A2];
  s32 scene_id;
  u8 pad_1354[0x468];
  f32 mode_fraction;
  u8 pad_17C0[0x120];
  s32 selection_override;
  u8 pad_18E4[0x104];
  s16 flag_1;
  s16 flag_2;
  s16 flag_4;
  s16 flag_8;
  s16 flag_16;
  u8 pad_19F2[0x66];
  s16 trigger_id;
  s16 trigger_issued;
  u8 pad_1A5C[0x5A3];
  s8 secondary_enabled;
  s8 mode_bits;
  u8 pad_2001[0xB];
  s8 suppress_mode;
} PlaybackActor;

typedef struct {
  u8 pad_000[0x2D0];
  CharacterAnimationEvent events;
  u8 pad_520[4];
  CharacterAnimationEvent_a1 *event_stream;
  u8 pad_528[8];
  CharacterModelResource *resource;
  u8 pad_534[4];
  MotionObject *motion;
  CharacterModelResource *channel_map;
  CharacterResourceCacheRecord *binding;
  u8 pad_544[4];
  s32 scene_mode;
  s32 variation_mode;
  u8 pad_550[0x18];
  PlaybackActor *actor;
  u8 pad_56C[0x9C];
  f32 event_time;
  u8 pad_60C[0x34];
  s32 selected_track;
  f32 track_time;
  s32 track_state;
  f32 speed;
  u8 pad_650[4];
  f32 blend_fraction;
  f32 blend_rate;
  u8 pad_65C[0xC];
  f32 accumulated_time;
  s8 playback_lock;
  u8 pad_66D[2];
  s8 collision_events;
  s8 negative_mode_slot;
  s8 special_mode_slot;
} AnimationPlaybackOwner;

#define LAYOUT_CHECK(name, type, field, offset) \
  typedef char name[(offsetof(type, field) == (offset)) ? 1 : -1]
typedef char PlaybackEventsHaveNativeExtent[(sizeof(CharacterAnimationEvent) == 0x250) ? 1 : -1];
LAYOUT_CHECK(PlaybackInitialEventSelection, CharacterAnimationEvent, initially_selected_event, 0x248);
LAYOUT_CHECK(PlaybackCollisionList, CharacterAnimationEvent, collision_ids, 0x22E);
LAYOUT_CHECK(PlaybackActionList, CharacterAnimationEvent, action_ids, 0x1CA);
LAYOUT_CHECK(PlaybackEffectList, CharacterAnimationEvent, effect_ids, 0x1FE);
LAYOUT_CHECK(ActorSceneIndex, PlaybackActor, scene_id, 0x1350);
LAYOUT_CHECK(ActorModeFraction, PlaybackActor, mode_fraction, 0x17BC);
LAYOUT_CHECK(ActorModeBits, PlaybackActor, mode_bits, 0x2000);
LAYOUT_CHECK(PlaybackEmbeddedEvents, AnimationPlaybackOwner, events, 0x2D0);
LAYOUT_CHECK(PlaybackMotionTable, AnimationPlaybackOwner, motion, 0x538);
LAYOUT_CHECK(PlaybackCachedActor, AnimationPlaybackOwner, actor, 0x568);
LAYOUT_CHECK(PlaybackLiveFlags, AnimationPlaybackOwner, playback_lock, 0x66C);
LAYOUT_CHECK(PlaybackChannelTable, MotionTable, channels, 0x08);
LAYOUT_CHECK(PlaybackCacheSample, CharacterResourceCacheRecord, motion_resource_index_state, 0x20);
LAYOUT_CHECK(PlaybackMotionGroupTable, MotionResourceIndexState, group_addresses, 0x0C);
#undef LAYOUT_CHECK

void update_character_animation_playback(u8 *argument)
{
  AnimationPlaybackOwner *owner = (AnimationPlaybackOwner *)argument;
  u8 *scene = D_00470570;
  s32 i;
  PlaybackActor *actor;
  CharacterAnimationEvent *event;
  MotionObject *motion;
  u8 *cursor;
  s32 slot;
  s32 frame_mode;
  f32 blend;
  f32 step;
  f32 fraction;
  AnimationEffectArgument effect;

  if (owner->playback_lock != 0)
    return;

  actor = owner->actor;
  motion = owner->motion;
  owner->collision_events = 0;
  event = &owner->events;

  if (owner->speed == 0.0f) {
    set_collision_scene_event_ids(0, event->collision_ids, actor->scene_id);
    return;
  }

  update_character_animation_event_records((CharacterAnimationEvent *)event,
      (CharacterAnimationEvent_a1 *)owner->event_stream, owner->event_time);

  if (owner->scene_mode == 0) {
    actor->secondary_enabled = (event->masks & 0x20) != 0;
    actor->mode_bits = (s8)(((u32)actor->mode_bits & ~1U) | ((event->masks & 0x20) != 0));
    actor->flag_1 = (event->masks & 1) != 0;
    actor->flag_2 = (event->masks & 2) != 0;
    actor->flag_4 = (event->masks & 4) != 0;
    actor->flag_8 = (event->masks & 8) != 0;
    actor->flag_16 = (event->masks & 0x10) != 0;
    if (actor->suppress_mode == 0 || actor->frame_status != 15) {
      f32 value = actor->mode_fraction;
      if (!(value < 0.0f)) {
        f32 ceiling = 1.1f * event->mode_scale;
        value = (value > ceiling) ? value : ceiling;
        actor->mode_fraction = value;
        { f32 clamped;
          clamped = (!(value > 1.0f)) ? ((value < 0.0f) ? 0.0f : value) : 1.0f;
          actor->mode_fraction = clamped;
        }
      }
    }
  }

  {
    s32 mode_b;
    s32 mode_a;
    MotionTable *base;
    s32 selection;
    s32 limit;
  base = (MotionTable *)(uintptr_t)motion->pending_resource_address;
  selection = event->selected_mode;
  mode_b = event->secondary_mode;
  limit = ((const MotionModeDescriptor *)(uintptr_t)base->header.source_record_address)->mode_count;
  mode_a = event->primary_mode;
  if (selection >= limit)
    selection = 0;
  if (mode_b >= limit)
    mode_b = 0;
  if (mode_a >= limit)
    mode_a = 0;

  {
    slot = owner->channel_map->runtime.motion_name_indices[9];
    if (slot >= 0)
      base->channels[slot].channel = mode_b;
  }
  slot = owner->channel_map->runtime.motion_name_indices[10];
  if (slot >= 0)
    { MotionTable *primary_table = (MotionTable *)(uintptr_t)motion->pending_resource_address; primary_table->channels[slot].channel = mode_a; }
  slot = owner->channel_map->runtime.motion_name_indices[18];
  if (slot >= 0) {
    if (actor->mode_bits != 0 && selection == 0)
      selection = actor->selection_override;
    { MotionTable *selected_table = (MotionTable *)(uintptr_t)motion->pending_resource_address; selected_table->channels[slot].channel = selection; }
  }
  }
  slot = owner->special_mode_slot;
  if (slot > 0) {
    s32 flags = 0;
    switch (owner->variation_mode) {
      case 1:
        flags = -(event->primary_mode == 0x16);
        break;
      case 8:
        flags = -(event->primary_mode == 0x16);
        break;
    }
    { MotionTable *special_table = (MotionTable *)(uintptr_t)motion->pending_resource_address; special_table->channels[slot].channel = flags; }
  }
  slot = owner->negative_mode_slot;
  if (slot > 0)
    { MotionTable *negative_table = (MotionTable *)(uintptr_t)motion->pending_resource_address; negative_table->channels[slot].channel = -(event->primary_mode < 0); }

  blend = 0.0f;
  step = FLOAT(scene, 0x88F0) * owner->speed;
  if (!(step <= 0.0f)) {
    f32 residual, weight;
    f32 current_fraction = owner->blend_fraction;
    f32 unit = 1.0f;
    residual = current_fraction - unit;
    weight = residual; weight *= residual;
    { f32 complement = unit - weight;
      f32 result;
      blend = current_fraction; blend *= step;
      result = complement * current_fraction + weight * blend;
      blend = (!(result > unit)) ? ((result < 0.0f) ? 0.0f : result) : unit;
    }
  }
  update_character_animation_motion_state(argument, blend);
  fraction = owner->blend_fraction;
  if (fraction < 1.0f) {
    f32 advanced = fraction + owner->blend_rate * step;
    owner->blend_fraction = advanced;
    if (!(advanced <= 1.0f))
      owner->blend_fraction = 1.0f;
  }
  owner->accumulated_time += step;

  frame_mode = WORD(scene, 0x88F8);
  if ((u32)frame_mode - 3U <= 2U || frame_mode == 8) {
    i = 0;
    if (i < event->action_count) {
      cursor = (u8 *)event;
      do {
        dispatch_character_animation_event_action(argument, HALF(cursor, 0x1CA));
        ++i;
        cursor += 2;
      } while (i < event->action_count);
    }
  }
  i = 0;
  if (i < event->cue_count) {
    cursor = (u8 *)event;
    do {
      configure_character_animation_event((s32)actor, 1, HALF(cursor, 0x1DE));
      ++i;
      cursor += 2;
    } while (i < event->cue_count);
  }
  i = 0;
  if (i < event->additional_cue_count) {
    cursor = (u8 *)event;
    do {
      configure_character_animation_event((s32)actor, actor->scene_id + 2, HALF(cursor, 0x1EE));
      ++i;
      cursor += 2;
    } while (i < event->additional_cue_count);
  }
  if (event->command_count > 0)
    dispatch_character_animation_action(actor, event->command_id);
  if (event->resource_active != 0 && HALF(D_00470570, 0x8944) == 0)
    dispatch_character_animation_resource_event((u8 *)actor, event->resource_id);

  i = 0;
  goto effect_setup;
effect_loop:
  FUN_002470b0(HALF(cursor, 0x1FE), effect);
  frame_mode = actor->frame_status;
  if (frame_mode == 0xF || frame_mode == 0x1D || frame_mode == 0x32) {
    s32 event_id = actor->trigger_id;
    if (event_id > 0 && actor->trigger_issued == 0) {
      FUN_001df830((u8 *)actor, event_id);
      actor->trigger_issued = 1;
    }
  }
  cursor += 2;
  ++i;

effect_test:
  if (i < event->effect_count)
    goto effect_loop;
after_effects:

  if (event->collision_count > 0)
    owner->collision_events = 1;
  set_collision_scene_event_ids(event->collision_count, event->collision_ids, actor->scene_id);

  if (event->motion_active != 0 && HALF(D_00470570, 0x8944) == 0) {
    s8 lock = owner->playback_lock;
    const CharacterResourceCacheRecord *binding = owner->binding;
    const CharacterModelResource *resource = owner->resource;
    s32 request = event->motion_id;
    if (lock == 0) {
      owner->selected_track = request | 0x10000;
      owner->track_time = 0.0f;
      owner->track_state = 0;
      if (!has_animation_sequence(binding, owner->selected_track)) {
        if (owner->playback_lock == 0) {
          owner->selected_track = -1;
          owner->track_time = 0.0f;
          owner->track_state = 0;
        }
      } else {
        transfer_character_model_motion_matrices(&binding->binding, resource, 1);
      }
    }
  }
  return;

effect_setup:
  if (i >= event->effect_count)
    goto after_effects;
  effect.p = (u8 *)actor;
  cursor = (u8 *)event;
  effect.n = 0;
  goto effect_test;
}

