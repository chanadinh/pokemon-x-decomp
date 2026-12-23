#include "battle_low_8.h"
#include <stddef.h>

static const struct px_pokemon_api *mem(const struct px_battle_low_8_api *api)
{
    return api->base->memory;
}

static uint32_t load8(uint32_t a, const struct px_battle_low_8_api *api)
{
    return mem(api)->load8(mem(api)->user, a);
}

static uint32_t load16(uint32_t a, const struct px_battle_low_8_api *api)
{
    return mem(api)->load16(mem(api)->user, a);
}

static uint32_t load32(uint32_t a, const struct px_battle_low_8_api *api)
{
    return mem(api)->load32(mem(api)->user, a);
}

static void store8(uint32_t a, uint32_t v, const struct px_battle_low_8_api *api)
{
    mem(api)->store8(mem(api)->user, a, (uint8_t)v);
}

static void store16(uint32_t a, uint32_t v, const struct px_battle_low_8_api *api)
{
    mem(api)->store16(mem(api)->user, a, (uint16_t)v);
}

static void store32(uint32_t a, uint32_t v, const struct px_battle_low_8_api *api)
{
    mem(api)->store32(mem(api)->user, a, v);
}

static uint32_t call(const struct px_battle_low_8_api *api, uint32_t target, uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    return api->base->call(api->base->user, target, a, b, c, d);
}

static void trap(const struct px_battle_low_8_api *api)
{
    api->abort(api->base->user);
}

/* The battler the word at 'word' names (its low byte): an entry of the table at ctx+8, with the original's two traps. */
static uint32_t battler(uint32_t ctx, uint32_t word, const struct px_battle_low_8_api *api)
{
    const uint32_t id = load32(word, api) & 0xff;
    const uint32_t table = load32(ctx + 8, api);
    if (id >= 0x18) trap(api);
    const uint32_t slot = table + 4 * id + 0x84;
    if (load32(slot, api) == 0) trap(api);
    return load32(slot, api);
}

/* A battler record holds a run of 14-byte entries from +0x116. */
static uint32_t entry(uint32_t p, uint32_t index)
{
    return p + 0x116 + 14 * index;
}

/* The marker test: the word at ctx+0x30 is the code pointer 108072e4 and the word at ctx+0x34 is zero. */
static int marked(uint32_t ctx, const struct px_battle_low_8_api *api)
{
    return load32(ctx + 0x30, api) == api->marker && load32(ctx + 0x34, api) == 0;
}

/* The step counter counts up. */
static void advance(uint32_t step, uint32_t by, const struct px_battle_low_8_api *api)
{
    store32(step, load32(step, api) + by, api);
}

/* The code of the battler the low byte of the word names (10873164 on ctx[0] and the table at ctx+8). */
static uint32_t code_of(uint32_t ctx, uint32_t word, const struct px_battle_low_8_api *api)
{
    return call(api, 0x10873164, load32(ctx, api), load32(ctx + 8, api), load32(word, api) & 0xff, 0);
}

/* The flag 4 of the byte +0x81c of ctx[0]. */
static int flagged(uint32_t ctx, const struct px_battle_low_8_api *api)
{
    return (load8(load32(ctx, api) + 0x81c, api) & 4) != 0;
}

/* The text buffer at ctx+0x1f8 is a message builder: 10874010 starts it (1 and a message number), 10873fd8 adds a word,
 * 1087405c sends it to ctx+0xc8. */
static void send_message(uint32_t ctx, uint32_t number, const uint32_t *words, unsigned count, const struct px_battle_low_8_api *api)
{
    call(api, 0x10874010, ctx + 0x1f8, 1, number, 0);
    for (unsigned i = 0; i < count; ++i) call(api, 0x10873fd8, ctx + 0x1f8, words[i], 0, 0);
    call(api, 0x1087405c, load32(ctx + 0xc8, api), ctx + 0x1f8, 0, 0);
}

/* Entry (second argument's low byte, trap from 4) of the battler: its byte +8 gains the third argument's low byte, capped
 * at its byte +9; with its byte +0xc set the byte +2 takes the result. */
uint32_t px_battle_command_10807878(uint32_t ctx, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t index = load32(args + 4, api) & 0xff;
    const uint32_t amount = load32(args + 8, api) & 0xff;
    if (index >= 4) trap(api);
    const uint32_t e = entry(p, index);
    const uint32_t limit = load8(e + 9, api);
    const uint32_t value = (load8(e + 8, api) + amount) & 0xff;
    store8(e + 8, value, api);
    if (value > limit) store8(e + 8, limit, api);
    if (load8(e + 0xc, api) != 0) store8(e + 2, load8(e + 8, api), api);
    return 1;
}

