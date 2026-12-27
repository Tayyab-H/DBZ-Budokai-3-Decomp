#include "m2c_prelude.h"

/* Prepare a render packet and publish its updated cursor and state. */

extern void flush_render_packet_batch(void);
typedef struct RenderResourceState {
    u8 reserved_00[0x14];
    u32 upload_primary;
    u32 upload_cached;
    s32 flags;
    u8 reserved_20[8];
    u32 upload_palette;
} RenderResourceState;
extern u32 get_or_update_render_resource_state(u32, s32, s32, s32, RenderResourceState **, void *);
extern f32 D_003F01E0[];
extern f32 D_003F01E4[];
extern f32 D_003F01E8[];
extern f32 D_003F01EC[];
extern s32 D_0046FD18;
extern u8 *D_00470228;
extern s32 D_00470238;
extern s32 D_00470270;
extern s32 D_00470274;
extern u32 D_00470278;
extern u8 *D_0047027C;
extern s16 *D_00470280;
extern s32 D_00470288;
extern s32 D_0047028C;
extern s32 D_00470290;
extern s32 D_00470294;
extern s32 D_00470298;
extern s32 D_0047029C;
typedef struct RenderQuad { u128 words; } RenderQuad;
extern s64 D_0047CA10[];
extern s64 D_0047CA18[];
extern s8 D_0047CA20[];
extern s8 D_0047CA21[];
extern s8 D_0047CA22[];
extern s8 D_0047CA23[];
extern f32 D_0047CA24[];
extern s64 D_0047CA28[];
extern f32 D_0047CA30[];
extern f32 D_0047CA34[];
extern f32 D_0047CA38[];
extern f32 D_0047CA3C[];

