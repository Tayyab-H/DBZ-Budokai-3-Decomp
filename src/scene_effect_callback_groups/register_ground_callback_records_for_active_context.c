typedef signed int s32;
typedef unsigned char u8;
typedef signed char s8;
extern s32 D_0051CD14[];
extern s32 D_0051CD20[];
extern char D_004698D0[];
extern void FUN_001f3a60(void);
extern void FUN_001f3c10(void);
extern u8 *register_priority_ordered_record(s32, void *, void *, void (*)(void), void (*)(void));
typedef struct Inner { u8 pad[0x10]; s32 count; u8 pad2[8]; s8 *arr; } Inner;
void register_ground_callback_records_for_active_context(void)
{
 u8 *ctx;
 s32 i;
 u8 *entry;
 s32 offset;
 u8 *nested;
 u8 *record;
 s32 flags;
 Inner *v;
 s32 k;
 s8 *q;
 ctx = (u8 *)(*D_0051CD14 + *D_0051CD20 * 0x24);
 i = 0;
 if (i < *(s32 *)(*(u8 **)(ctx + 4) + 0x80)) {
 offset = 0;
 do {
 entry = *(u8 **)((u8 *)(*D_0051CD14 + *D_0051CD20 * 0x24) + 0xC) + offset;
 nested = *(u8 **)(entry + 4);
 { s32 j; u8 *p;
 j = 0;
 if (j < *(s32 *)(nested + 4)) {
 p = nested;
 do {
 *(s32 *)(p + 8) = 0;
 j++;
 p += 8;
 } while (j < *(s32 *)(nested + 4));
 }
 }
 record = register_priority_ordered_record(0x80000000, D_004698D0, entry, FUN_001f3a60, FUN_001f3c10);
 *(s32 *)(record + 0x20) &= ~0x10;
 *(s32 *)(record + 0x20) |= 0x10;
 v = **(Inner ***)(**(u8 ***)(entry + 4) + 0x1C);
 flags = 0;
 if (v != 0) {
 k = 0;
 if (k < v->count) {
 q = v->arr;
 do {
 if (*q == 0x58) flags |= 0x200;
 k++;
 q += 0x20;
 } while (k < v->count);
 }
 }
 *(s32 *)(record + 0x20) &= ~flags;
 *(s32 *)(record + 0x20) |= flags;
 i++;
 offset += 0x20;
 } while (i < *(s32 *)(*(u8 **)(ctx + 4) + 0x80));
 }
}
