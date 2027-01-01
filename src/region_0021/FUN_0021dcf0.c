#include "m2c_prelude.h"
#include <stddef.h>

typedef union { u128 alignment; f32 f[4]; } MenuColor;
typedef struct {
    u8 prefix[0x10];
    s16 width, height;
} MenuTile;
typedef struct {
    u8 prefix[0x14];
    u32 offsets;
    s32 first_id;
} MenuArchive;
typedef struct {
    u8 prefix[0x1C];
    void **tracks;
} MenuResources;
typedef struct {
    u8 prefix[0xE30];
    u32 flags;
    u8 gap[0xA4];
    const MenuArchive *archive;
    MenuResources *resources;
} MenuRuntime;
typedef struct {
    u8 prefix[4];
    s32 mode;
    u8 gap[2];
    s16 selected;
    u8 padding[0x10];
    f32 elapsed;
} MenuPayload;
typedef union {
    u128 alignment;
    struct {
        u8 prefix[0x18];
        s16 texture_id;
        u8 gap[0xA];
        f32 center_y;
        u8 gap2[8];
        f32 left, top, right, bottom;
        f32 u0, v0, u1, v1;
        u8 tail[0x10];
    } fields;
} MenuRecord;
typedef char MenuRenderLayout[(sizeof(MenuRecord)==0x60 &&
    offsetof(MenuRecord, fields.center_y)==0x24 &&
    offsetof(MenuRecord, fields.left)==0x30 &&
    offsetof(MenuRecord, fields.top)==0x34 &&
    offsetof(MenuRecord, fields.right)==0x38 &&
    offsetof(MenuRecord, fields.bottom)==0x3C &&
    offsetof(MenuRecord, fields.u0)==0x40 &&
    offsetof(MenuRecord, fields.v1)==0x4C)?1:-1];
typedef union { s64 packed; s32 id[2]; } MenuTileIds;

extern MenuRuntime *D_0046FDFC;
extern const MenuColor D_0044FA50;
extern MenuTileIds D_0046FE28;
extern const MenuArchive *D_00470704;
extern u32 D_0047070C, D_00470708, D_00470238;
extern void set_resource_translation_context(const void *, u32);
extern void push_render_state_record(s32);
extern void pop_render_state_record(void);
extern void build_render_record_from_timeline(void *, void *, f32);
extern void render_record_if_active(void *);
extern void emit_tiled_quad_packet(s32, const void *, s32, s32, s32, f32);
extern void FUN_0021d6c0(s32, f32, f32);
extern void FUN_00224480(void *);

static inline const MenuTile *menu_tile(const MenuArchive *archive, s32 id)
{
    s32 first_id=archive->first_id;
    u32 offsets=archive->offsets;
    s32 index=id-first_id;
    const s32 *table=(const s32 *)(offsets+(u32)archive);
    return (const MenuTile *)((u32)archive+(u32)table[index]);
}

static inline void draw_menu_overlay(void *payload, f32 alpha)
{
    MenuColor color = D_0044FA50;
    color.f[3] *= alpha;
    emit_tiled_quad_packet(0x902, &color, -1, 0x44, 0, 0.0f);
    FUN_00224480(payload);
}

void FUN_0021dcf0(void *payload)
{
    MenuRecord record;
    const MenuPayload *menu = payload;
    MenuRuntime *runtime = D_0046FDFC;
    const MenuArchive *archive;
    s32 id;
    s32 i;
    s32 track_index;
    const s32 *tile_id;
    f32 *center;
    s32 measure_index;
    f32 y0;
    MenuTileIds tiles;
    f32 y1;
    f32 width;
    f32 x0;
    f32 x1;
    f32 height;
    const MenuArchive *measure_archive;
    const s32 *scan_id;
    f32 *top;
    f32 *bottom;

    tiles=D_0046FE28;
    archive = runtime->archive;
    D_00470704 = archive;
    D_0047070C = 0x04040000;
    D_00470708 = 0;
    set_resource_translation_context(archive, 0x04040000);
    D_00470238 = 0;
    push_render_state_record(0);
    build_render_record_from_timeline(runtime->resources->tracks[6], &record, 0.0f);
    pop_render_state_record();

    x0 = record.fields.left;
    x1 = record.fields.right;
    width = x1 - x0;
    if (width < 0.0f)
        width = -x1 - x0;
    top = &record.fields.top;
    bottom = &record.fields.bottom;
    y0 = *top;
    y1 = *bottom;
    height = y1 - y0;
    height = height < 0.0f ? -y1 - y0 : height;

    measure_index = 0;
    goto begin_measurement;
measure_tiles:
    for (; measure_index < 2; ) {
        s32 first;
        u32 offsets;
        s32 id;
        const MenuTile *tile;
        s32 index;
        id=*scan_id;
        first=measure_archive->first_id;
        offsets=measure_archive->offsets;
        index=id-first;
        offsets+=(u32)measure_archive;
        tile=(const MenuTile *)((u32)measure_archive+*(const u32 *)(offsets+(u32)index*4));
        if (tile != 0) {
            f32 tile_width = (f32)tile->width;
            if (width < tile_width)
                width = tile_width;
            height += (f32)tile->height;
        }
        ++scan_id;
        ++measure_index;
    }

    height += 48.0f;
    width += 30.0f;
    switch (menu->mode) {
    case 3: {
        f32 scale = menu->elapsed / 8.0f;
        height *= scale;
        width *= scale;
        FUN_0021d6c0(0, width, height);
        if (runtime->flags & 2)
            draw_menu_overlay(payload, 1.0f);
        break;
    }
    case 4: {
        FUN_0021d6c0(0, width, height);
        push_render_state_record(0);
        build_render_record_from_timeline(runtime->resources->tracks[6], &record, 0.0f);
        pop_render_state_record();
        center = &record.fields.center_y;
        *center -= (height / 2.0f + *top) - 10.0f;
        render_record_if_active(&record);
        height = 10.0f + (*center + *bottom);
        for (i = 0; i < 2; ++i, ++tile_id) {
            const MenuTile *tile;
            f32 half_extent;
            track_index=10;
            if(menu->selected==i) track_index=8;
            id=*tile_id;

            push_render_state_record(0);
            build_render_record_from_timeline(runtime->resources->tracks[track_index], &record, 0.0f);
            pop_render_state_record();
            record.fields.texture_id = (s16)id;
            tile = menu_tile(runtime->archive, id);
            half_extent = -((f32)tile->width - 1.0f) / 2.0f;
            record.fields.left = half_extent;
            record.fields.right = -half_extent;
            half_extent = -((f32)tile->height - 1.0f) / 2.0f;
            *top = half_extent;
            *bottom = -half_extent;
            *center = height + *bottom;
            record.fields.v0 = 0.5f;
            record.fields.u0 = 0.5f;
            record.fields.v1 = (f32)tile->height - 0.5f;
            record.fields.u1 = (f32)tile->width - 0.5f;
            render_record_if_active(&record);
            height = 8.0f + (*center + *bottom);
        }
        if (runtime->flags & 2)
            draw_menu_overlay(payload, 1.0f);
        break;
    }
    case 5: {
        f32 scale = (8.0f - menu->elapsed) / 8.0f;
        height *= scale;
        width *= scale;
        FUN_0021d6c0(0, width, height);
        if (runtime->flags & 2)
            draw_menu_overlay(payload, 1.0f);
        break;
    }
    }
    return;
begin_measurement:
    measure_archive = runtime->archive;
    tile_id = tiles.id;
    scan_id = tile_id;
    goto measure_tiles;
}
