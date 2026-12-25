#include "m2c_prelude.h"

void FUN_0029e120(void *, s32, f32, f32, s32);
void FUN_0029e610(u8 *);
s32 FUN_002a8ca0(s32);
void FUN_002b9d30(void);
void FUN_002ba610(u8 *);
void FUN_002bb650(u8 *);
typedef struct tcb_record tcb_record;
void FUN_002bccd0(tcb_record *);
void FUN_002bfc00(void *);
void FUN_002bfe60(s32);
void begin_fade_decrement(s32,s32);
s32 dispatch_registered_resource_format(u8 *);
typedef struct FileRequest FileRequest;
void release_file_request(FileRequest *,s32);
s32 request_audio_resource_on_route(s32,u32,s32);
void set_audio_route_gain(s32, f32);
extern s32 D_0046FD80;
extern u8 *D_00470910;
extern f32 D_004E0610[];

void FUN_002bd140(u8 *arg0)
{
  struct 
  {
    u8 data[16];
    u32 mode;
    u32 flags;
    u8 rest[24];
  } sp40;
  void *var_v0;
  void *var_v1;
  s32 var_s1;
  s32 var_s0;
  u8 *temp_v0;
  u8 *temp_v1;
  var_s1 = 0;
  var_s0 = 0;
  do
  {
    temp_v1 = D_00470910 + var_s0;
    temp_v0 = *((u8 **) (temp_v1 + 0));
    if (temp_v0 != ((void *) 0))
    {
      *((s32 *) (temp_v1 + 0x1C)) = *((s32 *) (temp_v0 + 0x40));
      *((s32 *) ((*((u8 **) (D_00470910 + var_s0))) + 0x40)) = 0;
      release_file_request(*((FileRequest **) (D_00470910 + var_s0)), 0);
      *((u8 **) (D_00470910 + var_s0)) = 0;
      dispatch_registered_resource_format(*((u8 **) (((s8 *) (*((u8 **) (((s8 *) (D_00470910 + var_s0)) + 0x1C)))) + 0x50)));
    }
    var_s1 += 1;
    var_s0 += 4;
  }
  while (var_s1 < 7);
  *((s32 *) (((s8 *) D_00470910) + 0x14C)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470910) + 0x1C)))) + 0x50)));
  *((s32 *) (((s8 *) D_00470910) + 0x158)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470910) + 0x20)))) + 0x50)));
  if ((*((s32 *) (((s8 *) D_00470910) + 0x280))) != 0)
  {
    *((s32 *) (((s8 *) D_00470910) + 0x150)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470910) + 0x24)))) + 0x50)));
    *((s32 *) (((s8 *) D_00470910) + 0x15C)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470910) + 0x28)))) + 0x50)));
    *((s32 *) (((s8 *) D_00470910) + 0x154)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470910) + 0x2C)))) + 0x50)));
    *((s32 *) (((s8 *) D_00470910) + 0x160)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470910) + 0x30)))) + 0x50)));
  }
  FUN_0029e610(*((u8 **) (((s8 *) D_00470910) + 0x25C)));
  FUN_002bfe60(*(*((s32 **) (((s8 *) D_00470910) + 0x25C))));
  sp40.mode = 2;
  sp40.flags = 0;
  FUN_002bfc00(&sp40);
  D_0046FD80 = 0x3E19999A;
  FUN_0029e120(*((s32 **) (((s8 *) D_00470910) + 0x25C)), FUN_002a8ca0(*((s32 *) (((s8 *) D_00470910) + 0x28C))), 1.0f, 0.0f, 1);
  FUN_002b9d30();
  begin_fade_decrement(-1, 0);
  if ((*((s32 *) (((s8 *) D_00470910) + 0x284))) != 0)
  {
    set_audio_route_gain(0, D_004E0610[0]);
    request_audio_resource_on_route(0, 0x210AA, 0);
  }
  *((s32 *) (((s8 *) D_00470910) + 0x27C)) = 2;
  if (*(s32*)(D_00470910+0x280)!=0) {
    *(s32*)(D_00470910+0x410)=0;
    *(s32*)(D_00470910+0x414)=0x3C;
    *(void**)(arg0+0x1C)=FUN_002ba610==0?0:(void*)FUN_002ba610;
    return;
  } else if (*(s32*)(D_00470910+0x2D8)==0) {
    var_v0=(void*)FUN_002bb650;
    *(void**)(arg0+0x1C)=var_v0==0?0:var_v0;
    FUN_002bb650(arg0);
    return;
  } else {
    var_v1=(void*)FUN_002bccd0;
    *(void**)(arg0+0x1C)=var_v1==0?0:var_v1;
  }
}
