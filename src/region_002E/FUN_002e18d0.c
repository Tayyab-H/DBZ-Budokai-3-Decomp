#include "m2c_prelude.h"

M2C_UNK FUN_002b6140();
s32 FUN_002c0630();
M2C_UNK FUN_002de910();
M2C_UNK FUN_002df3d0();
M2C_UNK FUN_002df4e0();
M2C_UNK FUN_002e3f80();
u8 *allocate_pool_block();
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
extern M2C_UNK D_0046F3C8[];
extern u8 *D_00470934;
extern s16 D_004E0608[];
typedef struct Settings { u8 pad[0x2C]; s16 selection; u8 pad2[2]; f32 values[3]; } Settings;
extern Settings D_004E05DC[];
extern void FUN_002d8b00();

static inline void set_values(u8 *p, Settings *base) {
    *(s32 *)(p + 0x404) = (s32)(255.0f * base->values[1]);
    *(s32 *)(p + 0x408) = (s32)(255.0f * base->values[2]);
    *(u8 **)(p + 0x3EC) = (u8 *)base->values;
}

void FUN_002e18d0(void)
{
  Settings **new_var;
  u8 *temp_s0;
  u8 *p;
  Settings *base;
  s32 *a;
  s32 *b;
  D_00470934 = allocate_pool_block(0x490, 0, D_0046F3C8, 0x5F3);
  memset_001258f8(D_00470934, 0, 0x490);
  temp_s0 = D_00470934;
  *((s32 *) (temp_s0 + 0)) = queue_file_read_by_id(0x10842, 0, 0);
  *((s32 *) (temp_s0 + 4)) = queue_file_read_by_id(0x10843, 0, 0);
  *((s32 *) (temp_s0 + 0x33C)) = FUN_002c0630(0x10804, 0x5010, 0);
  *((s32 *) (temp_s0 + 0x340)) = FUN_002c0630(0x10801, 0x5020, 0);
  *((s32 *) (temp_s0 + 8)) = 0;
  *((s32 *) (temp_s0 + 0xC)) = 0;
  FUN_002b6140();
  FUN_002e3f80(0x2000, 0);
  FUN_002df4e0();
  FUN_002df3d0();
  base = D_004E05DC;
  new_var = &base;
  *((s16 *) (D_00470934 + 0x418)) = *D_004E0608;
  p = D_00470934;
  a = (s32 *) (p + 0x404);
  b = (s32 *) (p + 0x408);
  set_values(p, *new_var);
  *((s32 **) (p + 0x3F0)) = a;
  *((s32 **) (p + 0x3F4)) = b;
  *((s32 *) (p + 0x3F8)) = 2;
  *((s32 *) (p + 0x3FC)) = 0x100;
  *((s32 *) (p + 0x400)) = 0x100;
  *((void (**)(void)) (temp_s0 + 0x36C)) = FUN_002d8b00;
  *((f32 *) (temp_s0 + 0x388)) = -95.0f;
  *((s32 *) (temp_s0 + 0x3A4)) = 0;
  FUN_002de910(0x100, 2, b, a);
}

