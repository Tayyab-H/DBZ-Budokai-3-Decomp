#include "m2c_prelude.h"
M2C_UNK FUN_002700e0();
u8 *allocate_pool_block();
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
s32 register_tcb();
extern M2C_UNK D_0046B4F0[];
extern M2C_UNK D_0046B500[], D_0046B510[];
extern u8 *D_004707FC;
extern M2C_UNK D_00470800;
extern u8 D_0058F680[];
extern void FUN_00272510();
#define W(p,o) (*(s32 *)((s8 *)(p)+(o)))
#define H(p,o) (*(s16 *)((u8 *)(p)+(o)))
typedef struct Args { s32 f[8]; } Args;
void FUN_00272660(Args *arg0)
{
  s32 cur;
  s8 *new_var3;
  s8 *new_var2;
  s32 value;
  s32 sum;
  s32 a;
  s8 *new_var;
  s32 id;
  s32 count;
  int new_var4;
  s32 i;
  u8 **slot;
  u8 *p;
  s32 *state;
  id = *((s32 *) (((s8 *) arg0) + 4));
  slot = (u8 **) (((u8 *) (&D_00470800)) + (id * 4));
  if (!(*slot))
  {
    *slot = allocate_pool_block(0x7C0, 0, D_0046B4F0, 0xAB);
    D_004707FC = *slot;
    memset_001258f8(D_004707FC, 0, 0x7C0);
    *((s32 *) (((s8 *) D_004707FC) + 0x44)) = id;
    *((s32 *) (((s8 *) D_004707FC) + 0)) = queue_file_read_by_id(0x107F1, 0, 1);
    *((s32 *) (((s8 *) D_004707FC) + 4)) = queue_file_read_by_id((id + 0x7F2) | 0x10000, 0, 1);
    *((s32 *) (((s8 *) D_004707FC) + 8)) = queue_file_read_by_id(0x10A9C, 0, 1);
    *((u8 **) (D_004707FC + 0x54)) = (D_0058F680 + (id * 0xD680)) + 0xD41D;
  }
  *((s32 *) (((s8 *) D_004707FC) + 0x44)) = arg0->f[1];
  *((s32 *) (((s8 *) D_004707FC) + 0x18)) = register_tcb(FUN_00272510, 0, 0x3200, 0x200, 8, D_0046B500);
  *((s32 *) (((s8 *) D_004707FC) + 0x1C)) = register_tcb(0, 0, 0x3200, 0x200, 8, D_0046B510);
  memset_001258f8((*((s32 *) (((s8 *) D_004707FC) + 0x18))) + 0x30, 0, 0x1C);
  FUN_002700e0();
  *((s32 *) (((s8 *) D_004707FC) + 0x40)) = *((s32 *) (((s8 *) arg0) + 0));
  *((s32 *) (((s8 *) D_004707FC) + 0x64)) = *((s32 *) (((s8 *) arg0) + 0x10));
  *((s32 *) (((s8 *) D_004707FC) + 0x68)) = *((s32 *) (((s8 *) arg0) + 0x14));
  *((s32 *) (((s8 *) D_004707FC) + 0x70)) = *((s32 *) (((s8 *) arg0) + 0x1C));
  *((s32 *) (((s8 *) D_004707FC) + 0x6C)) = *((s32 *) (((s8 *) arg0) + 0x18));
  if (!(*((s32 *) (((s8 *) D_004707FC) + 0x70))))
  {
    *((s32 *) (((s8 *) D_004707FC) + 0x48)) = arg0->f[3];
    p = (s8 *) arg0;
    *((s32 *) (((s8 *) D_004707FC) + 0x4C)) = *((s32 *) (p + 8));
  }
  else
  {
    a = arg0->f[2];
    sum = arg0->f[3] + a;
    if (sum < 0)
    {
      value = -1;
    }
    else
    {
      if (sum < (*((s32 *) (((s8 *) D_004707FC) + 0x58))))
      {
        value = ((s16 *)(D_004707FC + 0x134))[sum];
      }
      else
      {
        value = -1;
      }
    }
    sum = arg0->f[6];
    if (sum == value)
    {
      *((s32 *) (((s8 *) D_004707FC) + 0x4C)) = a;
      *((s32 *) (((s8 *) D_004707FC) + 0x48)) = arg0->f[3];
    }
    else
    {
      cur = *((s16 *) (((u8 *) D_004707FC) + 0x134));
      count = 0;
      if (cur != sum)
      {
        id = (*((s32 *) (((s8 *) D_004707FC) + 0x58))) - 1;
        do
        {
          i = 0;
          if (0 < id)
          {
            p = D_004707FC;
            loop:
            if (cur == (*((s16 *) (((u8 *) p) + 0x134))))
            {
              cur = *((s16 *) (((u8 *) (D_004707FC + (i * 2))) + 0x136));
            }
            else
            {
              i++;
              p += 2;
              if (i >= id)
              {
                goto fail;
              }
              goto loop;
            }

          }
          else
          {
            fail:
            cur = -1;

          }
          count++;
        }
        while (cur != sum);
      }
      *((s32 *) (((s8 *) D_004707FC) + 0x4C)) = count;
      *((s32 *) (((s8 *) D_004707FC) + 0x48)) = 0;
    }
  }
  if ((*((s32 *) (((s8 *) D_004707FC) + 0x48))) < 0)
  {
    *((s32 *) (((s8 *) D_004707FC) + 0x48)) = 0;
  }
  *((s32 *) (((s8 *) D_004707FC) + 0x48)) %= 9;
  if ((*((s32 *) (((s8 *) D_004707FC) + 0x4C))) < 0)
  {
    *((s32 *) (((s8 *) D_004707FC) + 0x4C)) = 0;
  }
  *((s32 *) (((s8 *) D_004707FC) + 0x4C)) %= (*((s32 *) (((s8 *) D_004707FC) + 0x58))) - 9;
  *((s32 *) (((s8 *) D_004707FC) + 0x74)) = 0;
  state = (s32 *) (D_004707FC + 0xA4);
  if ((*((s32 *) (((s8 *) D_004707FC) + 0x4C))) > 0)
  {
    *state = 2;
  }
  else
  {
    *state = 3;
    state[2] = 0x2710;
  }
  state = (s32 *) (D_004707FC + 0xD4);
  if ((((*((s32 *) (((s8 *) D_004707FC) + 0x4C))) + (*((s32 *) (((s8 *) D_004707FC) + 0x48)))) + 9) < (*((s32 *) (((s8 *) D_004707FC) + 0x58))))
  {
    *state = 4;
  }
  else
  {
    *state = 5;
    state[2] = 0x2710;
  }
  *((s32 *) (((s8 *) D_004707FC) + 0x104)) = 8;
}



