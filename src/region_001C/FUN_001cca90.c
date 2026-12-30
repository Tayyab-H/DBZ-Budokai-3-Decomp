#include "m2c_prelude.h"
typedef struct {s32 kind; s32 pad[3];const void *actor_positions[2];s32 rest[6];} SceneRequest;
typedef struct {s32 second_joint,second_actor,first_joint,first_actor;} SceneInput;
typedef struct { u8 pad[0x650]; u8 joints[3][16]; } JointBlock;
extern void *memset_001258f8(void *,s32,u32);
extern void dispatch_character_light_scene_callback(s32,s32,const void *);
extern void *D_00470570;
s32 FUN_001cca90(void *unused,void *arg1) {
    SceneRequest request;
    const SceneInput *input;

    s32 joint2,actor2,joint1,actor1,index2;
    u8 *base;
    const void **data;
    input=*(SceneInput **)((u8 *)arg1+0x2c);
    base=D_00470570;
    joint2=input->second_joint;
    actor2=input->second_actor;
    joint1=input->first_joint;
    actor1=input->first_actor;
    memset_001258f8(&request,0,0x30);
    request.kind=1;
    data=request.actor_positions;
    if(actor1>=0) {
        s32 index=actor1/2;
        s32 groupOffset=index*0x680;
        s32 side=actor1%2;
        u8 **actors=(u8 **)(base+0x8934);
        s32 jointOffset=joint1*16;
        u8 *actor=actors[side];
        data[0] = (u8 *)((s32)jointOffset + (s32)((index * 0x680) + actor)) + 0x650;
    }
    if(actor2<0) goto dispatch;
    index2=actor2/2;
    {
        s32 index=index2;
        s32 groupOffset=index*0x680;
        s32 side=actor2%2;
        u8 **actors=(u8 **)(base+0x8934);
        s32 jointOffset=joint2*16;
        u8 *actor=actors[side];
        data[1] = (u8 *)((s32)jointOffset + (s32)(actor + groupOffset)) + 0x650;
    }
    dispatch:
    dispatch_character_light_scene_callback(0,0,&request);
    return 1;
}



