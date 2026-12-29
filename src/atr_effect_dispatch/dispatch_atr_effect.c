#include "m2c_prelude.h"
extern u8 *D_00470130,*D_00470570;
extern s8 D_004703F4;
extern u8 *D_005BD260[];
extern void (*D_004563A0[])(u8 *);
extern char D_0046EF70[],D_0046EF80[];
extern u8 *FUN_00215320(s32,s64);
extern void FUN_002152e0(u8 *);
extern void FUN_0020ccf0(s32,char *);
extern s32 find_motion_factory_entry(void *,const char *);
extern void *memset_001258f8(void *,s32,u32);
extern u8 *register_tcb(void *,void *,s32,s32,s32,void *);
extern void FUN_002c9b20(u8 *),FUN_002c9bc0(u8 *);
extern void dispatch_atr_effect_retirement_handler(u8 *),update_atr_effect_instance(u8 *);
void dispatch_atr_effect(u8 *definition, u8 *request)
{
  u8 *new_node;
  u8 *node;
  u8 *slot;
  s32 bank;
  char motion_name[32];
  *((s16 *) (D_00470130 + 0x4d84)) += 1;
  if ((*((s16 *) (request + 0x2c))) & 0x2000)
  {
    bank = 0;
  }
  else
  {
    bank = *((s32 *) ((*((u8 **) (request + 0x10))) + 0x1350));
  }
  new_node = FUN_00215320((s16) bank, *((s16 *) (request + 0x2e)));
  node = new_node;
  if (node)
  {
    f32 scale;
    f32 weight;
    s16 kind;
    u8 *previous;
    *((void (**)(u8 *)) (node + 8)) = update_atr_effect_instance;
    *((void (**)(u8 *)) (node + 0xc)) = dispatch_atr_effect_retirement_handler;
    *((f32 *) (node + 0x18)) = -1.0f;
    slot = node + 0x20;
    memset_001258f8(slot, 0, 0x60);
    weight = *((f32 *) (request + 0x14));
    scale = 0;
    if (weight != scale)
    {
      if (D_00470570)
      {
        scale = *((f32 *) (D_00470570 + 0x88f0));
      }
      else
      {
        scale = (D_004703F4 != 3) ? (1.0f) : (1.2f);
      }
      *((f32 *) (slot + 0x20)) = (*((f32 *) (slot + 0x24)) = weight * scale);
    }
    else
    {
      if (D_00470570)
      {
        scale = *((f32 *) (D_00470570 + 0x88f0));
      }
      else
      {
        scale = (D_004703F4 != 3) ? (1.0f) : (1.2f);
      }
      *((f32 *) (slot + 0x20)) = (*((f32 *) (slot + 0x24)) = (*((f32 *) (definition + 0x30))) * scale);
    }
    if ((*((s16 *) (request + 0x2c))) & 0x4000)
    {
      *((u32 *) (slot + 0x48)) = *((u32 *) (request + 0x20));
      *((u32 *) (slot + 0x4c)) = *((u32 *) (request + 0x24));
    }
    else
    {
      *((u32 *) (slot + 0x48)) = *((u32 *) (definition + 0x60));
      *((u32 *) (slot + 0x4c)) = *((u32 *) (definition + 0x64));
    }
    *((u8 **) (slot + 0x14)) = *((u8 **) (request + 0x10));
    *((s16 *) (slot + 0x3e)) = *((s32 *) (D_00470130 + 0x4d80));
    *((u8 **) (slot + 0)) = definition;
    *((f32 *) (slot + 0x28)) = *((f32 *) (definition + 0x34));
    *((u32 *) (slot + 4)) = *((u32 *) (definition + 0x20));
    *((u32 *) (slot + 8)) = *((u32 *) (definition + 0x24));
    *((u32 *) (slot + 0xc)) = *((u32 *) (definition + 0x28));
    kind = *((s16 *) (definition + 0x84));
    if (kind == 2)
    {
      *((u32 *) (slot + 0x10)) = *((u32 *) (definition + 0x2c));
      FUN_0020ccf0(*((s16 *) (definition + 0x68)), motion_name);
      *((s16 *) (slot + 0x5e)) = find_motion_factory_entry(*((void **) ((*((u8 **) ((*((u8 **) (slot + 0x14))) + 0xb88))) + 4)), motion_name);
    }
    else
    {
      if (kind == 3)
      {
        *((s16 *) (slot + 0x38)) |= 0x80;
      }
    }
    previous = D_005BD260[*((s16 *) (slot + 0x3e))];
    if (previous)
    {
      FUN_002152e0(previous);
    }
    D_005BD260[*((s16 *) (slot + 0x3e))] = node;
    if ((*((s16 *) (request + 0x2c))) & 0x2000)
    {
      *((u8 **) (slot + 0x18)) = register_tcb(FUN_002c9b20, 0, 0x9002, 0x400, 0x20000, D_0046EF70);
    }
    else
    {
      *((u8 **) (slot + 0x18)) = register_tcb(FUN_002c9bc0, 0, 0x3780, 0x400, 0x40000, D_0046EF80);
    }
    *((u8 **) ((*((u8 **) (slot + 0x18))) + 0x30)) = slot;
    D_004563A0[*((s16 *) ((*((u8 **) slot)) + 0x84))](slot);
    *((s32 *) (D_00470130 + 0x4d80)) += 1;
    if ((*((s32 *) (D_00470130 + 0x4d80))) >= 5)
    {
      *((s32 *) (D_00470130 + 0x4d80)) = 0;
    }
  }
}