/* The address of the stage byte a stat number (1 to 7) names: +0x103 + number. The original jumps through a table of eight
 * words whose first entry is the abort, so the number 0 and the numbers from 8 are the abort and nothing else. */
static uint32_t stage(uint32_t p, uint32_t number)
{
    return p + 0x103 + number;
}

/* The stage byte (the second argument's low byte names the stat, 1 to 7; else the abort) rises by the third argument's low
 * byte, to 12 at most; a stage already at 12 or more, as a signed byte, stays. */
uint32_t px_battle_command_10807930(uint32_t ctx, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t number = load32(args + 4, api) & 0xff;
    uint32_t delta = load32(args + 8, api) & 0xff;
    if (number == 0 || number >= 8) {
        trap(api);
        return 1;
    }
    const uint32_t q = stage(p, number);
    const int32_t current = (int8_t)load8(q, api);
    if (current < 12) {
        if (current + (int32_t)delta > 12) delta = (uint32_t)(12 - current) & 0xff;
        store8(q, delta + (uint32_t)current, api);
    }
    return 1;
}

/* The stage byte falls by the third argument's low byte, to 0 at least; a stage of 0 or below, as a signed byte, stays. */
uint32_t px_battle_command_10808b0c(uint32_t ctx, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t number = load32(args + 4, api) & 0xff;
    uint32_t delta = load32(args + 8, api) & 0xff;
    if (number == 0 || number >= 8) {
        trap(api);
        return 1;
    }
    const uint32_t q = stage(p, number);
    const int32_t current = (int8_t)load8(q, api);
    if (current > 0) {
        if (current - (int32_t)delta < 0) delta = (uint32_t)current & 0xff;
        store8(q, (uint32_t)current - delta, api);
    }
    return 1;
}

/* Step 0: 10873164 gives the code and 1083b268 gets it with ctx+0xc8; step 1: once 10839bb0 says yes the battler the first
 * argument names goes to 108721b4 and the command is done. */
uint32_t px_battle_command_10806f70(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t n = load32(step, api);
    if (n == 0) {
        const uint32_t code = code_of(ctx, args, api);
        call(api, 0x1083b268, load32(ctx + 0xc8, api), code, 0, 0);
        advance(step, 1, api);
        return 0;
    }
    if (n == 1) {
        if (call(api, 0x10839bb0, load32(ctx + 0xc8, api), 0, 0, 0) == 0) return 0;
        const uint32_t p = battler(ctx, args, api);
        call(api, 0x108721b4, p, 0, 0, 0);
        return 1;
    }
    return 0;
}

/* The code goes first (every step). Step 0 is done at once while the marker test holds, else 10871ed8 gets ctx+0xc8, the
 * code and 1 and the step advances. Step 1: once 10871e3c says yes the byte of the 24-byte table at 10b07a8e that the first
 * argument's low byte names is set to 1 (the abort from 0x18) and the step advances. Later steps answer 1. */
uint32_t px_battle_command_10807a4c(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t code = code_of(ctx, args, api);
    const uint32_t n = load32(step, api);
    if (n == 0) {
        if (marked(ctx, api)) return 1;
        call(api, 0x10871ed8, load32(ctx + 0xc8, api), code, 1, 0);
        advance(step, 1, api);
        return 0;
    }
    if (n == 1) {
        if (call(api, 0x10871e3c, load32(ctx + 0xc8, api), code, 0, 0) == 0) return 0;
        const uint32_t id = load32(args, api) & 0xff;
        if (id < 0x18) store8(api->flags + id, 1, api);
        else trap(api);
        advance(step, 1, api);
        return 0;
    }
    return 1;
}

/* A script cursor: ctx+0x1c points at an object whose first word is the byte base and whose words from +8 are the cursors
 * (the byte ctx+0x90 picks one). A byte whose bits 4 to 6 hold 2 moves the cursor on by one. With ctx+0xc8 set the command
 * first asks 10807138 (answer 0: nothing else happens and 0 is returned) and then also sets bit 3 of byte ctx+0x22 when the
 * script byte's bit 7 is set; the answer is that of 10807138, or 1 with ctx+0xc8 zero. */
uint32_t px_battle_command_10807e78(uint32_t ctx, const struct px_battle_low_8_api *api)
{
    uint32_t answer = 1;
    const int with_object = load32(ctx + 0xc8, api) != 0;
    if (with_object) {
        answer = call(api, 0x10807138, ctx, 0, 0, 0);
        if (answer == 0) return answer;
    }
    const uint32_t object = load32(ctx + 0x1c, api);
    const uint32_t cursor = object + load8(ctx + 0x90, api) * 4 + 8;
    const uint32_t position = load32(cursor, api);
    const uint32_t value = load8(load32(object, api) + position, api);
    if (((value >> 4) & 7) == 2) {
        store32(cursor, position + 1, api);
        if (with_object && (value >> 7) != 0) store8(ctx + 0x22, load8(ctx + 0x22, api) | 8, api);
    }
    return answer;
}

