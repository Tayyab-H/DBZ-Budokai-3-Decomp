#include "m2c_prelude.h"
typedef struct RenderResourceOwner { s8 mode; } RenderResourceOwner;
typedef struct RenderResourceContext RenderResourceContext;
typedef struct RenderResourceContext_0 RenderResourceContext_0;

/* Retail 0x40-byte render context slot, fields used by this initializer. */
struct RenderResourceContext {
    RenderResourceContext_0 * unk_0; /* 0x0 */
    u8 pad_4[0x4];
    u32 unk_8; /* biased native image address, not an allocated C-object base */
    s16 unk_C; /* 0xc */
    u8 pad_E[0x6];
    u32 unk_14; /* 0x14: DMA address */
    u32 unk_18; /* 0x18: DMA address */
    u8 pad_1C[0x4];
    s16 unk_20; /* 0x20 */
    u8 pad_22[0x1];
    s8 unk_23; /* 0x23 */
    s32 unk_24; /* 0x24 */
    u32 unk_28; /* 0x28: optional extension DMA address */
    u8 pad_2C[0x14];
};
typedef char dbz_size_check_RenderResourceContext[1 - 2 * (sizeof(RenderResourceContext) != 0x40)];

/* 0x30 bytes; used by 1 functions; e.g. arg:00146680:arg1>0x0 */
struct RenderResourceContext_0 {
    u8 pad_0[0x4];
    s32 unk_4; /* 0x4 */
    s32 unk_8; /* 0x8 */
    s16 unk_C; /* 0xc */
    s16 unk_E; /* 0xe */
    s16 unk_10; /* 0x10 */
    s16 unk_12; /* 0x12 */
    s32 unk_14; /* 0x14 */
    s32 unk_18; /* 0x18 */
    s32 unk_1C; /* 0x1c */
    s32 unk_20; /* 0x20 */
    u8 pad_24[0x4];
    s32 unk_28; /* 0x28 */
    s16 unk_2C; /* 0x2c */
    s16 unk_2E; /* 0x2e */
};
typedef char dbz_size_check_RenderResourceContext_0[1 - 2 * (sizeof(RenderResourceContext_0) != 0x30)];


typedef struct RenderMipPacket {
    u64 tag_00, tag_08, tag_10, value_18;
    u16 untouched_20, width_flags;
    s16 pitch;
    u16 height_flags;
    u64 tag_28, value_30, tag_38;
    s32 width, height;
    u64 tag_48, value_50, tag_58;
    u32 dma_count, dma_address;
    u64 tail_68;
} RenderMipPacket;
typedef char verify_mip_stride[(sizeof(RenderMipPacket) == 0x70) ? 1 : -1];

s32 allocate_16byte_aligned_block_from_end(s32);
extern u8 *D_00470390;

