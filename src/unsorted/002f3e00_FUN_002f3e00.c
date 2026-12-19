#include "m2c_prelude.h"

M2C_UNK FUN_002f2a10();
M2C_UNK FUN_002f2c90();
s32 build_render_node_from_source(s32, float);
M2C_UNK dispatch_registered_resource_format();
M2C_UNK release_file_request();
M2C_UNK relocate_resource_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0047096C;
extern void FUN_002f3c60();

typedef struct {
  u8 pad[0x1C];
  void (*cb)();
} Task;

void FUN_002f3e00(u8 *arg0)
{
  u8 *c;
  u8 *obj;
  void (*fn)();
  s32 t;
  c = D_0047096C;
  obj = *((u8 **) (arg0 + 0x30));
  if ((*((s32 *) (c + 0x14))) == 0)
  {
    if ((*((s16 *) ((*((u8 **) (c + 8))) + 4))) != 3)
    {
      goto end;
    }
    *((s32 *) (c + 0xC)) = *((s32 *) ((*((u8 **) (c + 0))) + 0x54));
    *((s32 *) ((*((u8 **) (c + 0))) + 0x54)) = 0;
    release_file_request(*((u8 **) (c + 0)), 0);
    *((u8 **) (c + 0)) = 0;
    *((s32 *) (c + 0x10)) = *((s32 *) ((*((u8 **) (c + 4))) + 0x54));
    *((s32 *) ((*((u8 **) (c + 4))) + 0x54)) = 0;
    release_file_request(*((u8 **) (c + 4)), 0);
    *((u8 **) (c + 4)) = 0;
    *((s32 *) (c + 0x14)) = *((s32 *) ((*((u8 **) (c + 8))) + 0x54));
    *((s32 *) ((*((u8 **) (c + 8))) + 0x54)) = 0;
    release_file_request(*((u8 **) (c + 8)), 0);
    *((u8 **) (c + 8)) = 0;
    relocate_resource_graph(*((s32 *) (c + 0xC)));
    dispatch_registered_resource_format(*((s32 *) (c + 0x10)));
    dispatch_registered_resource_format(*((s32 *) (c + 0x14)));
  }
  c = D_0047096C;
  t = *((s32 *) (c + 0x10));
  D_00470704 = t;
  D_0047070C = 0x5000;
  D_00470708 = 0;
  set_resource_translation_context(t, 0x5000);
  D_00470238 = 0;
  *((s32 *) obj) = build_render_node_from_source(*((s32 *) ((*((u8 **) ((*((u8 **) (c + 0xC))) + 0x14))) + 8)), 0.0f);
  obj[0x60] = 1;
  *((s32 *) (obj + 0x40)) = 0x41F00000;
  *((s16 *) (obj + 0x4C)) = 0x21;
  FUN_002f2c90(obj);
  FUN_002f2a10(obj);
  fn = FUN_002f3c60;
  ((Task *)arg0)->cb = fn == 0 ? 0 : fn;
  end:
  ;

  ;
  ;
  ;
}