/* Step 0: three numbers (the first argument's low byte is the side, the second and third arguments' low bytes slot numbers)
 * go through 10871b10 and 10872954; with the side below 4 and the slot answers below the side's count byte (+0x1c of its
 * 28-byte part of the table at ctx+8; the abort otherwise) the words of the two slots are swapped, and 10871a58 is called with
 * ctx+0xc8, the side, both 10872954 answers and on the stack both 10871b10 answers. Step 1: whether 10871a28 says yes. */
uint32_t px_battle_command_10807f20(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t n = load32(step, api);
    if (n == 0) {
        const uint32_t side = load32(args, api) & 0xff;
        const uint32_t first = load32(args + 4, api) & 0xff;
        const uint32_t second = load32(args + 8, api) & 0xff;
        const uint32_t slot_first = call(api, 0x10871b10, load32(ctx, api), first, 0, 0);
        const uint32_t slot_second = call(api, 0x10871b10, load32(ctx, api), second, 0, 0);
        const uint32_t kind_first = call(api, 0x10872954, load32(ctx, api), first, 0, 0);
        const uint32_t kind_second = call(api, 0x10872954, load32(ctx, api), second, 0, 0);
        const uint32_t part = load32(ctx + 8, api) + 28 * side;
        if (side >= 4) trap(api);
        if (!(load8(part + 0x1c, api) > slot_first)) trap(api);
        if (!(load8(part + 0x1c, api) > slot_second)) trap(api);
        const uint32_t a = load32(part + 4 + 4 * slot_second, api);
        const uint32_t b = load32(part + 4 + 4 * slot_first, api);
        store32(part + 4 + 4 * slot_first, a, api);
        store32(part + 4 + 4 * slot_second, b, api);
        api->base->call_stack(api->base->user, 0x10871a58, load32(ctx + 0xc8, api), side, kind_first, kind_second,
                              slot_first, slot_second);
        advance(step, 1, api);
        return 0;
    }
    if (n == 1) return call(api, 0x10871a28, load32(ctx + 0xc8, api), 0, 0, 0) != 0 ? 1 : 0;
    return 0;
}

/* The kind of a battler: 255 when its code is 10, else the answer of 10872954 on it. */
static uint32_t kind_of(uint32_t ctx, uint32_t word, const struct px_battle_low_8_api *api)
{
    const uint32_t code = code_of(ctx, word, api);
    return code == 0xa ? 0xff : call(api, 0x10872954, load32(ctx, api), code, 0, 0);
}

/* Step 0: the two battlers the first two arguments name go to 1082a720 and their kinds to 1083b110 (with ctx+0xc8); step 1:
 * whether 108399ec says yes. */
uint32_t px_battle_command_10808054(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t n = load32(step, api);
    if (n == 0) {
        const uint32_t first = battler(ctx, args, api);
        const uint32_t second = battler(ctx, args + 4, api);
        const uint32_t kind_first = kind_of(ctx, args, api);
        const uint32_t kind_second = kind_of(ctx, args + 4, api);
        call(api, 0x1082a720, first, second, 0, 0);
        call(api, 0x1083b110, load32(ctx + 0xc8, api), kind_first, kind_second, 0);
        advance(step, 1, api);
        return 0;
    }
    if (n == 1) return call(api, 0x108399ec, load32(ctx + 0xc8, api), 0, 0, 0) != 0 ? 1 : 0;
    return 0;
}

/* The kind of the battler the first argument names (10872954 on its code) goes first, every step. Step 0 is done at once
 * while the marker test holds or the flag 4 of the byte +0x81c of ctx[0] is clear, else 1083f2b4 gets ctx+0xc8 and the kind
 * and the step advances; step 1: whether 108749bc says yes. */
uint32_t px_battle_command_10808300(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t code = code_of(ctx, args, api);
    const uint32_t kind = call(api, 0x10872954, load32(ctx, api), code, 0, 0);
    const uint32_t n = load32(step, api);
    if (n == 0) {
        if (marked(ctx, api)) return 1;
        if (!flagged(ctx, api)) return 1;
        call(api, 0x1083f2b4, load32(ctx + 0xc8, api), kind, 0, 0);
        advance(step, 1, api);
        return 0;
    }
    if (n == 1) return call(api, 0x108749bc, load32(ctx + 0xc8, api), kind, 0, 0) != 0 ? 1 : 0;
    return 0;
}

