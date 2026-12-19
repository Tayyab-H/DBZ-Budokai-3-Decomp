#include "m2c_prelude.h"
extern void FUN_002f4330(u8 *);
extern void FUN_002f44e0(u8 *);
extern void set_resource_translation_context(s32,s32);
extern void collect_render_node_graph(s32,s32);
extern s32 acquire_render_record_node(s32,f32);
extern s32 D_00470238,D_00470704,D_00470708,D_0047070C;
extern u8 *D_0047096C;
extern f32 D_004703BC;
void FUN_002f4780(u8 *task)
{
    u8 *node = *(u8 **)(task+0x30);
    FUN_002f4330(node);
    *(f32 *)(node+0x14) -= D_004703BC;
    if (*(f32 *)(node+0x14) <= 0.0f) {
        u8 *state;
        s32 context;
        u32 offset;
        u32 base;
        void (*callback)(u8 *);
        *(s16 *)(node+0xE) = 2;
        state = D_0047096C;
        switch (*(s16 *)(node+0xC)) {
        case 0:
        case 4:
        case 6:
            context=*(s32 *)(state+0x10);
            D_00470704=context;
            D_0047070C=0x5000;
            D_00470708=0;
            set_resource_translation_context(context,0x5000);
            D_00470238=0;
            if (*(s32 *)(node+8)!=0)
                collect_render_node_graph(*(s32 *)(node+8),1);
            base=*(u32 *)(*(u8 **)(state+0xC)+0x1C);
            offset=(u32)(*(s16 *)(node+0x10)+64)*4u;
            *(s32 *)(node+8)=acquire_render_record_node(*(s32 *)(base+offset),0.0f);
        }
        callback=&FUN_002f44e0;
        if (callback==0)
            callback=0;
        else
            callback=&FUN_002f44e0;
        *(void (**)(u8 *))(task+0x1C)=callback;
    }
}
