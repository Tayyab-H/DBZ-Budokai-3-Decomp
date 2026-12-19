#include "m2c_prelude.h"

/* The on-disc words are offsets from the AMG container. The pass changes
 * the very same words into EE pointers, before the registry marks it loaded. */
typedef union AmgAddress {
    u32 offset;
    u8 *pointer;
} AmgAddress;

typedef struct AmgSurfaceElement {
    u8 reserved_00[0x0C];
    AmgAddress payload;
    u8 reserved_10[0x10];
} AmgSurfaceElement;

typedef struct AmgIndexElement {
    u8 reserved_00[0x0C];
    AmgAddress payload;
} AmgIndexElement;

typedef struct AmgSubgroup {
    u32 reserved_00;
    s32 surface_count;
    AmgAddress surfaces;
    s32 index_count;
    AmgAddress indices;
    u8 reserved_14[0x0C];
} AmgSubgroup;

typedef struct AmgGroupTable {
    u8 reserved_00[0x0C];
    s32 subgroup_count;
} AmgGroupTable;

typedef struct AmgObjectAttachment {
    u32 reserved_00;
    AmgAddress optional_primary;
    AmgAddress group_table;
    AmgAddress optional_secondary;
} AmgObjectAttachment;

typedef struct AmgObject {
    u8 reserved_00[0x34];
    AmgAddress attachment;
    AmgAddress optional_data_38;
    AmgAddress optional_data_3c;
    AmgAddress optional_data_40;
    u32 reserved_44;
    u16 ordinal;
    u8 reserved_4a[6];
} AmgObject;

typedef struct AmgHeader {
    u8 reserved_00[0x10];
    s32 object_count;
    AmgAddress objects;
    u32 reserved_18;
    AmgAddress optional_data_1c;
} AmgHeader;

typedef char AmgAddressIsOneWord[sizeof(AmgAddress) == 4 ? 1 : -1];
typedef char AmgHeaderIs20[sizeof(AmgHeader) == 0x20 ? 1 : -1];
typedef char AmgObjectIs50[sizeof(AmgObject) == 0x50 ? 1 : -1];
typedef char AmgSubgroupIs20[sizeof(AmgSubgroup) == 0x20 ? 1 : -1];
typedef char AmgSurfaceIs20[sizeof(AmgSurfaceElement) == 0x20 ? 1 : -1];
typedef char AmgIndexIs10[sizeof(AmgIndexElement) == 0x10 ? 1 : -1];

void FUN_0012c540(u8 *buffer)
{
    AmgHeader *header = (AmgHeader *)buffer;
    AmgObject *objects;
    s32 i;

    if (header->object_count <= 0)
        return;
    if (!header->objects.offset)
        return;

    header->objects.pointer = buffer + header->objects.offset;
    objects = (AmgObject *)header->objects.pointer;
    if (header->optional_data_1c.offset)
        header->optional_data_1c.pointer = buffer + header->optional_data_1c.offset;

    for (i = 0; i < header->object_count; ++i) {
        objects[i].ordinal = (u16)i;
        if (objects[i].attachment.offset) {
            objects[i].attachment.pointer = buffer + objects[i].attachment.offset;
            if (((AmgObjectAttachment *)objects[i].attachment.pointer)->optional_primary.offset) {
                ((AmgObjectAttachment *)objects[i].attachment.pointer)->optional_primary.pointer =
                    buffer + ((AmgObjectAttachment *)objects[i].attachment.pointer)->optional_primary.offset;
            }
            if (((AmgObjectAttachment *)objects[i].attachment.pointer)->group_table.offset) {
                AmgSubgroup *subgroup;
                s32 group_index;

                ((AmgObjectAttachment *)objects[i].attachment.pointer)->group_table.pointer =
                    buffer + ((AmgObjectAttachment *)objects[i].attachment.pointer)->group_table.offset;
                subgroup = (AmgSubgroup *)
                    (((AmgObjectAttachment *)objects[i].attachment.pointer)->group_table.pointer + 0x10);
                for (group_index = 0;
                     group_index < ((AmgGroupTable *)((AmgObjectAttachment *)
                         objects[i].attachment.pointer)->group_table.pointer)->subgroup_count;
                     ++group_index, ++subgroup) {
                    if (subgroup->surfaces.offset) {
                        AmgSurfaceElement *surface;
                        s32 j;

                        subgroup->surfaces.pointer = buffer + subgroup->surfaces.offset;
                        surface = (AmgSurfaceElement *)subgroup->surfaces.pointer;
                        for (j = 0; j < subgroup->surface_count; ++j, ++surface)
                            surface->payload.pointer = buffer + surface->payload.offset;
                    } else {
                        subgroup->surfaces.pointer = (u8 *)&subgroup->surfaces;
                    }

                    if (subgroup->indices.offset) {
                        AmgIndexElement *index;
                        s32 j;

                        subgroup->indices.pointer = buffer + subgroup->indices.offset;
                        index = (AmgIndexElement *)subgroup->indices.pointer;
                        for (j = 0; j < subgroup->index_count; ++j, ++index)
                            index->payload.pointer = buffer + index->payload.offset;
                    } else {
                        subgroup->indices.pointer = (u8 *)&subgroup->indices;
                    }
                }
            }
            if (((AmgObjectAttachment *)objects[i].attachment.pointer)->optional_secondary.offset) {
                ((AmgObjectAttachment *)objects[i].attachment.pointer)->optional_secondary.pointer =
                    buffer + ((AmgObjectAttachment *)objects[i].attachment.pointer)->optional_secondary.offset;
            }
        }

        if (objects[i].optional_data_38.offset)
            objects[i].optional_data_38.pointer = buffer + objects[i].optional_data_38.offset;
        if (objects[i].optional_data_3c.offset)
            objects[i].optional_data_3c.pointer = buffer + objects[i].optional_data_3c.offset;
        if (objects[i].optional_data_40.offset)
            objects[i].optional_data_40.pointer = buffer + objects[i].optional_data_40.offset;
    }
}

