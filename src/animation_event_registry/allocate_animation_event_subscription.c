#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
extern s32 D_00470674;
extern s32 D_0047067C;
extern M2C_UNK D_0058A900[];
extern u8 *D_0058A918[];
extern M2C_UNK D_0058AB20[];

typedef struct { u16 a; u8 b; u8 c; } Key;

void allocate_animation_event_subscription(u8 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
  u8 *new_var;
  s32 temp_a3;
  s32 temp_c;
  u8 *var_s0;
  u8 new_var3;
  u8 new_var2;
  if (D_0047067C >= 0x10)
  {
    var_s0 = (void *) 0;
  }
  else
  {
    temp_a3 = D_00470674;
    ;
    var_s0 = (unsigned char *) (*((&(*D_0058AB20)) + temp_a3));
    D_0047067C += 1;
    D_00470674 = (D_00470674 + 1) & 0xF;
    memset_001258f8(var_s0, 0, 0x20, temp_a3 * 4);
    new_var = D_0058A918[0];
    *((u8 **) (new_var + 0x1C)) = var_s0;
    *((M2C_UNK **) (((s8 *) var_s0) + 0x1C)) = &(*D_0058A900);
    *((u8 **) (((s8 *) var_s0) + 0x18)) = new_var;
    D_0058A918[0] = var_s0;
  }
  if (var_s0 != ((void *) 0))
  {
    ((Key *) var_s0)->a = ((Key *) arg0)->a;
    temp_a3 = ((Key *) arg0)->b;
    temp_c = ((Key *) arg0)->c;
    ((Key *) var_s0)->b = temp_a3;
    ((Key *) var_s0)->c = temp_c;
    *((s32 *) (((s8 *) var_s0) + 4)) = arg1;
    *((s32 *) (((s8 *) var_s0) + 8)) = arg2;
    *((s32 *) (((s8 *) var_s0) + 0xC)) = arg3;
  }
}




