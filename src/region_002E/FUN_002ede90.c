#include "m2c_prelude.h"
typedef struct {u16 kind;u8 value;u8 pad03[0x1D];} GalleryEntry;
typedef struct {s8 available;u8 pad01[3];void *thumbnail,*separator,*tens,*ones,*label;u8 pad18[0x20];} GalleryTile;
typedef struct {u8 pad00[0x1C];void **models;} GalleryModelBank;
typedef struct {u8 pad00[0xC];s16 count;u8 pad0e[4];s16 offset;u8 pad14[0x18];s16 banner_index;u8 pad2e[0x4A];void *banner;GalleryTile tiles[8];GalleryModelBank *bank;u8 *translation;u8 *entries;} GalleryState;
extern u8 D_004B4B40[];
extern u8 *D_00470704;
extern s32 D_0047070C,D_00470708,D_00470238;
extern void set_resource_translation_context(u8 *,s32);
extern void FUN_002ee100(GalleryTile *);
extern void *acquire_render_record_node(const void *,f32);
extern void collect_render_node_graph(void *,s32);
static inline void *acquire_gallery_model(s32 model,GalleryModelBank *bank) {return acquire_render_record_node(bank->models[model],0.0f);}
void FUN_002ede90(GalleryState *state) {
    GalleryEntry *entry=(GalleryEntry *)(state->entries+state->offset*0x20+0xC8);
    u8 *translation=state->translation;
    GalleryTile *tile;
    s32 i;
    s16 ones;
    u8 *cursor;
    s16 tens;
    void *banner;
    D_00470704=translation;D_0047070C=0x4000;D_00470708=0;
    set_resource_translation_context(translation,0x4000);
    D_00470238=0;
    i=0;cursor=(u8 *)state;
    do {
        s32 index=state->offset+i;
        tile=(GalleryTile *)(cursor+0x7C);
        if(index>=state->count) tile->available=-1;
        else {
            u8 *base=D_004B4B40+state->offset;
            if(base[i+0x2B456]!=0) tile->available=1;
            else tile->available=0;
            FUN_002ee100(tile);
            tens=(s16)entry->value/10;
            ones=(s16)entry->value-tens*10;
            {s32 model=entry->kind+0xF;tile->thumbnail=acquire_render_record_node(state->bank->models[model],0.0f);}
            tile->separator=acquire_render_record_node(state->bank->models[0x73],0.0f);
            if(tens) tile->tens=acquire_render_record_node(state->bank->models[0x7A+tens],0.0f);
            else tile->tens=0;
            tile->ones=acquire_render_record_node(state->bank->models[0x7A+ones],0.0f);
            {s32 model=entry->kind+0x4B;tile->label=acquire_render_record_node(state->bank->models[model],0.0f);}
        }
        i++;cursor+=0x38;entry++;
    } while(i<8);
    if(state->banner) collect_render_node_graph(state->banner,1);
    if(state->banner_index==-1) {banner=0;goto store_banner;}
    {s32 model=state->banner_index+0x4B;banner=acquire_gallery_model(model,state->bank);}
store_banner:
    state->banner=banner;
}

