#include "m2c_prelude.h"
#include "format_dispatch_registry.h"

typedef struct MddResourceNode MddResourceNode;
typedef struct MddResourceBlock {
    u8 opaque_00[4];
    s32 object_count;
    s32 nested_count;
    s32 record_20_count;
    s32 record_30_count;
    u8 opaque_14[8];
    u32 format_offset;
    u32 object_offsets;
    u32 nested_offsets;
    u32 record_20_table;
    u32 record_30_table;
    u32 optional_tail;
} MddResourceBlock;
typedef struct {
    u8 opaque_00[0x90];
    s32 nested_count;
    s32 first_20_count;
    s32 first_30_count;
    s32 second_20_count;
    s32 second_30_count;
    u32 format_offset;
    u32 nested_offsets;
    u32 first_20_table;
    u32 first_30_table;
    u32 second_20_table;
    u32 second_30_table;
    u32 first_node;
    u32 optional_c0;
    u32 second_node;
    u32 optional_c8;
    u32 third_node;
    u32 optional_d0;
    s32 format_count;
    u32 format_offsets;
} MddResourceObject;
typedef struct {
    s32 first_count;
    s32 second_count;
    u32 format_offset;
    u32 first_table;
    u32 second_table;
} MddNestedRecord;
typedef struct {
    u32 opaque_00;
    u32 format_offset;
    u32 data_offset;
    u32 opaque_0c;
} MddFormatRecord;
typedef struct { u32 pointer[5]; u8 opaque_14[0xC]; } MddRecord20;
typedef struct { u32 pointer[8]; u8 opaque_20[0x10]; } MddRecord30;

extern void relocate_mdd_resource_node(MddResourceNode *, const void *);

#define ADDRESS(type, value) ((type *)(u32)(value))
#define REL(field) do { if ((field) != 0) { (field) = (u32)(base + (field)); } } while (0)
#define FORMAT(field) do { \
    if ((field) != 0) { \
        (field) = (u32)(base + (field)); \
        dispatch_registered_resource_format(ADDRESS(void, field)); \
    } \
} while (0)
#define NODE(field) do { \
    if ((field) != 0) { \
        (field) = (u32)(base + (field)); \
        relocate_mdd_resource_node(ADDRESS(MddResourceNode, field), ADDRESS(void, base)); \
    } \
} while (0)
#define NESTED_TABLE(table, count) do { \
    if ((table) != 0) { \
        MddFormatRecord *entry; \
        s32 index; \
        (table) = (u32)(base + (table)); \
        entry = ADDRESS(MddFormatRecord, table); \
        index = 0; \
        if (index < (count)) { \
            do { \
                entry->format_offset = (u32)(base + entry->format_offset); \
                dispatch_registered_resource_format(ADDRESS(void, entry->format_offset)); \
                entry->data_offset = (u32)(base + entry->data_offset); \
                ++index; \
                ++entry; \
            } while (index < (count)); \
        } \
    } \
} while (0)
#define NESTED_FIRST(table, count) do { \
    if ((table) != 0) { \
        s32 index; \
        MddFormatRecord *entry; \
        (table) = (u32)(base + (table)); \
        entry = ADDRESS(MddFormatRecord, table); \
        index = 0; \
        if (index < (count)) { \
            do { \
                entry->format_offset = (u32)(base + entry->format_offset); \
                dispatch_registered_resource_format(ADDRESS(void, entry->format_offset)); \
                entry->data_offset = (u32)(base + entry->data_offset); \
                ++index; \
                ++entry; \
            } while (index < (count)); \
        } \
    } \
} while (0)
#define NESTED(record) do { \
    (record)->format_offset = (u32)(base + (record)->format_offset); \
    dispatch_registered_resource_format(ADDRESS(void, (record)->format_offset)); \
    NESTED_FIRST((record)->first_table, (record)->first_count); \
    NESTED_TABLE((record)->second_table, (record)->second_count); \
} while (0)
#define NESTED_BLOCK_TABLE(table, count) do { \
    if ((table) != 0) { \
        MddFormatRecord *entry; \
        (table) = (u32)(base + (table)); \
        entry = ADDRESS(MddFormatRecord, table); \
        counts.inner = 0; \
        if (counts.inner < (count)) { \
            do { \
                entry->format_offset = (u32)(base + entry->format_offset); \
                dispatch_registered_resource_format(ADDRESS(void, entry->format_offset)); \
                entry->data_offset = (u32)(base + entry->data_offset); \
                ++counts.inner; \
                ++entry; \
            } while (counts.inner < (count)); \
        } \
    } \
} while (0)
#define NESTED_BLOCK(record) do { \
    (record)->format_offset = (u32)(base + (record)->format_offset); \
    dispatch_registered_resource_format(ADDRESS(void, (record)->format_offset)); \
    NESTED_BLOCK_TABLE((record)->first_table, (record)->first_count); \
    NESTED_BLOCK_TABLE((record)->second_table, (record)->second_count); \
} while (0)
#define FIXED_SLOT(type, field, off, word) do { \
    u32 *p = &ADDRESS(type, (field) + (off))->pointer[(word)]; \
    *p = (u32)(base + *p); \
} while (0)
#define RECORD_WORDS5(type, table, off) \
    FIXED_SLOT(type, table, off, 0); \
    FIXED_SLOT(type, table, off, 1); \
    FIXED_SLOT(type, table, off, 2); \
    FIXED_SLOT(type, table, off, 3); \
    FIXED_SLOT(type, table, off, 4)