/* Step 0: when the word +0xa8 of the object ctx[0]+0x10 has the flag 0x200 clear and 108717dc on ctx[0] answers a value, the
 * message 0x3d is sent with the byte +0x815 of ctx[0] and that value; the step advances either way and the command goes on
 * with step 1 in the same call. Step 1: once 10874c04 says yes, 10871718 is called on ctx, and unless 1087168c then answers
 * 0 (done at once) the step advances. Step 2: whether 10871590 says yes. */
uint32_t px_battle_command_10808708(uint32_t ctx, uint32_t step, const struct px_battle_low_8_api *api)
{
    uint32_t n = load32(step, api);
    if (n == 0) {
        const uint32_t server = load32(ctx, api);
        if ((load32(load32(server + 0x10, api) + 0xa8, api) & 0x200) == 0) {
            const uint32_t value = call(api, 0x108717dc, server, 0, 0, 0);
            if (value != 0) {
                const uint32_t words[2] = {load8(load32(ctx, api) + 0x815, api), value};
                send_message(ctx, 0x3d, words, 2, api);
            }
        }
        advance(step, 1, api);
        n = 1;
    }
    if (n == 1) {
        if (call(api, 0x10874c04, load32(ctx + 0xc8, api), 0, 0, 0) == 0) return 0;
        call(api, 0x10871718, ctx, 0, 0, 0);
        if (call(api, 0x1087168c, ctx, 0, 0, 0) == 0) return 1;
        advance(step, 1, api);
        return 0;
    }
    if (n == 2) return call(api, 0x10871590, ctx, 0, 0, 0) != 0 ? 1 : 0;
    return 0;
}

/* The code of the battler the first argument names goes first, every step. Step 0 is done at once while the marker test holds
 * or the flag 4 of the byte +0x81c of ctx[0] is clear, else the second argument decides: when it is not zero 1083c770 gets
 * ctx+0xc8 and the code and the step advances by 1, else 1083b9f0 does and it advances by 2. Step 1: whether 1083c424 says
 * yes; step 2: whether 1083b17c says yes. */
uint32_t px_battle_command_10808810(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t code = code_of(ctx, args, api);
    const uint32_t n = load32(step, api);
    if (n == 0) {
        if (marked(ctx, api)) return 1;
        if (!flagged(ctx, api)) return 1;
        if (load32(args + 4, api) != 0) {
            call(api, 0x1083c770, load32(ctx + 0xc8, api), code, 0, 0);
            advance(step, 1, api);
        } else {
            call(api, 0x1083b9f0, load32(ctx + 0xc8, api), code, 0, 0);
            advance(step, 2, api);
        }
        return 0;
    }
    if (n == 1) return call(api, 0x1083c424, load32(ctx + 0xc8, api), code, 0, 0) != 0 ? 1 : 0;
    if (n == 2) return call(api, 0x1083b17c, load32(ctx + 0xc8, api), code, 0, 0) != 0 ? 1 : 0;
    return 0;
}

/* Swaps two slots of a side of the table at ctx+8 (the side and the two slot numbers are the low bytes of the words at
 * ctx+0x120, +0x124 and +0x128; the abort when the side is not below 4 and when a slot number is not below the side's count
 * byte), then prepares the Pokemon of the first slot (zero when that slot is out of range): its halfword +0x15a takes the
 * fourth argument's low halfword (the abort from 9999), +0x158 is cleared, bit 7 of byte +0x1b is set, 0x90 bytes from +0x172
 * are cleared by 10800414, halfword +0x202 and bytes +0x204 to +0x206 are cleared and 1082a8bc is called on it. */
uint32_t px_battle_command_10808994(uint32_t ctx, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t side = load32(ctx + 0x120, api) & 0xff;
    const uint32_t first = load32(ctx + 0x124, api) & 0xff;
    const uint32_t second = load32(ctx + 0x128, api) & 0xff;
    const uint32_t table = load32(ctx + 8, api);
    if (side >= 4) trap(api);
    const uint32_t part = table + 28 * side + 4;
    if (first != second) {
        if (!(load8(part + 0x18, api) > first)) trap(api);
        if (!(load8(part + 0x18, api) > second)) trap(api);
        const uint32_t a = load32(part + 4 * second, api);
        const uint32_t b = load32(part + 4 * first, api);
        store32(part + 4 * first, a, api);
        store32(part + 4 * second, b, api);
    }
    const uint32_t number = load32(args + 0xc, api) & 0xffff;
    const uint32_t pokemon = load8(part + 0x18, api) > first ? load32(part + 4 * first, api) : 0;
    if (!(number < 9999)) trap(api);
    store16(pokemon + 0x15a, number, api);
    store16(pokemon + 0x158, 0, api);
    store8(pokemon + 0x1b, load8(pokemon + 0x1b, api) | 0x80, api);
    call(api, 0x10800414, pokemon + 0x172, 0x90, 0, 0);
    store16(pokemon + 0x202, 0, api);
    store8(pokemon + 0x204, 0, api);
    store8(pokemon + 0x205, 0, api);
    store8(pokemon + 0x206, 0, api);
    call(api, 0x1082a8bc, pokemon, 0, 0, 0);
    return 1;
}