void FUN_00136870(s32 arg0, s32 var_s3, f32 *var_s2, s32 arg3, u64 arg4, u64 arg5)
{
  RenderResourceState *sp9C;

  f32 var_f1;
  s32 temp_a0;
  s32 temp_v0;
  u8 *var_s1;
  s32 var_s0;

  s64 var_a0;

  var_s0 = 0;
  if (var_s2 == 0)
  {
    var_s2 = D_0047CA30;
    switch (var_s3 & 0x700)
    {
      case 0x200:
      case 0x400:
        break;
      case 0x300:
        var_s3 &= ~0x700;
        var_s3 |= 0x200;
        break;
      default:
        var_s3 &= ~0x700;
        var_s3 |= 0x400;
        break;
    }
  }
  D_00470274 = var_s3;
  flush_render_packet_batch();
  var_s1 = D_00470228;
  D_00470278 = (u32)var_s1;
  if (arg3 >= 0)
  {
    temp_v0 = get_or_update_render_resource_state(D_00470238, arg3, 0, 1, &sp9C, 0);
    if (temp_v0 & 2)
    {
      *((s32 *) (((s8 *) var_s1) + 0)) = 0x50000000;
      *(u32 *)(var_s1 + 4) = sp9C->upload_palette;
      *((s32 *) (((s8 *) var_s1) + 8)) = 0;
      *((s32 *) (((s8 *) var_s1) + 0xC)) = 0;
      var_s1 += 0x10;
    }
    if (temp_v0 & 1)
    {
      *((s32 *) (((s8 *) var_s1) + 0)) = 0x50000000;
      *(u32 *)(var_s1 + 4) = sp9C->upload_primary;
      *((s32 *) (((s8 *) var_s1) + 8)) = 0;
      *((s32 *) (((s8 *) var_s1) + 0xC)) = 0;
    }
    else
    {
      *((s32 *) (((s8 *) var_s1) + 0)) = 0x50000000;
      *(u32 *)(var_s1 + 4) = sp9C->upload_cached;
      *((s32 *) (((s8 *) var_s1) + 8)) = 0;
      *((s32 *) (((s8 *) var_s1) + 0xC)) = 0;
    }
    var_s1 += 0x10;
    if (sp9C->flags & (s32)0x80000000u)
    {
      var_s0 = 1;
    }
  }
  D_00470280 = (s16 *)var_s1;
  D_0047027C = var_s1;
  if (D_00470288 != 0)
  {
    *((s32 *) (((s8 *) var_s1) + 0)) = 0x10000007;
    if (D_0047028C == 0)
    {
      D_0047028C = D_00470278;
    }
  }
  else
  {
    *((s32 *) (((s8 *) var_s1) + 0)) = 0x60000007;
  }
  *((s32 *) (((s8 *) var_s1) + 4)) = 0;
  *((s32 *) (((s8 *) var_s1) + 8)) = 0;
  *(u32 *)(var_s1 + 0xC) = 0x50000007;
  *(u64 *)(var_s1 + 0x10) = 0x1000000000008006ULL;
  *((s64 *) (((s8 *) var_s1) + 0x18)) = 0xE;
  *((s64 *) (((s8 *) var_s1) + 0x20)) = 1;
  *((s64 *) (((s8 *) var_s1) + 0x28)) = 0x46;

  if (var_s3 & 0x1000)
  {
    *((s32 *) (((s8 *) var_s1) + 0x30)) = (s32) (D_0046FD18 | 1);
  }
  else
  {
    *((s32 *) (((s8 *) var_s1) + 0x30)) = (s32) D_0046FD18;
  }
  *(u64 *)(var_s1 + 0x40) = arg4;
  *(u64 *)(var_s1 + 0x50) = arg5;
  if (var_s0 == 0)
  {
    *((s64 *) (((s8 *) var_s1) + 0x38)) = 0x47;
    *((s64 *) (((s8 *) var_s1) + 0x48)) = 0x42;
    *((s64 *) (((s8 *) var_s1) + 0x58)) = 8;
  }
  else
  {
    *((s64 *) (((s8 *) var_s1) + 0x38)) = 0x48;
    *((s64 *) (((s8 *) var_s1) + 0x48)) = 0x43;
    *((s64 *) (((s8 *) var_s1) + 0x58)) = 9;
  }
  var_s1 = (u8 *)((u32)var_s1 + 0x60);
  switch (arg0)
  {
    case 1:
      var_a0 = 4;
      break;

    case 2:
      var_a0 = 5;
      break;

    default:
    case 0:
      var_a0 = 3;
      break;

  }

  if (var_s3 & 0x10)
  {
    var_a0 |= 8;
  }
  if (var_s3 & 0x20)
  {
    var_a0 |= 0x10;
  }
  if (var_s3 & 0x800)
  {
    var_a0 |= 0x40;
  }
  if (var_s3 & 0x40000000)
  {
    var_a0 |= 0x100;
  }
  if (var_s3 & 0x8000)
  {
    var_a0 |= 0x20;
  }

  if (var_s0 != 0)
  {
    var_a0 |= 0x200;
  }
  *D_0047CA10 = (s64)var_a0;
  *D_0047CA18 = 0;
  *(u128 *)var_s1 = *(const u128 *)D_0047CA10;
  if ((u32)var_s3 & 0x20u)
  {
    var_f1 = 128.0f;
  }
  else
  {
    var_f1 = 255.0f;
  }
  temp_a0 = var_s3 & 0x700;
  switch (temp_a0)
  {
    case 0x300:
    {
      u8 *vu_ptr1 = (u8 *) (&(*D_0047CA30));
      u8 *vu_ptr0 = (u8 *) (&(*D_003F01E0));
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(var_s2)
lqc2 vf2, 0(vu_ptr0)
vmul.xyzw vf1, vf1, vf2
sqc2 vf1, 0(vu_ptr1)
}
    }
      *D_0047CA30 *= var_f1;
      *D_0047CA34 *= var_f1;
      *D_0047CA38 *= var_f1;
      var_f1 = 128.0f;
      *D_0047CA3C *= var_f1;
      break;

    case 0x200:
      *D_0047CA30 = (*D_003F01E0) * var_f1;
      *D_0047CA34 = (*D_003F01E4) * var_f1;
      *D_0047CA38 = (*D_003F01E8) * var_f1;
      *D_0047CA3C = 128.0f * (*D_003F01EC);
      break;

    case 0x0:
    case 0x400:
      *D_0047CA30 = var_f1;
      *D_0047CA34 = var_f1;
      *D_0047CA38 = var_f1;
      *D_0047CA3C = 128.0f;
      break;

    default:
      *D_0047CA30 = var_s2[0] * var_f1;
      *D_0047CA34 = var_s2[1] * var_f1;
      *D_0047CA38 = var_s2[2] * var_f1;
      *D_0047CA3C = 128.0f * var_s2[3];
      break;

  }

  {
    u8 *vu_ptr0 = (u8 *) (&(*D_0047CA30));
    /* VU0 macro code */
asm volatile {
lqc2 vf22, 0(vu_ptr0)
}
  }
  *D_0047CA20 = (s8) (*D_0047CA30);
  *D_0047CA21 = (s8) (*D_0047CA34);
  *D_0047CA22 = (s8) (*D_0047CA38);
  *D_0047CA23 = (s8) (*D_0047CA3C);
  *D_0047CA24 = 1.0f;
  *D_0047CA28 = 1;
  *(RenderQuad *)(var_s1 + 0x10) = *(const RenderQuad *)D_0047CA20;
  var_s1 += 0x20;
  D_00470270 = 6;
  D_00470290 = 7;
  D_00470294 = 7;
  D_00470298 = 6;
  D_0047029C = arg0;
  D_00470228 = var_s1;
}
