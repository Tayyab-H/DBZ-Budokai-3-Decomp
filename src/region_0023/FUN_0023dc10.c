#include "m2c_prelude.h"

extern s32 FUN_0021c3d0(s32);
extern s32 FUN_0021c400(s32);
extern s32 FUN_0021c430(s32);
extern s32 FUN_0021c620(u32);
extern s32 FUN_0021c660(s32);
extern void FUN_0023ab60(s32, u8 *, u8 *, s32);
extern void set_resource_translation_context(u8 *, s32);
extern u8 *D_0046FDFC;
extern s32 D_00470238;
extern u8 *D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern f32 D_00470710;
extern u8 D_0058BF70[];

void FUN_0023dc10(s32 arg0)
{
  u8 *temp_s2;
  u8 *temp_s3;
  s8 *new_var3;
  u8 *temp_s1;
  u8 *entry;
  u8 *resource;
  s32 object;
  temp_s2 = D_0046FDFC;
  object = FUN_0021c3d0(arg0);
  FUN_0021c660(object);
  FUN_0021c430(object);
  temp_s3 = (u8 *)FUN_0021c620(object);
  temp_s1 = (u8 *)FUN_0021c400(object) + 0x4C;
  resource = *(u8 **)(temp_s2 + 0xE64);
  entry = D_0058BF70 + arg0 * 0x70 + 0x3A0;
  D_00470704 = resource;
  new_var3 = (s8 *)temp_s3 + 0x4C;
  D_0047070C = 0x04001000;
  D_00470708 = 0;
  set_resource_translation_context(resource, 0x04001000);
  D_00470238 = 0;
  if (*(s16 *)(temp_s1 + 0x4) < *(s16 *)(new_var3 + 0x4))
  {
    u16 flags = *(u16 *)new_var3;
    if (flags & 0x1)
    {
      if (!(*(f32 *)(temp_s3 + 0x60) < 30.0f))
        *(f32 *)(temp_s3 + 0x60) = 30.0f;
    }
    else
    {
      *(u16 *)new_var3 = flags | 0x1;
      *(f32 *)(temp_s3 + 0x60) = 0.0f;
    }
  }
  if (*(u16 *)new_var3 & 0x1)
  {
    f32 frame = *(f32 *)(temp_s3 + 0x60) + D_00470710;
    *(f32 *)(temp_s3 + 0x60) = frame;
    if (!(frame <= 90.0f))
    {
      *(u16 *)new_var3 ^= 0x1;
      *(f32 *)(temp_s3 + 0x60) = 0.0f;
    }
  }
  {
    s16 current = *(s16 *)(new_var3 + 0x6);
    if (*(s16 *)(temp_s1 + 0x6) != current && current != 0)
    {
      *(u16 *)new_var3 |= 0x2;
      *(f32 *)(temp_s3 + 0x64) = 0.0f;
    }
    else if (current != 0)
    {
      f32 frame = *(f32 *)(temp_s3 + 0x64) + D_00470710;
      *(f32 *)(temp_s3 + 0x64) = frame;
      if (!(frame < 90.0f))
      {
        *(u16 *)new_var3 ^= 0x2;
        *(f32 *)(temp_s3 + 0x64) = 0.0f;
        *(s16 *)(new_var3 + 0x6) = 0;
      }
    }
  }
  {
    s16 current = *(s16 *)(new_var3 + 0x8);
    if (*(s16 *)(temp_s1 + 0x8) != current && current != 0)
    {
      *(u16 *)new_var3 |= 0x4;
      *(f32 *)(temp_s3 + 0x68) = 0.0f;
    }
    else if (current != 0)
    {
      f32 frame = *(f32 *)(temp_s3 + 0x68) + D_00470710;
      *(f32 *)(temp_s3 + 0x68) = frame;
      if (!(frame < 90.0f))
      {
        *(u16 *)new_var3 ^= 0x4;
        *(f32 *)(temp_s3 + 0x68) = 0.0f;
        *(s16 *)(new_var3 + 0x8) = 0;
      }
    }
  }
  if (*(s16 *)(temp_s1 + 0xA) < *(s16 *)(new_var3 + 0xA))
  {
    u16 flags = *(u16 *)new_var3;
    if (flags & 0x8)
    {
      if (!(*(f32 *)(temp_s3 + 0x6C) < 30.0f))
        *(f32 *)(temp_s3 + 0x6C) = 30.0f;
    }
    else
    {
      *(u16 *)new_var3 = flags | 0x8;
      *(f32 *)(temp_s3 + 0x6C) = 0.0f;
    }
  }
  if (*(u16 *)new_var3 & 0x8)
  {
    f32 frame = *(f32 *)(temp_s3 + 0x6C) + D_00470710;
    *(f32 *)(temp_s3 + 0x6C) = frame;
    if (!(frame <= 90.0f))
    {
      *(u16 *)new_var3 ^= 0x8;
      *(f32 *)(temp_s3 + 0x6C) = 0.0f;
    }
  }
  if (*(s16 *)(temp_s1 + 0xC) > *(s16 *)(new_var3 + 0xC))
  {
    u16 flags = *(u16 *)new_var3;
    if (flags & 0x20)
    {
      if (!(*(f32 *)(temp_s3 + 0x70) < 30.0f))
        *(f32 *)(temp_s3 + 0x70) = 30.0f;
    }
    else
    {
      *(u16 *)new_var3 = flags & 0xFFCF;
      *(u16 *)new_var3 |= 0x20;
      *(f32 *)(temp_s3 + 0x70) = 0.0f;
    }
  }
  if (*(s16 *)(temp_s1 + 0xC) < *(s16 *)(new_var3 + 0xC))
  {
    u16 flags = *(u16 *)new_var3;
    if (flags & 0x10)
    {
      if (!(*(f32 *)(temp_s3 + 0x70) < 30.0f))
        *(f32 *)(temp_s3 + 0x70) = 30.0f;
    }
    else
    {
      *(u16 *)new_var3 = flags & 0xFFCF;
      *(u16 *)new_var3 |= 0x10;
      *(f32 *)(temp_s3 + 0x70) = 0.0f;
    }
  }
  if (*(u16 *)new_var3 & 0x30)
  {
    f32 frame = *(f32 *)(temp_s3 + 0x70) + D_00470710;
    *(f32 *)(temp_s3 + 0x70) = frame;
    if (!(frame <= 90.0f))
    {
      *(u16 *)new_var3 &= 0xFFCF;
      *(f32 *)(temp_s3 + 0x70) = 0.0f;
    }
  }
  if (*(s16 *)(temp_s1 + 0xE) > *(s16 *)(new_var3 + 0xE))
  {
    u16 flags = *(u16 *)new_var3;
    if (flags & 0x80)
    {
      if (!(*(f32 *)(temp_s3 + 0x74) < 30.0f))
        *(f32 *)(temp_s3 + 0x74) = 30.0f;
    }
    else
    {
      *(u16 *)new_var3 = flags & 0xFF3F;
      *(u16 *)new_var3 |= 0x80;
      *(f32 *)(temp_s3 + 0x74) = 0.0f;
    }
  }
  if (*(s16 *)(temp_s1 + 0xE) < *(s16 *)(new_var3 + 0xE))
  {
    u16 flags = *(u16 *)new_var3;
    if (flags & 0x40)
    {
      if (!(*(f32 *)(temp_s3 + 0x74) < 30.0f))
        *(f32 *)(temp_s3 + 0x74) = 30.0f;
    }
    else
    {
      *(u16 *)new_var3 = flags & 0xFF3F;
      *(u16 *)new_var3 |= 0x40;
      *(f32 *)(temp_s3 + 0x74) = 0.0f;
    }
  }
  if (*(u16 *)new_var3 & 0xC0)
  {
    f32 frame = *(f32 *)(temp_s3 + 0x74) + D_00470710;
    *(f32 *)(temp_s3 + 0x74) = frame;
    if (!(frame <= 90.0f))
    {
      *(u16 *)new_var3 &= 0xFF3F;
      *(f32 *)(temp_s3 + 0x74) = 0.0f;
    }
  }
  if (*(s16 *)(temp_s1 + 0x10) < *(s16 *)(new_var3 + 0x10) && *(s16 *)(new_var3 + 0x10) != 0)
  {
    u16 flags = *(u16 *)new_var3;
    if (flags & 0x100)
    {
      if (!(*(f32 *)(temp_s3 + 0x78) < 30.0f))
        *(f32 *)(temp_s3 + 0x78) = 30.0f;
    }
    else
    {
      *(u16 *)new_var3 = flags | 0x100;
      *(f32 *)(temp_s3 + 0x78) = 0.0f;
    }
  }
  if (*(u16 *)new_var3 & 0x100)
  {
    f32 frame = *(f32 *)(temp_s3 + 0x78) + D_00470710;
    *(f32 *)(temp_s3 + 0x78) = frame;
    if (!(frame <= 90.0f))
    {
      *(u16 *)new_var3 ^= 0x100;
      *(f32 *)(temp_s3 + 0x78) = 0.0f;
    }
  }
  if (*(s16 *)(temp_s1 + 0x12) < *(s16 *)(new_var3 + 0x12))
  {
    u16 flags = *(u16 *)new_var3;
    if (flags & 0x200)
    {
      if (!(*(f32 *)(temp_s3 + 0x7C) < 30.0f))
        *(f32 *)(temp_s3 + 0x7C) = 30.0f;
    }
    else
    {
      *(u16 *)new_var3 = flags | 0x200;
      *(f32 *)(temp_s3 + 0x7C) = 0.0f;
    }
  }
  if (*(u16 *)new_var3 & 0x200)
  {
    f32 frame = *(f32 *)(temp_s3 + 0x7C) + D_00470710;
    *(f32 *)(temp_s3 + 0x7C) = frame;
    if (!(frame <= 90.0f))
    {
      *(u16 *)new_var3 ^= 0x200;
      *(f32 *)(temp_s3 + 0x7C) = 0.0f;
    }
  }
  FUN_0023ab60(arg0, entry, temp_s3, 0);
}
