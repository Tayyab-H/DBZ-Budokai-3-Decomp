#include "m2c_prelude.h"

s32 FUN_00283bf0(void);
void FUN_00283c20(void);
void FUN_002e3f60(s32,s32,s32);
void FUN_002e3f80(unsigned long,s32);
struct RenderRecordNode;
void advance_render_animation_node(struct RenderRecordNode *, f32);
void collect_render_queue_records(u8 *);
void flush_render_queue_records(void);
void set_resource_translation_context(u8 *, s32);
extern s16 D_00455350[];
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0047090C;
extern s8 D_004B4BEA[];
extern s8 D_004B4BEB[];
extern u8 D_004DFB19[];
extern void FUN_002b7f00(u8 *);

void FUN_002b8070(u8 *arg0)
{
  u8 *record;
  u8 *state = *((u8 **) (arg0 + 0x30));
  u8 *resource = *((u8 **) (D_0047090C + 0xC));
  D_00470704 = (s32)(u32)resource;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(resource, 0x1000);
  record = D_0047090C;
  D_00470238 = 0;
  {
    struct RenderRecordNode *nodes[6] = {0};
    struct RenderRecordNode *node;
    s32 index;
    nodes[0] = *((struct RenderRecordNode **) (state + 0));
    nodes[1] = *((struct RenderRecordNode **) (state + 4));
    nodes[2] = *((struct RenderRecordNode **) (state + 8));
    nodes[3] = *((struct RenderRecordNode **) (state + 0xC));
    nodes[4] = *((struct RenderRecordNode **) (state + 0x40));
    nodes[5] = *((struct RenderRecordNode **) (state + 0x44));
    resource = *((u8 **) (record + 0xC));
    D_00470704 = (s32)(u32)resource;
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
        collect_render_queue_records((u8 *)node);
      }
    }

  }
  flush_render_queue_records();
  if (FUN_00283bf0() == 8)
  {
    u8 *entry;
    void (*callback)(u8 *);
    FUN_00283c20();
    entry = D_004DFB19 + D_00455350[state[0x5E]];
    *entry += 1;
    if ((*D_004B4BEA) < 0xC)
    {
      state[0x5E] += 1;
      *D_004B4BEA += 1;
    }
    else
    {
      *D_004B4BEB = 1;
    }
    FUN_002e3f80(0x2000, 0);
    FUN_002e3f60(6, -1, 0);
    callback = FUN_002b7f00;
    if (FUN_002b7f00 == ((void *) 0))
    {
      callback = (void *) 0;
    }
    *(void (**)(u8 *))(arg0 + 0x1C) = callback;
  }
}
