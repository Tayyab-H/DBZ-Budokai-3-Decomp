#include "m2c_prelude.h"

void FUN_00143d60(s32, s32, s32, s32);
void FUN_00143f20(s32, s32, f32);
s32 acquire_render_record_node(s32, f32);
s32 build_render_node_from_source(s32, f32);
void collect_render_node_graph(s32, s32);
void dispatch_registered_resource_format(s32);
void release_file_request(s32, s32);
void relocate_resource_graph(s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0047096C;
extern f32 D_004E0614[];
extern void FUN_002f4780();

void FUN_002f4880(u8 *arg0)
{
  u8 *state;
  u8 *node;
  s16 kind;
  s32 context;
  void *callback;
  state = D_0047096C;
  node = *((u8 **) (arg0 + 0x30));
  if ((*((s32 *) (state + 0x14))) == 0)
  {
    if ((*((s16 *) ((*((u8 **) (state + 8))) + 4))) != 3)
    {
      return;
    }
    *((s32 *) (state + 0xC)) = *((s32 *) ((*((u8 **) (state + 0))) + 0x54));
    *((s32 *) ((*((u8 **) (state + 0))) + 0x54)) = 0;
    release_file_request(*((s32 *) (state + 0)), 0);
    *((s32 *) (state + 0)) = 0;
    *((s32 *) (state + 0x10)) = *((s32 *) ((*((u8 **) (state + 4))) + 0x54));
    *((s32 *) ((*((u8 **) (state + 4))) + 0x54)) = 0;
    release_file_request(*((s32 *) (state + 4)), 0);
    *((s32 *) (state + 4)) = 0;
    *((s32 *) (state + 0x14)) = *((s32 *) ((*((u8 **) (state + 8))) + 0x54));
    *((s32 *) ((*((u8 **) (state + 8))) + 0x54)) = 0;
    release_file_request(*((s32 *) (state + 8)), 0);
    *((s32 *) (state + 8)) = 0;
    relocate_resource_graph(*((s32 *) (state + 0xC)));
    dispatch_registered_resource_format(*((s32 *) (state + 0x10)));
    dispatch_registered_resource_format(*((s32 *) (state + 0x14)));
  }
  state = D_0047096C;
  context = *((s32 *) (state + 0x10));
  D_00470704 = context;
  D_0047070C = 0x5000;
  D_00470708 = 0;
  set_resource_translation_context(context, 0x5000);
  D_00470238 = 0;
  if ((*((s32 *) (node + 0))) != 0)
  {
    collect_render_node_graph(*((s32 *) (node + 0)), 1);
  }
  *((s32 *) (node + 0)) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) (state + 0xC))) + 0x1C))) + 0xEC)), 0.0f);
  kind = *((s16 *) (node + 0xC));
  switch (kind)
  {
    case 0:

    case 4:

    case 6:
      if ((*((s32 *) (node + 4))) != 0)
    {
      collect_render_node_graph(*((s32 *) (node + 4)), 1);
    }
      *((s32 *) (node + 4)) = build_render_node_from_source(*((s32 *) ((*((u8 **) ((*((u8 **) (state + 0xC))) + 0x14))) + 0x10)), 0.0f);

  }

  *((s16 *) (node + 0xE)) = 1;
  *((f32 *) (node + 0x14)) = 30.0f;
  FUN_00143f20(0, 0, *D_004E0614);
  if (!((*D_004E0614) <= 0.0f))
  {
    FUN_00143d60(0, 0, 0x15, 0);
  }
  callback = &FUN_002f4780;
  if (callback == 0)
    callback = (void *) 0;
  else
    callback = &FUN_002f4780;
  *((void **) (arg0 + 0x1C)) = callback;
}


