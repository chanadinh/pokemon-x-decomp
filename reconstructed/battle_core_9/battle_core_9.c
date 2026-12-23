#include "battle_core_9.h"

#define L32(addr) m->load32(m->user, (addr))
#define L16(addr) m->load16(m->user, (addr))
#define L8(addr) m->load8(m->user, (addr))
#define S32(addr, v) m->store32(m->user, (addr), (v))
#define S16(addr, v) m->store16(m->user, (addr), (uint16_t)(v))
#define S8(addr, v) m->store8(m->user, (addr), (uint8_t)(v))
#define CALL(f, a, b, c, d, e) api->call(api->user, (f), (a), (b), (c), (d), (e))

/* The method marker: the word at +0x6c of the trace global is set unless it already holds it. */
static void mark(uint32_t marker, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    if (L32(api->trace + 0x6c) != marker) S32(api->trace + 0x6c, marker);
}

/* 108743a8: the kind (a call of 108620d4) 8 to 12 selects the halfword at +0xf6 ... +0xfe; 6 and 7 give 6;
 * anything else falls into the next function with the object in r0 and r3. */
uint32_t px_battle_stat_half_for_kind(uint32_t object, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t kind = CALL(0x108620d4, object, 0, 0, 0, 0);
    switch (kind - 6) {
    case 0:
    case 1: return 6;
    case 2: return L16(object + 0xf6);
    case 3: return L16(object + 0xf8);
    case 4: return L16(object + 0xfa);
    case 5: return L16(object + 0xfc);
    case 6: return L16(object + 0xfe);
    default: break;
    }
    return CALL(0x10874420, object, kind, 0, object, 0);
}

/* 10860e00: jump table 10860e14 (6 entries: 10860e58, 10860e2c, 10860e34, 10860e2c, 10860e2c, 10860e2c). */
uint32_t px_battle_kind_flags(uint32_t kind, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    switch (kind) {
    case 1:
    case 3:
    case 4:
    case 5: return 1;
    case 2: {
        const uint32_t value = CALL(0x108003dc, L32(api->global_ca00 + 0x54), 3, 0, 0, 0);
        return (((value + 2) << 3) & 0x1f8) | 2;
    }
    default: api->abort(api->user); return 0; /* index 0 and 6 up: the fault idiom, then 0 */
    }
}

/* 10872954: jump table 10872980 (5 entries: 108729a4, 108729b8, 108729cc, 108729cc, 108729e0). */
uint32_t px_battle_parity_value(uint32_t object, uint32_t value, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t kind = L8(L32(object + 0x10) + 1);
    const uint32_t half = value >> 1;
    const uint32_t equal_bits = (~(value ^ L8(object + 0x816))) & 1; /* bic: 1 when bit 0 of value equals the byte's */
    switch (kind) {
    case 0: return equal_bits == 0;
    case 1: return L8(api->table_1d00 + equal_bits * 5 + half);
    case 2:
    case 3: return L8(api->table_1d0a + equal_bits * 5 + half);
    case 4: return equal_bits == 0 ? ((half + 1) & 0xff) : 0;
    default: api->abort(api->user); return equal_bits == 0;
    }
}

/* 1086de1c: jump table 1086de34 (5 entries: 1086de48, 1086de54, 1086de60, 1086de6c, 1086de84). */
uint32_t px_battle_kind_count_code(uint32_t kind, uint32_t value, uint32_t count, const struct px_battle_core_9_api *api)
{
    int ok;
    switch (kind) {
    case 0: ok = count == 0; break;
    case 1: ok = count < 2; break;
    case 2: ok = count < 3; break;
    case 3: ok = count == 0; break;
    case 4: ok = 1; break;
    default: ok = 0; break;
    }
    if (!ok) api->abort(api->user);
    return ((value & 1) == 0 ? 1 + (count << 1) : (count << 1)) & 0xff;
}

/* 1084b82c: jump table 1084b844 (8 entries: 1084b8b8, then the signed bytes at +0x104 ... +0x10a). */
uint32_t px_battle_twelve_minus_byte(uint32_t object, uint32_t index, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    int32_t value = 0;
    if (index >= 1 && index <= 7)
        value = (int8_t)L8(object + 0x103 + index);
    else
        api->abort(api->user);
    return (uint32_t)(12 - value);
}

static uint32_t apply_offsets(uint32_t object, uint32_t index, uint32_t table, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    CALL(0x108015ec, L32(object + 0x100), index & 0xff, 0, 0, 0);
    CALL(0x108015f4, L32(object + 0x100), 0, 0, 0, 0);
    CALL(0x108568ec, 1, 0, 0, 0, 0);
    return CALL(0x10853d20, L32(object + 0xf4), L32(table + 24 * index + 8), 0, 0, 0);
}

