#include "m2c_prelude.h"

void emit_tiled_quad_packet(s32 a0, void *a1, s32 a2, s32 a3, s32 t0, float f);
typedef struct { u64 lo; u64 hi; } s128_t;
extern s128_t D_00455EC0;

void FUN_002bb100(void)
{
  s128_t sp10;
  sp10 = D_00455EC0;
  emit_tiled_quad_packet(0x900, &sp10, -1, 0x44, 0, 600.0f);
}

