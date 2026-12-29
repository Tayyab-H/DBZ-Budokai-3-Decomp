#include "m2c_prelude.h"
typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderGraphSourceNode RenderGraphSourceNode;
typedef struct CollectRenderNode CollectRenderNode;
typedef struct MenuRenderResources { u8 pad00[0x14]; const RenderGraphSourceNode **graph; } MenuRenderResources;
typedef union { s64 packed; s32 ids[2]; } AudioIds;
extern void FUN_00285d90(u8 *);
extern s32 FUN_0022bf80(RenderRecordNode *);
extern u32 advance_pseudorandom_state(s32);
extern void advance_render_animation_node(RenderRecordNode *,f32);
extern RenderRecordNode *build_render_node_from_source(const RenderGraphSourceNode *,f32);
extern void collect_render_node_graph(CollectRenderNode *,s32);
extern void collect_render_queue_records(u8 *);
extern s32 request_audio_resource_on_route(s32,u32,s32);
extern void set_audio_route_gain(s32,f32);
extern void set_audio_route_state(s32,s32);
extern void set_resource_translation_context(const void *,u32);
extern u8 D_0046B880[], D_0046B881[];
extern s64 D_00470040;
extern s32 D_00470238;
extern f32 D_004703BC;
extern u8 *D_00470704;
extern s32 D_00470708,D_0047070C;
extern f32 D_004E0618[];
#define I(o) (*(s32 *)(arg0+(o)))
#define B(o) (*(s8 *)(arg0+(o)))
#define U(o) (*(u8 *)(arg0+(o)))
#define F(o) (*(f32 *)(arg0+(o)))
void FUN_00285ef0(u8 *arg0) {
    RenderRecordNode *node;
    s32 choice;
    void *resource;
    u32 random;
    AudioIds table;
    u32 id;
    u32 route_mode;
    switch (B(0x266)) {
    case 0:
        return;
    case 1:
        if (U(0x262)==2 || U(0x262)==3) {
            F(0x280)-=D_004703BC;
            if (F(0x280)<=0.0f) {
                B(0x266)=2;
                B(0x267)=advance_pseudorandom_state(0x20)%3u;
                B(0x268)=0;
            }
        }
        return;
    case 2:
        resource=*(u8 **)(arg0+4);
        D_00470704=resource;
        D_0047070C=0x7000;
        D_00470708=0;
        set_resource_translation_context(resource,0x7000);
        D_00470238=0;
        if (*(CollectRenderNode **)(arg0+0x40)!=0) collect_render_node_graph(*(CollectRenderNode **)(arg0+0x40),1);
        choice=B(0x267);
        
        { MenuRenderResources *owner=*(MenuRenderResources **)arg0; u8 *table_base=D_0046B880; s32 offset=(s32)((u32)choice*3u); const RenderGraphSourceNode **graph=owner->graph; *(RenderRecordNode **)(arg0+0x40)=build_render_node_from_source(graph[table_base[offset]],0.0f); }
        F(0x280)=0.0f;
        B(0x266)=3;
        random=advance_pseudorandom_state(0x20)&1;
        resource = &table;
        ((AudioIds *)resource)->packed=D_00470040;
        route_mode=0x20000u;
        id=(u32)table.ids[random];
        I(0x288)=request_audio_resource_on_route(1,route_mode|id,0);
        set_audio_route_gain(I(0x288),D_004E0618[0]);
        set_audio_route_state(I(0x288),0);
        break;
    case 3:
    case 4:
        FUN_00285d90(arg0);
        break;
    case 5:
    case 6:
        node=*(RenderRecordNode **)(arg0+0x40);
        resource=*(u8 **)(arg0+4);
        D_00470704=resource;
        D_0047070C=0x7000;
        D_00470708=0;
        set_resource_translation_context(resource,0x7000);
        D_00470238=0;
        if (node) {
            if (FUN_0022bf80(node)==0xff) {
                if(B(0x268)==0) {
                    if(*(CollectRenderNode **)(arg0+0x40)!=0) collect_render_node_graph(*(CollectRenderNode **)(arg0+0x40),1);
                    choice=B(0x267);
                    
                    { MenuRenderResources *owner=*(MenuRenderResources **)arg0; u8 *table_base=D_0046B881; s32 offset=(s32)((u32)choice*3u); const RenderGraphSourceNode **graph=owner->graph; *(RenderRecordNode **)(arg0+0x40)=build_render_node_from_source(graph[table_base[offset]],0.0f); }
                }
                if(B(0x268)>=2) {
                    B(0x266)=1;
                    goto finished_record_case;
                }
            }
            advance_render_animation_node(node,1.0f);
            collect_render_queue_records((u8 *)node);
        }
    finished_record_case:
        return;
    }
    if(U(0x262)>=4) {
        if(U(0x262)==4) B(0x266)=5;
        else B(0x266)=6;
    }
}

