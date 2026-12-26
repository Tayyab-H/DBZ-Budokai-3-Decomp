#include "m2c_prelude.h"
#include "vu_matrix_state.h"
#include <stddef.h>
typedef struct RenderRecordNode RenderRecordNode;
typedef struct PanelRenderOwner {
    void *bank;
    u8 *resource;
    u8 pad08[4];
    u8 *view_resource;
    RenderRecordNode *background;
    RenderRecordNode *panels[12];
    RenderRecordNode *pair44[2];
    RenderRecordNode *pair4C[2];
    RenderRecordNode *lead,*overlay,*items[7],*marker,*footer;
    RenderRecordNode *pair80[2];
    RenderRecordNode *caption;
    void *transform;
} PanelRenderOwner;
typedef char check80[(offsetof(PanelRenderOwner,pair80)==0x80)?1:-1];
typedef char check8C[(offsetof(PanelRenderOwner,transform)==0x8C)?1:-1];
extern void FUN_0012f2c0(void);
extern void FUN_00266390(PanelRenderOwner *);
extern void advance_render_animation_node(RenderRecordNode *,f32);
extern void begin_render_packet_frame(void);
extern void collect_render_queue_records(u8 *);
extern void configure_view_projection_state(void *,f32,f32);
extern void flush_render_queue_records(void);
extern void process_transform_matrix_descriptor(void *);
extern void set_resource_translation_context(u8 *,s32);
extern void transform_four_vectors_with_two_global_matrices(const void *);
extern u8 D_003F0800[],D_0047CA40[];
extern f32 D_00470004,D_00470008,D_0047000C,D_00470010,D_00470014;
extern s32 D_00470238,D_00470708,D_0047070C;
extern u8 *D_00470704;
extern f32 D_00495758[];
static inline void queue_node(RenderRecordNode *node)
{
    if(node) {
        advance_render_animation_node(node,1.0f);
        collect_render_queue_records((u8 *)node);
    }
}
void FUN_00267090(PanelRenderOwner *owner)
{
    f32 time,scale;
    f32 one=1.0f;
    u8 *resource;
    RenderRecordNode *first,*second;
    begin_render_packet_frame();
    time=*D_00495758+D_00470014;
    *D_00495758=time;
    if(!(time<=one)) {
        *D_00495758=time-one;
    } else if(time<0.0f) {
        *D_00495758=time+one;
    }
    set_resource_translation_context(owner->view_resource,0x2000);
    configure_view_projection_state(D_0047CA40,400.0f,400.0f);
    transform_four_vectors_with_two_global_matrices(D_003F0800);
    push_vu_register_state(D_003F0800);
    compose_vu_translation_from_three_axes(D_00470004,D_00470008,D_0047000C);
    scale=D_00470010;
    scale_active_vu_matrix_xyz_from_scalars(scale,scale,scale);
    process_transform_matrix_descriptor(owner->transform);
    pop_vu_register_states(1);
    resource=owner->resource;
    D_00470704=resource;
    D_0047070C=0x1000;
    D_00470708=0;
    set_resource_translation_context(resource,0x1000);
    D_00470238=0;
    {RenderRecordNode *panel;
    u8 *cursor=(u8 *)owner->background;
    s32 i;
    queue_node((RenderRecordNode *)cursor);
    i=0;
    cursor=(u8 *)owner;
    do {
        panel=*(RenderRecordNode **)(cursor+0x14);
        queue_node(panel);
        ++i;
        cursor+=4;
    } while(i<12);}
    first=owner->pair80[0]; second=owner->pair80[1];
    queue_node(first); queue_node(second);
    first=owner->pair44[0]; second=owner->pair44[1];
    queue_node(first); queue_node(second);
    first=owner->pair4C[0]; second=owner->pair4C[1];
    queue_node(first); queue_node(second);
    FUN_00266390(owner);
    flush_render_queue_records();
    FUN_0012f2c0();
}
