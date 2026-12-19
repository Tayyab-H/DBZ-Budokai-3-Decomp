#include "m2c_prelude.h"

void FUN_00143d60(s32, s32, s32, s32);
void FUN_00143f20(s32, s32, f32);
s32 build_render_node_from_source(s32, f32);
void dispatch_registered_resource_format(s32);
void release_file_request(void *, s32);
void relocate_resource_graph(s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0047099C;
extern f32 D_004E0614[];
extern void FUN_0030ff30();

typedef struct {
  u8 *a;
  u8 *b;
  s32 c;
  s32 d;
} Ctx;

typedef struct {
  u8 pad[0x1C];
  s32 cb;
} Obj;

void FUN_00310080(u8 *arg0)
{
  u8 *node;
  Ctx *ctx;
  s32 fn;
  s32 d;
  ctx = (Ctx *) D_0047099C;
  node = *((u8 **) (arg0 + 0x30));
  if (ctx->d == 0)
  {
    if ((*((s16 *) (ctx->b + 4))) != 3)
    {
      goto end;
    }
    ctx->c = *((s32 *) (ctx->a + 0x54));
    *((s32 *) (ctx->a + 0x54)) = 0;
    release_file_request(ctx->a, 0);
    ctx->a = 0;
    ctx->d = *((s32 *) (ctx->b + 0x54));
    *((s32 *) (ctx->b + 0x54)) = 0;
    release_file_request(ctx->b, 0);
    ctx->b = 0;
    relocate_resource_graph(ctx->c);
    dispatch_registered_resource_format(ctx->d);
  }
  ctx = (Ctx *) D_0047099C;
  d = ctx->d;
  D_00470704 = d;
  D_0047070C = 0x6000;
  D_00470708 = 0;
  set_resource_translation_context(d, 0x6000);
  D_00470238 = 0;
  *((s32 *) node) = build_render_node_from_source(*(*((s32 **) (((u8 *) ctx->c) + 0x14))), 0.0f);
  node[0xE] = 2;
  *((s32 *) (node + 0x10)) = 0x41F00000;
  FUN_00143f20(0, 0, D_004E0614[0]);
  if (!(D_004E0614[0] <= 0.0f))
  {
    FUN_00143d60(0, 0, 0x15, 0);
  }
  fn = (s32) FUN_0030ff30;
  ((Obj *)arg0)->cb = (fn == 0) ? 0 : fn;
  end:
  ;

  ;
}


