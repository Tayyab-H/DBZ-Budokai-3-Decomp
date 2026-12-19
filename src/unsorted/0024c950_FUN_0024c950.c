#include "m2c_prelude.h"
#include "character_animation_state.h"
#include "ordered_resource_record.h"
#include "vector_math.h"

typedef union { u128 alignment; f32 lanes[4]; u32 words[4]; } EffectVector;
typedef struct EffectSetup {
  f32 timer;
  u32 flags_storage;
  u8 *owner;
  u8 *params;
  EffectVector original_position;
  EffectVector position;
  EffectVector velocity;
  u32 goal_word;
  OrderedResourceRecord *resource;
  u32 untouched_48;
  f32 wait_frames;
  u32 task;
} EffectSetup;

void FUN_0020d400(EffectVector *, const void *, u32);
OrderedResourceDescriptorRoot *FUN_0020b020(s32, s32, s32);
extern u8 *D_0046FE54;
extern u8 *D_00470570;
extern s8 D_004703F4;

void FUN_0024c950(EffectSetup *effect)
{
  u8 *params = effect->params;
  u8 *owner = effect->owner;
  s32 mode = *(s32 *)(owner + 0x1350);
  OrderedResourceDescriptorRoot *root;
  f32 multiplier;
  u32 resource_flags;
  EffectVector raised;

  effect->goal_word = *(u32 *)(D_0046FE54 + 0x10);
  configure_character_animation_event(owner, mode + 2, 0x2d);
  FUN_0020d400(&effect->original_position, *(const void **)(owner + 0x1354), 0);
  effect->original_position.lanes[1] -= 20.0f;
  {
    EffectVector *dst = &effect->position;
    EffectVector *src = &effect->original_position;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }

  effect->velocity.lanes[0] = 0.0f;
  effect->velocity.lanes[1] = -1.0f;
  effect->velocity.lanes[2] = 0.0f;
  effect->velocity.lanes[3] = 1.0f;
  if (D_00470570) {
    multiplier = *(f32 *)(D_00470570 + 0x88f0);
  } else {
    if (D_004703F4 != 3) {
      multiplier = 1.0f;
    } else {
      multiplier = 1.2f;
    }
  }
  scale_vector4(*(f32 *)(params + 0x28) * multiplier, effect->velocity.lanes, effect->velocity.lanes);
  effect->wait_frames = *(f32 *)(params + 0xcc);
  effect->timer += 40.0f;
  effect->task = 0;
  root = FUN_0020b020(mode, *(s16 *)(params + 0x58), *(s16 *)(params + 0x5e));
  if (mode) {
    resource_flags = 0x04000020;
  } else {
    resource_flags = 0x04000010;
  }
  effect->resource = create_ordered_resource_record_with_children(root, resource_flags, 0);
  {
    EffectVector *dst = &raised;
    EffectVector *src = &effect->position;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
  raised.lanes[1] += 100.0f;
  {
    EffectVector *dst = &effect->position;
    EffectVector *src = &raised;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
}
