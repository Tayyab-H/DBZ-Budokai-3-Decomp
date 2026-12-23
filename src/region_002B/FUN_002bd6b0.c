#include "m2c_prelude.h"

typedef struct { u32 word[35]; } ResourceTable;
typedef struct {
    s8 mode, first, secondary, second;
    s8 option, flags[7];
    u32 scene_resource;
    s32 pending_state;
    const ResourceTable *resource_table;
    s32 conditions[7];
} SceneSettings;
typedef struct { u8 reserved[0x10]; f32 origin[3]; } PresetOrigin;
typedef struct { f32 x, y, z, w; } SourceVector;
typedef struct {
    s32 file[6];
    u8 reserved18[0x240];
    s32 character_context;
    u8 *resource_context;
    u8 reserved260[0x1C];
    s32 active, with_resources, mode;
    s32 category, first, secondary, second, option;
    s32 current[7], starting[7];
    u32 scene_resource;
    s32 pending_state;
    s32 conditions[7];
    ResourceTable resource_table;
    u8 reserved384[0x9C];
    s32 point_cap;
    u8 reserved424[0x18C];
} SetupScene;

extern SetupScene *D_00470910;
extern char D_0046EE20[];
extern const PresetOrigin D_00455920[];
extern const u16 D_00455D50[];
extern const s32 D_004553A0[];
extern u8 *allocate_pool_block(s32, u32, const char *, s32);
extern void release_pool_block(u8 *);
extern void *memset_001258f8(void *, s32, u32);
extern void release_character_resource_context(s32);
extern void set_render_source_vector(s32);
extern void FUN_002b6140(void);
extern void FUN_002f5760(void);
extern void FUN_0029e450(u8 *);
extern s32 FUN_002a8ca0(s32);
extern u8 *FUN_0029e9b0(s32, s32, s32, s32, s32, s32, s32);
extern s32 queue_file_read_by_id(s32, u32, s32);

