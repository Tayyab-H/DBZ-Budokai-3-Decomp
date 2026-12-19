#include "m2c_prelude.h"

M2C_UNK * FUN_00209f80();
M2C_UNK memset_001258f8();
extern u8 *D_0046FDCC;
extern M2C_UNK D_00568C10[];
extern M2C_UNK *D_00568C14[];

M2C_UNK *FUN_00215320(s32 arg0, s64 arg1)
{
  M2C_UNK *temp_v0;
  s64 temp_v1;
  temp_v0 = FUN_00209f80();
  if (temp_v0 == ((void *) 0))
  {
    return (void *) 0;
  }
  memset_001258f8(temp_v0, 0, 0x80);
  temp_v1 = (s16) arg1;
  *((M2C_UNK ***) D_00568C14)[0] = temp_v0;
  *((M2C_UNK **) (((s8 *) temp_v0) + 4)) = D_00568C14[0];
  D_00568C14[0] = temp_v0;
  *((M2C_UNK **) (((s8 *) temp_v0) + 0)) = (M2C_UNK *) D_00568C10;
  *((s16 *) (((s8 *) temp_v0) + 0x1C)) = arg0;
  *((s16 *) (((s8 *) temp_v0) + 0x1E)) = (s16) arg1;
  switch (temp_v1)
  {
    case 0x1:
      *((s32 *) (((s8 *) D_0046FDCC) + 0x84)) = (s32) ((*((s32 *) (((s8 *) D_0046FDCC) + 0x84))) + 1);
      break;

    case 0x2:
      *((s32 *) (((s8 *) D_0046FDCC) + 0x7C)) = (s32) ((*((s32 *) (((s8 *) D_0046FDCC) + 0x7C))) + 1);
      break;

    case 0x40:
      *((s32 *) (((s8 *) D_0046FDCC) + 0x80)) = (s32) ((*((s32 *) (((s8 *) D_0046FDCC) + 0x80))) + 1);
      break;

    case 0x4:
      *((s32 *) (((s8 *) D_0046FDCC) + 0x88)) = (s32) ((*((s32 *) (((s8 *) D_0046FDCC) + 0x88))) + 1);
      break;

    case 0x10:
      *((s32 *) (((s8 *) D_0046FDCC) + 0x8C)) = (s32) ((*((s32 *) (((s8 *) D_0046FDCC) + 0x8C))) + 1);
      break;

    case 0x80:
      *((s32 *) (((s8 *) D_0046FDCC) + 0x90)) = (s32) ((*((s32 *) (((s8 *) D_0046FDCC) + 0x90))) + 1);
      break;

    case 0x100:
      *((s32 *) (((s8 *) D_0046FDCC) + 0x94)) = (s32) ((*((s32 *) (((s8 *) D_0046FDCC) + 0x94))) + 1);
      break;

    case 0x400:
      *((s32 *) (((s8 *) D_0046FDCC) + 0x98)) = (s32) ((*((s32 *) (((s8 *) D_0046FDCC) + 0x98))) + 1);
      break;

    case 0x800:
      *((s32 *) (((s8 *) D_0046FDCC) + 0x9C)) = (s32) ((*((s32 *) (((s8 *) D_0046FDCC) + 0x9C))) + 1);
      break;

  }

  return temp_v0;
}