void initialize_render_resource_context_storage(void *owner, void *record)
{
  RenderResourceOwner *arg0 = (RenderResourceOwner *)owner;
  RenderResourceContext *arg1 = (RenderResourceContext *)record;
  const RenderResourceContext_0 *temp_s0 = arg1->unk_0;
  s32 var_t3;
  s32 var_t2;
  s32 var_t1;
  s32 temp_a1;
  u64 temp_a3;
  u32 halfword_flags;
  s32 temp_t4;
  u32 var_a3_2;
  s32 var_a2;
  s32 var_a1;
  u32 mip_pos;
  u64 var_a3;
  u32 var_v1;
  u32 extra_pos;
  {
    s32 temp_s3 = (temp_s0->unk_4 >> 2) & 3;
  if ((var_v1 = arg1->unk_8) == 0)
  {
    var_v1 = (u32)allocate_16byte_aligned_block_from_end((temp_s0->unk_1C != 0 ? 0xA0 : 0) + 0x230 - (3 - temp_s3) * 0x70) - (u32)((3 - temp_s3) * 0x70);
    arg1->unk_8 = var_v1;
  }
  arg1->unk_28 = 0;
  if (arg0->mode != 2)
  {
    arg1->unk_14 = (var_v1 + (3 - temp_s3) * 0x70) & 0x0FFFFFFFu;
    arg1->unk_18 = (var_v1 + 0x1F0) & 0x0FFFFFFFu;
  }
  else
  {
    arg1->unk_14 = 0;
    arg1->unk_18 = 0;
  }
  *((s64 *) (((s8 *) var_v1) + 0x1C0)) = 0x10000002;
  *((s64 *) (((s8 *) var_v1) + 0x1C8)) = ((u64)0x50000002 << 32);
  *(u64 *)(var_v1 + 0x1D0) = 1ULL | ((u64)0x10000000 << 32);
  *((s64 *) (((s8 *) var_v1) + 0x1D8)) = 0xE;
  *((s64 *) (((s8 *) var_v1) + 0x1E0)) = 0;
  *((s64 *) (((s8 *) var_v1) + 0x1E8)) = 0x3F;
  *((s64 *) (((s8 *) var_v1) + 0x1F0)) = 0x60000003;
  *(u64 *)(var_v1 + 0x1F8) = (u64)0x50000003 << 32;
  *((s64 *) (((s8 *) var_v1) + 0x200)) = (1ULL | ((u64)0x20000000 << 32));
  *((s64 *) (((s8 *) var_v1) + 0x208)) = 0xEE;
  temp_t4 = temp_s0->unk_4 < 0;
  *((s32 *) (((s8 *) var_v1) + 0x210)) = (s32) ((((u32)(s32)temp_s0->unk_2E << 19) | 0x200) | (temp_s0->unk_4 & 0x1FD));
  *((s32 *) (((s8 *) var_v1) + 0x214)) = (s32) temp_s0->unk_2C;
  *((s64 *) (((s8 *) var_v1) + 0x218)) = (s64)(temp_t4 + 0x14);
  var_a2 = temp_s0->unk_10;
  var_a1 = temp_s0->unk_12;
  var_t3 = arg1->unk_C;
  *(s64 *)(var_v1 + 0x228) = (s64)(temp_t4 + 6);
  halfword_flags = (u32)(s32)temp_s0->unk_C << 26;
  var_a3 = temp_s0->unk_8;
  temp_a3 = (u64)(s64)(s32)(halfword_flags | ((u32)var_t3 | ((u32)var_a3 << 20)))
          | ((u64)(s64)temp_s0->unk_E << 30) | ((u64)4 << 32)
          | (((u64)(s64)(s32)(temp_s0->unk_4 >> 9) & 3ULL) << 35) | ((u64)(s64)arg1->unk_20 << 37)
          | ((u64)(s64)temp_s0->unk_20 << 51) | ((u64)0x20000000 << 32);
  if ((temp_s0->unk_8 & 7) < 3)
  {
    temp_a3 |= ((u64)(s64)(s32)((u32)((var_a2 + 0x3F) >> 6) << 14));
  }
  else
  {
    temp_a3 |= ((u64)(s64)(s32)((u32)((var_a2 + 0x7F) >> 7) << 15));
  }
  *(u64 *)(var_v1 + 0x220) = temp_a3;
  mip_pos = var_v1 + 0x150;
  temp_t4 = temp_s3 + 1;
  }
  var_t1 = (s32)(u32)D_00470390;
  var_a3_2 = (u32)var_t1 + (u32)temp_s0->unk_14;
  var_t2 = temp_s0->unk_18;
  var_t1 = var_t2;
  if (temp_s0->unk_8 == 1)
  {
    var_t1 = (s32)((u32)var_t2 << 2) / 3;
  }
  while (temp_t4-- != 0)
  {
    RenderMipPacket *packet = (RenderMipPacket *)mip_pos;
    packet->tag_00 = 0x10000005ULL;
    packet->tag_08 = (u64)0x50000005 << 32;
    packet->tag_10 = 1ULL | ((u64)0x40000000 << 32);
    packet->value_18 = 0xEEEE;
    packet->width_flags = (u16)((u32)((var_a2 + 0x3F) >> 6) | ((u32)temp_s0->unk_8 << 8));
    packet->pitch = (s16)var_t3;
    if ((temp_s0->unk_8 & 7) < 3)
    {
      packet->height_flags = (u16)((u32)((var_a2 + 0x3F) >> 6) | ((u32)temp_s0->unk_8 << 8));
    }
    else
    {
      packet->height_flags = (u16)(((u32)((var_a2 + 0x7F) >> 7) << 1) | ((u32)temp_s0->unk_8 << 8));
    }
    packet->tag_28 = 0x50;
    packet->value_30 = 0;
    packet->tag_38 = 0x51;
    packet->width = (s32) var_a2;
    packet->height = (s32) var_a1;
    packet->tag_48 = 0x52;
    packet->value_50 = 0;
    packet->tag_58 = 0x53;
    packet->dma_count = (s32) ((((s32)((u32)var_t2 + 0xFu) >> 4) + 2) | 0x30000000u);
    packet->dma_address = var_a3_2;
    packet->tail_68 = 0;
    var_a3_2 += (u32)var_t2 + 0x20u;
    var_t3 = (s32)((u32)var_t3 + (u32)((s32)((u32)var_t1 + 0xFFu) >> 8));
    var_t2 = var_t2 >> 2;
    var_t1 = var_t1 >> 2;
    var_a2 = (s32) (var_a2 >> 1);
    var_a1 >>= 1;
    mip_pos -= 0x70;
  }
  if (temp_s0->unk_1C != 0)
  {
    extra_pos = var_v1 + 0x230;
    if (arg0->mode != 2)
    {
      arg1->unk_28 = extra_pos & 0x0FFFFFFFu;
    }
    *(u64 *)extra_pos = 0x10000005ULL;
    *(u64 *)(extra_pos + 8) = (u64)0x50000005 << 32;
    *((s64 *) (extra_pos + 0x10)) = (1ULL | ((u64)0x40000000 << 32));
    *((s64 *) (extra_pos + 0x18)) = 0xEEEE;
    *((s32 *) (extra_pos + 0x20)) = (s32) (((u32)temp_s0->unk_20 << 24) | 0x10000u);
    *((s16 *) (extra_pos + 0x24)) = (s16) arg1->unk_20;
    *(u8 *)(extra_pos + 0x26) = 1;
    *((s8 *) (extra_pos + 0x27)) = (s8) temp_s0->unk_20;
    *((s64 *) (extra_pos + 0x28)) = 0x50;
    *((s64 *) (extra_pos + 0x30)) = 0;
    *((s64 *) (extra_pos + 0x38)) = 0x51;
    temp_a1 = temp_s0->unk_8 & 7;
    switch (temp_a1)
    {
      case 3:
        *((s32 *) (extra_pos + 0x40)) = 0x10;
        *(s32 *)(extra_pos + 0x44) = 0x10;
        break;

      case 4:
        *(s32 *)(extra_pos + 0x40) = 8;
        *((s32 *) (extra_pos + 0x44)) = 2;
        break;

    }

    *(u64 *)(extra_pos + 0x48) = 0x52;
    *((s64 *) (extra_pos + 0x50)) = 0;
    *(u64 *)(extra_pos + 0x58) = 0x53;
    *((s32 *) (extra_pos + 0x60)) = (s32) ((((s32)((u32)temp_s0->unk_28 + 0xFu) >> 4) + 2) | 0x30000000u);
    *((s32 *) (extra_pos + 0x64)) = ((u32)arg1->unk_24 + ((u32)temp_s0->unk_28 + 0x20u) * (u32)(s32)arg1->unk_23);
    *((s64 *) (extra_pos + 0x68)) = 0;
    *((s64 *) (extra_pos + 0x70)) = 0x60000002;
    *((s64 *) (extra_pos + 0x78)) = ((u64)0x50000002 << 32);
    *(u64 *)(extra_pos + 0x80) = 1ULL | ((u64)0x10000000 << 32);
    *((s64 *) (extra_pos + 0x88)) = 0xE;
    *((s64 *) (extra_pos + 0x90)) = 0;
    *((s64 *) (extra_pos + 0x98)) = 0x3F;
  }
}