/* 10850998: jump table 108509b4 (8 entries) maps the byte at +0xe1 to an index 0 to 7. */
uint32_t px_battle_apply_offsets_f44c(uint32_t object, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    static const uint8_t index[8] = {0, 1, 2, 3, 7, 5, 6, 4};
    const uint32_t kind = L8(object + 0xe1);
    return apply_offsets(object, kind < 8 ? index[kind] : 0, api->table_f44c, api);
}

/* 1084fe30: jump table 1084fe4c (10 entries) maps the byte at +0xe1 to an index 0 to 8. */
uint32_t px_battle_apply_offsets_f908(uint32_t object, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    static const uint8_t index[10] = {0, 1, 2, 3, 8, 6, 7, 0, 4, 5};
    const uint32_t kind = L8(object + 0xe1);
    return apply_offsets(object, kind < 10 ? index[kind] : 0, api->table_f908, api);
}

/* 108706e4: jump table 1087072c (6 entries) picks the byte at +2, +3, +4, +6, +7 or +5 of the record at +0x10c. */
void px_battle_add_clamped(uint32_t object, uint32_t index, uint32_t amount, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t record = object + 0x10c;
    uint32_t total, target, current;
    if (amount == 0) return;
    total = L16(record);
    if (0x1fe <= total) return;
    if (total + amount > 0x1fe) {
        amount = (0xfe - total) & 0xff;
        if (amount == 0) return;
    }
    switch (index) {
    case 0: target = record + 2; break;
    case 1: target = record + 3; break;
    case 2: target = record + 4; break;
    case 3: target = record + 6; break;
    case 4: target = record + 7; break;
    case 5: target = record + 5; break;
    default: api->abort(api->user); return;
    }
    current = L8(target);
    if (current + amount > 0xfc) amount = (0xfc - current) & 0xff;
    S8(target, current + amount);
    S16(record, L16(record) + amount);
    S8(record + 9, 1);
}

/* 10874810: a record in the object (+8) or in the data block (+0x33c, null when the halfword at +0x1ab0 is 0). */
uint32_t px_battle_entry_half(uint32_t object, uint32_t out, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    uint32_t entry;
    if ((L8(object + 0x1783) & 0xf0) == 0) {
        entry = object + 8;
    } else {
        if (L8(api->data_7ad8 + 0x11) == 0) api->abort(api->user);
        entry = api->data_7ad8 + 0x33c;
        if (L16(api->data_7ad8 + 0x1ab0) == 0) entry = 0;
    }
    S32(out, entry + 4);
    return L16(entry + 2);
}

/* 1087168c: clear the halfword pair at +0x2a0, then walk the list at +0xa48 of the word at +0: clear an entry unless
 * the byte at +0x4b of the word at +0x10 is not 1 and a call of 1080031c accepts it; 1 when one was kept. */
uint32_t px_battle_prune_halves(uint32_t object, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t base = L32(object);
    uint32_t kept = 0;
    S16(object + 0x2a0, 0);
    S16(object + 0x2a2, 0);
    for (uint32_t i = 0; L16(base + 0xa4e) > i; ++i) {
        const uint32_t entry = base + 0xa48 + 2 * i;
        const uint32_t value = L16(entry);
        if (value != 0) {
            const uint32_t record = L32(base + 0x10);
            if (L8(record + 0x4b) != 1 && CALL(0x1080031c, L32(record + 0x80), value, 1, 0, 0) != 0)
                kept = 1;
            else
                S16(entry, 0);
        }
    }
    return kept;
}

/* 10871e3c: trace marker 0x1085, then 1 when word +0x6b8 is 0xff, else the result of two import calls. */
uint32_t px_battle_marker_1085_check(uint32_t object, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    uint32_t helper;
    mark(0x1085, api);
    if (L32(object + 0x6b8) == 0xff) return 1;
    if (CALL(0x108003f4, 0xd025c, 0xffffffffu, 0, 0, 0) == 0) return 0;
    helper = L32(object + 0x190) + 0x450;
    return CALL(0x10801094, L32(helper + 0x14), L8(helper + 0x88) != 0 ? 3 : 2, 0, 0, 0) != 0;
}