/* A message sequence: step 0 sends the message 0x38 with the byte +0x90 of ctx; step 1 (once 10874c04 says yes) sends 0x39
 * with that byte and the answer of 10871440 on ctx[0] when it is not zero; step 2 (once 10874c04 says yes) sends 0x3b with
 * the byte; step 3 only waits for 10874c04. Each of steps 0 to 3 that runs advances the step and answers 0; later steps
 * answer 1. */
uint32_t px_battle_command_10808fec(uint32_t ctx, uint32_t step, const struct px_battle_low_8_api *api)
{
    const uint32_t n = load32(step, api);
    if (n > 3) return 1;
    if (n == 0) {
        const uint32_t words[1] = {load8(ctx + 0x90, api)};
        send_message(ctx, 0x38, words, 1, api);
    } else {
        if (call(api, 0x10874c04, load32(ctx + 0xc8, api), 0, 0, 0) == 0) return 0;
        if (n == 1) {
            const uint32_t value = call(api, 0x10871440, load32(ctx, api), 0, 0, 0);
            if (value != 0) {
                const uint32_t words[2] = {load8(ctx + 0x90, api), value};
                send_message(ctx, 0x39, words, 2, api);
            }
        } else if (n == 2) {
            const uint32_t words[1] = {load8(ctx + 0x90, api)};
            send_message(ctx, 0x3b, words, 1, api);
        }
    }
    advance(step, 1, api);
    return 0;
}

/* 108c76b0 on ctx[0] and the first battler: with the second argument not 0x1f and the third not zero it gets a record of the
 * second battler (a word) and the third argument's low halfword, else none. Always done. */
uint32_t px_battle_command_108098e4(uint32_t ctx, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t first = battler(ctx, args, api);
    if (load32(args + 4, api) != 0x1f && load32(args + 8, api) != 0) {
        const uint32_t second = battler(ctx, args + 4, api);
        const uint32_t half = load32(args + 8, api);
        const uint8_t record[6] = {(uint8_t)second, (uint8_t)(second >> 8), (uint8_t)(second >> 16), (uint8_t)(second >> 24),
                                   (uint8_t)half, (uint8_t)(half >> 8)};
        api->call_record(api->base->user, 0x108c76b0, load32(ctx, api), first, record, 6);
    } else {
        api->call_record(api->base->user, 0x108c76b0, load32(ctx, api), first, NULL, 0);
    }
    return 1;
}

/* Halfword +0x166 and byte +0x168 are cleared; halfword +0x158 counts up below 9999; byte +0x205 counts up and wraps from 3
 * to 0 and the byte +0x202 + it is cleared; byte +0x20c becomes 0x1f (and halfword +0x20a is cleared) unless it is already. */
uint32_t px_battle_command_10809b2c(uint32_t ctx, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    store16(p + 0x166, 0, api);
    store8(p + 0x168, 0, api);
    const uint32_t count = load16(p + 0x158, api);
    if (count < 9999) store16(p + 0x158, count + 1, api);
    const uint32_t cursor = (load8(p + 0x205, api) + 1) & 0xff;
    store8(p + 0x205, cursor, api);
    if (cursor >= 3) store8(p + 0x205, 0, api);
    store8(p + 0x202 + load8(p + 0x205, api), 0, api);
    if (load8(p + 0x20c, api) != 0x1f) {
        store8(p + 0x20c, 0x1f, api);
        store16(p + 0x20a, 0, api);
    }
    return 1;
}

/* Copies the bytes 10874810 hands back for ctx[0x54] (a count and a pointer; the first byte is skipped) to the buffer at
 * ctx[0x18] (a halfword fill level at +0, a failure byte at +2, data from +4, 0xc00 at most; the failure byte is set instead
 * when the copy would overflow) through 1080042c, and with ctx[0xc4] set passes the bytes to 10811714 and keeps their first
 * byte in ctx+0x97. */
