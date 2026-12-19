#include "m2c_prelude.h"
u8 *allocate_pool_block();
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
M2C_UNK release_pool_block();
extern s32 D_004537A0[];
extern s32 D_004538C0[];
extern u8 D_0046BAE8[];
extern s8 D_00470058[2];
extern u8 *D_004708A4;
typedef struct { s32 value; u8 reserved[12]; } EffectValue;
void FUN_00291390(s32 arg0)
{
  s32 i;
  s32 off;
  s32 k;
  s32 off2;
  s32 n;
  s32 off3;
  u32 count;
  s32 *p;
  if (D_004708A4)
  {
    release_pool_block(D_004708A4);
  }
  D_004708A4 = allocate_pool_block(0x3CF0, 0, D_0046BAE8, 0xE6);
  memset_001258f8(D_004708A4, 0, 0x3CF0);
  off = 0;
  off++;
  off--;
  i = 0;
  off = 0;
  do
  {
    i += 6;
    *((s32 *) ((D_004708A4 + off) + 0x354)) = 0x10000;
    *((s32 *) ((D_004708A4 + off) + 0x364)) = 0x10000;
    *((s32 *) ((D_004708A4 + off) + 0x374)) = 0x10000;
    *((s32 *) ((D_004708A4 + off) + 0x384)) = 0x10000;
    *((s32 *) ((D_004708A4 + off) + 0x394)) = 0x10000;
    *((s32 *) ((D_004708A4 + off) + 0x3a4)) = 0x10000;
    off += 0x60;
  }
  while (i < 7);
  ((s32 *)(D_004708A4 + 0x354))[i * 4] = 0x10000;
  n = 0;
  off2 = 0;
  do
  {
    n += 8;
    *((s32 *) ((D_004708A4 + off2) + 0x438)) = -1;
    *((s32 *) ((D_004708A4 + off2) + 0x488)) = -1;
    *((s32 *) ((D_004708A4 + off2) + 0x4d8)) = -1;
    *((s32 *) ((D_004708A4 + off2) + 0x528)) = -1;
    *((s32 *) ((D_004708A4 + off2) + 0x578)) = -1;
    *((s32 *) ((D_004708A4 + off2) + 0x5c8)) = -1;
    *((s32 *) ((D_004708A4 + off2) + 0x618)) = -1;
    *((s32 *) ((D_004708A4 + off2) + 0x668)) = -1;
    off2 += 0x280;
  }
  while (n < 0x48);
  *((s8 *) (D_004708A4 + 0x1AB4)) = arg0;
  *((s32 *) (D_004708A4 + 0x1AB0)) = 0;
  *((s8 *) (D_004708A4 + 0x1AE0)) = D_00470058[arg0];
  if (!arg0)
  {
    *((s32 *) (D_004708A4 + 0)) = queue_file_read_by_id(0xeb1, 0, 1);
    *((s32 *) (D_004708A4 + 4)) = queue_file_read_by_id(0xeb2, 0, 1);
    *((s32 *) (D_004708A4 + 8)) = queue_file_read_by_id(0xeb3, 0, 1);
    *((s32 *) (D_004708A4 + 12)) = queue_file_read_by_id(0xeb4, 0, 1);
    *((s32 *) (D_004708A4 + 16)) = queue_file_read_by_id(0xeb5, 0, 1);
    *((s32 *) (D_004708A4 + 20)) = queue_file_read_by_id(0xeb6, 0, 1);
    *((s32 *) (D_004708A4 + 24)) = queue_file_read_by_id(0xeb7, 0, 1);
    *((s32 *) (D_004708A4 + 28)) = queue_file_read_by_id(0xeb8, 0, 1);
  }
  else
  {
    *((s32 *) (D_004708A4 + 0)) = queue_file_read_by_id(0xed4, 0, 1);
    off = i;
    *((s32 *) (D_004708A4 + 4)) = queue_file_read_by_id(0xed5, 0, 1);
    *((s32 *) (D_004708A4 + 8)) = queue_file_read_by_id(0xed6, 0, 1);
    *((s32 *) (D_004708A4 + 12)) = queue_file_read_by_id(0xed7, 0, 1);
    *((s32 *) (D_004708A4 + 16)) = queue_file_read_by_id(0xed8, 0, 1);
    *((s32 *) (D_004708A4 + 20)) = queue_file_read_by_id(0xed9, 0, 1);
    *((s32 *) (D_004708A4 + 24)) = queue_file_read_by_id(0xeda, 0, 1);
    *((s32 *) (D_004708A4 + 28)) = queue_file_read_by_id(0xedb, 0, 1);
  }
  p = D_004537A0 + (arg0 * 36);
  k = 0x1c;
  i = 0;
  if ((*p) != (-1))
  {
    off = 0x70;
    do
    {
      *((s32 *) (D_004708A4 + off)) = queue_file_read_by_id(p[0], 0, 1);
      if (p[1] != (-1))
      {
        *((s32 *) ((D_004708A4 + off) + 4)) = queue_file_read_by_id(p[1], 0, 1);
      }
      if (p[2] != (-1))
      {
        *((s32 *) ((D_004708A4 + off) + 8)) = queue_file_read_by_id(p[2], 0, 1);
      }
      if (p[3] != (-1))
      {
        *((s32 *) ((D_004708A4 + off) + 12)) = queue_file_read_by_id(p[3], 0, 1);
      }
      p += 4;
      i++;
      off += 16;
      k += 4;
    }
    while ((*p) != (-1));
  }
  p = D_004538C0 + (arg0 * 24);
  n = 0;
  k = 8;
  if ((*p) != (-1))
  {
    off = 0x20;
    do
    {
      *((s32 *) (D_004708A4 + off)) = queue_file_read_by_id(p[0], 0, 1);
      *((s8 *) (D_004708A4 + 0x1AB5)) = k;
      if (p[1] != (-1))
      {
        *((s32 *) ((D_004708A4 + off) + 4)) = queue_file_read_by_id(p[1], 0, 1);
        *((s8 *) (D_004708A4 + 0x1AB5)) = k + 1;
      }
      if (p[2] != (-1))
      {
        *((s32 *) ((D_004708A4 + off) + 8)) = queue_file_read_by_id(p[2], 0, 1);
        *((s8 *) (D_004708A4 + 0x1AB5)) = k + 2;
      }
      if (p[3] != (-1))
      {
        *((s32 *) ((D_004708A4 + off) + 12)) = queue_file_read_by_id(p[3], 0, 1);
        *((s8 *) (D_004708A4 + 0x1AB5)) = k + 3;
      }
      p += 4;
      n++;
      off += 16;
      k += 4;
    }
    while ((*p) != (-1));
  }
}



