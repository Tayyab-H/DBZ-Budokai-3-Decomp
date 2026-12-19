#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef void (*StageMenuTick)(tcb_record *);

void FUN_00131d00(void *, s32, float, float);
M2C_UNK FUN_00284cb0();
M2C_UNK FUN_00286a30();
void configure_view_projection_state(void *, float, float);
M2C_UNK dispatch_registered_resource_format();
M2C_UNK fill_default_view_projection_parameters();
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
M2C_UNK release_file_request();
M2C_UNK relocate_resource_graph();
M2C_UNK transform_four_vectors_with_two_global_matrices();
extern M2C_UNK D_003F0800[];
extern u8 *D_0047082C;
extern void FUN_002878b0(tcb_record *);
typedef struct { s16 v; u8 pad[10]; } Ent12;

void FUN_00287a70(tcb_record *record)
{
    u8 *arg0 = (u8 *)record;
  u8 sp40[0x60];
  StageMenuTick var_v1;
  u8 *new_var4;
  u8 temp_a1;
  s32 *new_var;
  s8 *new_var2;
  u8 *temp_s0;
  u8 *temp_s1;
  s8 *new_var3;
  temp_s1 = *((u8 **) (((s8 *) arg0) + 0x30));
  temp_s0 = D_0047082C;
  if ((*((s16 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 4)))) + 4))) == 3)
  {
    *((s32 *) (((s8 *) temp_s1) + 8)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 8)))) + 0x54)));
    new_var3 = (s8 *) temp_s0;
    *((s32 *) (((s8 *) (*((u8 **) (new_var3 + 8)))) + 0x54)) = 0;
    release_file_request(*((u8 **) (new_var3 + 8)), 0);
    *((s32 *) (new_var3 + 8)) = 0;
    *((s32 *) (((s8 *) temp_s1) + 0xC)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (new_var3 + 0xC)))) + 0x54)));
    *((s32 *) (((s8 *) (*((u8 **) (new_var3 + 0xC)))) + 0x54)) = 0;
    release_file_request(*((u8 **) (new_var3 + 0xC)), 0);
    *((u8 **) (new_var3 + 0xC)) = (void *) 0;
    *((s32 *) (((s8 *) temp_s1) + 0x10)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (new_var3 + 0x10)))) + 0x54)));
    *((s32 *) (((s8 *) (*((u8 **) (new_var3 + 0x10)))) + 0x54)) = 0;
    release_file_request(*((u8 **) (new_var3 + 0x10)), 0);
    *((u8 **) (new_var3 + 0x10)) = (void *) 0;
    new_var = (s32 *)(arg0 + 0x1C);
    *((s32 *) (((s8 *) temp_s1) + 0)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (new_var3 + 0)))) + 0x54)));
    *((s32 *) (((s8 *) (*((u8 **) (new_var3 + 0)))) + 0x54)) = 0;
    release_file_request(*((u8 **) (new_var3 + 0)), 0);
    *((u8 **) (new_var3 + 0)) = (void *) 0;
    new_var2 = (s8 *) temp_s1;
    *((s32 *) (new_var2 + 4)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (new_var3 + 4)))) + 0x54)));
    *((s32 *) (((s8 *) (*((u8 **) (new_var3 + 4)))) + 0x54)) = 0;
    release_file_request(*((u8 **) (new_var3 + 4)), 0);
    *((u8 **) (new_var3 + 4)) = (void *) 0;
    dispatch_registered_resource_format(*((s32 *) (new_var2 + 8)));
    dispatch_registered_resource_format(*((s32 *) (new_var2 + 0xC)));
    dispatch_registered_resource_format(*((s32 *) (new_var2 + 0x10)));
    relocate_resource_graph(*((s32 *) (new_var2 + 0)));
    dispatch_registered_resource_format(*((s32 *) (new_var2 + 4)));
    FUN_00284cb0(temp_s1);
    FUN_00286a30(temp_s1);
    temp_a1 = *((u8 *) (new_var2 + 0x260));
    *((s16 *) (new_var2 + 0x25C)) = (s16) (((Ent12 *) (temp_s1 + 0x4C))[temp_a1].v);
    *((s32 *) (((s8 *) temp_s1) + 0x28C)) = 0x42700000;
    push_vu_register_state(&(*D_003F0800), temp_a1);
    fill_default_view_projection_parameters(sp40);
    FUN_00131d00(sp40, 0, 0.0f, 0.0f);
    configure_view_projection_state(sp40, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(0);
    pop_vu_register_states(1);
    var_v1 = &FUN_002878b0;
    if ((&FUN_002878b0) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *(s32 *)(arg0 + 0x1C) = (s32)(u32)var_v1;
  }
}