uint32_t px_battle_command_1080bb98(uint32_t ctx, const struct px_battle_low_8_api *api)
{
    uint32_t pointer = 0;
    const uint32_t count = api->call_out(api->base->user, 0x10874810, load32(ctx + 0x54, api), &pointer);
    const uint32_t buffer = load32(ctx + 0x18, api);
    if (buffer != 0 && load8(buffer + 2, api) == 0) {
        const uint32_t fill = load16(buffer, api);
        const uint32_t total = fill + (count - 1);
        if (total > 0xc00) {
            store8(buffer + 2, 1, api);
        } else {
            call(api, 0x1080042c, buffer + 4 + fill, pointer + 1, count - 1, 0);
            store16(buffer, total, api);
        }
    }
    if (load32(ctx + 0xc4, api) != 0) {
        call(api, 0x10811714, load32(ctx + 0xc4, api), pointer, count, 0);
        store8(ctx + 0x97, load8(pointer, api), api);
    }
    return 1;
}

/* The kind of the battler the first argument's low byte names (10872954 on it) goes first, every step. Later steps (the step
 * counter is not 0): whether 108724b8 says yes. Step 0 is done at once while the marker test holds; when the flag 4 of the
 * byte +0x81c of ctx[0] is clear it is done at once as well if 1086fe6c answers yes for the second argument's low halfword,
 * the data 108d2482 and 0x17; else 10872524 gets ctx+0xc8, the kind and that halfword, and the step advances. */
uint32_t px_battle_command_1080c8a0(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t kind = call(api, 0x10872954, load32(ctx, api), load32(args, api) & 0xff, 0, 0);
    if (load32(step, api) != 0) return call(api, 0x108724b8, load32(ctx + 0xc8, api), 0, 0, 0) != 0 ? 1 : 0;
    if (marked(ctx, api)) return 1;
    if (!flagged(ctx, api)) {
        if (call(api, 0x1086fe6c, load32(args + 4, api) & 0xffff, api->text, 0x17, 0) != 0) return 1;
    }
    call(api, 0x10872524, load32(ctx + 0xc8, api), kind, load32(args + 4, api) & 0xffff, 0);
    advance(step, 1, api);
    return 0;
}

/* Step 0: the battler the first argument names loses the flag 0x40 of byte +0x1b and its word +4 is cleared; 1083f078 gets
 * ctx+0xc8, the code and whether the marker test holds; the step advances. Step 1: once 1083e628 says yes the step advances.
 * Both answer 0; later steps answer 1. */
uint32_t px_battle_command_1080c9ac(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t n = load32(step, api);
    if (n == 0) {
        const uint32_t code = code_of(ctx, args, api);
        const uint32_t p = battler(ctx, args, api);
        const uint32_t held = marked(ctx, api) ? 1 : 0;
        store8(p + 0x1b, load8(p + 0x1b, api) & ~0x40u, api);
        store32(p + 4, 0, api);
        call(api, 0x1083f078, load32(ctx + 0xc8, api), code, held, 0);
        advance(step, 1, api);
        return 0;
    }
    if (n == 1) {
        if (call(api, 0x1083e628, load32(ctx + 0xc8, api), 0, 0, 0) != 0) advance(step, 1, api);
        return 0;
    }
    return 1;
}

/* Four steps on ctx+0xc8: 10874dd4; 10874c7c (the step advances once it says yes); the message 0xbd (sent through the builder
 * at ctx+0x1f8); 10874c04 (the step advances once it says yes). Later steps answer 1; the others answer 0. */
uint32_t px_battle_command_1080d3d0(uint32_t ctx, uint32_t step, const struct px_battle_low_8_api *api)
{
    const uint32_t n = load32(step, api);
    const uint32_t object = load32(ctx + 0xc8, api);
    if (n == 0) {
        call(api, 0x10874dd4, object, 0, 0, 0);
        advance(step, 1, api);
    } else if (n == 1) {
        if (call(api, 0x10874c7c, object, 0, 0, 0) != 0) advance(step, 1, api);
    } else if (n == 2) {
        send_message(ctx, 0xbd, NULL, 0, api);
        advance(step, 1, api);
    } else if (n == 3) {
        if (call(api, 0x10874c04, object, 0, 0, 0) != 0) advance(step, 1, api);
    } else {
        return 1;
    }
    return 0;
}

/* Step 0: the first argument's low byte 1, 2, 3, 4 picks 0x5c, 0x5d, 0x5f, 0x5e for 108723b8 (with ctx+0xc8 and 0), then the
 * step advances; any other number is the abort and the command is done. Step 1: once 10874c04 says yes 1083c2d4 gets ctx+0xc8
 * and 0 and the step advances. Step 2: once 10842074 says yes the byte +1 and the word +4 of the object ctx[0x40] are cleared
 * and the command is done. */
