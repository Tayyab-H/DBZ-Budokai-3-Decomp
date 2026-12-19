#include "m2c_prelude.h"

void FUN_002b6140(void);
s32 FUN_002c0630(s32, s32, s32);
void FUN_002e8720(void);
u8 *allocate_pool_block(s32, s32, void *, s32);
void memset_001258f8(void *, s32, s32);
u8 *register_tcb(void *, s32, s32, s32, s32, void *);
void set_global_flag_004705F8(void);
extern char D_0046F2A0[];
extern char D_0046F290[];
extern u8 *D_0047092C;
extern void tick_scene_effect_resource_wait_context();

void begin_scene_effect_resource_sequence(s32 arg0)
{
  u8 *t;
  u8 **slot;
  u8 *p;
  u8 *g = D_0047092C;
  *(u8 **)(g + 8) = t = register_tcb(tick_scene_effect_resource_wait_context, 0, 0x1001, 8, 2, D_0046F290);
  slot = (u8 **)(t + 0x30);
  *(s32 *)((u8 *)slot + 4) = 0xA;
  *slot = p = allocate_pool_block(0x48, 0, D_0046F2A0, 0x9B);
  memset_001258f8(p, 0, 0x48);
  *(s32 *)(p + 0x30) = FUN_002c0630(0x107FC, 0x2000, 0);
  *(s8 *)(p + 0x35) = arg0;
  *(s8 *)(p + 0x37) = 0;
  *(s32 *)(p + 0x40) = -1;
  set_global_flag_004705F8();
  FUN_002e8720();
  FUN_002b6140();
}
