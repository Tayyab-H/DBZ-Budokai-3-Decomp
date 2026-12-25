#include "m2c_prelude.h"

typedef struct {
    u32 reg[2][16];
} ScriptOperandBanks;

u8 *resolve_script_operand_token_bank1(ScriptOperandBanks *ctx, u8 **pc)
{
    s32 token = **pc;
    u8 *operand;
    s32 offset;
    u32 addition, lo, base, result;
    *pc += 1;

    switch (token >> 4) {
    case 0:
        return (u8 *)&ctx->reg[1][token & 0xF];
    case 1:
        operand = *pc;
        *pc += 1;
        return (u8 *)(s32)*(s8 *)operand;
    case 2:
        operand = *pc;
        *pc += 2;
        { u32 low = operand[0]; u32 high = (u32)(s32)(s8)operand[1] << 8; return (u8 *)(low | high); }
    case 3:
        operand = *pc;
        *pc += 4;
        return (u8 *)((u32)operand[0] | ((u32)operand[1] << 8) |
                      ((u32)operand[2] << 16) | ((u32)operand[3] << 24));
    case 4:
        return (u8 *)ctx->reg[0][token & 0xF];
    case 5:
        offset = *(s8 *)*pc;
        *pc += 1;
        base = ctx->reg[0][token & 0xF]; base += offset; return (u8 *)base;
    case 6:
        operand = *pc;
        *pc += 2;
        { u32 low = operand[0]; u32 high = (u32)(s32)(s8)operand[1] << 8; addition = low | high; }
        base = ctx->reg[0][token & 0xF]; base += addition; return (u8 *)base;
    case 7:
        addition = ctx->reg[0][((s32)*(s8 *)*pc >> 4) & 0xF];
        *pc += 1;
        base = ctx->reg[0][token & 0xF]; base += addition; return (u8 *)base;
    }
    return 0;
}
