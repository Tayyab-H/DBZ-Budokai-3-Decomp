#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef void (*StageMenuTick)(tcb_record *);
void FUN_00286da0();
void FUN_002b6140(void);
s32 advance_pseudorandom_state(s32);
u8 *allocate_pool_block();
void *memset_001258f8();
u8 *register_tcb();
extern u8 D_0046B8C8[], D_0046B8D8[], D_0046B8E8[];
extern u8 *D_0047082C;
extern u16 D_004B4B50[];
extern void FUN_00286fd0();
extern void FUN_00287a70(tcb_record *);

u8 *FUN_00287e60(u8 arg0, u8 arg1)
{
  u8 *obj;
  u8 *parent = D_0047082C;
  u8 *task;
  u8 *child;
  u32 saved = *D_004B4B50;
  unsigned short new_var;
  if ((arg1 & 0xff) > (13 - 1))
  {
    arg1 = 0;
  }
  task = (*((u8 **) (parent + 0x14)) = register_tcb(FUN_00287a70, 0, 0x2600, 8, 2, D_0046B8C8));
  obj = (*((u8 **) (task + 0x30)) = allocate_pool_block(0x290, 0, D_0046B8D8, 0x127));
  memset_001258f8(obj, 0, 0x290);
  *((s16 *) (obj + 0x23c)) = arg0 & 0xff;
  *((s16 *) (obj + 0x25e)) = arg1 & 0xff;
  *((s16 *) (obj + 0x25c)) = -1;
  *((s32 *) (obj + 0x270)) = 0;
  *((s32 *) (obj + 0x274)) = 0;
  *((s8 *) (obj + 0x262)) = 1;
  *((s8 *) (obj + 0x264)) = 1;
  *((s8 *) (obj + 0x267)) = -1;
  *((f32 *) (obj + 0x280)) = 60.0f * ((u32) ((advance_pseudorandom_state(0x20) + 1) & 7));
  *((s8 *) (obj + 0x266)) = 1;
  *((s32 *) (obj + 0x284)) = 0;
  *((u8 **) (obj + 0x230)) = register_tcb(FUN_00286fd0, 0, 0x2680, 8, 2, D_0046B8E8);
  child = *((u8 **) (obj + 0x230));
  *((s16 *) (child + 0x34)) = -1;
  new_var = (saved & 0xffff) | 0x1000;
  *((s16 *) (child + 0x36)) = -1;
  FUN_00286da0(obj, new_var);
  FUN_002b6140();
  return task;
}

