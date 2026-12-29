#include "m2c_prelude.h"

typedef struct {
    u8 reserved[0x10];
    s32 tree_count;
    u32 tree_table;
    s32 record_count;
    u32 records;
    u32 pointer_table_20;
    u32 pointer_table_24;
} ResourceGraph;

extern s32 allocate_16byte_aligned_block(s32);
extern void *memset_001258f8(void *, s32, u32);
extern void relocate_resource_pointer_tree(s32, u8 *);

#define WORDS(value) ((u32 *)(value))

/* The retail scratch scan steps by two words; the writer steps by one. */
#define RELOCATE_COMPONENT(index, seen_start, seen_slot, relocate_fields) do { \
    u32 *reference = WORDS(*entry) + (index); \
    value = *reference; \
    if (value != 0) { \
        int fresh = 1; \
        *reference = base + value; \
        if (*(seen_start) != 0) { \
            u32 *scan; \
            u32 key; \
            scan = (seen_start); \
            key = WORDS(*entry)[(index)]; \
            do { \
                if (*scan == key) { \
                    fresh = 0; \
                    break; \
                } \
                scan += 2; \
            } while (*scan != 0); \
        } \
        if (fresh) { \
            u32 *object = WORDS(WORDS(*entry)[(index)]); \
            relocate_fields; \
            *(seen_slot) = (u32)object; \
        } \
    } \
} while (0)

#define RELOCATE_OTHER(index, seen_start, seen_slot, relocate_fields) do { \
    int fresh; \
    u32 *reference = WORDS(*entry) + (index); \
    value = *reference; \
    if (value != 0) { \
        *reference = base + value; \
        fresh = 1; \
        if (*(seen_start) != 0) { \
            u32 key = WORDS(*entry)[(index)]; \
            u32 *scan = (seen_start); \
            do { \
                if (*scan == key) { \
                    fresh = 0; \
                    break; \
                } \
                scan += 2; \
            } while (*scan != 0); \
        } \
        if (fresh) { \
            u32 *object = WORDS(WORDS(*entry)[(index)]); \
            relocate_fields; \
            *(seen_slot) = (u32)object; \
        } \
    } \
} while (0)

#define PAIR_IF(offset) do { \
    value = object[(offset) + 1]; \
    if (value != 0) { \
        object[(offset) + 1] = base + value; \
        value = object[(offset)]; \
        object[(offset)] = base + value; \
    } \
} while (0)

