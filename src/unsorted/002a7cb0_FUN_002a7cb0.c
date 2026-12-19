#include "m2c_prelude.h"
typedef struct RenderSource RenderSource;
typedef struct RenderNode RenderNode;
typedef struct tcb_record tcb_record;
struct tcb_record { u8 pad[0x1c]; void (*step)(tcb_record *); };
typedef struct { u8 pad[0x14]; RenderSource **nodes; } NodeBank;
typedef struct {
    u8 pad00[0xc]; u32 flags; u8 pad10[4]; u16 mode; u8 pad16[0x5e];
    NodeBank *bank; u8 *translation; u8 pad7c[4];
    RenderNode *left,*right;
    u8 pad88[8]; s32 left_index,right_index; f32 timer;
    u8 pad9c[0x88]; s32 sub_enabled; tcb_record *sub, *spare;
} Scene;
extern Scene *D_004708D0;
extern u8 *D_00470704;
extern s32 D_00470708,D_0047070C,D_00470238,D_004700A8;
extern const char D_0046EAA8[];
extern void begin_fade_decrement(s32,s32), set_resource_translation_context(u8 *,s32);
extern RenderNode *build_render_node_from_source(RenderSource *,f32);
extern tcb_record *register_tcb(void (*)(tcb_record *),void (*)(tcb_record *),u32,u32,u32,const char *);
extern void FUN_002a7160(void *);
extern void FUN_002a7b50(u8 *);
extern void FUN_002a75c0(void *);
void FUN_002a7cb0(u8 *task)
{
    tcb_record *record=(tcb_record *)task;
    Scene *scene=D_004708D0;
    s32 mode=scene->mode;
    u8 *translation;
    if (scene->flags & 1) {
        begin_fade_decrement(-1,0);
        scene->timer=0.0f;
        translation=scene->translation;
        D_00470704=translation;
        D_0047070C=0x870000;
        D_00470708=0;
        set_resource_translation_context(translation,0x870000);
        D_00470238=0;
        switch(mode) {
        case 0:
        case 4:
            scene->left_index=4; scene->right_index=5;
            scene->left=build_render_node_from_source(scene->bank->nodes[scene->left_index],0.0f);
            scene->right=build_render_node_from_source(scene->bank->nodes[scene->right_index],0.0f);
            scene=D_004708D0;
            if(scene) {
                scene->flags|=1;
                if(scene->sub_enabled>=0) {
                    scene->sub=register_tcb((void (*)(tcb_record *))FUN_002a7160,0,0x8000,0x4000,0,D_0046EAA8);
                    scene->spare=0;
                }
            }
            D_004700A8=mode+0x40000001;
            record->step=FUN_002a7b50==0?0:(void (*)(tcb_record *))FUN_002a7b50;
            break;
        case 1:
        case 5:
            scene->left_index=6; scene->right_index=7;
            scene->left=build_render_node_from_source(scene->bank->nodes[scene->left_index],0.0f);
            scene->right=build_render_node_from_source(scene->bank->nodes[scene->right_index],0.0f);
            scene=D_004708D0;
            if(scene) {
                scene->flags|=1;
                if(scene->sub_enabled>=0) {
                    scene->sub=register_tcb((void (*)(tcb_record *))FUN_002a7160,0,0x8000,0x4000,0,D_0046EAA8);
                    scene->spare=0;
                }
            }
            record->step=FUN_002a75c0==0?0:(void (*)(tcb_record *))FUN_002a75c0;
            D_004700A8=-1;
            break;
        case 2:
            scene->left_index=0; scene->right_index=1;
            scene->left=build_render_node_from_source(scene->bank->nodes[scene->left_index],0.0f);
            scene->right=build_render_node_from_source(scene->bank->nodes[scene->right_index],0.0f);
            D_004700A8=-1;
            record->step=FUN_002a7b50==0?0:(void (*)(tcb_record *))FUN_002a7b50;
            break;
        }
    }
}
