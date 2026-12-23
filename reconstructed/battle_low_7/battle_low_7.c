#include "battle_low_7.h"

static const struct px_pokemon_api *mem(const struct px_battle_low_7_api *api)
{
    return api->base->memory;
}

static uint32_t load8(uint32_t a, const struct px_battle_low_7_api *api)
{
    return mem(api)->load8(mem(api)->user, a);
}

static uint32_t load16(uint32_t a, const struct px_battle_low_7_api *api)
{
    return mem(api)->load16(mem(api)->user, a);
}

static uint32_t load32(uint32_t a, const struct px_battle_low_7_api *api)
{
    return mem(api)->load32(mem(api)->user, a);
}

static void store8(uint32_t a, uint32_t v, const struct px_battle_low_7_api *api)
{
    mem(api)->store8(mem(api)->user, a, (uint8_t)v);
}

static void store16(uint32_t a, uint32_t v, const struct px_battle_low_7_api *api)
{
    mem(api)->store16(mem(api)->user, a, (uint16_t)v);
}

static void store32(uint32_t a, uint32_t v, const struct px_battle_low_7_api *api)
{
    mem(api)->store32(mem(api)->user, a, v);
}

static uint32_t call(const struct px_battle_low_7_api *api, uint32_t target, uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    return api->base->call(api->base->user, target, a, b, c, d);
}

static void trap(const struct px_battle_low_7_api *api)
{
    api->abort(api->base->user);
}

/* The battler the first argument word names: an entry of the table at ctx+8, with the original's two traps. */
static uint32_t battler(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api)
{
    const uint32_t id = load32(args, api) & 0xff;
    const uint32_t table = load32(ctx + 8, api);
    if (id >= 0x18) trap(api);
    const uint32_t slot = table + 4 * id + 0x84;
    if (load32(slot, api) == 0) trap(api);
    return load32(slot, api);
}

/* A battler record holds a run of 14-byte entries from +0x116 (the index is a byte; the original checks it only where noted). */
static uint32_t entry(uint32_t p, uint32_t index)
{
    return p + 0x116 + 14 * index;
}

/* Clears slots 1 to 5 of the words from +0x20 and the bytes from +0xb5 (and slot 2's word +0x40 and byte +0xbd) when the
 * index (second argument's low halfword) is below 6, then sets slot 'index' to the third argument and clears its byte. */
uint32_t px_battle_command_10808584(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t index = load32(args + 4, api) & 0xffff;
    const uint32_t value = load32(args + 8, api);
    if (index < 6) {
        for (uint32_t i = 1; i < 6; ++i) {
            store32(p + 0x1c + 4 * i, 0, api);
            store8(p + 0xb4 + i, 0, api);
            if (i == 2) {
                store32(p + 0x40, 0, api);
                store8(p + 0xbd, 0, api);
            }
        }
    }
    store32(p + 0x1c + 4 * index, value, api);
    store8(p + 0xb4 + index, 0, api);
    return 1;
}

/* 108714fc on the battler for the seven argument words after the first (their low bytes, with the numbers 1 to 7); the
 * ninth word's low byte goes to +0x155 when it is at most 3. */
uint32_t px_battle_command_10808c24(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    for (uint32_t k = 1; k <= 7; ++k) call(api, 0x108714fc, p, k, load32(args + 4 * k, api) & 0xff, 0);
    const uint32_t last = load32(args + 0x20, api) & 0xff;
    if (last <= 3) store8(p + 0x155, last, api);
    return 1;
}

/* Entry (second argument's low byte) of the battler: if its byte +0xb has no high nibble it gets the nibble 1 and the byte
 * +0x156 of the battler counts up; the low nibble of +0xb becomes 1; with +0xc set, byte +5 takes the byte +0xb (the
 * original merges the nibbles of the two, which gives exactly that). */
uint32_t px_battle_command_10808d18(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t e = entry(p, load32(args + 4, api) & 0xff);
    const uint32_t b = load8(e + 0xb, api);
    if ((b & 0xf0) == 0) {
        store8(e + 0xb, (b & ~0xf0u) | 0x10, api);
        store8(p + 0x156, load8(p + 0x156, api) + 1, api);
    }
    const uint32_t c = (load8(e + 0xb, api) & ~0xfu) | 1;
    const uint32_t flag = load8(e + 0xc, api);
    store8(e + 0xb, c, api);
    if (flag != 0) store8(e + 5, c, api);
    return 1;
}

/* 1082aea4 on the battler named by the second argument and the first. */
uint32_t px_battle_command_1080afdc(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api)
{
    const uint32_t first = battler(ctx, args, api);
    const uint32_t second = battler(ctx, args + 4, api);
    call(api, 0x1082aea4, second, first, 0, 0);
    return 1;
}

