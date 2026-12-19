#include "m2c_prelude.h"
/* Draw the same atlas item in three passes; shade alpha is changed for the last two passes. */
enum { X, Y, Z };
typedef struct { u8 prefix[0x10]; s16 w,h; } Sprite;
typedef struct { u8 prefix[0x14]; u32 table_offset; } Atlas;
extern s32 update_gs_display_mode(s32);
extern void set_resource_translation_context(u8 *, s32);
extern void FUN_00136e80(u32, void *, s32, u64, u64);
extern void emit_transformed_render_vertex(const f32 *, const f32 *, const f32 *);
extern void flush_render_packet_batch(void);
void FUN_00305130(const f32 *center, f32 *tint, u8 *resource, s32 index, s32 translation) {
    f32 top[4],bottom[4],start_uv[4],end_uv[4];
    s32 old_mode=update_gs_display_mode(0);
    u8 *base=resource;
    const Atlas *atlas=(const Atlas *)resource;
    const u32 *table=(const u32 *)(base+atlas->table_offset);
    const Sprite *sprite=(const Sprite *)(base+table[index]);
    f32 *top_y=&top[Y], *bottom_y=&bottom[Y], *bottom_z=&bottom[Z];
    top[X]=center[X]-0.5f*(f32)sprite->w-0.5f;
    *top_y=center[Y]-0.5f*(f32)sprite->h-0.5f;
    top[Z]=center[Z];
    start_uv[X]=0.0f; start_uv[Y]=0.0f; start_uv[Z]=1.0f;
    bottom[X]=0.5f+(top[X]+(f32)sprite->w);
    *bottom_y=0.5f+(*top_y+(f32)sprite->h);
    *bottom_z=center[Z];
    end_uv[X]=(f32)sprite->w; end_uv[Y]=(f32)sprite->h; end_uv[Z]=1.0f;
    set_resource_translation_context(resource,translation);
    FUN_00136e80(0x40001826,0,index,0x44,
        0xaULL | ((u64)(sprite->w-1)<<14) | ((u64)(sprite->h-1)<<34));
    emit_transformed_render_vertex(top,tint,start_uv);
    emit_transformed_render_vertex(bottom,tint,end_uv);
    *top_y-=1.0f; *bottom_y-=1.0f; *bottom_z-=1.0f; tint[3]=0.25f;
    emit_transformed_render_vertex(top,tint,start_uv);
    emit_transformed_render_vertex(bottom,tint,end_uv);
    *top_y+=2.0f; *bottom_y+=2.0f; *bottom_z-=1.0f;
    emit_transformed_render_vertex(top,tint,start_uv);
    emit_transformed_render_vertex(bottom,tint,end_uv);
    flush_render_packet_batch();
    update_gs_display_mode(old_mode);
}
