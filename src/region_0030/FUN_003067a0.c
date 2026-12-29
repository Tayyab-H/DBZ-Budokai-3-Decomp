#include "m2c_prelude.h"
typedef struct { u16 buttons; u8 pad[0xB6]; } ControllerState;
extern ControllerState D_00492FCE[];
extern s8 D_004B4B63[];
extern u8 *D_0047097C;
extern f32 FUN_002b06a0(void);
extern void FUN_00305130(const f32 *, f32 *, u8 *, s32, s32);
extern void FUN_00283bd0(s32);
extern void cleanup_audio_routes(s32);
extern s32 call_sif_rpc_operation_0x14(s32);
extern void FUN_003066f0(void *);
void FUN_003067a0(u8 *arg0)
{
 f32 pos[4];
 f32 color[4];
 f32 elapsed;
 u8 *state;
 u8 *current;
 u32 buttons;
 void (*callback)(void *);
 buttons = D_00492FCE[*D_004B4B63].buttons;
 state=D_0047097C;
 elapsed=*(f32*)(state+8)+FUN_002b06a0();
 *(f32*)(state+8)=elapsed;
 pos[0]=320.0f;
 pos[1]=400.0f;
 current=D_0047097C;
 pos[2]=0.0f;
 pos[3]=1.0f;
 color[0]=1.0f; color[1]=1.0f; color[2]=1.0f;
 color[3]=1.0f;
 if (0.0f < *(f32 *)(current + 8) && *(f32 *)(current + 8) < 200.0f) {
     FUN_00305130(pos, color, *(u8 **)(current + 0x15C), 2, 0x800000);
 }
 if((buttons&8) || !(*(f32*)(state+8)<200.0f)) {
   FUN_00283bd0(0);
   cleanup_audio_routes(1);
   call_sif_rpc_operation_0x14(0);
   if(FUN_003066f0==0) callback=0; else callback=FUN_003066f0;
   *(void (**)(void*))(arg0+0x1C)=callback;
 }
}
