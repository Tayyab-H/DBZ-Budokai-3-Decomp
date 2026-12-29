#include "m2c_prelude.h"
typedef union {u128 aligned;f32 value[4];} RenderVector;
typedef struct {u8 pad[0x20];RenderVector position,direction;} VectorPair;
typedef struct OrderedResourceRecord OrderedResourceRecord;
typedef struct OrderedResourceDescriptorRoot OrderedResourceDescriptorRoot;
OrderedResourceDescriptorRoot *FUN_0020b020(s32, s32, s32);
OrderedResourceRecord *create_ordered_resource_record_with_children(OrderedResourceDescriptorRoot *, u32, s32);
f32 normalize_vector3_in_place(f32 *);
void scale_vector4(f32, f32 *, const f32 *);
void set_record_word_0x38_to_minus_one(void *);
extern s8 D_004703F4;
extern u8 *D_00470570;

struct Obj;
void FUN_0024cb00(struct Obj *obj)
{
  u8 *arg0=(u8 *)obj;
  RenderVector sp50;
  u32 kind;
  u8 *params;
  f32 factor;
  u8 *owner;
  s32 id;
  u8 *record;
  OrderedResourceDescriptorRoot *root;
  u8 *dst;
  u8 *src;
  u8 *pos;
  owner = *((u8 **) (arg0 + 8));
  params = *((u8 **) (arg0 + 0xC));
  id = *((s32 *) (owner + 0x1350));
  *((s32 *) arg0) = 0;
  *((s16 *) (arg0 + 4)) &= ~0x1000;
  record = *((u8 **) (arg0 + 0x54));
  if (record)
  {
    set_record_word_0x38_to_minus_one(record);
    *((s32 *) (arg0 + 0x54)) = 0;
  }
  record = *((u8 **) (arg0 + 0x58));
  if (record)
  {
    set_record_word_0x38_to_minus_one(record);
    *((s32 *) (arg0 + 0x58)) = 0;
  }
  root = FUN_0020b020(id, *((s16 *) (params + 0x30)), *((s16 *) (params + 0x36)));
  if (id)
  {
    kind = 0x04000020;
  }
  else
  {
    kind = 0x04000010;

  }
  *((OrderedResourceRecord **) (arg0 + 0x54)) = create_ordered_resource_record_with_children(root, kind, 0);
  src = (*((u8 **) (owner + 0x1354))) + 0x660;
  dst = (u8 *) (&sp50);
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  { RenderVector *output=(RenderVector *)(arg0+0x30);
  const RenderVector *input = &sp50; const RenderVector *other=(const RenderVector *)(arg0+0x20); 
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(input)
lqc2 vf2, 0(other)
vsub.xyz vf1, vf1, vf2
sqc2 vf1, 0(output)
} }
  normalize_vector3_in_place((f32 *)(arg0 + 0x30));
  if (D_00470570)
  {
    factor = *((f32 *) (D_00470570 + 0x88F0));
  }
  else
  {
    if (D_004703F4 != 3)
    {
      factor = 1.0f;
    }
    else
    {
      factor = 1.2f;
    }
  }
  scale_vector4((*((f32 *)(params+0x28)))*factor, (f32 *)(arg0+0x30), (const f32 *)(arg0+0x30));
}