/* 1084b67c: two entries (of the 24 words at +0x84 of the block at +8) are compatible. */
uint32_t px_battle_slots_compatible(uint32_t object, uint32_t a, uint32_t b, uint32_t flag, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    uint32_t block, first, second, p, q;
    block = L32(object + 8);
    if (a >= 0x18) api->abort(api->user);
    if (L32(block + a * 4 + 0x84) == 0) api->abort(api->user);
    first = L32(block + a * 4 + 0x84);
    block = L32(object + 8);
    if (b >= 0x18) api->abort(api->user);
    if (L32(block + b * 4 + 0x84) == 0) api->abort(api->user);
    second = L32(block + b * 4 + 0x84);
    if (L8(L32(L32(object + 4) + 0x10) + 1) != 2) return 0;
    if (flag != 0 && CALL(0x1080049c, flag, 0xb, 0, 0, 0) != 0) return 0;
    p = CALL(0x10873164, L32(object + 4), L32(object + 8), L8(first + 0x19), 0, 0);
    q = CALL(0x10873164, L32(object + 4), L32(object + 8), L8(second + 0x19), 0, 0);
    return CALL(0x108673f8, p, q, 0, 0, 0) == 0 ? 1 : 0;
}

/* 1086ed04 */
void px_battle_clear_ready_flags(uint32_t object, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    for (uint32_t i = 0; i < 4; ++i) {
        const uint32_t slot = object + 12 * i;
        uint32_t unit, state, flags, r1;
        if (L8(slot + 0x27) == 0xff) continue;
        r1 = L8(slot + 0x27);
        unit = L32(slot + 0x1c);
        state = L8(unit + 0x1782);
        if (state != 0 && state != 4) {
            api->abort(api->user);
            r1 = 0; /* the fault idiom clears r1 */
        }
        S8(unit + 0x1782, 0);
        flags = L8(unit + 0x1783);
        if ((flags & 0xf0) != 0) CALL(0x1086eff8, flags, r1, 0, 0, 0);
    }
}

/* 1086fde0 */
uint32_t px_battle_switch_slot_owner(uint32_t object, uint32_t owner, uint32_t a, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    if (L8(object + 9) == owner) return 0;
    if (L32(object + 0x29c) != 0) {
        if (L32(object + 0x34) != 0) {
            CALL(0x1084d1c8, L32(object + 0x34), 0, 0, 0, 0);
            S32(object + 0x34, 0);
        }
        CALL(0x1086fd30, object, 10, 0, 0, 0);
    }
    if (owner != 0) {
        uint32_t flag = a;
        if (L8(object + 8) == owner) flag = 1;
        CALL(0x108712c0, object, 10, flag, owner, 0);
    }
    S8(object + 9, owner);
    return 1;
}

/* 10871a58: marker 0x12b4, reset the bytes around +0x6c8, then two virtual calls (+0xbc, +0xc0), the first non-zero
 * result is returned, else a tail call of 1080024c. The second argument of the original (r1) is not used. */
uint32_t px_battle_reset_and_start(uint32_t object, uint32_t b, uint32_t c, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    uint32_t result;
    mark(0x12b4, api);
    CALL(0x1086fd18, object + 0x6ca, 0xff, 0, 0, 0);
    S8(object + 0x25d, 0);
    S8(object + 0x6c8, b);
    S8(object + 0x6c9, c);
    S8(object + 0x6ca, c);
    S32(object + 0x6b8, 0);
    S32(object + 0x6bc, 0);
    result = CALL(L32(L32(object) + 0xbc), object, 0, 0, 0, 0);
    if (result != 0) return result;
    result = CALL(L32(L32(object) + 0xc0), object, 0, 0, 0, 0);
    if (result != 0) return result;
    return CALL(0x1080024c, 0xd002b, 0, 0xffffffffu, 0, 0);
}

/* 1086fbcc: the history of six entries of eight bytes per unit (48 bytes per unit, at +0x172). */
void px_battle_push_history(uint32_t object, uint32_t value, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t index = L8(object + 0x205);
    const uint32_t base = object + 48 * index;
    uint32_t count = L8(object + index + 0x202);
    if (count == 6) {
        for (uint32_t k = 0; k < 5; ++k)
            CALL(0x108747fc, base + 0x172 + 8 * k, base + 0x17a + 8 * k, 0, 0, 0);
        count = 5;
    }
    CALL(0x108747fc, base + count * 8 + 0x172, value, 0, 0, 0);
    count = L8(object + index + 0x202);
    if (count < 6) S8(object + index + 0x202, count + 1);
}

/* 10871718: when the byte at +0xe8 is 0, set it, copy the halfword at +0xa of the word at +0xd8 into the list at +0xec,
 * as many times as the count (the low halfword of the word at +0xd4, kept at +0xea); then push the listed values onto
 * the list of three halfwords at +0xa48 of the word at +0 (its count is the halfword at +0xa4e). The original tests the
 * byte and the index against the count again for each value and takes 0 otherwise; both tests always hold there (the
 * byte is set by the first block, the index is below the count), and are kept as in the listing. */