/* Entry index (second argument's low byte, trap from 4) gets the third argument's low byte added to its byte +2, capped
 * at its byte +3; with its byte +0xc set the byte +8 takes the result. */
uint32_t px_battle_command_1080b0fc(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t index = load32(args + 4, api) & 0xff;
    const uint32_t amount = load32(args + 8, api) & 0xff;
    if (index >= 4) trap(api);
    const uint32_t e = entry(p, index);
    const uint32_t limit = load8(e + 3, api);
    uint32_t value = (load8(e + 2, api) + amount) & 0xff;
    store8(e + 2, value, api);
    if (value > limit) store8(e + 2, limit, api);
    if (load8(e + 0xc, api) != 0) store8(e + 8, load8(e + 2, api), api);
    return 1;
}

/* Byte +0x155 moves by the second argument (a signed word): up, capped at 3 (and only below 3 to begin with), or down to a
 * floor of 0 (and only from above 0). */
uint32_t px_battle_command_1080c244(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t word = load32(args + 4, api);
    const uint32_t current = load8(p + 0x155, api);
    if ((int32_t)word > 0) {
        if (current < 3) {
            const uint32_t sum = (word + current) & 0xff;
            store8(p + 0x155, sum, api);
            if (sum > 3) store8(p + 0x155, 3, api);
        }
    } else if (current != 0) {
        const uint32_t down = 0u - word;
        store8(p + 0x155, (int32_t)current > (int32_t)down ? current - down : 0, api);
    }
    return 1;
}

/* Byte +0x118 of the entry (second argument's low byte) falls by the third argument's low byte, to 0 at least; unless the
 * entry's byte +0x122 is set, and then 1080047c is called on the battler's first word with the index and the new value. */
uint32_t px_battle_command_1080c354(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t index = load32(args + 4, api) & 0xff;
    const uint32_t amount = load32(args + 8, api) & 0xff;
    const uint32_t e = p + 14 * index;
    if (load8(e + 0x122, api) == 0) {
        const int32_t left = (int32_t)load8(e + 0x118, api) - (int32_t)amount;
        const uint32_t value = left < 0 ? 0 : (uint32_t)left;
        store8(e + 0x118, value, api);
        call(api, 0x1080047c, load32(p, api), index, value, 0);
    }
    return 1;
}

/* The seven signed bytes +0x104..+0x10a that are below 6 are set to 6 (battle_low_6's 108099d8 sets them all). */
uint32_t px_battle_command_1080c3ec(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    for (uint32_t i = 0; i < 7; ++i)
        if ((int8_t)load8(p + 0x104 + i, api) < 6) store8(p + 0x104 + i, 6, api);
    return 1;
}

/* Builds a record of seven bytes (the fifth argument's low halfword, the sixth's, then the fourth, second and third
 * argument's low bytes) and passes it with the battler to 1086fbcc. */
uint32_t px_battle_command_1080d8f4(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t a1 = load32(args + 4, api), a2 = load32(args + 8, api), a3 = load32(args + 0xc, api);
    const uint32_t a4 = load32(args + 0x10, api), a5 = load32(args + 0x14, api);
    const uint8_t record[7] = {(uint8_t)a4, (uint8_t)(a4 >> 8), (uint8_t)a5, (uint8_t)(a5 >> 8), (uint8_t)a3, (uint8_t)a1, (uint8_t)a2};
    api->call_bytes(api->base->user, 0x1086fbcc, p, record, 7);
    return 1;
}

/* Halfword +0x14e takes the second argument's low byte. */
uint32_t px_battle_command_1080d984(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    store16(p + 0x14e, load32(args + 4, api) & 0xff, api);
    return 1;
}

/* 1080d9ec and 1080da6c clear bit v & 7 of byte v >> 3 of the bit sets at +0x169 and +0x166 (the low_6 handlers set them). */
static uint32_t clear_bit(uint32_t ctx, uint32_t args, uint32_t offset, const struct px_battle_low_7_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t v = load32(args + 4, api) & 0xff;
    const uint32_t address = p + offset + (v >> 3);
    store8(address, load8(address, api) & ~(1u << (v & 7)), api);
    return 1;
}

uint32_t px_battle_command_1080d9ec(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api)
{
    return clear_bit(ctx, args, 0x169, api);
}

uint32_t px_battle_command_1080da6c(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api)
{
    return clear_bit(ctx, args, 0x166, api);
}

/* Fields of the battler's record from the arguments: byte +0x15e, byte +0x157, halfwords +0x160 and +0x162, and the
 * halfword counter +0x15c, which counts up while the fifth argument's halfword repeats and the third word is set, and is
 * 0 or 1 (the third word's truth) when it changes. */