#define COPY_RESOURCE_WORD(i) (resource_words[(i)] = resources->word[(i)])
void FUN_002bd6b0(const SceneSettings *settings, s32 mode)
{

    u32 *resource_words;
    const PresetOrigin *preset;
    s32 i, extra;
    s8 choice;
    const s32 *condition;

    if (D_00470910 != 0)
        release_pool_block((u8 *)D_00470910);
    D_00470910 = (SetupScene *)allocate_pool_block(0x5B0, 0, D_0046EE20, 0x288);
    memset_001258f8(D_00470910, 0, 0x5B0);
    D_00470910->mode = mode;
    D_00470910->active = 1;
    D_00470910->category = settings->mode;
    D_00470910->first = settings->first;
    D_00470910->secondary = settings->secondary;
    D_00470910->second = settings->second;
    D_00470910->option = settings->option;
    D_00470910->current[0] = settings->flags[0];
    D_00470910->starting[0] = settings->flags[0];
    D_00470910->current[1] = settings->flags[1];
    D_00470910->starting[1] = settings->flags[1];
    D_00470910->current[2] = settings->flags[2];
    D_00470910->starting[2] = settings->flags[2];
    D_00470910->current[3] = settings->flags[3];
    D_00470910->starting[3] = settings->flags[3];
    D_00470910->current[4] = settings->flags[4];
    D_00470910->starting[4] = settings->flags[4];
    D_00470910->current[5] = settings->flags[5];
    D_00470910->starting[5] = settings->flags[5];
    D_00470910->current[6] = settings->flags[6];
    D_00470910->starting[6] = settings->flags[6];
    D_00470910->scene_resource = settings->scene_resource;
    D_00470910->pending_state = settings->pending_state;
    D_00470910->point_cap = 100;
    if (settings->resource_table != 0) {
        const ResourceTable *resources = settings->resource_table;
        resource_words = D_00470910->resource_table.word;
        COPY_RESOURCE_WORD(0);
        COPY_RESOURCE_WORD(1);
        COPY_RESOURCE_WORD(2);
        COPY_RESOURCE_WORD(3);
        COPY_RESOURCE_WORD(4);
        COPY_RESOURCE_WORD(5);
        COPY_RESOURCE_WORD(6);
        COPY_RESOURCE_WORD(7);
        COPY_RESOURCE_WORD(8);
        COPY_RESOURCE_WORD(9);
        COPY_RESOURCE_WORD(10);
        COPY_RESOURCE_WORD(11);
        COPY_RESOURCE_WORD(12);
        COPY_RESOURCE_WORD(13);
        COPY_RESOURCE_WORD(14);
        COPY_RESOURCE_WORD(15);
        COPY_RESOURCE_WORD(16);
        COPY_RESOURCE_WORD(17);
        COPY_RESOURCE_WORD(18);
        COPY_RESOURCE_WORD(19);
        COPY_RESOURCE_WORD(20);
        COPY_RESOURCE_WORD(21);
        COPY_RESOURCE_WORD(22);
        COPY_RESOURCE_WORD(23);
        COPY_RESOURCE_WORD(24);
        COPY_RESOURCE_WORD(25);
        COPY_RESOURCE_WORD(26);
        COPY_RESOURCE_WORD(27);
        COPY_RESOURCE_WORD(28);
        COPY_RESOURCE_WORD(29);
        COPY_RESOURCE_WORD(30);
        COPY_RESOURCE_WORD(31);
        COPY_RESOURCE_WORD(32);
        COPY_RESOURCE_WORD(33);
        COPY_RESOURCE_WORD(34);
        D_00470910->with_resources = 1;
        extra = 0;
        condition = settings->conditions;
        i = 0;
        do {
            switch (*condition) {
            case 453: extra += 10; break;
            case 454: extra += 25; break;
            case 455: extra += 50; break;
            case 456: extra += 100; break;
            case -1: goto finished;
            }
            ++i;
            ++condition;
        } while (i < 7);
finished:
        D_00470910->point_cap += extra * (D_00455D50[D_00470910->starting[5]] + 100) / 100;
    }
    D_00470910->conditions[0] = settings->conditions[0];
    D_00470910->conditions[1] = settings->conditions[1];
    D_00470910->conditions[2] = settings->conditions[2];
    D_00470910->conditions[3] = settings->conditions[3];
    D_00470910->conditions[4] = settings->conditions[4];
    D_00470910->conditions[5] = settings->conditions[5];
    D_00470910->conditions[6] = settings->conditions[6];
    if (D_00470910->character_context != 0)
        release_character_resource_context(D_00470910->character_context);
    preset = &D_00455920[D_00470910->first];
    {
    SourceVector origin = {0};
    origin.x = preset->origin[0];
    origin.y = preset->origin[1];
    origin.z = preset->origin[2];
    set_render_source_vector((s32)&origin);
    }
    FUN_002b6140();
    FUN_002f5760();
    if (D_00470910->resource_context != 0)
        FUN_0029e450(D_00470910->resource_context);
    choice = settings->first;
    D_00470910->resource_context = FUN_0029e9b0(FUN_002a8ca0(choice),
                                               settings->second, settings->secondary, 4,
                                               D_004553A0[choice], -1, 0xEDD);
    if (D_00470910->with_resources != 0) {
        D_00470910->file[2] = queue_file_read_by_id(0x107DA, 0, 1);
        D_00470910->file[3] = queue_file_read_by_id(0x107DB, 0, 1);
        D_00470910->file[4] = queue_file_read_by_id(0x107E5, 0, 1);
        D_00470910->file[5] = queue_file_read_by_id(0x107E6, 0, 1);
    }
    D_00470910->file[0] = queue_file_read_by_id(0x107E9, 0, 1);
    D_00470910->file[1] = queue_file_read_by_id(0x107EA, 0, 1);
}
