#include "m2c_prelude.h"

M2C_UNK FUN_00209a90();
s32 FUN_00284120();
void FUN_0029dd30(void *, float);
void FUN_0029e120(void *, s32, float, float, s32);
M2C_UNK FUN_0029e610();
s32 FUN_0029e7f0();
void FUN_002faca0(void);
s32 create_ordered_resource_record_with_children();
M2C_UNK dispatch_registered_resource_format();
extern M2C_UNK D_00458C60[];
extern u8 **D_00470974;
extern void FUN_002fc510();
typedef struct { u8 pad[0x1C]; s32 cb; } Obj;

void FUN_002fc660(u8 *arg0)
{
  M2C_UNK *var_v0;
  s32 var_a2;
  u8 **temp_a0_2;
  u8 **var_a1;
  u8 *temp_s1;
  var_a1 = D_00470974;
  for (var_a2 = 0; var_a2 < 9; var_a2++, var_a1++)
  {
    if (((*var_a1) != 0) && ((*((s16 *) ((*var_a1) + 4))) != 3))
    {
      return;
    }
  }

  if (FUN_00284120() == 1)
  {
    {
      if ((*((u8 ***) (((s8 *) D_00470974) + 0x74))) != 0)
      {
        if (FUN_0029e7f0(*((u8 ***) (((s8 *) D_00470974) + 0x74))) == 0)
        {
          return;
        }
        FUN_0029e610(*((u8 ***) (((s8 *) D_00470974) + 0x74)));
        temp_a0_2 = *((u8 ***) (((s8 *) D_00470974) + 0x74));
        FUN_0029e120(temp_a0_2, *((s32 *) ((*temp_a0_2) + 0xC)), 1.0f, 0.0f, 1);
        FUN_0029dd30(*((u8 ***) (((s8 *) D_00470974) + 0x74)), 1.0f);
      }
      {
        *((s32 *) (((s8 *) D_00470974) + 0x34)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470974) + 8)))) + 0x54)));
        dispatch_registered_resource_format(*((s32 *) (((s8 *) D_00470974) + 0x34)));
        *((s32 *) (((s8 *) D_00470974) + 0x28)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470974) + 0xC)))) + 0x54)));
        dispatch_registered_resource_format(*((s32 *) (((s8 *) D_00470974) + 0x28)));
        *((s32 *) (((s8 *) D_00470974) + 0x2C)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470974) + 0x10)))) + 0x54)));
        dispatch_registered_resource_format(*((s32 *) (((s8 *) D_00470974) + 0x2C)));
        *((s32 *) (((s8 *) D_00470974) + 0x38)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470974) + 0x14)))) + 0x54)));
        dispatch_registered_resource_format(*((s32 *) (((s8 *) D_00470974) + 0x38)));
        temp_s1 = (unsigned char *) ((*((s32 *) (((s8 *) D_00470974) + 0x40))) + 0x30);
        *((s32 *) (((s8 *) (var_v0 = temp_s1)) + 8)) = create_ordered_resource_record_with_children(*((s32 *) (((s8 *) D_00470974) + 0x38)), 0, 0);
        FUN_00209a90(*((s32 *) (((s8 *) var_v0) + 8)), &(*D_00458C60));
        {
          s32 f = (s32) FUN_002fc510;
          ((Obj *) arg0)->cb = (f == 0) ? 0 : f;
        }
        FUN_002faca0();
      }
    }
  }
}





