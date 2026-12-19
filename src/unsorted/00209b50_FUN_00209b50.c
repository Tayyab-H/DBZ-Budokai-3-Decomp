#include "m2c_prelude.h"

typedef struct ChildPosition ChildPosition;
typedef struct ChildState ChildState;
typedef struct EffectLink EffectLink;

struct ChildPosition {
  ChildPosition *next;
  u8 reserved_04[0x0c];
  u128 position;
};

typedef struct {
  u8 reserved_00[8];
  u32 flags;
  u8 reserved_0c[0x24];
  u128 local_position;
} EffectDescriptor;

struct ChildState {
  u8 reserved_00[8];
  u32 flags;
  u8 reserved_0c[8];
  EffectDescriptor *descriptor;
  u8 reserved_18[8];
  ChildPosition * volatile primary;
  u8 reserved_24[0x18];
  ChildPosition *first;
  u8 reserved_40[4];
  u8 sentinel_storage[8];
  u32 child_count;
};

struct EffectLink {
  EffectLink *next;
  u32 reserved_04;
  ChildState *state;
};

typedef struct {
  u8 reserved_00[0x10];
  u128 position;
  u8 reserved_20[0x10];
  EffectLink *children;
} EffectRecord;

void FUN_00209b50(EffectRecord *record, const u128 *position, s32 relative)
{
  EffectLink *entry;
  u128 *dst = &record->position;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(position)
sqc2 vf1, 0(dst)
}
  entry = record->children;
  while (entry != 0) {
    ChildState *child = entry->state;
    if ((child->flags & 0x2000) != 0 && (child->descriptor->flags & 0x04000000) == 0) {
      if (child->primary != 0) {
        if (relative) {
          const u128 *src = &child->descriptor->local_position;
          u128 *out = &child->primary->position;
          /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
lqc2 vf2, 0(position)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(out)
}
        } else {
          u128 *out = &child->primary->position;
          /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(position)
sqc2 vf1, 0(out)
}
        }
      }
      if (child->child_count) {
        ChildPosition *item = child->first;
        void *end = child->sentinel_storage;
        while ((void *)item != end) {
          if (relative) {
            const u128 *src = &child->descriptor->local_position;
            u128 *out = &item->position;
            /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
lqc2 vf2, 0(position)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(out)
}
          } else {
            u128 *out = &item->position;
            /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(position)
sqc2 vf1, 0(out)
}
          }
          item = item->next;
        }
      }
    }
    entry = entry->next;
  }
}
