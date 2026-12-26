#include "m2c_prelude.h"
#include "character_animation_action_abi.h"
#include "vector_math.h"
#include <stddef.h>
typedef struct Obj_001BA070_a0 Obj_001BA070_a0;

typedef struct RenderFrameContext {
    u8 pad_0000[0x88F0];
    f32 frame_step;
    u8 pad_88F4[0x50];
    s16 animation_gate;
    u8 pad_8946[0x162];
    s32 animation_flags;
    u8 pad_8AAC[0x14];
} RenderFrameContext;
typedef union AlignedActorVector {
    f32 lanes[4];
    u128 quadword;
} AlignedActorVector;

typedef struct ContactDescriptor {
    s16 side;
    s16 duration;
} ContactDescriptor;

typedef struct CharacterContactState {
    u8 pad_00[0x44];
    s16 active;
    u8 pad_46[0xA];
    s32 distance;
    u8 pad_54[4];
    s32 first_ring_index;
    s32 descriptor_index;
    s32 third_ring_index;
    ContactDescriptor first_ring[32];
    ContactDescriptor facing[32];
    ContactDescriptor third_ring[32];
} CharacterContactState;

/* Native actor slots start at render context +0x830 and use 0x2020 strides. */
struct Obj_001BA070_a0 {
    union { f32 matrix[4][4]; u128 quad[4]; } transform;
    AlignedActorVector position; /* 0x40 */
    u8 pad_50[0x80];
    AlignedActorVector movement; /* 0xD0 */
    u8 pad_E0[0xB84];
    s32 unk_C64;
    u8 pad_C68[0x34];
    f32 unk_C9C; /* 0xc9c */
    u8 pad_CA0[0x16];
    s16 unk_CB6; /* 0xcb6 */
    f32 unk_CB8; /* 0xcb8 */
    u8 pad_CBC[0x6A4];
    CharacterContactState contacts; /* 0x1360 */
    u8 pad_1544[0x268];
    s32 unk_17AC; /* 0x17ac */
    u8 pad_17B0[0x94];
    f32 unk_1844; /* 0x1844 */
    u8 pad_1848[0x5c];
    f32 unk_18A4; /* 0x18a4 */
    u8 pad_18A8[0x750];
    s8 unk_1FF8; /* 0x1ff8 */
    s8 unk_1FF9; /* 0x1ff9 */
    s8 unk_1FFA; /* 0x1ffa */
    s8 unk_1FFB; /* 0x1ffb */
    u8 pad_1FFC[0x8];
    s8 unk_2004; /* 0x2004 */
    u8 pad_2005[0x1];
    s8 unk_2006; /* 0x2006 */
    u8 pad_2007[0xc];
    s8 unk_2013; /* 0x2013 */
};
typedef char dbz_size_check_Obj_001BA070_a0[1 - 2 * (sizeof(Obj_001BA070_a0) != 0x2020)];


typedef char render_state_size_check[(sizeof(RenderFrameContext) == 0x8AC0) ? 1 : -1];
typedef char actor_vector_size_check[(sizeof(AlignedActorVector) == 0x10) ? 1 : -1];
typedef char actor_motion_offset_check[(offsetof(Obj_001BA070_a0, movement) == 0xD0) ? 1 : -1];
typedef char actor_contact_offset_check[(offsetof(Obj_001BA070_a0, contacts) == 0x1360) ? 1 : -1];
typedef char actor_facing_offset_check[(offsetof(CharacterContactState, facing) == 0xE4 &&
                                      offsetof(CharacterContactState, descriptor_index) == 0x5C &&
                                      sizeof(CharacterContactState) == 0x1E4) ? 1 : -1];
s32 FUN_001e92d0(void *);
void advance_character_frame_state_with_unit_scale(void *, s32);
s32 is_phase_in_window_centered_at_180(s32, f32);
s32 query_character_relative_side(void *);
void record_character_animation_status_event(s32, void *);
extern s32 apply_character_health_delta(void *,s32,u32);
extern CharacterAnimationAction D_004684A8[];
extern CharacterAnimationAction D_00468460[52];
extern u8 *D_00470570;

void FUN_001ba7f0(Obj_001BA070_a0 *arg0)
{
  union { f32 vector[4]; u128 alignment; } sp40;
  f32 temp_f20;
  const s16 *contact_side;
  CharacterContactState *contacts;
  s32 distance;
  s32 action;
  const RenderFrameContext *scene;
  scene=(const RenderFrameContext *)(const void *)D_00470570;
  temp_f20=scene->frame_step*arg0->unk_C9C;
  advance_character_frame_state_with_unit_scale(arg0,0);
  if(D_00470570!=0) action=((const RenderFrameContext *)(const void *)D_00470570)->animation_flags&0x1000;
  else action=0;
  if(action==0 && arg0->unk_1FFA==1 && arg0->unk_2013<=0) {
    if((0-1)<arg0->contacts.active) {
      if(arg0->unk_1FF8>=2 && arg0->unk_CB8<=6.0f) {
        distance=arg0->contacts.distance;
        contacts=&arg0->contacts;
        if(distance>=-6 && distance<7) {
          contact_side=&contacts->facing[contacts->descriptor_index].side;
          if(D_00470570!=0) action=((const RenderFrameContext *)(const void *)D_00470570)->animation_flags&0x2000;
          else action=0;
          if(action==0) {
            if(is_phase_in_window_centered_at_180(arg0->unk_17AC,180.0f)) {
              s32 side=*contact_side;
              if(side==-1) action=0x25;
              else if(side==1) action=0x24;
              else goto early_default;
            } else {
              s32 side=*contact_side;
              if(side==-1) action=0x24;
              else if(side==1) action=0x25;
              else goto early_default;
            }
          } else {
            early_default:
            action=0x23;
          }
          arg0->unk_2004=1;
          arg0->unk_1FFB=1;
          if(action!=0xf) arg0->unk_CB6=0;
          arg0->unk_2006=0;
          D_00468460[action]((u8 *)arg0);
          record_character_animation_status_event(1,arg0);
          return;
        }
        goto tail;
      }
      arg0->unk_1FFA=-1;
      goto tail;
    }
    if(arg0->unk_1FF8>=2 && arg0->unk_CB8<=(0.1f+temp_f20)) {
      action=FUN_001e92d0(arg0);
      if(action>=0) {
        arg0->unk_2004=1;
        arg0->unk_1FFB=1;
        if(action!=0xf) arg0->unk_CB6=0;
        arg0->unk_2006=0;
        D_00468460[action]((u8 *)arg0);
        record_character_animation_status_event(1,arg0);
        return;
      }
    }
  }
  tail:
  if(arg0->unk_1FFA<0) {
    apply_character_health_delta(arg0,0x80,0xa0);
    arg0->unk_1FFA=0;
  }
  if(arg0->unk_C64!=0) {
    arg0->unk_2004=1;
    arg0->unk_1FFB=1;
    arg0->unk_CB6=0;
    arg0->unk_2006=0;
    D_004684A8[0]((u8 *)arg0);
    record_character_animation_status_event(1,arg0);
    return;
  }
  scale_vector4(temp_f20,sp40.vector,arg0->movement.lanes);
  {
    AlignedActorVector *dst=&arg0->position;
    f32 *src=sp40.vector;
    /* VU0 macro code */
    asm volatile {lqc2 vf1,0(dst)
                  lqc2 vf2,0(src)
                  vadd.xyz vf1,vf1,vf2
                  sqc2 vf1,0(dst)}
  }
}
