#include "m2c_prelude.h"
void FUN_001b05e0(float, float, int);
M2C_UNK FUN_00218440();
M2C_UNK FUN_00226030();
M2C_UNK advance_character_animation_variant_state();
M2C_UNK advance_character_frame_state_with_unit_scale();
M2C_UNK dispatch_character_action_callback();
M2C_UNK ease_character_animation_linked_spacing();
M2C_UNK reset_character_animation_action_state();
M2C_UNK select_character_animation_variant_state();
M2C_UNK set_character_animation_transform();
M2C_UNK set_character_status_property_value_if_valid();
#define H(o) (*(s16 *)(p+(o)))
#define W(o) (*(s32 *)(p+(o)))
#define F(o) (*(float *)(p+(o)))
#define B(o) (*(s8 *)(p+(o)))
void FUN_001b70b0(void *arg0) {
 s32 sp50[6];
 s32 sp20[10];
 void *sp68[2];
 s8 *p=arg0;
 s16 count;
 s32 rem, delta, magnitude;
 switch(H(0xCB4)) {
 case 0:
 if (!(F(0xCB8)<=60.0f)) {
 W(0x1864)=0;
 if(B(0x1FF9)) W(0x1864)=1; else W(0x1864)=5;
 set_character_animation_transform(arg0);
 B(0x1FF9)=1;
 advance_character_animation_variant_state(arg0);
 reset_character_animation_action_state(arg0);
 select_character_animation_variant_state(arg0);
 sp50[0]=W(0x1350);
 FUN_00226030(0x2F,sp50);
 H(0xCB4)=1;
 F(0xCB8)=0;
 F(0xCA4)=0.2f;
 F(0xCA8)=0.15f;
 H(0x1A38)=H(0x1A38)+H(0x1A36);
 H(0x1A36)=0;
 set_character_status_property_value_if_valid(arg0,14,0);
 }
 break;
 case 1:
 FUN_001b05e0(0.55f,0.0f,0);
 ease_character_animation_linked_spacing(arg0);
 advance_character_frame_state_with_unit_scale(arg0,0);
 if (!(F(0xCB8)<=6.0f) && H(0x1A3C)>=0) {
 sp20[4]=W(0x1350);
 sp20[5]=H(0x1A3A);
 sp20[6]=1;
 FUN_00218440(H(0x1A3C),sp20);
 H(0x1A3C)=-1;
 }
 if (!(F(0xCB8)<=8.0f)) {
 H(0x1A34)=H(0x1A34)+1;
 count=H(0x1A34);
 rem=count%8;
 if(rem==0) {
 delta=H(0x1A38)-*(s16 *)((s8 *)*(void **)(p+0x1354)+0x1A38);
 if(delta==0) {
 if(H(0x1A32)<0) delta=-1;
 else delta=1;
 }
 if(((delta < 0) ? -delta : delta)>=76 || count>50) {
 if(delta>=0) {
 sp68[0]=arg0;
 sp68[1]=*(void **)(p+0x1354);
 dispatch_character_action_callback(1,sp68,count);
 }
 B(0x1FFE)=0;
 return;
 }
 }
 if(rem==7) {
 H(0x1A38)=H(0x1A38)+H(0x1A36);
 H(0x1A36)=0;
 }
 advance_character_animation_variant_state(arg0);
 reset_character_animation_action_state(arg0);
 select_character_animation_variant_state(arg0);
 F(0xCB8)=0;
 F(0xCA4)=0.2f;
 F(0xCA8)=0.15f;
 }
 break;
 }
}
