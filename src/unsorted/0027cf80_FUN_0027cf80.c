#include "m2c_prelude.h"
void FUN_00143d60(s32,s32,s32,s32);
void FUN_00143f20(s32,s32,f32);
void FUN_0027a4c0(void *);
s32 FUN_00280e70(u16,s32);
s32 FUN_002b7270(u16,s32,s32);
s32 acquire_render_record_node(s32,f32);
s32 build_render_node_from_source(s32,f32);
void collect_render_node_graph(s32,s32);
void set_resource_translation_context(u8 *,s32);
extern s16 D_0046B560[];
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704, D_00470708, D_0047070C;
extern u8 *D_00470810;
extern f32 D_004E0614[];
extern void FUN_0027c2f0(void *);
extern void FUN_0027cb20(void *);

void FUN_0027cf80(void *task)
{
  struct MenuTask {u8 pad[0x1c]; void (*callback)(void *); u8 padding[0x10]; u8 *state; } *record = task;
  u8 *arg0 = task;
  u8 *s4;
  u8 *s3;
  u16 flags;
  u8 *s1;
  s32 index;
  u8 byte7;
  f32 time;
  f32 added;
  s32 context;
  s32 node;
  void (*callback2)(void *);
  s3 = record->state;
  s4 = D_00470810;
  FUN_0027a4c0(s3);
  time = *((f32 *) (s3 + 0x68));
  if (time < 30.0f)
  {
    added = time + D_004703BC;
    *((f32 *) (s3 + 0x68)) = added;
    if (!(added < 30.0f))
    {
      FUN_00143f20(1, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(1, 0, 9, 0);
      }
    }
  }
  time = (*((f32 *) (s3 + 0x54))) - D_004703BC;
  *((f32 *) (s3 + 0x54)) = time;
  if (time <= 0.0f)
  {
    byte7 = s3[7];
    flags = 0;
    if (byte7)
    {
      flags |= 1;
    }
    if (!(s3[6] & 8))
    {
      index = !byte7;
      s1 = D_00470810;
      if ((*((s8 *) (s3 + 1))) != 1)
      {
        s3[1] = 1;
        context = *((s32 *) (s1 + 0xC));
        D_00470704 = context;
        D_0047070C = 0x3000;
        D_00470708 = 0;
        set_resource_translation_context((u8 *)context, 0x3000);
        D_00470238 = 0;
        node = *((s32 *) (s3 + 0x50));
        if (node)
        {
          collect_render_node_graph(node, 1);
        }
        *((s32 *) (s3 + 0x50)) = build_render_node_from_source(((s32 **) (*((u8 **) (s1 + 8))))[5][index], 0.0f);
      }
    }
    context = *((s32 *) (s4 + 0xC));
    D_00470704 = context;
    D_0047070C = 0x3000;
    D_00470708 = 0;
    set_resource_translation_context((u8 *)context, 0x3000);
    D_00470238 = 0;
    {
      s32 resource_index = *((s8 *)(s3 + 4)) + 0x69;
      s32 **tables = *(s32 ***)(s4 + 8);
      s32 *resources = tables[7];
      s32 *entry = &resources[resource_index];
      *((s32 *)(s3 + 0x4C)) = acquire_render_record_node(*entry, 0.0f);
    }
    *((s32 *) (s3 + 0x2C)) = FUN_00280e70(flags, *((s8 *) (s3 + 4)));
    *((s32 *) (s3 + 0x30)) = FUN_002b7270(flags, D_0046B560[*((s8 *) (s3 + 4))], *((s8 *) (s3 + 5)));
    if (s3[6] & 8)
    {
      s3[0] = 5;
      record->callback = (void (*)(void *))
          (&FUN_0027c2f0 == 0 ? 0 : &FUN_0027c2f0);
      return;
    }
    s3[0] = 4;
    callback2 = FUN_0027cb20;
    record->callback = callback2 == 0 ? 0 : callback2;
  }
}
