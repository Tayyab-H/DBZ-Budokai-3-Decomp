#ifndef BUDOKAI3_WHEEL_POSITION_H
#define BUDOKAI3_WHEEL_POSITION_H

#include "m2c_prelude.h"

/* One row in the character wheel, beginning at owner + 0x38. */
typedef struct WheelPosition {
  s16 active;
  s16 pad2;
  s8 pad4[8];
  s8 idx;
  s8 enabled;
  s16 step;
  s32 val; /* Turn angle, 0x10000 units per revolution. */
  f32 x;
  f32 y;
} WheelPosition;

typedef char WheelPositionSizeCheck[(sizeof(WheelPosition) == 0x1C) ? 1 : -1];

void FUN_002f8860(WheelPosition *row, s32 right);

#endif