uint32_t px_battle_command_1080daec(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t a1 = load32(args + 4, api), a2 = load32(args + 8, api), a3 = load32(args + 0xc, api);
    const uint32_t a4 = load32(args + 0x10, api), a5 = load32(args + 0x14, api);
    const uint32_t flag = a2 != 0;
    const uint32_t before = load16(p + 0x160, api);
    store16(p + 0x162, a5, api);
    store16(p + 0x160, a4, api);
    store8(p + 0x15e, a1, api);
    store8(p + 0x157, a3, api);
    if (before != (a4 & 0xffff)) {
        store16(p + 0x15c, flag, api);
    } else {
        store16(p + 0x15c, flag != 0 ? load16(p + 0x15c, api) + 1 : 0, api);
    }
    return 1;
}

/* Bytes +0x100, +0x101 and +0x102 take three five-bit fields of the second argument (bits 0-4, 5-9 and 10-14). */
uint32_t px_battle_command_1080e824(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t word = load32(args + 4, api);
    store8(p + 0x100, word & 0x1f, api);
    store8(p + 0x101, (word >> 5) & 0x1f, api);
    store8(p + 0x102, (word >> 10) & 0x1f, api);
    return 1;
}

/* Traps when the halfword +0x208 is already set; it takes the second argument's low halfword and 1086fd8c is called on the battler with 8. */
uint32_t px_battle_command_1080e8b0(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t value = load32(args + 4, api) & 0xffff;
    if (load16(p + 0x208, api) != 0) trap(api);
    store16(p + 0x208, value, api);
    call(api, 0x1086fd8c, p, 8, 0, 0);
    return 1;
}

/* Byte +0x16d + i takes the third argument's low byte; i is the second argument's low byte (trap from 5). */
uint32_t px_battle_command_1080e9a0(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t index = load32(args + 4, api) & 0xff;
    const uint32_t value = load32(args + 8, api) & 0xff;
    if (index >= 5) trap(api);
    store8(p + 0x16d + index, value, api);
    return 1;
}

/* 1082b064 on the battler, the entry (second argument's low byte), the fifth argument's low halfword and the third's low
 * byte, with the fourth argument's truth on the stack. */
uint32_t px_battle_command_1080f804(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t index = load32(args + 4, api) & 0xff;
    const uint32_t byte = load32(args + 8, api) & 0xff;
    const uint32_t flag = load32(args + 0xc, api) != 0;
    const uint32_t half = load32(args + 0x10, api) & 0xffff;
    api->base->call_stack(api->base->user, 0x1082b064, p, entry(p, index), half, byte, flag, 0);
    return 1;
}

/* The stepped commands: step 0 starts a job and advances, later steps answer. */

/* 1080d694: while the step counter is not 0 it answers whether 10839818 says yes; at step 0, unless ctx+0x30 holds the
 * marker and ctx+0x34 is zero (then done at once), it passes the first argument's low halfword to 108395d8 and advances. */
uint32_t px_battle_command_1080d694(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_7_api *api)
{
    if (load32(step, api) != 0) return call(api, 0x10839818, load32(ctx + 0xc8, api), 0, 0, 0) != 0 ? 1 : 0;
    if (load32(ctx + 0x30, api) == api->marker && load32(ctx + 0x34, api) == 0) return 1;
    call(api, 0x108395d8, load32(ctx + 0xc8, api), load32(args, api) & 0xffff, 0, 0);
    store32(step, load32(step, api) + 1, api);
    return 0;
}

/* The code (10873164 from the first argument's low byte) goes through 10872954 unless it is 10 (then 255); the result and
 * whether the second argument is zero go to 1083e3dc. Step 1 answers 1 at once. */
uint32_t px_battle_command_1080d7ac(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_7_api *api)
{
    const uint32_t n = load32(step, api);
    if (n == 0) {
        const uint32_t code = call(api, 0x10873164, load32(ctx, api), load32(ctx + 8, api), load32(args, api) & 0xff, 0);
        const uint32_t result = code != 0xa ? call(api, 0x10872954, load32(ctx, api), code, 0, 0) : 0xff;
        call(api, 0x1083e3dc, load32(ctx + 0xc8, api), result, load32(args + 4, api) == 0 ? 1 : 0, 0);
        store32(step, load32(step, api) + 1, api);
        return 0;
    }
    return n == 1 ? 1 : 0;
}

/* Done at once while ctx+0x30 holds the marker and ctx+0x34 is zero; else step 0 asks 10873164 for a code and passes it
 * with 1 and 1 to 10874a94, and step 1 answers whether 10874a74 says yes. */
