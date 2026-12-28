#include "m2c_prelude.h"

typedef struct RankHeader {
    s32 count, mode;
    f32 width, extent;
} RankHeader;
typedef struct RankIcon {
    s32 kind, conditional, resource;
} RankIcon;
typedef struct RankOwner {
    u8 prefix[8];
    s16 selected;
    u8 middle[0xE];
    s32 show_default;
} RankOwner;
typedef struct RankTimelines {
    u8 prefix[0x1C];
    void **item;
} RankTimelines;
typedef struct RankArchive {
    u8 prefix[0x14];
    u32 offset_table, first_id;
} RankArchive;
typedef struct RankRuntime {
    u8 prefix[0xDF0];
    s16 page;
    u8 middle[0x50];
    s16 profile;
    u8 middle2[2];
    s16 bank;
    u8 tail[0x90];
    RankArchive *archive;
    RankTimelines *timelines;
} RankRuntime;
typedef struct RankSprite {
    u8 prefix[0x10];
    s16 width, height;
} RankSprite;
typedef union RankRenderRecord {
    u128 aligned;
    struct {
        u8 prefix[0x18];
        s16 sprite_id;
        u8 middle[0xA];
        f32 y;
        u8 gap[8];
        f32 left, top, right, bottom;
        f32 min_u, min_v, max_u, max_v;
        u8 tail[0x10];
    } field;
} RankRenderRecord;

extern RankRuntime *D_0046FDFC;
extern const RankHeader D_0044F720[];
extern const RankIcon D_0044F810[];
extern const RankHeader *D_0046FE10[2];
extern const RankIcon **D_0046FE18[2];
extern const void *D_00470704;
extern u32 D_0047070C, D_00470708, D_00470238;
extern void set_resource_translation_context(u8 *, s32);
extern void push_render_state_record(const void *);
extern void pop_render_state_record(void);
extern void build_render_record_from_timeline(void *, void *, f32);
extern void render_record_if_active(void *);
extern s32 FUN_0021c460(s32);

static inline void build_rank_timeline(RankRuntime *runtime, RankRenderRecord *record, s32 index)
{
    push_render_state_record(0);
    build_render_record_from_timeline(runtime->timelines->item[index], record, 0.0f);
    pop_render_state_record();
}

static inline const RankHeader *find_rank_header(RankRuntime *runtime)
{
    return (*(s16 *)((u8 *)runtime+0xE42)==-1 && !*(s16 *)((u8 *)runtime+0xE46)) ? D_0044F720 : &D_0046FE10[*(s16 *)((u8 *)runtime+0xE46)][*(s16 *)((u8 *)runtime+0xDF0)];
}

static inline const RankIcon *find_rank_icons(RankRuntime *runtime)
{
    return (*(s16 *)((u8 *)runtime+0xE42)==-1 && !*(s16 *)((u8 *)runtime+0xE46)) ? D_0044F810 : D_0046FE18[*(s16 *)((u8 *)runtime+0xE46)][*(s16 *)((u8 *)runtime+0xDF0)];
}

static inline RankSprite *rank_archive_sprite(RankArchive *archive, s16 sprite_id)
{
    s32 glyph=sprite_id;
    const s32 *offsets=(const s32 *)(archive->offset_table+(u32)archive);
    return (RankSprite *)((u32)archive+(u32)offsets[(u32)glyph-archive->first_id]);
}

void FUN_00221950(RankOwner *owner)
{
    RankRenderRecord output;
    const RankIcon *icon;
    RankRuntime *runtime = D_0046FDFC;
    const RankHeader *header;
    f32 y;
    s32 index;
    header = find_rank_header(runtime);
    icon = find_rank_icons(runtime);
    {
        const void *archive = runtime->archive;
        D_00470704 = archive;
        D_0047070C = 0x04040000u;
        D_00470708 = 0;
        set_resource_translation_context((u8 *)archive, 0x04040000);
    }
    D_00470238 = 0;
    switch (header->mode) {
    case 0:
    {
        s32 profile = runtime->profile;
        if (profile == -1) {
            build_rank_timeline(runtime, &output, 7);
        } else {
            s32 variant = FUN_0021c460(profile) == 0 ? 2 : 3;
            build_rank_timeline(runtime, &output, variant);
        }
        break;
    }
    case 1:
        build_rank_timeline(runtime, &output, 4);
        break;
    case 2:
        build_rank_timeline(runtime, &output, 7);
        break;
    case 3:
        build_rank_timeline(runtime, &output, 5);
        break;
    case 4:
        build_rank_timeline(runtime, &output, 6);
        break;
    }
    output.field.y -= header->extent / 2.0f + output.field.top - 15.0f;
    render_record_if_active(&output);
    index = 0;
    y = 10.0f + (output.field.y + output.field.bottom);
    if (index < header->count) {
        const RankIcon *current_icon = icon;
        s32 timeline;
        do {
            s16 *sprite_id = &output.field.sprite_id;
            RankArchive *archive;
            RankSprite *sprite;
            f32 size;
            f32 *position = &output.field.y;
            f32 *bottom = &output.field.bottom;
            if (owner->selected==index) timeline=8;
            else timeline=10;
            build_rank_timeline(runtime, &output, timeline);
            if (current_icon->conditional == 1 && owner->show_default == 0)
                *sprite_id = 9;
            else
                *sprite_id = (s16)current_icon->resource;
            archive = runtime->archive;
            sprite = rank_archive_sprite(archive, *sprite_id);
            size = -((f32)sprite->width - 1.0f) / 2.0f;
            output.field.left = size;
            output.field.right = -size;
            size = -((f32)sprite->height - 1.0f) / 2.0f;
            output.field.top = size;
            size = -size;
            *bottom = size;
            *position = y + size;
            output.field.min_v = 0.5f;
            output.field.min_u = 0.5f;
            output.field.max_v = (f32)sprite->height - 0.5f;
            output.field.max_u = (f32)sprite->width - 0.5f;
            render_record_if_active(&output);
            ++index;
            ++current_icon;
            y = 8.0f + (*position + *bottom);
        } while (index < header->count);
    }
}
