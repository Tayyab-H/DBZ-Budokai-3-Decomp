#include "m2c_prelude.h"

M2C_UNK FUN_00291390();
M2C_UNK FUN_0029b000();
s32 FUN_002a8ca0();
M2C_UNK FUN_002b6140();
M2C_UNK FUN_002bfee0();
s32 create_character_resource_context();
s32 queue_file_read_by_id();
M2C_UNK release_character_resource_context();
M2C_UNK set_render_source_vector();
typedef struct { s128 value; } Vector;
extern Vector D_00453DA0[];
extern s32 D_00453980[][5];
extern s32 D_00453C80[];
extern s32 D_005AA550[];
extern s32 D_005AA554[];
extern s32 D_005AA558[];
extern s32 D_005AA55C[];
extern s32 D_005AA560[];
extern s32 D_005AA564[];
extern s32 D_005AA568[];
extern s32 D_005AA56C[];
extern s32 D_005AA570[];
extern s32 D_005AA574[];
extern u8 *D_005AA604[];
extern s32 D_005AA608[];

void FUN_00299000(void)
{
  s8 *new_var;
  Vector *vector;
  Vector sp20;
  s8 temp_a3;
  s32 var_s0;
  u8 *temp_s0;
  vector = D_00453DA0;
  sp20 = *vector;
  set_render_source_vector(&sp20);
  temp_s0 = *D_005AA604;
  if ((*D_005AA608) != 0)
  {
    release_character_resource_context(*D_005AA608);
  }

  new_var = (s8 *) temp_s0;
  *D_005AA608 = create_character_resource_context(FUN_002a8ca0(*((s8 *) (new_var + 0x11E1))), *(new_var + 0x11E2), *((s8 *) (new_var + 0x11E3)), 3, 1);
  *D_005AA568 = queue_file_read_by_id(D_00453C80[*((s8 *) (new_var + 0x11E1))], 0, 1);
  FUN_002bfee0(*((s8 *) (new_var + 0x11E1)), *((s8 *) (new_var + 0x11E2)), 1);
  FUN_002b6140();
  *D_005AA550 = queue_file_read_by_id(0x107E3, 0, 1);
  *D_005AA554 = queue_file_read_by_id(0x107E4, 0, 1);
  var_s0 = *((s8 *) (((s8 *) *D_005AA604) + 0x11E3));
  if ((*((s8 *) (((s8 *) *D_005AA604) + 0x11E2))) >= 3)
  {
    var_s0 = 4;
  }
  *D_005AA560 = queue_file_read_by_id(0xEDE, 0, 1);
  temp_a3 = *((s8 *) (((s8 *) *D_005AA604) + 0x11E1));
  *D_005AA564 = queue_file_read_by_id(D_00453980[temp_a3][var_s0], 0, 1, temp_a3);
  *D_005AA558 = queue_file_read_by_id(((*((s8 *) (((s8 *) *D_005AA604) + 0x11E6))) * 2) + 0xEE0, 0, 1);
  *D_005AA55C = queue_file_read_by_id(((*((s8 *) (((s8 *) *D_005AA604) + 0x11E6))) * 2) + 0xEE1, 0, 1);
  FUN_0029b000(*((s8 *) (((s8 *) *D_005AA604) + 0x11E0)));
  FUN_00291390(*((s8 *) (((s8 *) *D_005AA604) + 0x11E0)));
  *D_005AA56C = queue_file_read_by_id(0x107E1, 0, 1);
  *D_005AA570 = queue_file_read_by_id(0x107E0, 0, 1);
  *D_005AA574 = queue_file_read_by_id(0x107E2, 0, 1);
}