uint32_t px_battle_command_1080bda8(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_7_api *api)
{
    if (load32(ctx + 0x30, api) == api->marker && load32(ctx + 0x34, api) == 0) return 1;
    const uint32_t n = load32(step, api);
    if (n == 0) {
        const uint32_t code = call(api, 0x10873164, load32(ctx, api), load32(ctx + 8, api), load32(args, api) & 0xff, 0);
        call(api, 0x10874a94, load32(ctx + 0xc8, api), 1, code, 1);
        store32(step, load32(step, api) + 1, api);
        return 0;
    }
    if (n == 1) return call(api, 0x10874a74, load32(ctx + 0xc8, api), 0, 0, 0) != 0 ? 1 : 0;
    return 0;
}

/* Three steps: 10872188 with the code, then (when 10872050 says yes) 108723b8 with 100 and the argument pointer itself, then
 * the answer of 10874c04. */
uint32_t px_battle_command_1080d840(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_7_api *api)
{
    const uint32_t n = load32(step, api);
    if (n == 0) {
        const uint32_t code = call(api, 0x10873164, load32(ctx, api), load32(ctx + 8, api), load32(args, api) & 0xff, 0);
        call(api, 0x10872188, load32(ctx + 0xc8, api), code, 0, 0);
        store32(step, load32(step, api) + 1, api);
        return 0;
    }
    if (n == 1) {
        if (call(api, 0x10872050, load32(ctx + 0xc8, api), 0, 0, 0) != 0) {
            call(api, 0x108723b8, load32(ctx + 0xc8, api), 0x64, args, 0);
            store32(step, load32(step, api) + 1, api);
        }
        return 0;
    }
    if (n == 2) return call(api, 0x10874c04, load32(ctx + 0xc8, api), 0, 0, 0) != 0 ? 1 : 0;
    return 0;
}

/* Three steps on ctx itself: 1086eef4 with 0x11, then 1086ed04 once 1086ed7c says yes, then done. */
uint32_t px_battle_command_10810c3c(uint32_t ctx, uint32_t step, const struct px_battle_low_7_api *api)
{
    const uint32_t n = load32(step, api);
    if (n == 0) {
        call(api, 0x1086eef4, ctx, 0x11, 0, 0);
        store32(step, load32(step, api) + 1, api);
        return 0;
    }
    if (n == 1) {
        if (call(api, 0x1086ed7c, ctx, 0, 0, 0) != 0) {
            call(api, 0x1086ed04, ctx, 0, 0, 0);
            store32(step, load32(step, api) + 1, api);
        }
        return 0;
    }
    return n == 2 ? 1 : 0;
}

/* 10811984 and 10811a3c: 1086eef4 with a number (0xb and 0xe), ctx+0xa6 and 4, then 1086ed04 once 1086ed7c says yes, then
 * the first two words of the relocated object's +0x138 and +0x13c go to ctx and ctx+4 and ctx+8 is cleared. They answer 0. */
static uint32_t job_object(uint32_t ctx, uint32_t step, uint32_t number, const struct px_battle_low_7_api *api)
{
    const uint32_t n = load32(step, api);
    if (n == 0) {
        call(api, 0x1086eef4, ctx, number, ctx + 0xa6, 4);
        store32(step, load32(step, api) + 1, api);
    } else if (n == 1) {
        if (call(api, 0x1086ed7c, ctx, 0, 0, 0) != 0) {
            call(api, 0x1086ed04, ctx, 0, 0, 0);
            store32(step, load32(step, api) + 1, api);
        }
    } else if (n == 2) {
        const uint32_t first = load32(api->object + 0x138, api);
        const uint32_t second = load32(api->object + 0x13c, api);
        store32(ctx, first, api);
        store32(ctx + 4, second, api);
        store32(ctx + 8, 0, api);
    }
    return 0;
}

uint32_t px_battle_command_10811984(uint32_t ctx, uint32_t step, const struct px_battle_low_7_api *api)
{
    return job_object(ctx, step, 0xb, api);
}

uint32_t px_battle_command_10811a3c(uint32_t ctx, uint32_t step, const struct px_battle_low_7_api *api)
{
    return job_object(ctx, step, 0xe, api);
}

/* The entry (14 bytes from +0x116 of the record) 'index' (trap when not below the byte count at +0x152): its byte +0x11e
 * falls by 'amount' to 0 at least; with its byte +0x122 set the byte +0x118 takes it and 1080047c is called on the
 * record's first word with the index and the value. */
void px_battle_service_1082ad20(uint32_t object, uint32_t index, uint32_t amount, const struct px_battle_low_7_api *api)
{
    if (load8(object + 0x152, api) <= index) trap(api);
    const uint32_t e = object + 14 * index;
    const uint32_t current = load8(e + 0x11e, api);
    const uint32_t value = current >= amount ? current - amount : 0;
    store8(e + 0x11e, value, api);
    if (load8(e + 0x122, api) != 0) {
        store8(e + 0x118, load8(e + 0x11e, api), api);
        call(api, 0x1080047c, load32(object, api), index, load8(e + 0x11e, api), 0);
    }
}
