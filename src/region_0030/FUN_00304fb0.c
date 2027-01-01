#include "m2c_prelude.h"
#include <stddef.h>

typedef struct {
    u32 pending;
    s8 mode;
    u8 unknown_05;
    u8 enabled;
    s8 round;
    s16 identity_a;
    s16 identity_b;
    f32 x;
    f32 y;
} BracketRow;

typedef struct BracketScene {
    u8 prefix[0x2EC];
    BracketRow rows[32];
} BracketScene;

typedef char BracketLayout[(offsetof(BracketScene, rows) == 0x2EC &&
                            sizeof(BracketRow) == 0x14) ? 1 : -1];

#include "dbzb3_bracket_scene.h"
extern s8 D_005D0080[];
extern s8 D_005D0081[];
extern s8 D_005D0082[];

static inline void update_bracket_position(f32 *x, f32 *y, const s8 *depth, s32 round, s32 index)
{
    s32 rounds = *depth;
    const f32 half = 0.5f;
    const f32 margin = 64.0f;
    const f32 upper = 50.0f;
    const f32 center = 200.0f;
    f32 start;
    f32 height;
    s32 step;

    start = (f32)(((1 << rounds) - 1) * 100 + 400 + rounds * 5);
    height = (upper + (f32)((rounds + 1) * 100 + 136));
    start /= -2.0f;
    height /= 2.0f;
    if (y != 0) {
        *y = height - margin - upper - (f32)(round * 100);
    }

    for (step = 1; step <= round; ++step) {
        f32 distance = half * (f32)((1 << (step - 1)) * 100);
        start += distance;
    }

    if (x != 0) {
        *x = center + start + (f32)(((1 << round) * 100) * (index >> round));
    }
}

static inline void update_bracket_position_value(f32 *x, f32 *y, s32 rounds, s32 round, s32 index)
{
    const f32 half = 0.5f;
    const f32 margin = 64.0f;
    const f32 upper = 50.0f;
    const f32 center = 200.0f;
    f32 start;
    f32 height;
    s32 step;

    start = (f32)(((1 << rounds) - 1) * 100 + 400 + rounds * 5);
    height = (upper + (f32)((rounds + 1) * 100 + 136));
    start /= -2.0f;
    height /= 2.0f;
    if (y != 0) {
        *y = height - margin - upper - (f32)(round * 100);
    }

    for (step = 1; step <= round; ++step) {
        f32 distance = half * (f32)((1 << (step - 1)) * 100);
        start += distance;
    }

    if (x != 0) {
        *x = center + start + (f32)(((1 << round) * 100) * (index >> round));
    }
}

static void FUN_002fcaf0(void)
{
    s32 i;
    s8 depth_value;
    i = 0;
    goto test;
advance:
    if (i != *D_005D0080 && i != *D_005D0081) {
        BracketRow *row = D_00470974->rows + i;
        if (row->mode == 1) {
            update_bracket_position_value(&row->x, &row->y, depth_value, row->round, i);
        }
        if (row->mode == 4) {
            row->mode = 5;
        }
        if (row->mode == 5) {
            update_bracket_position(&row->x, &row->y, D_005D0082, 0, i);
        }
    }
    ++i;
test:
    depth_value = *D_005D0082;
    if (i < (1 << depth_value)) {
        goto advance;
    }
}

M2C_UNK FUN_002fd090();
M2C_UNK FUN_002fd560();
s32 FUN_002fd7e0();
M2C_UNK FUN_002fdac0();
u8 * allocate_pool_block();
M2C_UNK memcpy_00125740();
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
extern M2C_UNK D_0046F9B8[];
extern s8 D_004B4B58[];
extern s8 D_004B4B63[];
extern M2C_UNK D_005CFE00[];
extern s8 D_005D0083[];

void FUN_00304fb0(s32 arg0)
{
  D_00470974 = (BracketScene *)allocate_pool_block(0x56C, 0, D_0046F9B8, 0x38B);
  memset_001258f8(D_00470974, 0, 0x56C);
  *((s32 *) ((u8 *)D_00470974 + 4)) = queue_file_read_by_id(0x10835, 0, 0);
  *((s32 *) ((u8 *)D_00470974 + 0)) = queue_file_read_by_id(0x10834, 0, 0);
  *((s32 *) ((u8 *)D_00470974 + 0x18)) = queue_file_read_by_id(0xF65, 0, 0);
  *((s32 *) ((u8 *)D_00470974 + 0x1C)) = queue_file_read_by_id(0xF66, 0, 0);
  *((s32 *) ((u8 *)D_00470974 + 0x20)) = queue_file_read_by_id(0xF67, 0, 0);
  if (arg0 == 0xFF)
  {
    *((s32 *) ((u8 *)D_00470974 + 0x48)) = 0;
    FUN_002fdac0();
  }
  else
  {
    *((s32 *) ((u8 *)D_00470974 + 0x48)) = 3;
    memcpy_00125740((u8 *)D_00470974 + 0x2EC, D_005CFE00, 0x280);
    FUN_002fd090(arg0);
    *D_004B4B63 = *D_005D0083;
    if (FUN_002fd7e0(0) == 5)
    {
      FUN_002fd560();
      *D_004B4B58 += 1;
      FUN_002fcaf0();
      *((s32 *) ((u8 *)D_00470974 + 0x68)) = 1;
    }
  }
  *((s32 *) ((u8 *)D_00470974 + 0x54)) = 0x40A00000;
}