uint32_t px_battle_command_1080d594(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t n = load32(step, api);
    if (n == 0) {
        const uint32_t number = load32(args, api) & 0xff;
        uint32_t code;
        if (number == 1) code = 0x5c;
        else if (number == 2) code = 0x5d;
        else if (number == 3) code = 0x5f;
        else if (number == 4) code = 0x5e;
        else {
            trap(api);
            return 1;
        }
        call(api, 0x108723b8, load32(ctx + 0xc8, api), code, 0, 0);
        advance(step, 1, api);
        return 0;
    }
    if (n == 1) {
        if (call(api, 0x10874c04, load32(ctx + 0xc8, api), 0, 0, 0) == 0) return 0;
        call(api, 0x1083c2d4, load32(ctx + 0xc8, api), 0, 0, 0);
        advance(step, 1, api);
        return 0;
    }
    if (n == 2) {
        if (call(api, 0x10842074, load32(ctx + 0xc8, api), 0, 0, 0) == 0) return 0;
        const uint32_t object = load32(ctx + 0x40, api);
        store8(object + 1, 0, api);
        store32(object + 4, 0, api);
        return 1;
    }
    return 0;
}

/* Byte +0xcc of ctx moves to a new value by a roll (108003dc on ctx+0x58 and 100): from 0 it becomes 2 below 30, 1 below 60,
 * else stays 0; from 1 it becomes 0 from 40 up, else 2; from 2 it becomes 0 from 40 up, else 1; from anything else it becomes
 * 1 below 50, else 2. Words +0xa8 and +0xac then hold ctx+0xcc and 1; the answer is 1. */
uint32_t px_battle_command_1080eb3c(uint32_t ctx, const struct px_battle_low_8_api *api)
{
    uint32_t value = load8(ctx + 0xcc, api);
    const uint32_t roll = call(api, 0x108003dc, ctx + 0x58, 100, 0, 0);
    if (value == 0) {
        if (roll < 0x1e) value = 2;
        else if (roll < 0x3c) value = 1;
    } else if (value == 1) {
        value = roll >= 0x28 ? 0 : 2;
    } else if (value == 2) {
        value = roll >= 0x28 ? 0 : 1;
    } else {
        value = roll < 0x32 ? 1 : 2;
    }
    store8(ctx + 0xcc, value, api);
    store32(ctx + 0xa8, ctx + 0xcc, api);
    store32(ctx + 0xac, 1, api);
    return 1;
}

/* Step 0: the first argument's low byte goes to byte +1 and the second argument's low halfword to word +4 of the object at
 * ctx[0x40]; with the number below 5, 1083c2d4 gets ctx+0xc8 and it; done at once while the marker test holds, else the step
 * advances. Step 1: once 10842074 says yes, 108723b8 gets ctx+0xc8, the halfword at 108d1ca0 + 4 * number and 0, and the step
 * advances. Step 2: whether 10874c04 says yes. */
uint32_t px_battle_command_1080ed7c(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t n = load32(step, api);
    const uint32_t number = load32(args, api) & 0xff;
    if (n == 0) {
        const uint32_t object = load32(ctx + 0x40, api);
        store8(object + 1, load32(args, api), api);
        store32(object + 4, load32(args + 4, api) & 0xffff, api);
        if (number < 5) call(api, 0x1083c2d4, load32(ctx + 0xc8, api), number, 0, 0);
        if (marked(ctx, api)) return 1;
        advance(step, 1, api);
        return 0;
    }
    if (n == 1) {
        if (call(api, 0x10842074, load32(ctx + 0xc8, api), 0, 0, 0) == 0) return 0;
        call(api, 0x108723b8, load32(ctx + 0xc8, api), load16(api->table + 4 * number, api), 0, 0);
        advance(step, 1, api);
        return 0;
    }
    if (n == 2) return call(api, 0x10874c04, load32(ctx + 0xc8, api), 0, 0, 0) != 0 ? 1 : 0;
    return 0;
}

/* Done at once while the marker test holds. The code goes first. Step 0: done at once for the code 10; else 1087198c is asked
 * about the record 108707d4 gives for the table at ctx+8 and the code (done at once when it says no), and the kind (10872954)
 * goes to 10872524 with ctx+0xc8 and 0x278 when the second argument is 1 or 2, and with 0x275 when it is 0 or 2; the step
 * advances. Step 1: once 108724b8 says yes the step advances. Later steps answer 1. */
