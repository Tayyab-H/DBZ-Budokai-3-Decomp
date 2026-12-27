#include "m2c_prelude.h"
#include "ordered_resource_record.h"
typedef struct SpawnRetireObject SpawnRetireObject;
extern s32 FUN_0020ad30(s32, s32, s32);
extern u8 *FUN_0020ae80(s32, s32, s32);
extern u8 *FUN_0020b020(s32, s32, s32);
extern void FUN_0020f870(s32);
extern M2C_UNK *FUN_00215320(s32, s64);
extern OrderedResourceRecord *create_ordered_resource_record_with_children(OrderedResourceDescriptorRoot *,u32,s32);
extern void *memset_001258f8(void *,s32,u32);
extern void save_vu_matrix_and_load_optional(const void *);
extern void write_motion_matrix_from_quaternion(f32 *, const void *, const void *);
extern u8 *D_0046FDCC;
extern u8 D_00568C90[];
extern void FUN_002114a0(u8 *);
extern void FUN_00211af0(u8 *);
extern void FUN_00212600(SpawnRetireObject *);

void FUN_00213180(u8 *arg0)
{
  s32 owner;
  u8 *record;
  u8 *body;
  u8 *table;
  u8 *matrix;
  unsigned long long kind;
  u8 *resource;
  s64 key;
  s32 flags;
  s32 count;
  f32 value;
  s16 mode;
  owner = *((s32 *) ((*((u8 **) (arg0 + 0x6c))) + 0x1350));
  mode = *((s16 *) (arg0 + 0x54));
  if ((mode == 11) || (mode == 12))
  {
    record = (u8 *)FUN_00215320((s16) owner, *((s16 *) (arg0 + 0x50)));
    if (!record)
    {
      return;
    }
    *((void (**)(u8 *)) (record + 8)) = FUN_002114a0;
    *((s32 *) (record + 12)) = 0;
    value = *((f32 *) (arg0 + 0x84));
    if (value)
    {
      *((f32 *) (record + 0x18)) = value;
    }
    else
    {
      *((f32 *) (record + 0x18)) = 100.0f;
    }
    body = record + 0x20;
    memset_001258f8(body, 0, 0x50);
    record = D_00568C90 + ((*((s16 *) (arg0 + 0x90))) * 0x2140);
    FUN_0020f870(*((s16 *) (arg0 + 0x90)));
    {
      u8 *position = record + 0x10;
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(arg0)
sqc2 vf1, 0(position)
}
    }
    *((s32 *) (body + 0x3c)) = *((s32 *) (arg0 + 0x78));
    *((s16 *) (body + 0x46)) = *((s16 *) (arg0 + 0x90));
    *((s16 *) (body + 0x48)) = *((s16 *) (arg0 + 0x5a));
    *((s16 *) (body + 0x4a)) = *((s16 *) (arg0 + 0x5c));
    *((s32 *) (body + 0x2c)) = *((s32 *) (arg0 + 0x74));
  }
  record = (u8 *)FUN_00215320((s16) owner, *((s16 *) (arg0 + 0x50)));
  if (!record)
  {
    return;
  }
  *((void (**)(u8 *)) (record + 8)) = FUN_00211af0;
  *((void (**)(SpawnRetireObject *)) (record + 12)) = FUN_00212600;
  body = record + 0x20;
  *((f32 *) (record + 0x18)) = *((f32 *) (arg0 + 0x84));
  memset_001258f8(body, 0, 0x50);
  kind = *((s16 *) (arg0 + 0x50));
  owner = *((s32 *) ((*((u8 **) (arg0 + 0x6c))) + 0x1350));
  resource = FUN_0020b020(owner, *((s16 *) (arg0 + 0x96)), *((s16 *) (arg0 + 0xa2)));
  if (resource)
  {
    key = ((s64) (((s64) kind) << 48)) >> 48;
    switch (key)
    {
      case 1:
        if (owner)
      {
        flags = 0x04000020;
      }
      else
      {
        flags = 0x04000010;
      }
        break;

      case 2:
        if (owner)
      {
        flags = 0x04000008;
      }
      else
      {
        flags = 0x04000004;
      }
        break;

      case 4:
        if (owner)
      {
        flags = 0x00400020;
      }
      else
      {
        flags = 0x00400010;
      }
        break;

      case 8:
        flags = 0x00400008;
        break;

      case 16:
        body = record + 0x20;
        flags = 0x04000002;
        break;

      case 0x400:
        flags = 0x04000040;
        break;

      case 0x800:
        if (owner)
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

    *((OrderedResourceRecord **) (record + 0x10)) = create_ordered_resource_record_with_children((OrderedResourceDescriptorRoot *)resource, flags, 0);
  }
  owner = *((s32 *) ((*((u8 **) (arg0 + 0x6c))) + 0x1350));
  *((u8 **) (body + 0x20)) = FUN_0020b020(owner, *((s16 *) (arg0 + 0x94)), *((s16 *) (arg0 + 0xa0)));
  *((s32 *) (body + 0x28)) = FUN_0020ad30(owner, *((s16 *) (arg0 + 0x94)), *((s16 *) (arg0 + 0xa0)));
  count = *((s16 *) (arg0 + 0xa4));
  if (count > 0)
  {
    *((u8 **) (body + 0x24)) = FUN_0020ae80(owner, *((s16 *) (arg0 + 0x98)), count);
  }
  else
  {
    *((u8 **) (body + 0x24)) = 0;
  }
  if (*((s32 *) (record + 0x10)))
  {
    table = D_00568C90 + ((*((s16 *) (arg0 + 0x90))) * 0x2140);
    FUN_0020f870(*((s16 *) (arg0 + 0x90)));
    record = (D_00568C90 + ((*((s16 *) (arg0 + 0x90))) * 0x2140)) + 0x40;
    matrix = record;
    save_vu_matrix_and_load_optional(matrix);
    /* VU0 macro code */
asm volatile {
lqc2 vf31, 0(arg0)
sqc2 vf28, 0(matrix)
sqc2 vf29, 0x10(matrix)
sqc2 vf30, 0x20(matrix)
sqc2 vf31, 0x30(matrix)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
    write_motion_matrix_from_quaternion((f32 *)(table + 0x40), arg0 + 0x40, arg0);
    *((s16 *) (body + 0x46)) = *((s16 *) (arg0 + 0x90));
    *((s16 *) (body + 0x48)) = *((s16 *) (arg0 + 0x5a));
    *((s16 *) (body + 0x4a)) = *((s16 *) (arg0 + 0x5c));
    *((s32 *) (body + 0x34)) = *((s32 *) (arg0 + 0x70));
    *((s16 *) (body + 0x44)) = *((s32 *) (arg0 + 0x68));
    *((s32 *) (D_0046FDCC + 0x74)) += 1;
    if ((((s32 *) (D_0046FDCC + 0x0))[29]) >= 16)
    {
      *((s32 *) (D_0046FDCC + 0x74)) = 0;
    }
  }
}

