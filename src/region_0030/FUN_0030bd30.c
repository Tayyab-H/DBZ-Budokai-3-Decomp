#include "m2c_prelude.h"
typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderIconRecord RenderIconRecord;
typedef struct { s8 active; u8 reserved[3]; RenderRecordNode *icon, *glyph[3]; RenderIconRecord *tiles[8]; } DrawRow;
typedef struct { s8 active,icon,number; u8 misc[0x15]; s16 tile[8]; } Entry;
typedef struct { u8 reserved[0x1C]; void **glyphs; } MenuAssets;
typedef struct { u8 reserved[8];MenuAssets *assets;u8 *resource; } Renderer;
extern Renderer *D_00470994;

typedef struct { u8 prefix[0x10]; s16 count,selected,top; u8 gap[0x52]; DrawRow rows[8]; } MenuList;
extern u8 *D_00470704;extern s32 D_00470708,D_0047070C,D_00470238;
extern void set_resource_translation_context(u8 *,s32);
extern void FUN_0030bf10(void *);
extern RenderRecordNode *acquire_render_record_node(void *,f32);
extern void FUN_0030b130(const void *,DrawRow *,const Entry *);
/* Entries start after all eight physical rows, and scroll independently of that array. */
void FUN_0030bd30(MenuList *menu) {
    s16 first=menu->top;
    Renderer *renderer=D_00470994;
    const Entry *entry=(const Entry *)((const u8 *)menu+first*sizeof(Entry)+sizeof(*menu));
    u8 *context=renderer->resource;
    DrawRow *row;
    s32 i;
    s16 ones;
    u8 *row_cursor;
    s16 tens;
    D_00470704=context; D_0047070C=0x4000; D_00470708=0;
    set_resource_translation_context(context,0x4000);
    D_00470238=0;
    i=0; row_cursor=(u8 *)menu;
    do {
        row=(DrawRow *)(row_cursor+0x68);
        if(menu->top+i>=menu->count) {
            row->active=-1;
        } else {
            row->active=0;
            FUN_0030bf10(row);
            if(entry->active) {
                s32 number=entry->number;
                s32 icon_id=entry->icon+15;
                tens=(s16)(number/10);
                ones=(s16)(number-tens*10);
                row->icon=acquire_render_record_node(renderer->assets->glyphs[icon_id],0.0f);
                row->glyph[0]=acquire_render_record_node(renderer->assets->glyphs[115],0.0f);
                if(tens) row->glyph[1]=acquire_render_record_node(renderer->assets->glyphs[122+tens],0.0f);
                else row->glyph[1]=0;
                row->glyph[2]=acquire_render_record_node(renderer->assets->glyphs[122+ones],0.0f);
                FUN_0030b130(menu,row,entry);
            }
        }
        ++i; row_cursor+=sizeof(DrawRow); ++entry;
    } while(i<8);
}