uint32_t px_battle_command_1080fdb0(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api)
{
    if (marked(ctx, api)) return 1;
    const uint32_t code = code_of(ctx, args, api);
    const uint32_t n = load32(step, api);
    if (n == 0) {
        if (code == 0xa) return 1;
        const uint32_t record = call(api, 0x108707d4, load32(ctx + 8, api), code, 0, 0);
        if (call(api, 0x1087198c, record, 0, 0, 0) == 0) return 1;
        const uint32_t kind = call(api, 0x10872954, load32(ctx, api), code, 0, 0);
        const uint32_t which = load32(args + 4, api);
        if (which == 1 || which == 2) call(api, 0x10872524, load32(ctx + 0xc8, api), kind, 0x278, 0);
        if (which == 0 || which == 2) call(api, 0x10872524, load32(ctx + 0xc8, api), kind, 0x275, 0);
        advance(step, 1, api);
        return 0;
    }
    if (n == 1) {
        if (call(api, 0x108724b8, load32(ctx + 0xc8, api), 0, 0, 0) != 0) advance(step, 1, api);
        return 0;
    }
    return 1;
}

/* Step 0: with the second argument zero the step becomes 2 at once; else the byte +0x19 of the record 108707d4 gives for the
 * first argument's low byte goes into the message 0x44 and the step becomes 1. Step 1: once 10874c04 says yes the step
 * becomes 2. Later steps answer 1; the others 0. */
uint32_t px_battle_command_1080ff24(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t id = load32(args, api) & 0xff;
    const int flag = load32(args + 4, api) != 0;
    const uint32_t n = load32(step, api);
    if (n == 0) {
        if (!flag) {
            store32(step, 2, api);
            return 0;
        }
        const uint32_t record = call(api, 0x108707d4, load32(ctx + 8, api), id, 0, 0);
        const uint32_t words[1] = {load8(record + 0x19, api)};
        send_message(ctx, 0x44, words, 1, api);
        store32(step, 1, api);
        return 0;
    }
    if (n == 1) {
        if (call(api, 0x10874c04, load32(ctx + 0xc8, api), 0, 0, 0) != 0) store32(step, 2, api);
        return 0;
    }
    return 1;
}

/* Clears the slots (38 words from +0x1c of the battler) that hold the effect number the second argument's low byte names
 * (not 0x1f, which is done at once): a slot whose low three bits are 3 or 4 holds a six-bit number at bit 3 or bit 9, any
 * other slot with low bits holds 0x1f; slot 2 also clears word +0x40 and byte +0xbd. */
uint32_t px_battle_command_1080ffc4(uint32_t ctx, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t wanted = load32(args + 4, api) & 0xff;
    if (wanted == 0x1f) return 1;
    for (uint32_t k = 0; k < 0x26; ++k) {
        const uint32_t slot = p + 4 * k;
        uint32_t value = load32(slot + 0x1c, api);
        if ((value & 7) == 0) continue;
        const uint32_t kind = value & 7;
        if (kind == 3) value = (value << 0x17) >> 0x1a;
        else if (kind == 4) value = (value << 0x11) >> 0x1a;
        else value = 0x1f;
        if (value != wanted) continue;
        store32(slot + 0x1c, 0, api);
        if (k == 2) {
            store32(p + 0x40, 0, api);
            store8(p + 0xbd, 0, api);
        }
    }
    return 1;
}

/* Step 0: with the byte +0xb0 of the object ctx[0]+0x10 set the step becomes 2; else the kind of the battler the first
 * argument names and the second argument's low halfword go to 10843a1c (with ctx+0xc8) and the step advances. Step 1: the
 * step advances once 10844d48 says no. Step 2: the message 0x45 is sent and the step advances. Step 3: whether 10874c04 says
 * yes. All other steps answer 0. */
uint32_t px_battle_command_10810384(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api)
{
    const uint32_t n = load32(step, api);
    if (n == 0) {
        if (load8(load32(load32(ctx, api) + 0x10, api) + 0xb0, api) != 0) {
            store32(step, 2, api);
            return 0;
        }
        const uint32_t kind = call(api, 0x10872954, load32(ctx, api), load32(args, api) & 0xff, 0, 0);
        call(api, 0x10843a1c, load32(ctx + 0xc8, api), kind, load32(args + 4, api) & 0xffff, 0);
        advance(step, 1, api);
        return 0;
    }
    if (n == 1) {
        if (call(api, 0x10844d48, load32(ctx + 0xc8, api), 0, 0, 0) == 0) advance(step, 1, api);
        return 0;
    }
    if (n == 2) {
        send_message(ctx, 0x45, NULL, 0, api);
        advance(step, 1, api);
        return 0;
    }
    if (n == 3) return call(api, 0x10874c04, load32(ctx + 0xc8, api), 0, 0, 0) != 0 ? 1 : 0;
    return 0;
}
