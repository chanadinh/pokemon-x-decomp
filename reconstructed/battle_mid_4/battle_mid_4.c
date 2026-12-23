#include "battle_mid_4.h"

static uint32_t load8(uint32_t at, const struct px_battle_mid_4_api *api)
{
    return api->memory->load8(api->memory->user, at);
}

static uint32_t load16(uint32_t at, const struct px_battle_mid_4_api *api)
{
    return api->memory->load16(api->memory->user, at);
}

static uint32_t load32(uint32_t at, const struct px_battle_mid_4_api *api)
{
    return api->memory->load32(api->memory->user, at);
}

static uint32_t call(uint32_t function, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f,
                     const struct px_battle_mid_4_api *api)
{
    return api->call(api->user, function, a, b, c, d, e, f);
}

static void abort_battle(const struct px_battle_mid_4_api *api)
{
    call(0x10800394, 0, 0, 0, 0, 0, 0, api);
}

/* The battler a case evaluates: the first argument is resolved (1085dc68), then looked up in the battle object (108707d4). */
static uint32_t battler(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api)
{
    const uint32_t resolved = call(0x1085dc68, load32(arguments, api), 0, 0, 0, 0, 0, api);
    return call(0x108707d4, load32(context + 8, api), resolved, 0, 0, 0, 0, api);
}

/* A pokemon value (10874420). */
static uint32_t value(uint32_t pokemon, uint32_t key, const struct px_battle_mid_4_api *api)
{
    return call(0x10874420, pokemon, key, 0, 0, 0, 0, api);
}

/* caseD_1b: the members of one team of a slot's side with a nonzero value 0xd and without the property 2 (108007cc),
 * counted. The slot (the resolved first argument, below 10) and the team (a byte of the context's table, below 4)
 * are checked by the abort helper, which returns; the team's members are listed from the object at +0x8. */
uint32_t px_battle_mid_10880050(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api)
{
    const uint32_t slot = call(0x1085dc68, load32(arguments, api), 0, 0, 0, 0, 0, api);
    const uint32_t table = load32(context, api);
    if (slot >= 10) abort_battle(api);
    uint32_t team = load8(table + slot + 0x7ec, api);
    const uint32_t object = load32(context + 8, api);
    if (team >= 4) abort_battle(api);
    const uint32_t list = object + 28 * team + 4;
    uint32_t i = call(0x1086f7c8, load32(context, api), team, 0, 0, 0, 0, api);
    const uint32_t size = load8(list + 0x18, api);
    uint32_t counted = 0;
    for (; i < size; i = (i + 1) & 0xffffffffu) {
        const uint32_t index = i & 0xff;
        const uint32_t member = load8(list + 0x18, api) > index ? load32(list + 4 * index, api) : 0;
        if (call(0x108007cc, load32(member, api), 2, 0, 0, 0, 0, api) != 0) continue;
        if (value(member, 0xd, api) != 0) ++counted;
    }
    return counted;
}

/* caseD_16: the halfword at +0xc6 has the property 3 (10800494). */
uint32_t px_battle_mid_10880124(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api)
{
    (void)arguments;
    return call(0x10800494, load16(context + 0xc6, api), 3, 0, 0, 0, 0, api) != 0;
}

/* caseD_2e: the battler holds an item (+0x12): the tail call 108003ac with the global's handle (+0x5c), the item and 2; else 0. */
uint32_t px_battle_mid_10880140(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api)
{
    const uint32_t pokemon = battler(context, arguments, api);
    const uint32_t item = load16(pokemon + 0x12, api);
    if (item == 0) return 0;
    return call(0x108003ac, load32(api->global + 0x5c, api), item, 2, 0, 0, 0, api);
}

/* caseD_50: the battler's value minus the one of the context's slot at +0x1c, for the key in the second argument's low byte. */
uint32_t px_battle_mid_10880188(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api)
{
    const uint32_t pokemon = battler(context, arguments, api);
    const uint32_t key = load32(arguments + 4, api) & 0xff;
    const uint32_t mine = value(pokemon, key, api);
    return mine - value(load32(context + 0x1c, api), key, api);
}

/* caseD_1e: the first argument's low byte against a count of 10863d44 (the context's +4, the +0x19 bytes of the slots at +0x1c
 * and +0x20 and the halfword at +0xc6): 5 means at most 5, 9 at least 9, anything else equality. */
uint32_t px_battle_mid_108801d4(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api)
{
    const uint32_t wanted = load32(arguments, api) & 0xff;
    const uint32_t halfword = load16(context + 0xc6, api);
    const uint32_t second = load8(load32(context + 0x20, api) + 0x19, api);
    const uint32_t first = load8(load32(context + 0x1c, api) + 0x19, api);
    const uint32_t count = call(0x10863d44, load32(context + 4, api), first, second, halfword, 0, 0, api);
    if (wanted == 5) return count <= 5;
    if (wanted == 9) return count >= 9;
    return count == wanted;
}