void relocate_resource_graph(void *resource_graph)
{
  u32 base = (u32) resource_graph;
  ResourceGraph *graph = (ResourceGraph *) resource_graph;
  u32 *entry_copy;
  u32 *seen4;
  u32 *seen8;
  u32 *seen_c;
  u32 *seen10;
  s32 index;
  u32 relocated;
  seen4 = (u32 *) ((u32) allocate_16byte_aligned_block(((u32) graph->record_count) << 2));
  seen8 = (u32 *) ((u32) allocate_16byte_aligned_block(((u32) graph->record_count) << 2));
  seen_c = (u32 *) ((u32) allocate_16byte_aligned_block(((u32) graph->record_count) << 2));
  seen10 = (u32 *) ((u32) allocate_16byte_aligned_block(((u32) graph->record_count) << 2));
  memset_001258f8(seen4, 0, ((u32) graph->record_count) << 2);
  memset_001258f8(seen8, 0, ((u32) graph->record_count) << 2);
  memset_001258f8(seen_c, 0, ((u32) graph->record_count) << 2);
  memset_001258f8(seen10, 0, ((u32) graph->record_count) << 2);
  relocated = graph->records;
  if (relocated != 0)
  {
    u32 *entry;
    u32 value;
    graph->records = base + relocated;
    index = 0;
    if (index < graph->record_count)
    {
      do
      {
        entry = &((u32 *) graph->records)[index];
        value = *entry;
        if (value != 0)
        {
          *entry = base + value;
          do
          {
            u32 *reference = ((u32 *) (*entry)) + 1;
            value = *reference;
            if (value != 0)
            {
              int fresh = 1;
              *reference = ((u32) resource_graph) + value;
              if (*seen4)
              {
                u32 *scan;
                u32 key;
                scan = seen4;
                key = ((u32 *) (*entry))[1];
                do
                {
                  if ((*scan) == key)
                  {
                    fresh = 0;
                    break;
                  }
                  scan += 2;
                }
                while ((*scan) != 0);
              }
              if (fresh)
              {
                u32 *object = (u32 *) ((u32 *) (*entry))[1];
                do
                {
                  value = object[4 + 1];
                  if (value != 0)
                  {
                    object[4 + 1] = base + value;
                    value = object[4];
                    object[4] = base + value;
                  }
                }
                while (0);
                do
                {
                  value = object[6 + 1];
                  if (value != 0)
                  {
                    object[6 + 1] = base + value;
                    value = object[6];
                    object[6] = base + value;
                  }
                }
                while (0);
                *(&seen4[index]) = (u32) object;
              }
            }
          }
          while (0);
          do
          {
            int fresh;
            u32 *reference = ((u32 *) (*entry)) + 2;
            value = *reference;
            if (value != 0)
            {
              fresh = base + value;
              *reference = fresh;
              fresh = 1;
              if ((*seen8) != 0)
              {
                u32 key = ((u32 *) (*entry))[2];
                u32 *scan = seen8;
                do
                {
                  if ((*scan) == ((u32 *) (*entry))[2])
                  {
                    fresh = 0;
                    break;
                  }
                  scan += 2;
                }
                while ((*scan) != 0);
              }
              if (fresh)
              {
                u32 *object = (u32 *) ((u32 *) (*entry))[2];
                do
                {
                  value = object[4 + 1];
                  if (value != 0)
                  {
                    object[4 + 1] = base + value;
                    value = object[4];
                    object[4] = base + value;
                  }
                }
                while (0);
                do
                {
                  value = object[6 + 1];
                  if (value != 0)
                  {
                    object[6 + 1] = base + value;
                    value = object[6];
                    object[6] = base + value;
                  }
                }
                while (0);
                *(&seen8[index]) = (u32) object;
              }
            }
          }
          while (0);
          do
          {
            int fresh;
            u32 *reference = ((u32 *) (*entry)) + 3;
            fresh = *reference;
            value = fresh;
            if (value != 0)
            {
              *reference = base + value;
              fresh = 1;
              if ((*seen_c) != 0)
              {
                u32 key = ((u32 *) (*entry))[3];
                u32 *scan = seen_c;
                do
                {
                  if ((*scan) == ((u32 *) (*entry))[3])
                  {
                    fresh = 0;
                    break;
                  }
                  scan += 2;
                }
                while ((*scan) != 0);
              }
              if (fresh)
              {
                u32 *object = (u32 *) ((u32 *) (*entry))[3];
                value = object[6 + 1];
                do
                {
                  value = object[6 + 1];
                  if (value != 0)
                  {
                    object[6 + 1] = base + value;
                    value = object[6];
                    object[6] = base + value;
                  }
                }
                while (0);
                do
                {
                  value = object[10 + 1];
                  if (value != 0)
                  {
                    object[10 + 1] = base + value;
                    value = object[10];
                    object[10] = base + value;
                  }
                }
                while (0);
                do
                {
                  value = object[8 + 1];
                  if (value != 0)
                  {
                    object[8 + 1] = base + value;
                    value = object[8];
                    object[8] = base + value;
                  }
                }
                while (0);
                *(&seen_c[index]) = (u32) object;
              }
            }
          }
          while (0);
          entry_copy = entry;
          do
          {
            int fresh;
            u32 *reference = ((u32 *) (*entry)) + 4;
            value = *reference;
            if (value != 0)
            {
              fresh = base + value;
              *reference = fresh;
              fresh = 1;
              if ((*seen10) != 0)
              {
                u32 key = ((u32 *) (*entry))[4];
                u32 *scan = seen10;
                do
                {
                  if ((*scan) == ((u32 *) (*entry_copy))[4])
                  {
                    fresh = 0;
                    break;
                  }
                  scan += 2;
                }
                while ((*scan) != 0);
              }
              if (fresh)
              {
                u32 *object = (u32 *) ((u32 *) (*entry))[4];
                value = object[3];
                object[3] = base + value;
                value = object[2];
                object[2] = base + value;
                ;
                *(&seen10[index]) = (u32) object;
              }
            }
          }
          while (0);
          {
            u32 *resource = ((u32 *) (*entry)) + 6;
            value = *resource;
            if (value != 0)
            {
              *resource = base + value;
            }
          }
        }
        ++index;
      }
      while (index < graph->record_count);
    }
  }
  relocated = graph->pointer_table_20;
  if (relocated != 0)
  {
    graph->pointer_table_20 = base + relocated;
    index = 0;
    if (index < graph->record_count)
    {
      do
      {
        u32 *entry = &((u32 *) graph->pointer_table_20)[index];
        relocated = *entry;
        if (relocated != 0)
        {
          *entry = base + relocated;
        }
        ++index;
      }
      while (index < graph->record_count);
    }
  }
  relocated = graph->pointer_table_24;
  if (relocated != 0)
  {
    graph->pointer_table_24 = base + relocated;
    index = 0;
    if (index < graph->record_count)
    {
      do
      {
        u32 *entry = &((u32 *) graph->pointer_table_24)[index];
        relocated = *entry;
        if (relocated != 0)
        {
          *entry = base + relocated;
        }
        ++index;
      }
      while (index < graph->record_count);
    }
  }
  relocated = graph->tree_table;
  if (relocated != 0)
  {
    graph->tree_table = base + relocated;
    index = 0;
    if (index < graph->tree_count)
    {
      do
      {
        u32 *entry = &((u32 *) graph->tree_table)[index];
        relocated = *entry;
        if (relocated != 0)
        {
          *entry = base + relocated;
          relocate_resource_pointer_tree((s32) base, (u8 *) (*entry));
        }
        ++index;
      }
      while (index < graph->tree_count);
    }
  }
}



