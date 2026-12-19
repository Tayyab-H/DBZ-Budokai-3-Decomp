#include "m2c_prelude.h"

M2C_UNK FUN_0026d530();
u8 * allocate_pool_block();
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
M2C_UNK release_pool_block();
M2C_UNK start_scene_runtime_mode_task();
extern M2C_UNK D_0046B550[];
extern u8 *D_0047080C;

void FUN_0027a370(void)
{
  s8 *new_var;
  s8 *new_var2;
  if (D_0047080C != ((u8 *) 0))
  {
    release_pool_block(D_0047080C);
  }
  D_0047080C = allocate_pool_block(0x1AF80, 0, D_0046B550, 0x7D);
  memset_001258f8(D_0047080C, 0, 0x1AF80);
  start_scene_runtime_mode_task(0x3210, 0, 0x11403000, 0);
  *((s32 *) (((s8 *) D_0047080C) + 0)) = queue_file_read_by_id(0x107F9, 0, 1);
  *((s32 *) (((s8 *) D_0047080C) + 4)) = queue_file_read_by_id(0x107FA, 0, 1);
  *((s32 *) (((s8 *) D_0047080C) + 8)) = queue_file_read_by_id(0x10A9C, 0, 1);
  *((s32 *) (((s8 *) D_0047080C) + 0xC)) = queue_file_read_by_id(0x10851, 0, 1);
  *((s32 *) (((s8 *) D_0047080C) + 0x98)) = 0;
  new_var2 = ((s8 *) D_0047080C) + 0x108;
  *((s32 *) (((s8 *) D_0047080C) + 0xF8)) = 2;
  *((s32 *) new_var2) = 6;
  new_var = ((s8 *) D_0047080C) + 0x138;
  *((s32 *) (((s8 *) D_0047080C) + 0x128)) = 3;
  *((s32 *) new_var) = 7;
  *((s32 *) (((s8 *) D_0047080C) + 0xC8)) = 8;
  *((s32 *) (((s8 *) D_0047080C) + 0xD8)) = -1;
  FUN_0026d530(2, -1, 7, 3);
  *((s32 *) (((s8 *) D_0047080C) + 0x164)) = 1;
  *((s32 *) (((s8 *) D_0047080C) + 0x1C4)) = 1;
}





