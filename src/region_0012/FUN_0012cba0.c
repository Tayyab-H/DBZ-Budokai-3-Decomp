#include "m2c_prelude.h"

typedef union AmoAddress {
    u32 offset;
    u8 *pointer;
} AmoAddress;

typedef struct AmoHeader {
    u8 prefix[0x10];
    s32 object_count;
    AmoAddress objects;
    s32 child_count;
    AmoAddress children;
    s32 row_count;
    AmoAddress optional_data;
} AmoHeader;

typedef struct AmoObject {
    u32 reserved_head;
    AmoAddress rows;
    AmoAddress optional_a;
    AmoAddress optional_b;
    AmoAddress optional_c;
    u8 reserved_tail[12];
} AmoObject;

typedef struct AmoRow {
    u8 reserved[8];
    AmoAddress optional_data;
    AmoAddress channels;
} AmoRow;

typedef struct AmoChannel {
    s32 kind;
    u32 reserved_head;
    AmoAddress data;
    u32 reserved_tail;
} AmoChannel;

typedef struct AmoLink {
    AmoAddress next;
    AmoAddress first;
    AmoAddress second;
} AmoLink;

typedef char AmoAddressSize[sizeof(AmoAddress) == 4 ? 1 : -1];
typedef char AmoHeaderSize[sizeof(AmoHeader) == 0x28 ? 1 : -1];
typedef char AmoObjectSize[sizeof(AmoObject) == 0x20 ? 1 : -1];
typedef char AmoRowSize[sizeof(AmoRow) == 0x10 ? 1 : -1];
typedef char AmoChannelSize[sizeof(AmoChannel) == 0x10 ? 1 : -1];
typedef char AmoLinkSize[sizeof(AmoLink) == 0xC ? 1 : -1];

extern s32 dispatch_registered_resource_format(u8 *buffer);

/* The loader replaces offsets relative to the AMO parent, then dispatches children. */
void FUN_0012cba0(u8 *buffer)
{
    AmoHeader *header = (AmoHeader *)buffer;
    s32 i;
    if (header->children.offset) {
        AmoAddress *child;
        header->children.pointer = buffer + header->children.offset;
        child = (AmoAddress *)header->children.pointer;
        for (i = 0; i < header->child_count; ++i, ++child) {
            child->pointer = buffer + child->offset;
            dispatch_registered_resource_format(child->pointer);
        }
    }
    if (header->objects.offset) {
        AmoObject *object;
        header->objects.pointer = buffer + header->objects.offset;
        object = (AmoObject *)header->objects.pointer;
        for (i = 0; i < header->object_count; ++i, ++object) {
            if (object->rows.offset) {
                AmoRow *row;
                s32 j;
                object->rows.pointer = buffer + object->rows.offset;
                row = (AmoRow *)object->rows.pointer;
                for (j = 0; j < header->row_count; ++j, ++row) {
                    if (row->optional_data.offset)
                        row->optional_data.pointer = buffer + row->optional_data.offset;
                    if (row->channels.offset) {
                        AmoChannel *channel;
                        AmoLink *link;
                        s32 k;
                        row->channels.pointer = buffer + row->channels.offset;
                        channel = (AmoChannel *)row->channels.pointer;
                        for (k = 0; k < 5; ++k, ++channel) {
                            if (channel->data.offset) {
                                channel->data.pointer = buffer + channel->data.offset;
                                link = (AmoLink *)channel->data.pointer;
                                if (channel->kind == 4) {
                                    while (link) {
                                        if (link->first.offset)
                                            link->first.pointer = buffer + link->first.offset;
                                        if (link->second.offset)
                                            link->second.pointer = buffer + link->second.offset;
                                        if (link->next.offset)
                                            link->next.pointer = buffer + link->next.offset;
                                        link = (AmoLink *)link->next.pointer;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (object->optional_a.offset)
                object->optional_a.pointer = buffer + object->optional_a.offset;
            if (object->optional_b.offset)
                object->optional_b.pointer = buffer + object->optional_b.offset;
            if (object->optional_c.offset)
                object->optional_c.pointer = buffer + object->optional_c.offset;
        }
    }
    if (header->optional_data.offset)
        header->optional_data.pointer = buffer + header->optional_data.offset;
}

