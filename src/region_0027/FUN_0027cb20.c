#include "m2c_prelude.h"

void FUN_0027a4c0(u8 *state);
void FUN_0027ac90(u8 *state);
u8 *FUN_00282ae0(u8 *state, u8 option, u8 mode);
void FUN_002b5fd0(u64 mask, u8 mode);
u8 *FUN_002e33d0(u8 *state, s8 mode);
void FUN_002e8f90(u8 *resource, s16 left, s16 right, s32 selector);
void FUN_002f91c0(void *task, s64 mask);
void FUN_002f92d0(u8 *task);
u8 *FUN_00310300(s32 resource, s16 mode);
void *build_render_node_from_source(void *source, f32 time);
typedef struct CollectRenderNode CollectRenderNode;
void collect_render_node_graph(CollectRenderNode *node, s32 release);
void set_resource_translation_context(u8 *base, s32 mode);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_00470810;
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern s8 D_004B4B41[];
extern s8 D_004B4B59[];
extern void FUN_0027c2f0(u8 *task);

void FUN_0027cb20(u8 *arg0)
{
  void (*callback)(u8 *);
  u8 var_a1_2;
  u16 var_a2_2;
  unsigned long long new_var12;
  s32 var_a2;
  int var_a1;
  s8 *new_var6;
  s32 temp_a0_4;
  s8 *new_var;
  u8 temp_a0;
  u64 temp_a2_2;
  u16 temp_v1_2;
  u8 *temp_s2;
  new_var12 = 1;
  temp_s2 = *((u8 **) (((s8 *) arg0) + 0x30));
  new_var6 = (s8 *) temp_s2;
  if ((*((s8 *) (new_var6 + 0))) == 4)
  {
    temp_a2_2 = *((s64 *) (new_var6 + 0x18));
    if ((*((s64 *) (new_var6 + 0x10))) != temp_a2_2)
    {
      var_a2 = 0;
      var_a1 = 0;
      *((s64 *) (new_var6 + 0x10)) = (s64) (temp_a2_2 & (*((s64 *) (new_var6 + 0x20))));
      *((s64 *) (new_var6 + 0x18)) = (s64) (temp_a2_2 & (*((s64 *) (new_var6 + 0x20))));
      do
      {
        if ((*((s64 *) (new_var6 + 0x10))) & (new_var12 << var_a1))
        {
          ++var_a2;
        }
        var_a1 += 1;
      }
      while (var_a1 < 0x27);
      *((s8 *) (new_var6 + 9)) = (s8)var_a2;
      FUN_002f91c0(*(void **)(new_var6 + 0x28), *(s64 *)(new_var6 + 0x10));
    }
  }
  temp_a0 = *((u8 *) (new_var6 + 6));
  var_a2_2 = 0;
  var_a1_2 = 0;
  if (temp_a0 & 2)
  {
    u16 port_buttons = D_00492FCE[0];
    var_a2_2 |= port_buttons;
    var_a1_2 |= 1;
  }
  if (temp_a0 & 4)
  {
    u16 port_buttons = D_00493086[0];
    var_a2_2 |= port_buttons;
    var_a1_2 |= 2;
  }
  temp_v1_2 = *((u8 *) (new_var6 + 0xA));
  switch (temp_v1_2)
  {
    case 1:
    case 7:
      break;
    case 3:
      if ((u16)var_a2_2 & 1)
        FUN_002b5fd0(0x40000ULL | (0x820048ULL << 32), (u8)var_a1_2);
      break;
    case 6:
      if ((u16)var_a2_2 & 1)
        FUN_002b5fd0(0x40000ULL | (0x800048ULL << 32), (u8)var_a1_2);
      break;
    case 5:
      if ((u16)var_a2_2 & 1)
      {
        s8 mode = D_004B4B59[0];
        if (mode == 1 || mode == 2)
          FUN_002b5fd0(0x02040000ULL | (0x800048ULL << 32), (u8)var_a1_2);
        else
          FUN_002b5fd0(0x02040008ULL | (0x800048ULL << 32), (u8)var_a1_2);
      }
      break;
    default:
      if ((u16)var_a2_2 & 1)
        FUN_002b5fd0(0x02040000ULL | (0x820048ULL << 32), (u8)var_a1_2);
      break;
  }

  FUN_0027ac90(temp_s2);
  new_var = new_var6;
  FUN_0027a4c0(temp_s2);
  if ((u8)new_var6[6] & 8)
  {
    s32 graph_index;
    u8 *resource_owner;
    u8 selector;
    s32 context;
    CollectRenderNode *old_node;

    callback = FUN_0027c2f0;
    callback = callback == 0 ? 0 : callback;
    *(void (**)(u8 *))(arg0 + 0x1C) = callback;
    new_var6[0] = 5;
    selector = (u8)new_var6[7];
    resource_owner = D_00470810;
    graph_index = selector ? 2 : 3;
    if (new_var6[1] == 1)
    {
      new_var6[1] = 2;
      context = *(s32 *)(resource_owner + 0xC);
      D_00470704 = context;
      D_0047070C = 0x3000;
      D_00470708 = 0;
      set_resource_translation_context((u8 *)(u32)context, 0x3000);
      D_00470238 = 0;
      old_node = *(CollectRenderNode **)(new_var6 + 0x50);
      if (old_node != 0)
        collect_render_node_graph(old_node, 1);
      *(CollectRenderNode **)(new_var6 + 0x50) = build_render_node_from_source((*(void ***)(*(u8 **)(resource_owner + 8) + 0x14))[graph_index], 0.0f);
    }
    return;
  }
  temp_a0_4 = *((s8 *) (new_var + 0));
  if (temp_a0_4 == 4)
    return;
  if (temp_a0_4 != 5)
    return;
  {
    u8 selector;
    s32 graph_index;
    u8 *resource_owner;
    s32 context;
    CollectRenderNode *old_node;

    selector = (u8)new_var6[7];
    resource_owner = D_00470810;
    graph_index = selector ? 2 : 3;
    if (new_var6[1] == 1)
    {
      new_var6[1] = 2;
      context = *(s32 *)(resource_owner + 0xC);
      D_00470704 = context;
      D_0047070C = 0x3000;
      D_00470708 = 0;
      set_resource_translation_context((u8 *)(u32)context, 0x3000);
      D_00470238 = 0;
      old_node = *(CollectRenderNode **)(new_var6 + 0x50);
      if (old_node != 0)
        collect_render_node_graph(old_node, 1);
      *(CollectRenderNode **)(new_var6 + 0x50) = build_render_node_from_source((*(void ***)(*(u8 **)(resource_owner + 8) + 0x14))[graph_index], 0.0f);
    }
    new_var = new_var6;
    switch ((u8)new_var[0xA])
    {
      case 0:
      case 1:
        break;
      case 2:
      case 3:
      case 4:
        FUN_002e8f90(*(u8 **)(new_var + 0x78), D_004B4B41[0], D_004B4B59[0], (u8)new_var[7]);
        FUN_002f92d0(*(u8 **)(new_var + 0x28));
        *(u8 **)(new_var + 0x34) = FUN_00282ae0((u8 *)new_var, (u8)new_var[0xC], (u8)new_var[0xA]);
        break;
      case 5:
        FUN_002e8f90(*(u8 **)(new_var + 0x78), D_004B4B41[0], D_004B4B59[0], (u8)new_var[7]);
        FUN_002f92d0(*(u8 **)(new_var + 0x28));
        *(u8 **)(new_var + 0x34) = FUN_002e33d0((u8 *)new_var, 0);
        break;
      case 6:
        break;
      case 7:
        *(u8 **)(new_var + 0x34) = FUN_00310300(*(s32 *)(new_var + 0x78), *(s8 *)(new_var + 4));
        break;
      default:
        break;
    }

    callback = FUN_0027c2f0;
    *(void (**)(u8 *))(arg0 + 0x1C) = callback == 0 ? 0 : callback;
  }
}
