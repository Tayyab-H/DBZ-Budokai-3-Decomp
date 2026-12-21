/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sys/unk_131700.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef unsigned __int128 u128;
typedef struct Vec4 {
    f32 x, y, z, w;
} Vec4;
typedef struct Q4 {
    u128 q[4];
} Q4;
extern s32 D_00470268;
extern u8 D_0047026C[4];
extern Q4 D_0047C950, D_0047C990, D_0047C9D0;
extern s32 D_00459250[4], D_00459260[4], D_00459270[4], D_00459280[4];
extern Vec4 D_00459310[4];
void set_render_context_mode(s32 mode)
{
  f32 zero[4] = {0};
  s32 i;
  D_00470268 = mode;
  switch (mode)
  {
    case 0:
      *((Q4 *) D_00459250) = D_0047C950;
      break;

    case 1:
      *((Q4 *) D_00459250) = D_0047C990;
      *((Q4 *) D_00459310) = D_0047C9D0;
      for (i = 0; i < 4; i++)
    {
      if (D_0047026C[i] == 0)
      {
        D_00459250[i] = 0;
        D_00459260[i] = 0;
        D_00459270[i] = 0;
        D_00459280[i] = 0;
        D_00459310[(int) i].x = zero[0];
        D_00459310[i].y = zero[1];
        D_00459310[i].z = zero[2];
        D_00459310[i].w = zero[3];
      }
    }

      break;

    case 2:
      break;

  }

}

