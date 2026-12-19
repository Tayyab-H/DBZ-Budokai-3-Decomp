#include "m2c_prelude.h"

M2C_UNK FUN_00209f40();
extern void *D_0046FDCC;

void FUN_0020cb90(void *arg0)
{
  s8 *new_var;
  s16 temp_v1;
  void **temp_a1;
  *(*((void ***) (((s8 *) arg0) + 4))) = *((void **) (((s8 *) arg0) + 0));
  temp_a1 = *((void ***) (((s8 *) arg0) + 4));
  *((void ***) (((s8 *) (*((void **) (((s8 *) arg0) + 0)))) + 4)) = temp_a1;
  temp_v1 = *((s16 *) (((s8 *) arg0) + 0x1E));
  switch (temp_v1)
  {
    case 0x1:
      *((s32 *) (((s8 *) D_0046FDCC) + 0x84)) = (s32) ((*((s32 *) (((s8 *) D_0046FDCC) + 0x84))) - 1);
      break;

    case 0x2:
      *((s32 *) (((s8 *) D_0046FDCC) + 0x7C)) = (s32) ((*((s32 *) (((s8 *) D_0046FDCC) + 0x7C))) - 1);
      break;

    case 0x40:
      *((s32 *) (((s8 *) D_0046FDCC) + 0x80)) = (s32) ((*((s32 *) (((s8 *) D_0046FDCC) + 0x80))) - 1);
      break;

    case 0x4:
      *((s32 *) (((s8 *) D_0046FDCC) + 0x88)) = (s32) ((*((s32 *) (((s8 *) D_0046FDCC) + 0x88))) - 1);
      break;

    case 0x10:
      *((s32 *) (((s8 *) D_0046FDCC) + 0x8C)) = (s32) ((*((s32 *) (((s8 *) D_0046FDCC) + 0x8C))) - 1);
      break;

    case 0x80:
      *((s32 *) (((s8 *) D_0046FDCC) + 0x90)) = (s32) ((*((s32 *) (((s8 *) D_0046FDCC) + 0x90))) - 1);
      break;

    case 0x100:
      *((s32 *) (((s8 *) D_0046FDCC) + 0x94)) = (s32) ((*((s32 *) (((s8 *) D_0046FDCC) + 0x94))) - 1);
      break;

    case 0x400:
      *((s32 *) (((s8 *) D_0046FDCC) + 0x98)) = (s32) ((*((s32 *) (((s8 *) D_0046FDCC) + 0x98))) - 1);
      break;

    case 0x800:
      *((s32 *) (((s8 *) D_0046FDCC) + 0x9C)) = (s32) ((*((s32 *) (((s8 *) D_0046FDCC) + 0x9C))) - 1);
      break;

  }

  FUN_00209f40(arg0);
}

