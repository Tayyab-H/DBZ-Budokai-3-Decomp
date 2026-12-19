#include "m2c_prelude.h"

void FUN_0027e7e0(void);
void FUN_002b5030(s32,s32,s32);
void FUN_002b5330(s32, s32, s32, s32, s32);
u8 *allocate_pool_block(s32, u32, const char *, s32);
void *memset_001258f8(void *,s32,u32);
void *queue_file_read_by_id(u32, void *, s32);
void release_pool_block(void *);
extern const char D_0046B490[];
extern u8 *D_004707F4;
extern s8 D_00470814;
extern u8 D_0058F680[];
extern u8 D_0058FF20[];

void FUN_0026f170(s32 profile_index)
{
  u8 *request;
  u8 *block;
  s32 profile_offset;
  if (D_004707F4 != 0)
  {
    release_pool_block(D_004707F4);
  }
  D_004707F4 = allocate_pool_block(0x58, 0, D_0046B490, 0x3F);
  profile_offset = 0;
  memset_001258f8(D_004707F4, profile_offset, 0x58);
  D_00470814 = (s8)profile_index;
  FUN_0027e7e0();
  /* The single-profile submenu supplies its selected profile slot. */
  profile_offset = (s32)((u32)profile_index * 0xD680u);
  FUN_002b5330(0x3010, (s32)(u32)(D_0058F680 + profile_offset + 0xD41D),
               profile_index, 0x11404000, 1);
  FUN_002b5030(0, 2, 0);
  block = D_004707F4;
  *((s32 *) (block + 0x20)) = profile_index;
  *((s32 *) (D_004707F4 + 0x24)) = *((s16 *) (D_0058FF20 + profile_offset));
  request = queue_file_read_by_id(0x107ED, 0, 1);
  *(u8 **)(D_004707F4 + 0) = request;
  request = queue_file_read_by_id(0x107EE, 0, 1);
  *(u8 **)(D_004707F4 + 4) = request;
  *((s32 *) (D_004707F4 + 0x28)) = 0;
}