#define RECORD_WORDS8(type, table, off) \
    RECORD_WORDS5(type, table, off); \
    FIXED_SLOT(type, table, off, 5); \
    FIXED_SLOT(type, table, off, 6); \
    FIXED_SLOT(type, table, off, 7)
#define FIXED_TABLE(table, count, type, edit) do { \
    if ((table) != 0) { \
        u32 offset; \
        s32 index; \
        (table) = (u32)(base + (table)); \
        index = 0; \
        if (index < (count)) { \
            offset = 0; \
            do { \
                ++index; \
                edit(type, table, offset); \
                offset += sizeof(type); \
            } while (index < (count)); \
        } \
    } \
} while (0)

#define FIXED_BLOCK_TABLE(table, count, type, edit) do { \
    if ((table) != 0) { \
        u32 offset; \
        s32 index; \
        (table) = (u32)base + (table); \
        index = 0; \
        if (index < (count)) { \
            offset = 0; \
            do { \
                ++index; \
                edit(type, table, offset); \
                offset += sizeof(type); \
            } while (index < (count)); \
        } \
    } \
} while (0)

void relocate_mdd_resource_block(void * raw)
{
    MddResourceBlock *block = (MddResourceBlock *)raw;
    u8 *base = (u8 *)raw;

    FORMAT(block->format_offset);
    if (block->object_offsets != 0) {
        u32 *objects;
        s32 i;
        u32 *nested;
        s32 j;
        MddResourceObject *object;
        block->object_offsets = (u32)(base + block->object_offsets);
        objects = ADDRESS(u32, block->object_offsets);
        i = 0;
        if (i < block->object_count) {
            do {

                *objects = (u32)(base + *objects);
                object = ADDRESS(MddResourceObject, *objects);
                FORMAT(object->format_offset);
                if (object->nested_offsets != 0) {

                    object->nested_offsets = (u32)(base + object->nested_offsets);
                    nested = ADDRESS(u32, object->nested_offsets);
                    j = 0;
                    if (j < object->nested_count) {
                        do {
                            MddNestedRecord *record;
                            *nested = (u32)(base + *nested);
                            record = ADDRESS(MddNestedRecord, *nested);
                            NESTED(record);
                            ++j;
                            ++nested;
                        } while (j < object->nested_count);
                    }
                }

                FIXED_TABLE(object->first_20_table, object->first_20_count, MddRecord20, RECORD_WORDS5);
                FIXED_TABLE(object->first_30_table, object->first_30_count, MddRecord30, RECORD_WORDS8);
                FIXED_TABLE(object->second_20_table, object->second_20_count, MddRecord20, RECORD_WORDS5);
                FIXED_TABLE(object->second_30_table, object->second_30_count, MddRecord30, RECORD_WORDS8);

                NODE(object->first_node);
                REL(object->optional_c0);
                NODE(object->second_node);
                REL(object->optional_c8);
                NODE(object->third_node);
                REL(object->optional_d0);

                if (object->format_offsets != 0) {
                    u32 offset;
                    s32 k;
                    object->format_offsets = (u32)(base + object->format_offsets);
                    k = 0;
                    if (k < object->format_count) {
                        offset = 0;
                        do {
                            u32 *format_entry = ADDRESS(u32, object->format_offsets + offset);
                            *format_entry = (u32)(base + *format_entry);
                            dispatch_registered_resource_format(ADDRESS(void, *ADDRESS(u32, object->format_offsets + offset)));
                            ++k;
                            offset += 4;
                        } while (k < object->format_count);
                    }
                }
                ++i;
                ++objects;
            } while (i < block->object_count);
        }
    }

    if (block->nested_offsets != 0) {
        struct { s32 outer, inner; } counts;
        u32 *nested;
        block->nested_offsets = (u32)(base + block->nested_offsets);
        nested = ADDRESS(u32, block->nested_offsets);
        counts.outer = 0;
        if (counts.outer < block->nested_count) {
            do {
                MddNestedRecord *record;
                *nested = (u32)(base + *nested);
                record = ADDRESS(MddNestedRecord, *nested);
                NESTED_BLOCK(record);
                ++counts.outer;
                ++nested;
            } while (counts.outer < block->nested_count);
        }
    }

    FIXED_BLOCK_TABLE(block->record_20_table, block->record_20_count, MddRecord20, RECORD_WORDS5);
    FIXED_BLOCK_TABLE(block->record_30_table, block->record_30_count, MddRecord30, RECORD_WORDS8);
    REL(block->optional_tail);
}
