#include "m2c_prelude.h"
#include "ordered_resource_record.h"
extern u32 advance_pseudorandom_state(s32);
extern void scale_vector4(f32,f32 *,const f32 *);
void initialize_descriptor_runtime_instance_variant_0(OrderedResourceRegistrationContext *context)
{
    OrderedResourceDescriptor *desc=context->descriptor;
    DescriptorRuntimeInstance *node=context->output_instance_0c;
    u8 *temp_v1;
    u8 *temp_v1_2;
    u8 *temp_v1_3;
    u8 *temp_v0;
    f32 fraction;
    u32 flags;
    node->lifetime_08=-desc->lifetime_54;
    node->flags_0c=0;
    {
        u8 *vu_ptr1=(u8 *)node->colour_30;
        u8 *vu_ptr0=(u8 *)desc->initial_colour_80;
        /* VU0 macro code */
asm {
lqc2 vf1, 0(vu_ptr0)
sqc2 vf1, 0(vu_ptr1)
}
    }
    if(node->lifetime_08<0.0f) node->flags_0c|=1;
    {
        u8 *vu_ptr0=(u8 *)context->input_vector_10;
        u8 *vu_ptr1=(u8 *)node->position_10;
        temp_v1=(u8 *)context->input_vector_18;
        /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(temp_v1)
lqc2 vf2, 0(vu_ptr0)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(vu_ptr1)
}
    }
    temp_v1_2=(u8 *)node->position_10;
    {
        u8 *vu_ptr0=(u8 *)desc->local_position_offset_30;
        /* VU0 macro code */
asm {
lqc2 vf1, 0(temp_v1_2)
lqc2 vf2, 0(vu_ptr0)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(temp_v1_2)
}
    }
    {
        const f32 *direction=context->input_vector_1c;
        f32 scale=desc->velocity_scale_58;
        scale_vector4(scale,node->velocity_20,direction);
    }
    temp_v1_3=(u8 *)context->input_vector_14;
    temp_v0=(u8 *)node->velocity_20;
    /* VU0 macro code */
asm {
lqc2 vf1, 0(temp_v0)
lqc2 vf2, 0(temp_v1_3)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(temp_v0)
}
    fraction=(f32)(advance_pseudorandom_state(8)&0xFFu)/255.0f;
    node->size_current_x_50=desc->size_base_5c+desc->size_randomness_60*fraction;
    node->size_current_y_54=node->size_current_x_50*(1.0f+desc->aspect_ratio_64);
    node->size_base_x_58=node->size_current_x_50;
    node->size_base_y_5c=node->size_current_y_54;
    node->size_current_x_50*=desc->size_scale_68;
    node->size_current_y_54*=desc->size_scale_68;
    flags=desc->config_flags_08;
    if(flags&0x8000) {
        const f32 *frame;
        node->animation_elapsed_60=0.0f;
        node->animation_frame_index_64=0;
        if(desc->config_flags_08&0x80000) node->animation_frame_index_64=(s32)(advance_pseudorandom_state(0x20)%desc->animation_frame_count_c4);
        frame=(const f32 *)((const u8 *)desc+(u32)node->animation_frame_index_64*0x14+0xCC);
        node->uv_rectangle_40[0]=frame[0];
        node->uv_rectangle_40[1]=frame[1];
        node->uv_rectangle_40[2]=frame[2];
        node->uv_rectangle_40[3]=frame[3];
    } else if(flags&0x2000) {
        node->uv_rectangle_40[0]=desc->uv_rectangle_a8[0];
        node->uv_rectangle_40[1]=desc->uv_rectangle_a8[1];
        node->uv_rectangle_40[2]=desc->uv_rectangle_a8[2];
        node->uv_rectangle_40[3]=desc->uv_rectangle_a8[3];
    } else {
        node->uv_rectangle_40[0]=0.0f;
        node->uv_rectangle_40[1]=0.0f;
        node->uv_rectangle_40[2]=1.0f;
        node->uv_rectangle_40[3]=1.0f;
    }
    if((desc->config_flags_08&0x20000) && (advance_pseudorandom_state(1)&1)) {
        f32 value;
        node->flags_0c|=8;
        value=node->uv_rectangle_40[0];
        node->uv_rectangle_40[0]=node->uv_rectangle_40[2];
        node->uv_rectangle_40[2]=value;
    }
    if((desc->config_flags_08&0x40000) && (advance_pseudorandom_state(1)&1)) {
        f32 value;
        node->flags_0c|=0x10;
        value=node->uv_rectangle_40[1];
        node->uv_rectangle_40[1]=node->uv_rectangle_40[3];
        node->uv_rectangle_40[3]=value;
    }
}
