#include "m2c_prelude.h"
typedef void (*Callback)(s32, s32, u8 *, s32);
typedef struct { Callback entries[21]; } CallbackTable;
extern CallbackTable D_004551C0;
extern u8 *D_004708D0;
extern s32 D_004708E4;
typedef void (*TaskCallback)(u8 *);
extern void FUN_002a6210(u8 *);
extern void FUN_002a5d80(u8 *);
void release_file_request(u8 *, s32);
void thunk_FUN_002a9c00(s32, s32, s32, u8 *, s32);

void FUN_002a5f50(u8 *arg0)
{
  CallbackTable table;
  Callback callback;
  s32 index;
  u8 *data;
  u8 *state = D_004708D0;
  u8 *request = *((u8 **) (state + 0xC8));
  D_004708E4 = (s32)((u32)D_004708E4 + 1u);
  if ((*((s16 *) (request + 4))) == 3)
  {
    table = D_004551C0;
    /* The two retail script layouts supply only valid dispatch indices. */
    index = *((s32 *) (state + 0xCC));
    callback = table.entries[index];
    if (callback)
    {
      data = *((u8 **) (request + 0x40));
      callback(*((s32 *) state), *((s32 *) (state + 0xD0)), data, *((s32 *) (data + 0x50)));
      *((u8 **) ((*((u8 **) (state + 0xC8))) + 0x40)) = 0;
      release_file_request(*((u8 **) (state + 0xC8)), 0);
    }
    else
    {
      if (index == 3)
      {
        data = *((u8 **) (request + 0x40));
        thunk_FUN_002a9c00(*((s32 *) state), *((s32 *) (state + 0xD0)), *((s32 *) (state + 0xD8)), data, *((s32 *) (data + 0x50)));
      }
    }
    if (*(s32 *)(state + 0xD4) < *(s32 *)(state + 0x30)) {
      *(TaskCallback *)(arg0 + 0x1C) =
        FUN_002a6210 == 0 ? (TaskCallback)0 : FUN_002a6210;
    } else {
      *(u32 *)(state + 0xC) |= 2u;
      *(TaskCallback *)(arg0 + 0x1C) =
        FUN_002a5d80 == 0 ? (TaskCallback)0 : FUN_002a5d80;
    }
  }
}
