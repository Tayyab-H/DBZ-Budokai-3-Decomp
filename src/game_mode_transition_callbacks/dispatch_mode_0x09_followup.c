#include "m2c_prelude.h"

M2C_UNK FUN_00298fc0();
M2C_UNK FUN_0029cdb0();
M2C_UNK FUN_002ecb10();
M2C_UNK begin_fade_decrement_with_callbacks();
M2C_UNK call_sif_rpc_operation_0x14();
M2C_UNK call_sif_rpc_operation_0x21();
M2C_UNK cleanup_audio_routes();
M2C_UNK initialize_game_mode_runtime();
s32 register_tcb();
extern s32 D_004705F8;
extern s8 D_004696B8[];
extern s32 D_004705FC;
extern s32 D_00470600;
extern s32 D_0047061C;
extern s8 D_004B4BB0[];
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern void FUN_001ea3c0();
extern void advance_story_mode_handoff();

typedef struct Obj
{
  u8 pad[0x1C];
  s32 cb;
} Obj;

static inline void set_cb(Obj *obj, void (*cb)())
{
  obj->cb = (cb == 0) ? 0 : (s32) cb;
}

void dispatch_mode_0x09_followup(u8 *arg0)
{
  void (*var_v1_2)();
  s32 new_var;
  s32 var_v1;
  if ((*D_004B4BB1) != 0)
  {
    initialize_game_mode_runtime(*D_004B4BB2);
    var_v1 = 1;
  }
  else
  {
    var_v1 = 0;
  }
  if ((var_v1 == 0) && (D_004705FC != 0))
  {
    set_cb((Obj *) arg0, &advance_story_mode_handoff);
    new_var = D_00470600;
    switch (new_var)
    {
      case 6:
        *D_004B4BB0 = 1;
        FUN_0029cdb0(new_var);
        return;

      case 8:
        *D_004B4BB0 = 1;
        FUN_00298fc0(new_var);
        return;

      case 13:
        *D_004B4BB0 = 1;
        D_0047061C = register_tcb(&FUN_001ea3c0, 0, 0x1000, 2, 2, D_004696B8);
        D_004705F8 = 1;
        call_sif_rpc_operation_0x21(-1);
        call_sif_rpc_operation_0x14(0);
        cleanup_audio_routes(-1);
        begin_fade_decrement_with_callbacks(-1, 0, 0);
        return;

      case 10:
        *D_004B4BB0 = 1;
        FUN_002ecb10(new_var);
        break;

    }

  }
}



