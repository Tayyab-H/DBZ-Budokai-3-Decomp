#include "m2c_prelude.h"

M2C_UNK FUN_00267bb0();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_004705F8;
extern s32 D_004705FC;
extern s32 D_00470600;
extern s32 D_00470604;
extern s8 D_004B4B40[];
extern s8 D_004B4B41[];
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern void handle_mode_0x04_transition();
extern void handle_mode_0x06_transition();
extern void handle_mode_0x0e_transition();
extern void handle_mode_0x10_transition();
extern void handle_mode_0x13_transition();
extern void handle_mode_0x16_transition();
extern void handle_mode_0x17_transition();
extern void handle_mode_0x1c_transition();

void advance_game_mode_runtime_handoff(u8 *arg0)
{
  s32 temp_a0;
  s32 temp_a1;
  s32 var_v1;
  void *callback;
  if ((*D_004B4BB1) != 0)
  {
    initialize_game_mode_runtime(*D_004B4BB2);
    var_v1 = 1;
  }
  else
  {
    var_v1 = 0;
  }
  if ((var_v1 == 0) && (D_004705F8 != 0))
  {
    temp_a1 = D_00470600;
    temp_a0 = D_00470604;
    D_004705F8 = 0;
    D_004705FC = 0;
    *D_004B4B40 = (s8)temp_a1;
    D_00470604 = -1;
    D_00470600 = temp_a0;
    switch (*D_004B4B40) {
    case 6:
      *D_004B4B41 = 1;
      callback = (&handle_mode_0x06_transition == (void *)0) ? (void *)0 : &handle_mode_0x06_transition;
      *(void **)(arg0 + 0x1C) = callback;
      break;
    case 16:
      *D_004B4B41 = 3;
      callback = (&handle_mode_0x10_transition == (void *)0) ? (void *)0 : &handle_mode_0x10_transition;
      *(void **)(arg0 + 0x1C) = callback;
      break;
    case 19:
      callback = (&handle_mode_0x13_transition == (void *)0) ? (void *)0 : &handle_mode_0x13_transition;
      *(void **)(arg0 + 0x1C) = callback;
      break;
    case 28:
      callback = (&handle_mode_0x1c_transition == (void *)0) ? (void *)0 : &handle_mode_0x1c_transition;
      *(void **)(arg0 + 0x1C) = callback;
      break;
    case 22:
      callback = (&handle_mode_0x16_transition == (void *)0) ? (void *)0 : &handle_mode_0x16_transition;
      *(void **)(arg0 + 0x1C) = callback;
      break;
    case 4:
      callback = (&handle_mode_0x04_transition == (void *)0) ? (void *)0 : &handle_mode_0x04_transition;
      *(void **)(arg0 + 0x1C) = callback;
      break;
    case 14:
      *D_004B4B41 = 2;
      callback = (&handle_mode_0x0e_transition == (void *)0) ? (void *)0 : &handle_mode_0x0e_transition;
      *(void **)(arg0 + 0x1C) = callback;
      break;
    case 23:
      *D_004B4B41 = 6;
      callback = (&handle_mode_0x17_transition == (void *)0) ? (void *)0 : &handle_mode_0x17_transition;
      *(void **)(arg0 + 0x1C) = callback;
      break;
    }
    FUN_00267bb0(temp_a0, temp_a1);
  }
}