/* caseD_3e: 108a08f0 of the context and the first argument equals the second argument's low byte (the battler is looked up first). */
uint32_t px_battle_mid_108814f8(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api)
{
    (void)battler(context, arguments, api);
    const uint32_t wanted = load32(arguments + 4, api) & 0xff;
    return call(0x108a08f0, context, load32(arguments, api), 0, 0, 0, 0, api) == wanted;
}

/* caseD_38: the battler's byte +0x170. */
uint32_t px_battle_mid_10881544(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api)
{
    return load8(battler(context, arguments, api) + 0x170, api);
}

/* caseD_34: the battler's halfword +0x14. */
uint32_t px_battle_mid_10881568(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api)
{
    return load16(battler(context, arguments, api) + 0x14, api);
}

/* caseD_5e, 5f and 5d: the battler's value 8 against its value 0xa (greater, different, smaller; signed). */
uint32_t px_battle_mid_108815f0(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api)
{
    const uint32_t pokemon = battler(context, arguments, api);
    const uint32_t first = value(pokemon, 8, api);
    return (int32_t)first > (int32_t)value(pokemon, 0xa, api);
}

uint32_t px_battle_mid_1088256c(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api)
{
    const uint32_t pokemon = battler(context, arguments, api);
    const uint32_t first = value(pokemon, 8, api);
    return first != value(pokemon, 0xa, api);
}

uint32_t px_battle_mid_108825b4(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api)
{
    const uint32_t pokemon = battler(context, arguments, api);
    const uint32_t first = value(pokemon, 8, api);
    return (int32_t)first < (int32_t)value(pokemon, 0xa, api);
}

/* caseD_2b: 108799d8 of the context and both arguments, inverted. */
uint32_t px_battle_mid_10882324(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api)
{
    return call(0x108799d8, context, load32(arguments, api), load32(arguments + 4, api), 0, 0, 0, api) ^ 1;
}

/* caseD_12: whether any of the slot at +0x1c's entries (14 bytes from +0x11c, as many as its byte +0x152) has the property 3. */
uint32_t px_battle_mid_108825fc(uint32_t context, const struct px_battle_mid_4_api *api)
{
    const uint32_t slot = load32(context + 0x1c, api);
    const uint32_t size = load8(slot + 0x152, api);
    for (uint32_t i = 0; i < size; ++i) {
        if (load8(slot + 0x152, api) <= i) abort_battle(api);
        if (call(0x10800494, load16(slot + 0x100 + 14 * i + 0x1c, api), 3, 0, 0, 0, 0, api) != 0) return 1;
    }
    return 0;
}

/* caseD_4e: the largest 10854cdc over the slot at +0x1c's entries (as in caseD_12) is nonzero, and smaller than the one of the
 * battler's own entry (+0x160), all asked for the two slots' +0x19 bytes with the flag 1 and the second argument's truth value. */
uint32_t px_battle_mid_10888380(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api)
{
    const uint32_t pokemon = battler(context, arguments, api);
    const uint32_t flag = load32(arguments + 4, api) != 0;
    const uint32_t slot = load32(context + 0x1c, api);
    const uint32_t other = load32(context + 0x20, api);
    const uint32_t mine = load8(slot + 0x19, api);
    const uint32_t size = load8(slot + 0x152, api);
    const uint32_t theirs = load8(other + 0x19, api);
    uint32_t largest = 0;
    uint32_t seen = 0;
    for (uint32_t i = 0; i < size; ++i) {
        if (load8(slot + 0x152, api) <= (i & 0xff)) abort_battle(api);
        const uint32_t word = load16(slot + 0x100 + 14 * (i & 0xff) + 0x1c, api);
        const uint32_t got = call(0x10854cdc, load32(context + 4, api), mine, theirs, word, 1, flag, api);
        if (largest < got) largest = got;
        seen = largest != 0;
    }
    const uint32_t reached = size == 0 ? 0 : seen;
    const uint32_t word = load16(pokemon + 0x100 + 0x60, api);
    const uint32_t result = call(0x10854cdc, load32(context + 4, api), load8(pokemon + 0x19, api), load8(other + 0x19, api), word, 1, flag, api);
    return reached < result;
}

/* caseD_5c: resolves the first argument (1085dc68) and falls through into 108a5378 with 3 and the result. */
uint32_t px_battle_mid_108a535c(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api)
{
    (void)context;
    const uint32_t resolved = call(0x1085dc68, load32(arguments, api), 0, 0, 0, 0, 0, api);
    return call(0x108a5378, 3, resolved, 0, 0, 0, 0, api);
}
