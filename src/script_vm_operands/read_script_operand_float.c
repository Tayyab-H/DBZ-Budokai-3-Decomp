#include "m2c_prelude.h"

typedef struct {
    u32 reg[16];
    f32 freg[16];
} ScriptOperandBanks;

typedef union {
    u32 word;
    f32 value;
} ScriptFloatBits;

inline static u32 read_script_target_word(const u8 *bytes)
{
    u32 a0;
    u32 v1;
    u32 v0;

    a0 = (u32)bytes[0] | ((u32)bytes[1] << 8);
    v1 = (u32)bytes[2] << 16 | a0;
    v0 = (u32)bytes[3] << 24 | v1;
    return v0;
}

f32 read_script_operand_float(ScriptOperandBanks *ctx, u8 **pc)
{
    s32 token = **pc;
    u32 value;
    s32 offset;
    u32 addition, base;
    ScriptFloatBits bits;
    *pc += 1;

    switch (token >> 4) {
    case 0:
        return ctx->freg[token & 0xF];
    case 1:
        value = (u32)*pc;
        *pc += 1;
        bits.word = (s32)*(s8 *)value;
        return bits.value;
    case 2:
        value = (u32)*pc;
        *pc += 2;
        { u32 low = ((u8 *)value)[0]; u32 high = (u32)(s32)(s8)((u8 *)value)[1] << 8; bits.word = low | high; }
        return bits.value;
    case 3:
        value = (u32)*pc;
        *pc += 4;
        break;
    case 4:
        value = ctx->reg[token & 0xF];
        break;
    case 5:
        offset = *(s8 *)*pc;
        *pc += 1;
        base = ctx->reg[token & 0xF]; base += offset; value = base;
        break;
    case 6:
        value = (u32)*pc;
        *pc += 2;
        { u32 low = ((u8 *)value)[0]; u32 high = (u32)(s32)(s8)((u8 *)value)[1] << 8; addition = low | high; }
        base = ctx->reg[token & 0xF]; base += addition; value = base;
        break;
    case 7:
        addition = ctx->reg[((s32)*(s8 *)*pc >> 4) & 0xF];
        *pc += 1;
        base = ctx->reg[token & 0xF]; base += addition; value = base;
        break;
    }
    bits.word = read_script_target_word((u8 *)value);
    return bits.value;
}
