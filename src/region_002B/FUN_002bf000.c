#include "m2c_prelude.h"
typedef union {u128 alignment; f32 v[4];} ControlVector;
typedef struct HyperEntry {s32 id; u32 flags;u8 reserved08[8];ControlVector position;u8 remaining[32];} HyperEntry;
typedef struct HyperProjection {ControlVector screen,view;HyperEntry *entry;u8 reserved24[12];} HyperProjection;
typedef struct EffectTask {u8 reserved[0x30];void *context;} EffectTask;
typedef struct EffectState {u8 reserved[0x160];void *slots[8];s32 ids[8];u8 pad1A0[8];s32 current;EffectTask *task;} EffectState;
typedef struct EffectPayload {ControlVector position;s32 kind,mode,variant;u8 remaining[0x14];} EffectPayload;
extern EffectState *D_0047011C;
extern HyperProjection D_005AA740[];
extern s32 D_005AA730[];
extern void *memset_001258f8(void *,s32,u32);
extern EffectTask *register_tcb(void (*)(s32),void (*)(s32),s32,s32,s32,const char *);
extern void FUN_002bef00(s32);
extern const char D_0046EEB0[];
extern void (*D_0046EE30[6])(EffectPayload *);
void FUN_002bf000(void *context)
{
  s32 used[8];
  EffectPayload payload;
  s32 assigned;
  HyperProjection *projection;
  HyperEntry *entry;
  s32 i;
  s32 j;
  s32 matched;
  s32 slot;
  s32 needs;
  EffectState *existing_owner;
  assigned = 0;
  projection = D_005AA740;
  entry = projection->entry;
  matched = 0;
  memset_001258f8(used, 0, sizeof(used));
  i = 0;
  goto first_test;
  first_body:
  i = 0;
  goto slot_test;
  slot_body:
  slot = i;
  if ((used[slot] == 0) && (D_0047011C->ids[slot] == entry->id))
  {
    used[i] = 1;
    ++matched;
    goto first_next;
  }

  ++i;
  slot_test:
  if (i < 8)
  {
    goto slot_body;
  }

  first_next:
  ++projection;

  entry = projection->entry;
  ++i;
  first_test:
  if (i < D_005AA730[0])
  {
    goto first_body;
  }

  if (matched == D_005AA730[0])
  {
    return;
  }
  matched = D_005AA730[0] - matched;
  projection = D_005AA740;
  entry = projection->entry;
  i = 0;
  goto outer_test;
  outer_body:
  existing_owner = D_0047011C;

  needs = 1;
  j = 0;
  goto existing_test;
  existing_body:
  if ((existing_owner->ids[j] == entry->id) && (entry->id != (-1)))
  {
    needs = 0;
  }

  ++j;
  existing_test:
  if (j < 8)
  {
    goto existing_body;
  }

  j = 0;
  goto alloc_test;
  alloc_body:
  if (!needs)
  {
    goto outer_next;
  }

  if ((!used[j]) && (D_0047011C->slots[j] == 0))
  {
    if (D_0047011C->task == 0U)
    {
      EffectTask *task = register_tcb(FUN_002bef00, 0, 0x9002, 0x400, 0x20000, D_0046EEB0);
      void **arg;
      D_0047011C->task = task;
      arg = &D_0047011C->task->context;
      memset_001258f8(arg, 0, 4);
      *arg = context;
    }
    {
      s32 spawn;
      if (!(entry->flags & 3))
      {
        spawn = 0;
      }
      else
      {
        spawn = 1;
      }
      if (spawn)
      {
        memset_001258f8(&payload, 0, sizeof(payload));
        {
          EffectPayload *out = &payload;
          const ControlVector *in = &entry->position;
          /* VU0 macro code */
asm volatile {
lqc2 vf1,0(in)
sqc2 vf1,0(out)
}
          payload.mode = 1;
          payload.variant = 2;
        }
        payload.kind = 1;
        D_0047011C->current = j;
        if ((payload.kind >= 0) && (payload.kind < 6))
        {
          D_0046EE30[payload.kind](&payload);
        }
      }
    }
    D_0047011C->ids[j] = entry->id;
    used[j] = 1;
    ++assigned;
    if (assigned == matched)
    {
      return;
    }
    goto outer_next;
  }
  ++j;
  alloc_test:
  if (j < 8)
  {
    goto alloc_body;
  }

  outer_next:
  ++projection;

  entry = projection->entry;
  ++i;
  outer_test:
  if (i < D_005AA730[0])
  {
    goto outer_body;
  }

}

