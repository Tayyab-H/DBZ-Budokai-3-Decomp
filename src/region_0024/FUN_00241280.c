#include "m2c_prelude.h"
M2C_UNK FUN_00209a90();
u8 *FUN_00215320();
s32 create_ordered_resource_record_with_children();
M2C_UNK memset_001258f8();
extern s32 D_0046FE48;
extern void FUN_00212480();
extern void FUN_00212650();

void FUN_00241280(u8 *arg0)
{
  s32 index;
  u8 *obj;
  u8 *body;
  s32 offset;
  s32 table;
  s32 resource;
  u8 *new_var;
  int new_var2;
  s32 flags;
  s32 n;
  s32 address;
  index = *((s32 *) (arg0 + 0x10));
  obj = FUN_00215320((s64) ((s16) index), *((s16 *) (arg0 + 0x1c)));
  if (obj != 0)
  {
    *((M2C_UNK **) (obj + 8)) = &FUN_00212480;
    *((M2C_UNK **) (obj + 12)) = &FUN_00212650;
    body = obj + 0x20;
    memset_001258f8(body, 0, 0x50);
    offset = index * 0x1a4;
    table = D_0046FE48 + offset;
    new_var2 = ((*((s32 *) (table + 12))) + (*((s16 *) (arg0 + 0x22)))) * 4;
    resource = *((s32 *) (new_var2 + table + 0x14));
    switch (*((s16 *) (arg0 + 0x1c)))
    {
      case 1:
        if (index)
      {
        flags = 0x04000020;
      }
      else
      {
        flags = 0x04000010;
      }
        break;

      case 2:
        if (index)
      {
        flags = 0x04000008;
      }
      else
      {
        flags = 0x04000004;
      }
        break;

      case 4:
        if (index)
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

      case 0x10:
        flags = 0x04000002;
        break;

      case 0x400:
        flags = 0x04000040;
        break;

      case 0x800:
        if (index)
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
    resource = *((s32 *) (obj + 0x10));
    if (resource)
    {
      FUN_00209a90(resource, arg0);
      new_var = arg0 + 0x20;
      address = (index * 0x600) + 0x03006000;
      table = D_0046FE48 + offset;
      new_var2 = ((*((s32 *) (table + 12))) + (*((s16 *) new_var))) * 4;
      *((s32 *) (body + 0x20)) = *((s32 *) (new_var2 + table + 0x14));
      *((s32 *) (body + 0x28)) = address + ((*((s16 *) new_var)) * 0x30);
      n = *((s16 *) (arg0 + 0x24));
      if (n > 0)
      {
        table = D_0046FE48 + offset;
        new_var2 = ((*((s32 *) (table + 12))) + n) * 4;
        *((s32 *) (body + 0x24)) = *((s32 *) ((new_var2 + table) + 0xd4));
      }
      else
      {
        *((s32 *) (body + 0x24)) = 0;
      }
    }
  }
}

