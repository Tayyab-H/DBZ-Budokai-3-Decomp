#include "m2c_prelude.h"
u8 *FUN_0021c660(s32);
s32 *FUN_0021c620(s32);
s32 FUN_0021c360(s32);
void FUN_002ccb70(void *,void *,s32,s32);
s32 build_render_node_from_source(s32,float);
void memset_001258f8(void *,s32,s32);
u8 *register_tcb(void *,void *,s32,s32,s32,void *);
void retire_tcb_record(void *);
void set_resource_translation_context(s32,s32);
extern u8 *D_0046FDFC;
extern s32 D_0046EFF0[][4];
extern u8 *D_005C2050[];
extern u8 D_0046F1F8[],D_0046F208[];
extern s32 D_0047035C,D_00470704,D_00470708,D_0047070C,D_00470238;
extern void FUN_002cd480(),FUN_002cd0c0(),FUN_002ccfd0();
s32 FUN_002cd5f0(s32 arg0, s32 arg1)
{
  s32 new_var;
  u8 *ctx = D_0046FDFC;
  int new_var3;
  u8 **slot;
  u8 *data;
  s32 *flags;
  s32 index;
  u8 *parent;
  int new_var2;
  u8 *child;
  data = FUN_0021c660(arg0);
  flags = FUN_0021c620(arg0);
  index = FUN_0021c360(arg0);
  slot = &D_005C2050[arg0];
  if (*slot)
  {
    return 0;
  }
  *((s32 *) (data + 0xC8)) = arg1 - 100;
  *((s32 *) (data + 0xCC)) = D_0046EFF0[*((s32 *) (data + 0xC8))][0];
  if ((*((s32 *) (data + 0xCC))) & 0x4000)
  {
    *flags &= ~0x800;
  }
  *slot = register_tcb(FUN_002cd480, FUN_002cd0c0, 0x5410, 0x1000, 0x02000000, D_0046F1F8);
  if (!(*slot))
  {
    return 0;
  }
  parent = (*slot) + 0x30;
  memset_001258f8(parent, 0, D_0047035C);
  *((s32 *) (parent + 0xC)) = arg0;
  *((s32 *) (parent + 8)) = 0;
  if ((*((s32 *) (data + 0xCC))) & 0x20040000)
  {
    *((float *) (parent + 4)) = 120.0f;
  }
  *((u8 **) parent) = register_tcb(FUN_002ccfd0, 0, 0x3A10, 0x1000, 0x02000008, D_0046F208);
  if (!(*((u8 **) parent)))
  {
    retire_tcb_record(*slot);
    *slot = 0;
    return 0;
  }
  child = (*((u8 **) parent)) + 0x30;
  memset_001258f8(child, 0, D_0047035C);
  *((u8 **) child) = parent;
  FUN_002ccb70(child, data, index, 0);
  new_var = *((s32 *) (ctx + 0xE84));
  D_00470704 = new_var;
  D_0047070C = 0x04010000;
  D_00470708 = 0;
  set_resource_translation_context(D_00470704, 0x04010000);
  D_00470238 = 0;
  new_var3 = 0x14;
  *(s32 *)(child + 0x14) = build_render_node_from_source(((s32 *)( (*(u8 ***)(ctx + 0xE88))[5] + 0x64))[index & 1], 0.0f);
  return 1;
}
