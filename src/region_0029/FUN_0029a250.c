#include "m2c_prelude.h"

typedef struct { u8 pad[0x40]; s32 x40; s32 pad44[3]; s32 x50; s32 x54; s32 pad58; s32 x5C; } Res;
typedef struct { u8 pad[0xC]; s32 xC; u8 pad10[0xC]; Res *x1C; } Src;
typedef struct { u8 pad[0x14]; Src *x14; u8 pad18[4]; Res *x1C; } Grp;
typedef struct { u8 pad[4]; s16 x4; } Chk;
typedef struct {
  Res *a[4];
  Res *b[4];
  u8 pad20[0x38];
  s32 x58;
  Grp *x5C;
  s32 x60;
  s32 x64;
  u8 pad68[0x24];
  s32 x8C;
  s32 x90;
  u8 pad94[8];
  s32 x9C[64];
  u8 pad19C;
  s8 state;
  s8 mode;
} G;

void FUN_002995f0(void);
void FUN_00299ca0(void);
void FUN_0029a090(s32);
s32 acquire_render_record_node(s32, float);
s32 build_render_node_from_source(s32, float);
void collect_render_node_graph(s32, s32);
void dispatch_registered_resource_format(s32);
void release_file_request(Res *, s32);
extern G *D_004708B4;

void FUN_0029a250(s32 arg0)
{
  s32 i;
  s32 j;
  Chk *c;
  switch (D_004708B4->state) {
  case 0:
    c = *(Chk **)((u8 *)D_004708B4 + 0xC);
    if (c != 0 && c->x4 != 3) return;
    for (i = 0; i <= 3; i++) {
      Res *r = D_004708B4->a[i];
      if (r != 0) {
        D_004708B4->b[i] = (Res *)r->x40;
        D_004708B4->a[i]->x40 = 0;
        release_file_request(D_004708B4->a[i], 0);
        D_004708B4->a[i] = 0;
        dispatch_registered_resource_format(D_004708B4->b[i]->x50);
      }
    }
    D_004708B4->x58 = D_004708B4->b[0]->x50;
    D_004708B4->x60 = D_004708B4->b[1]->x50;
    D_004708B4->x5C = (Grp *)D_004708B4->b[2]->x50;
    D_004708B4->x64 = D_004708B4->b[3]->x50;
    switch (D_004708B4->mode) {
    case 0:
      FUN_0029a090(arg0);
      D_004708B4->state = 2;
      break;
    case 1:
      if (D_004708B4->x90 != 0) collect_render_node_graph(D_004708B4->x90, 1);
      D_004708B4->x90 = acquire_render_record_node(D_004708B4->x5C->x1C->x54, 0.0f);
      if (D_004708B4->x8C != 0) collect_render_node_graph(D_004708B4->x8C, 1);
      D_004708B4->x8C = build_render_node_from_source(D_004708B4->x5C->x14->xC, 0.0f);
      for (j = 0; j < 64; j++) {
        if (D_004708B4->x9C[j] != 0) collect_render_node_graph(D_004708B4->x9C[j], 1);
        D_004708B4->x9C[j] = acquire_render_record_node(D_004708B4->x5C->x1C->x5C, 0.0f);
      }
      D_004708B4->state = 2;
      break;
    }
    break;
  case 1:
    return;
  case 2:
    break;
  }
  switch (D_004708B4->mode) {
  case 0:
    FUN_00299ca0();
    break;
  case 1:
    FUN_002995f0();
    break;
  }
}
