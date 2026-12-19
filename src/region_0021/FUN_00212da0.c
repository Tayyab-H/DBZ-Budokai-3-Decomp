#include "m2c_prelude.h"
s32 FUN_0020ad30();
s32 FUN_0020ae80();
s32 FUN_0020b020();
M2C_UNK FUN_0020f870();
u8 *FUN_00215320(s64, s16);
s32 create_ordered_resource_record_with_children();
M2C_UNK memset_001258f8();
M2C_UNK save_vu_matrix_and_load_optional();
M2C_UNK write_motion_matrix_from_quaternion();
extern s8 D_004703F4;
extern u8 *D_00470570;
extern u8 D_00568C90[];
extern void FUN_002115a0();
extern void FUN_00211af0();
extern void FUN_00212600();
void FUN_00212da0(u8 *arg0)
{
  unsigned long long owner;
  s32 owner2;
  u8 *obj;
  u8 *body;
  s64 new_var;
  unsigned long long kind;
  s64 key;
  s32 resource;
  s64 flags;
  f32 scale;
  u8 *base;
  owner = *((s32 *) ((*((u8 **) (arg0 + 0x6C))) + 0x1350));
  obj = FUN_00215320((s16) owner, *((s16 *) (arg0 + 0x50)));
  if (obj)
  {
    *((void **) (obj + 8)) = FUN_002115a0;
    *((s32 *) (obj + 0xC)) = 0;
    if (*((f32 *) (arg0 + 0x84)))
    {
      *((f32 *) (obj + 0x18)) = *((f32 *) (arg0 + 0x84));
    }
    else
    {
      *((f32 *) (obj + 0x18)) = 100.0f;
    }
    body = obj;
    body = body + 0x20;
    memset_001258f8(body, 0, 0x50);
    /* VU0 macro code */
asm {
lqc2 vf1, 0(arg0)
sqc2 vf1, 0(body)
}
    {
      u8 *dst = body + 0x10;
      u8 *src = arg0 + 0x30;
      /* VU0 macro code */
asm {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
    }
    new_var = owner;
    if (D_00470570)
    {
      scale = *((f32 *) (D_00470570 + 0x88F0));
    }
    else
    {
      if (D_004703F4 != 3)
      {
        scale = 1.0f;
      }
      else
      {
        scale = 1.2f;
      }
    }
    flags = (s16) new_var;
    *((f32 *) (body + 0x30)) = (*((f32 *) (arg0 + 0x80))) * scale;
    *((s16 *) (body + 0x46)) = *((s16 *) (arg0 + 0x90));
    *((s16 *) (body + 0x48)) = *((s16 *) (arg0 + 0x5A));
    *((s16 *) (body + 0x4A)) = *((s16 *) (arg0 + 0x5C));
    obj = FUN_00215320(flags, *((s16 *) (arg0 + 0x50)));
    if (obj)
    {
      *((void **) (obj + 8)) = FUN_00211af0;
      *((void **) (obj + 0xC)) = FUN_00212600;
      body = obj + 0x20;
      *((f32 *) (obj + 0x18)) = *((f32 *) (arg0 + 0x84));
      memset_001258f8(body, 0, 0x50);
      kind = *((s16 *) (arg0 + 0x50));
      owner2 = *((s32 *) ((*((u8 **) (arg0 + 0x6C))) + 0x1350));
      resource = FUN_0020b020(owner2, *((s16 *) (arg0 + 0x96)), *((s16 *) (arg0 + 0xA2)));
      if (resource)
      {
        key = ((s64) (kind << 48)) >> 48;
        switch (key)
        {
          case 1:
            if (owner2)
          {
            flags = 0x04000020;
          }
          else
          {
            flags = 0x04000010;
          }
            break;

          case 2:
            if (owner2)
          {
            flags = 0x04000008;
          }
          else
          {
            flags = 0x04000004;
          }
            break;

          case 4:
            if (owner2)
          {
            flags = 0x400020;
          }
          else
          {
            flags = 0x400010;
          }
            break;

          case 8:
            flags = 0x400008;
            break;

          case 0x10:
            flags = 0x04000002;
            break;

          case 0x400:
            flags = 0x04000040;
            break;

          case 0x800:
            if (owner2)
          {
            flags = 0x04000100;
          }
          else
          {
            flags = 0x04000080;
          }
            break;

          default:
            flags = 0;
            break;

        }

        *((s32 *) (obj + 0x10)) = create_ordered_resource_record_with_children(resource, flags, 0);
      }
      owner2 = *((s32 *) ((*((u8 **) (arg0 + 0x6C))) + 0x1350));
      *((s32 *) (body + 0x20)) = FUN_0020b020(owner2, *((s16 *) (arg0 + 0x94)), *((s16 *) (arg0 + 0xA0)));
      *((s32 *) (body + 0x28)) = FUN_0020ad30(owner2, *((s16 *) (arg0 + 0x94)), *((s16 *) (arg0 + 0xA0)));
      resource = *((s16 *) (arg0 + 0xA4));
      if (resource > 0)
      {
        *((s32 *) (body + 0x24)) = FUN_0020ae80(owner2, *((s16 *) (arg0 + 0x98)), resource);
      }
      else
      {
        *((s32 *) (body + 0x24)) = 0;
      }
      if (*((s32 *) (obj + 0x10)))
      {
        base = D_00568C90 + ((*((s16 *) (arg0 + 0x90))) * 0x2140);
        FUN_0020f870(*((s16 *) (arg0 + 0x90)));
        obj = (D_00568C90 + ((*((s16 *) (arg0 + 0x90))) * 0x2140)) + 0x40;
        save_vu_matrix_and_load_optional(obj);
        /* VU0 macro code */
asm {
lqc2 vf31, 0(arg0)
sqc2 vf28, 0(obj)
sqc2 vf29, 0x10(obj)
sqc2 vf30, 0x20(obj)
sqc2 vf31, 0x30(obj)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
        write_motion_matrix_from_quaternion(base + 0x40, arg0 + 0x40, arg0);
        *((s16 *) (body + 0x46)) = *((s16 *) (arg0 + 0x90));
        *((s16 *) (body + 0x48)) = *((s16 *) (arg0 + 0x5A));
        *((s16 *) (body + 0x4A)) = *((s16 *) (arg0 + 0x5C));
        *((s32 *) (body + 0x34)) = *((s32 *) (arg0 + 0x70));
        *((s16 *) (body + 0x44)) = *((s32 *) (arg0 + 0x68));
      }
    }
  }
}



