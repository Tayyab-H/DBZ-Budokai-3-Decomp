#include "m2c_prelude.h"
M2C_UNK FUN_001351f0();
M2C_UNK FUN_00136130();
s32 FUN_0020ad30();
s32 FUN_0020b020();
M2C_UNK FUN_002c63c0();
M2C_UNK flush_render_packet_batch();
M2C_UNK queue_zbuf_register_update();
M2C_UNK set_resource_translation_context();
typedef union { s128 q; f32 f[4]; } Vec;
extern Vec D_00456490[];
extern s32 D_00470130;
extern s8 D_004703F4;
extern u8 *D_00470570;
void FUN_002c6700(u8 *arg0)
{
  Vec color;
  Vec position;
  f32 scale[4];
  f32 factor;
  f32 rate;
  f32 maximum;
  u8 *new_var;
  f32 current;
  s32 resource;
  f32 new_var2;
  u8 *data;
  u8 *node;
  u8 *head;
  u8 *base;
  u8 *settings;
  base = (u8 *) (D_00470130 + ((*((s16 *) (arg0 + 0x3E))) * 0xF80));
  data = *((u8 **) arg0);
  node = *((u8 **) (base + 0xF78));
  head = base + 0xF00;
  if (((*((u8 **) (node + 0x38))) != head) && (!(*((f32 *)(arg0 + 0x20)) <= 0.0f)))
  {
    color = *D_00456490;
    factor = 1.0f;
    position = *((Vec *) (data + 0x10));
    settings = D_00470570;
    if (settings)
    {
      rate = *((f32 *) (settings + 0x88F0));
    }
    else
    {
      rate = (D_004703F4 != 3) ? (1.0f) : (1.2f);
    }
    maximum = *((f32 *) (arg0 + 0x28));
    current = *((f32 *)(arg0 + 0x20));
    if (current < (maximum * rate))
    {
      if (settings)
      {
        rate = *((f32 *) (settings + 0x88F0));
      }
      else
      {
        rate = (D_004703F4 != 3) ? (1.0f) : (1.2f);
      }
      factor = current / (maximum * rate);
      factor *= factor;
    }
    *((f32 *) (arg0 + 0x2C)) = factor;
    ((f32 *) (&position))[3] = (*((f32 *) (data + 0x50))) * factor;
    resource = FUN_0020b020(0, *((s16 *) (data + 0x88)), *((s16 *) (data + 0x8A)));
    set_resource_translation_context(resource, FUN_0020ad30(0, *((s16 *) (data + 0x88)), *((s16 *) (data + 0x8A))));
    queue_zbuf_register_update(0, 1);
    scale[0] = (scale[1] = (*((f32 *) (data + 0x44))) * factor);
    scale[2] = 0.0f;
    new_var = head;
    scale[3] = 0.0f;
    FUN_001351f0(1, 0xC23, 0, &color, *((s32 *) (arg0 + 0x4C)), *((s64 *) (arg0 + 0x30)), 0);
    FUN_00136130(node, scale, &position);
    node = *((u8 **) (node + 0x38));
    if (node != head)
    {
      do
      {
        FUN_002c63c0(node, arg0, &position, scale);
        node = *((u8 **) (node + 0x38));
      }
      while (node != new_var);
    }
    flush_render_packet_batch();
    queue_zbuf_register_update(0, 0);
  }
}

