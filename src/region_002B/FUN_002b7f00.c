#include "m2c_prelude.h"
s32 FUN_002e3ed0(void);
void FUN_002e3ef0(void);
void advance_render_animation_node(void *, float);
void collect_render_queue_records(void *);
void flush_render_queue_records(void);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern u8 *D_0047090C;
extern void FUN_002b89e0(void);
void FUN_002b7f00(u8 *arg0)
{
  u8 *record;
  u8 *context = *((u8 **) (arg0 + 0x30));
  s32 resource = *((s32 *) (D_0047090C + 0xC));
  D_00470704 = resource;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(resource, 0x1000);
  record = D_0047090C;
  D_00470238 = 0;
  {
    void *nodes[6] = {0};
    void *node;
    s32 index;
    nodes[0] = *((void **) (context + 0));
    nodes[1] = *((void **) (context + 4));
    nodes[2] = *((void **) (context + 8));
    nodes[3] = *((void **) (context + 0xC));
    nodes[4] = *((void **) (context + 0x40));
    nodes[5] = *((void **) (context + 0x44));
    resource = *((s32 *) (record + 0xC));
    D_00470704 = resource;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(resource, 0x1000);
    D_00470238 = 0;
    for (index = 0; index < 6; ++index)
    {
      node = nodes[index];
      if (node != 0)
      {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records(node);
      }
    }

  }
  flush_render_queue_records();
  if (FUN_002e3ed0() > (3 - 1))
  {
    void *callback;
    FUN_002e3ef0();
    *((float *) (context + 0x68)) = 35.0f;
    context[0x5D] = 3;
    context[0x61] = 7;
    callback = FUN_002b89e0 == 0 ? 0 : (void *) FUN_002b89e0;
    *((void **)(arg0 + 0x1C)) = callback;
  }
}

