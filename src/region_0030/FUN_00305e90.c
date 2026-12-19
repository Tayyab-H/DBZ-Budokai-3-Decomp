#include "m2c_prelude.h"

typedef struct { u8 pad[0x44]; s32 x44; u8 p2[8]; s32 x50; } Obj;
typedef struct {
  u8 p0[4]; s32 id; u8 p1[0x24]; Obj *o2c; u8 p2[4]; Obj *o34; Obj *o38; u8 p3[0xC];
  Obj *o48; Obj *o4c; Obj *o50; u8 p4[0xC]; Obj *o60; Obj *o64; Obj *o68; u8 p5[0xC];
  Obj *o78; Obj *o7c; Obj *o80; Obj *o84; u8 p6[0x34]; Obj *obc; Obj *oc0; Obj *oc4;
  u8 p7[0x88]; s32 x150; s32 x154; s32 x158;
} G;

void FUN_00260b80(s32, s32, s32, s32);
void FUN_00260bd0(s32, s32, s32);
void FUN_002a92b0(s32);
void FUN_002a9780(s32, s32, Obj *, s32, s32);
void FUN_002a9810(s32, s32, Obj *, s32, s32);
void FUN_002a98a0(s32, s32, Obj *, s32, s32);
void FUN_002aa0f0(s32, s32, Obj *, s32);
void FUN_002aa1b0(s32, s32, Obj *, s32);
void FUN_002aa260(s32, s32, s32, Obj *, s32);
void FUN_002aa340(s32, s32, Obj *, s32);
void begin_fade_decrement(s32, s32);
s32 initialize_resource_descriptor(s32, s32);
void launch_script_thread_from_callback_slot(s32, s32);
void thunk_FUN_002a9c00(s32, s32, s32, Obj *, s32);
void thunk_FUN_002a9ea0(s32, s32, Obj *, s32);
extern G *D_0047097C;
extern s32 D_00470980;

void FUN_00305e90(void)
{
  G *g = D_0047097C;
  FUN_002a92b0(g->id);
  thunk_FUN_002a9ea0(g->id, 0, g->o60, g->o60->x50);
  FUN_002aa340(g->id, 0, g->o64, g->o64->x50);
  thunk_FUN_002a9c00(g->id, 0, 0, g->o68, g->o68->x50);
  thunk_FUN_002a9ea0(g->id, 1, g->o48, g->o48->x50);
  FUN_002aa340(g->id, 1, g->o4c, g->o4c->x50);
  thunk_FUN_002a9c00(g->id, 1, 0, g->o50, g->o50->x50);
  FUN_002aa1b0(g->id, 0, g->o2c, g->o2c->x50);
  FUN_002aa0f0(g->id, 0, g->o34, g->o34->x50);
  FUN_002aa0f0(g->id, 1, g->o38, g->o38->x50);
  thunk_FUN_002a9ea0(g->id, 2, g->o78, g->o78->x50);
  FUN_002aa340(g->id, 2, g->o7c, g->o7c->x50);
  thunk_FUN_002a9c00(g->id, 2, 0, g->o80, g->o80->x50);
  FUN_002aa260(g->id, 2, 0, g->o84, g->o84->x50);
  FUN_002a98a0(g->id, 0, g->oc4, g->oc4->x50, g->oc4->x44);
  FUN_002a9810(g->id, 0xF, g->oc0, g->oc0->x50, g->oc0->x44);
  FUN_002a9780(g->id, 0xF, g->obc, g->obc->x50, g->obc->x44);
  D_00470980 = initialize_resource_descriptor(g->x150, 0);
  FUN_00260b80(g->x154, D_00470980, 0x100, 0);
  FUN_00260bd0(g->x158, 0, 0);
  begin_fade_decrement(-1, 0);
  launch_script_thread_from_callback_slot(g->id, 0);
}
