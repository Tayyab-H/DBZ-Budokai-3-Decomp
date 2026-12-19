#include "m2c_prelude.h"

extern void FUN_00284060(s32, s32);
extern void FUN_002840b0(s32);
extern void request_audio_resource_on_route(s32, s32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern f32 D_004703BC;
extern u8 *D_00470974;
extern s32 D_004DFAE8[];
extern f32 D_004E0618[];
extern void FUN_002fb170();
extern void FUN_002fb4c0();
extern void FUN_002fbfd0();

typedef struct { u8 pad0[0x1C]; void *cb; } Obj;
typedef struct { u8 pad0[0x40]; Obj *obj; u8 pad44[8]; s32 mode; } Ctx;

void FUN_002fc510(u8 *arg0)
{
  Ctx *ctx;
  Obj *o;
  void (*cb)();
  u8 *new_var2;
  s32 *timer;
  u8 *obj = *((u8 **) (D_00470974 + 0x40));
  u8 *new_var;
  u8 *new_var3;
  *((s32 *) (obj + 0x30)) += 1;
  new_var = obj + 0x30;
  if (!((((f32) (*((s32 *) new_var))) * D_004703BC) <= 120.0f))
  {
    timer = (s32 *) new_var;
    FUN_00284060(*D_004DFAE8, *D_004DFAE8);
    FUN_002840b0(0);
    *timer = 0;
    new_var3 = (u8 *) FUN_002fbfd0;
    *((void **) (arg0 + 0x1C)) = (new_var3 == 0) ? 0 : new_var3;
    ctx = (Ctx *) D_00470974;
    if (ctx->mode)
    {
      o = ctx->obj;
      cb = FUN_002fb4c0;
      o->cb = (cb == 0) ? 0 : cb;
    }
    else
    {
      o = ctx->obj;
      cb = FUN_002fb170;
      o->cb = (cb == 0) ? 0 : cb;
    }
    if ((*((s32 *) (D_00470974 + 0x4C))) == 2)
    {
      set_audio_route_gain(0, D_004E0618[0]);
      set_audio_route_state(0, 0);
      request_audio_resource_on_route(0, 0x211B2, 0);
      return;
    }
    set_audio_route_gain(0, D_004E0618[0]);
    set_audio_route_state(0, 0);
    request_audio_resource_on_route(0, 0x211B1, 0);
  }
}









