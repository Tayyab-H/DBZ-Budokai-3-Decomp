#include "m2c_prelude.h"
#include "ordered_resource_record.h"
typedef struct EffectArgs {
    const void *position; u8 pad04[8]; s32 mode; s32 side,joint;
    s32 field18,field1c; s16 effect,frame,flags;
} EffectArgs;
typedef struct {void *previous[2]; s32 enabled[2],joint[2]; OrderedResourceRecord *record[2];} SideState;
typedef struct Spawn {
    u8 pad00[8]; void (*update)(u8 *); void (*retire)(void *);
    OrderedResourceRecord *record; u8 pad14[0xc]; u8 payload[0x50];
} Spawn;
extern OrderedResourceDescriptorRoot **D_0046FDD0;
extern u8 *D_00470570;
extern Spawn *FUN_00215320(s32,s64);
extern void FUN_00216f50(EffectArgs *);
extern void FUN_00212480(u8 *);
extern void FUN_00212650(void *);
extern void *memset_001258f8(void *,s32,u32);
extern void set_record_word_0x38_to_minus_one(OrderedResourceRecord *);
void FUN_002175a0(EffectArgs *request)
{
    u8 *slots=(u8 *)D_0046FDD0;
    s32 side=request->side;
    u128 sp60;
    SideState *state=(SideState *)(0x188 + slots);
    u8 *actor = ((side * 0x2020) + D_00470570) + 0x830;
    state->joint[side] = request->joint;
    switch(request->mode) {
    case 1:
        {
          u8 *vu_ptr0=actor+request->joint*16+0x650;
          u8 *vu_ptr1=(u8 *)&sp60;
          /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
sqc2 vf1, 0(vu_ptr1)
}
        }
        request->position=&sp60;
        request->frame=0; request->effect=12; request->flags=0;
        {
            u8 *table=(u8 *)D_0046FDD0;
            OrderedResourceDescriptorRoot *resource=D_0046FDD0[request->effect];
            SideState *current=(SideState *)(table+0x188);
            if(resource) {
                OrderedResourceRecord *record=create_ordered_resource_record_with_children(resource,0x04000002,0);
                current->record[request->side]=record;
            }
        }
        state->enabled[request->side]=1;
        break;
    case 2:
        {
            OrderedResourceRecord *record=state->record[request->side];
            if(record) {
                set_record_word_0x38_to_minus_one(record);
                state->record[request->side]=0;
            }
        }
        state->enabled[request->side]=0;
        break;
    case 3:
        {
            OrderedResourceRecord *record=state->record[request->side];
            if(record) {
                set_record_word_0x38_to_minus_one(record);
                state->record[request->side]=0;
            }
        }
        FUN_00216f50(request);
        {
          u8 *vu_ptr0=actor+request->joint*16+0x650;
          u8 *vu_ptr1=(u8 *)&sp60;
          /* VU0 macro code */
asm {
lqc2 vf1, 0(vu_ptr0)
sqc2 vf1, 0(vu_ptr1)
}
        }
        request->position=&sp60;
        request->frame=0; request->effect=13; request->flags=0;
        {
            Spawn *node=FUN_00215320(-1,0x10);
            s32 id=request->effect;
            if(node) {
                u8 *temp_s2_3;
                OrderedResourceDescriptorRoot *resource;
                node->update=FUN_00212480;
                node->retire=FUN_00212650;
                temp_s2_3=node->payload;
                memset_001258f8(temp_s2_3,0,0x50);
                resource=D_0046FDD0[id];
                if(resource) node->record=create_ordered_resource_record_with_children(resource,0x04000002,0);
                if(node->record) {
                    u8 *vu_ptr0=(u8 *)request->position;
                    /* VU0 macro code */
asm {
lqc2 vf1, 0(vu_ptr0)
sqc2 vf1, 0(temp_s2_3)
}
                    *(OrderedResourceDescriptorRoot **)(temp_s2_3+0x20)=D_0046FDD0[(s32)request->frame];
                    *(u32 *)(temp_s2_3+0x28)=0x03001000u+(u32)(s32)request->frame*32u;
                }
            }
        }
        state->enabled[request->side]=1;
        break;
    }
}
