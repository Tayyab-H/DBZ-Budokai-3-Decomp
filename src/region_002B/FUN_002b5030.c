#include "m2c_prelude.h"
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
u8 *register_tcb(void (*)(void), s32, s32, s32, s32, char *);
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK sprintf_00127488();
extern s16 D_00455260[];
extern s16 D_0046B560[];
extern char D_0046EB50[];
extern u8 *D_00470900;
extern void FUN_002b4950(void);
void FUN_002b5030(s32 arg0, s32 arg1, s32 arg2)
{
  char sp60[24];
  s64 sp78;
  s32 *file_id;
  s32 selected;
  s32 id;
  u8 **new_var;
  s32 changed;
  u8 **slot;
  u8 *task;
  u8 *entry;
  u8 *state;
  id = D_0046B560[arg2];
  changed = arg0 >> 1;
  new_var = (u8 **) ((D_00470900 + (changed * 8)) + 0x18);
  slot = new_var;
  sprintf_00127488(sp60, D_0046EB50, arg1);
  *slot = register_tcb(FUN_002b4950, 0, *((s32 *) (D_00470900 + 0x38)), 0x200, 0x400, sp60);
  task = *slot;
  *((s32 *) (task + 0x30)) = changed;
  entry = D_00470900 + ((*((s32 *) (task + 0x30))) * 0x1C8);
  changed = (*((s32 *) (entry + 0x64))) != id;
  state = entry + 0x48;
  *((s32 *) (entry + 0x54)) = 0;
  *((s32 *) (entry + 0x64)) = id;
  *((s32 *) (entry + 0x58)) = arg0;
  *((s32 *) (entry + 0x60)) = arg1;
  if (changed)
  {
    memset_001258f8(state + 0x48, 0, 0x70);
  }
  if (((*((s32 *) (state + 0x10))) == 0) && ((*((s32 *) (D_00470900 + 0x40))) != 0))
  {
    selected = 0xA9C;
  }
  else
  {
    selected = D_00455260[id];
  }
  *((s32 *) (&sp78)) = selected;
  file_id = (s32 *) (&sp78);
  if (changed)
  {
    if (*((s32 *) state))
    {
      release_file_request(*((s32 *) state), 0);
      *((s32 *) state) = 0;
    }
    if (*((s32 *) (state + 4)))
    {
      release_file_work_reference(*((s32 *) (state + 4)));
      *((s32 *) (state + 4)) = 0;
    }
  }
  if ((*((s32 *) state)) == 0)
  {
    *((s32 *) state) = queue_file_read_by_id((*file_id) | 0x10000, 0, 0);
  }
}