void px_battle_collect_halves(uint32_t object, const struct px_pokemon_api *m)
{
    const uint32_t record = object + 0xd4;
    uint32_t count;
    if (L8(object + 0xe8) == 0) {
        S8(record + 0x14, 1);
        count = L32(record) & 0xffff;
        S16(record + 0x16, count);
        if (count != 0) {
            uint32_t i = 0;
            do {
                S16(record + 0x18 + 2 * i, L16(L32(record + 4) + 0xa));
                ++i;
            } while (L16(record + 0x16) > i);
        }
    }
    count = L16(record + 0x16);
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t base = L32(object);
        uint32_t value = 0, n;
        if (L8(object + 0xe8) != 0 && L16(record + 0x16) > i) value = L16(record + 0x18 + 2 * i);
        n = L16(base + 0xa4e);
        if (n < 3) {
            S16(base + 0xa4e, n + 1);
            S16(base + 2 * n + 0xa48, value);
        }
    }
}

/* 10874a94: marker 0xb55, three virtual calls (+0x10c) fill the bytes +0x6c8, +0x6c9, +0x6ca, one more (+0xbc) sets
 * the word at +0x6b8 to 100 when it answers. */
void px_battle_reset_and_query(uint32_t object, uint32_t index, uint32_t value, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    mark(0xb55, api);
    CALL(0x1086fd18, object + 0x6ca, 0xff, 0, 0, 0);
    S8(object + 0x6c8, 0xff);
    S8(object + 0x6c9, 0xff);
    S8(object + 0x25d, 0);
    S8(object + 0x6c8, CALL(L32(L32(object) + 0x10c), object, index, 0, 0, 0));
    S8(object + 0x6c9, CALL(L32(L32(object) + 0x10c), object, index, 0, 0, 0));
    S8(object + 0x6ca, CALL(L32(L32(object) + 0x10c), object, index, 0, 0, 0));
    S8(object + 0x740, value);
    S32(object + 0x6b8, 0);
    if (CALL(L32(L32(object) + 0xbc), object, 0, 0, 0, 0) != 0) S32(object + 0x6b8, 0x64);
}

/* 1086fff0 */
uint32_t px_battle_load_stats(uint32_t object, uint32_t flag, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t owner = L32(object);
    uint32_t saved, source;
    S8(object + 0x153, flag);
    saved = CALL(0x108009a4, owner, 0, 0, 0, 0);
    CALL(0x108006c4, owner, flag, 0, 0, 0);
    source = L32(object);
    S8(object + 0x100, CALL(0x10801614, source, 0, 0, 0, 0));
    S8(object + 0x101, CALL(0x1080161c, source, 0, 0, 0, 0));
    S8(object + 0x102, 0x12);
    S8(object + 0x103, CALL(0x10801684, source, 0, 0, 0, 0));
    for (uint32_t k = 1; k <= 5; ++k)
        S16(object + 0xf4 + 2 * k, CALL(0x10801894, source, k, 0, 0, 0));
    if (L16(object + 0xc) == 0x1ec && flag == 0) {
        S8(object + 0x1b, L8(object + 0x1b) & ~0x1fu);
        S16(object + 0x14e, CALL(0x1080099c, owner, 0, 0, 0, 0));
    }
    return CALL(0x108009b4, owner, saved, 0, 0, 0);
}

/* 1086eef4: five stack words (the registers r0-r3 are saved and the second is read back from the stack). */
void px_battle_queue_message(uint32_t object, uint32_t kind, uint32_t source, uint32_t length, const struct px_battle_core_9_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    if (L8(api->global_ca00) != 0) CALL(0x1086eff8, L8(api->global_ca00), 0, 0, 0, 0);
    for (uint32_t i = 0; i < 4; ++i) {
        const uint32_t slot = object + 12 * i + 0x1c;
        uint32_t unit;
        if (L8(slot + 0xb) == 0xff) continue;
        unit = L32(slot);
        if (L8(unit + 0x1782) != 0) api->abort(api->user);
        S8(unit + 0x1782, 1);
        S8(unit + 0x1780, kind);
        if (length >= 0x1774) CALL(0x108003a4, 0, 0, 0, 0, 0);
        S16(unit + 8, kind);
        S16(unit + 10, length);
        CALL(0x1080042c, unit + 12, source, length, 0, 0);
        S32(unit, 0);
        S32(unit + 4, 0);
        S8(unit + 0x1783, L8(unit + 0x1783) & ~0xfu);
    }
}
