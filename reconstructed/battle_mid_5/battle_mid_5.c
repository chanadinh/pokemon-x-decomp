#include "battle_mid_5.h"
#include <string.h>

#define READ_INTEGER 0x10800504u
#define READ_FLOAT 0x10801accu
#define READ_VECTOR 0x10801ab4u

static uint32_t load8(uint32_t at, const struct px_battle_mid_5_api *api)
{
    return api->memory->load8(api->memory->user, at);
}

static uint32_t load16(uint32_t at, const struct px_battle_mid_5_api *api)
{
    return api->memory->load16(api->memory->user, at);
}

static uint32_t load32(uint32_t at, const struct px_battle_mid_5_api *api)
{
    return api->memory->load32(api->memory->user, at);
}

static void store8(uint32_t at, uint32_t value, const struct px_battle_mid_5_api *api)
{
    api->memory->store8(api->memory->user, at, (uint8_t)value);
}

static void store32(uint32_t at, uint32_t value, const struct px_battle_mid_5_api *api)
{
    api->memory->store32(api->memory->user, at, value);
}

static uint32_t call(uint32_t function, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f,
                     const struct px_battle_mid_5_api *api)
{
    return api->call(api->user, function, a, b, c, d, e, f);
}

static void abort_battle(const struct px_battle_mid_5_api *api)
{
    call(0x10800394, 0, 0, 0, 0, 0, 0, api);
}

static float as_float(uint32_t bits)
{
    float value;
    memcpy(&value, &bits, sizeof value);
    return value;
}

static uint32_t as_bits(float value)
{
    uint32_t bits;
    memcpy(&bits, &value, sizeof bits);
    return bits;
}

/* An argument reader: (reader, buffer, 1) fills the buffer at `into` (a word, a float or a 12-byte vector). */
static void read_argument(uint32_t reader, uint32_t function, uint32_t into, const struct px_battle_mid_5_api *api)
{
    call(function, reader, into, 1, 0, 0, 0, api);
}

/* 10880820: one integer; the handle of the command's list entry (object+4*index+0x414) set: 10800864 with the handle's +8 and the integer. */
void px_battle_mid_10880820(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_5_api *api)
{
    const uint32_t index = load32(command + 0xc, api);
    read_argument(reader, READ_INTEGER, api->scratch, api);
    const uint32_t handle = load32(object + 4 * index + 0x414, api);
    if (handle != 0) call(0x10800864, load32(handle + 8, api), load32(api->scratch, api), 0, 0, 0, 0, api);
}

/* 10880858: one float; the same handle set: its word +0x74 becomes the float's bits when the handle's +0xc is nonzero. */
void px_battle_mid_10880858(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_5_api *api)
{
    const uint32_t index = load32(command + 0xc, api);
    read_argument(reader, READ_FLOAT, api->scratch, api);
    const uint32_t handle = load32(object + 4 * index + 0x414, api);
    if (handle == 0) return;
    if (load32(handle + 0xc, api) != 0) store32(handle + 0x74, load32(api->scratch, api), api);
}

/* 1088070c: one float; below 0.0 (an ordered comparison, so not NaN) it is replaced by 50.0 (also in the buffer); stored to object+0xf8. */
void px_battle_mid_1088070c(uint32_t reader, uint32_t object, const struct px_battle_mid_5_api *api)
{
    read_argument(reader, READ_FLOAT, api->scratch, api);
    uint32_t bits = load32(api->scratch, api);
    if (as_float(bits) < as_float(0x00000000u)) {
        bits = 0x42480000u;
        store32(api->scratch, bits, api);
    }
    store32(object + 0xf8, bits, api);
}

/* 10883888 and 10885080: two vectors (buffer +0 and +0xc) copied, a word at a time, into the two places of every entry of the command's list. */
static void copy_vectors(uint32_t reader, uint32_t object, uint32_t command, uint32_t first, uint32_t second,
                         const struct px_battle_mid_5_api *api)
{
    const uint32_t index = load32(command + 0xc, api);
    read_argument(reader, READ_VECTOR, api->scratch, api);
    read_argument(reader, READ_VECTOR, api->scratch + 0xc, api);
    const uint32_t base = object + 4 * index;
    const int32_t count = (int32_t)load32(base + 0x45c, api);
    for (int32_t i = 0; i < count; ++i) {
        const uint32_t entry = load32(load32(base + 0x448, api) + 4 * (uint32_t)i, api);
        if (entry == 0) continue;
        uint32_t words[3];
        for (uint32_t k = 0; k < 3; ++k) words[k] = load32(api->scratch + 4 * k, api);
        for (uint32_t k = 0; k < 3; ++k) store32(entry + first + 4 * k, words[k], api);
        for (uint32_t k = 0; k < 3; ++k) words[k] = load32(api->scratch + 0xc + 4 * k, api);
        for (uint32_t k = 0; k < 3; ++k) store32(entry + second + 4 * k, words[k], api);
    }
}

void px_battle_mid_10883888(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_5_api *api)
{
    copy_vectors(reader, object, command, 0x11c, 0x128, api);
}

void px_battle_mid_10885080(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_5_api *api)
{
    copy_vectors(reader, object, command, 0x104, 0x110, api);
}

/* 10884af0: one integer; 10857848 on the object with its truth value, twice. */
void px_battle_mid_10884af0(uint32_t reader, uint32_t object, const struct px_battle_mid_5_api *api)
{
    read_argument(reader, READ_INTEGER, api->scratch, api);
    const uint32_t flag = load32(api->scratch, api) != 0;
    call(0x10857848, object, flag, flag, 0, 0, 0, api);
}

/* 108853a0 and 10888130: one integer; every entry of the command's list is called through its method +0xa8 with the truth value. */
void px_battle_mid_108853a0(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_5_api *api)
{
    const uint32_t index = load32(command + 0xc, api);
    read_argument(reader, READ_INTEGER, api->scratch, api);
    const uint32_t base = object + 4 * index;
    const int32_t count = (int32_t)load32(base + 0x324, api);
    for (int32_t i = 0; i < count; ++i) {
        const uint32_t entry = load32(load32(base + 0x34c, api) + 4 * (uint32_t)i, api);
        const uint32_t flag = load32(api->scratch, api) != 0;
        call(load32(load32(entry, api) + 0xa8, api), entry, flag, 0, 0, 0, 0, api);
    }
}

void px_battle_mid_10888130(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_5_api *api)
{
    const uint32_t index = load32(command + 0xc, api);
    read_argument(reader, READ_INTEGER, api->scratch, api);
    const uint32_t base = object + 4 * index;
    const int32_t count = (int32_t)load32(base + 0x2d4, api);
    for (int32_t i = 0; i < count; ++i) {
        if ((int32_t)load32(base + 0x2d4, api) <= i) continue;
        const uint32_t entry = load32(load32(base + 0x2fc, api) + 4 * (uint32_t)i, api);
        if (entry == 0) continue;
        const uint32_t flag = load32(api->scratch, api) != 0;
        call(load32(load32(entry, api) + 0xa8, api), entry, flag, 0, 0, 0, 0, api);
    }
}

/* 1088638c: two integers, read and dropped. */
void px_battle_mid_1088638c(uint32_t reader, const struct px_battle_mid_5_api *api)
{
    read_argument(reader, READ_INTEGER, api->scratch, api);
    read_argument(reader, READ_INTEGER, api->scratch + 4, api);
}

/* 10887a0c: one integer, the index of the word at object+4*index+0x6d0 (written back to the buffer). With that word 0 or 2 the byte +0x34a
 * of the object at +0x190 is set and the global's words +0xc8, +0xcc go to its +0x35c, +0x360; otherwise the byte +0x34b and the words +0xe0,
 * +0xe4 to +0x364, +0x368. */
void px_battle_mid_10887a0c(uint32_t reader, uint32_t object, const struct px_battle_mid_5_api *api)
{
    read_argument(reader, READ_INTEGER, api->scratch, api);
    const uint32_t word = load32(object + 4 * load32(api->scratch, api) + 0x6d0, api);
    store32(api->scratch, word, api);
    const uint32_t target = load32(object + 0x190, api);
    if (word == 0 || word == 2) {
        store8(target + 0x34a, 1, api);
        const uint32_t high = load32(api->pair_global + 0xcc, api);
        const uint32_t low = load32(api->pair_global + 0xc8, api);
        store32(target + 0x35c, low, api);
        store32(target + 0x360, high, api);
    } else {
        store8(target + 0x34b, 1, api);
        const uint32_t high = load32(api->pair_global + 0xe4, api);
        const uint32_t low = load32(api->pair_global + 0xe0, api);
        store32(target + 0x364, low, api);
        store32(target + 0x368, high, api);
    }
}

/* 10887ac8: one integer; its low halfword as a float times the constant at 10887b00 (0x3c8efa35, the degree-to-radian factor), stored at +0x1f0 of the object at +0x2ac. */
void px_battle_mid_10887ac8(uint32_t reader, uint32_t object, const struct px_battle_mid_5_api *api)
{
    read_argument(reader, READ_INTEGER, api->scratch, api);
    const uint32_t value = load32(api->scratch, api) & 0xffff;
    const float result = (float)value * as_float(0x3c8efa35u);
    store32(load32(object + 0x2ac, api) + 0x1f0, as_bits(result), api);
}

/* 10882108 and 10885748: two integers; the object 1086e340(object, first, 0) (when found) is asked through its method +0x98 and, when that answers,
 * through the method +0x100 (+0x104) with the truth value of the second integer. The method table is read again after the first call. */
static void ask_object(uint32_t reader, uint32_t object, uint32_t method, const struct px_battle_mid_5_api *api)
{
    read_argument(reader, READ_INTEGER, api->scratch, api);
    read_argument(reader, READ_INTEGER, api->scratch + 4, api);
    const uint32_t found = call(0x1086e340, object, load32(api->scratch, api), 0, 0, 0, 0, api);
    if (found == 0) return;
    if (call(load32(load32(found, api) + 0x98, api), found, 0, 0, 0, 0, 0, api) == 0) return;
    const uint32_t flag = load32(api->scratch + 4, api) != 0;
    call(load32(load32(found, api) + method, api), found, flag, 0, 0, 0, 0, api);
}

void px_battle_mid_10882108(uint32_t reader, uint32_t object, const struct px_battle_mid_5_api *api)
{
    ask_object(reader, object, 0x100, api);
}

void px_battle_mid_10885748(uint32_t reader, uint32_t object, const struct px_battle_mid_5_api *api)
{
    ask_object(reader, object, 0x104, api);
}

/* 10882cb4: a vector (buffer +0..+0xb) and an integer (+0xc); with the integer 1 and the object's byte +0x25d nonzero the vector's third component
 * changes sign; then 10800fb4 with the word at object+0xc8 and the vector. */
void px_battle_mid_10882cb4(uint32_t reader, uint32_t object, const struct px_battle_mid_5_api *api)
{
    read_argument(reader, READ_VECTOR, api->scratch, api);
    read_argument(reader, READ_INTEGER, api->scratch + 0xc, api);
    if (load32(api->scratch + 0xc, api) == 1 && load8(object + 0x25d, api) != 0)
        store32(api->scratch + 8, load32(api->scratch + 8, api) ^ 0x80000000u, api);
    call(0x10800fb4, load32(object + 0xc8, api), api->scratch, 0, 0, 0, 0, api);
}

/* 10889668: six integer pairs (buffer +0x4*i and +0x18+4*i); the first array's word the byte object+0x73d indexes, when nonzero: 1080107c with the
 * reader; the second array's word the same byte (read again) indexes goes into the reader at +0x18. */
void px_battle_mid_10889668(uint32_t reader, uint32_t object, const struct px_battle_mid_5_api *api)
{
    for (uint32_t i = 0; i < 6; ++i) {
        read_argument(reader, READ_INTEGER, api->scratch + 4 * i, api);
        read_argument(reader, READ_INTEGER, api->scratch + 0x18 + 4 * i, api);
    }
    if (load32(api->scratch + 4 * load8(object + 0x73d, api), api) != 0) call(0x1080107c, reader, 0, 0, 0, 0, 0, api);
    store32(reader + 0x18, load32(api->scratch + 0x18 + 4 * load8(object + 0x73d, api), api), api);
}

/* 108866cc: an integer (buffer +0xc) and a vector (+0x10); 1085419c with the object, the entry at object+4*index+0x470, command+8 minus command+4,
 * the integer and the vector's address (the fifth argument, also stored at the frame's +0). */
void px_battle_mid_108866cc(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_5_api *api)
{
    const uint32_t first = load32(command + 4, api);
    const uint32_t second = load32(command + 8, api);
    const uint32_t index = load32(command + 0xc, api);
    read_argument(reader, READ_INTEGER, api->scratch + 0xc, api);
    read_argument(reader, READ_VECTOR, api->scratch + 0x10, api);
    const uint32_t entry = load32(object + 4 * index + 0x470, api);
    store32(api->scratch, api->scratch + 0x10, api);
    call(0x1085419c, object, entry, second - first, load32(api->scratch + 0xc, api), api->scratch + 0x10, 0, api);
}

/* 10880250: the nodes of the list at the global's +0x60 (next at +4) whose byte +0x3b is the object's byte +0x19 and whose byte +0x10 is 5 get
 * bit 30 set in their word +0x18. */
void px_battle_mid_10880250(uint32_t object, const struct px_battle_mid_5_api *api)
{
    const uint32_t wanted = load8(object + 0x19, api);
    for (uint32_t node = load32(api->list_global + 0x60, api); node != 0; node = load32(node + 4, api)) {
        if (load8(node + 0x3b, api) == wanted && load8(node + 0x10, api) == 5)
            store32(node + 0x18, load32(node + 0x18, api) | 0x40000000u, api);
    }
}

/* 108a5378: the nodes 1084d3c0(1), then 1084d370 of each, until one has the halfword +0x38 equal to the argument. */
uint32_t px_battle_mid_108a5378(uint32_t value, const struct px_battle_mid_5_api *api)
{
    for (uint32_t node = call(0x1084d3c0, 1, 0, 0, 0, 0, 0, api); node != 0; node = call(0x1084d370, node, 0, 0, 0, 0, 0, api)) {
        if (load16(node + 0x38, api) == value) return 1;
    }
    return 0;
}

/* 108a08f0: the battler is 108707d4 of the context's +8 and 1085dc68(context, mode). With the mode 1 or 3 the result is the battler's value 0x11
 * (10874420, low byte). Otherwise that value is returned unless it is not 0x17, 0x2a or 0x47 and the byte of the table at the battler's byte +0x19 is
 * 0: then each of the three bytes of the word is turned into a candidate (10800b9c from the battler's halfword +0xc and byte +0x153, then
 * 10800ba4 with the byte), the nonzero candidates are listed and one is picked with 10800484 over their count. */
uint32_t px_battle_mid_108a08f0(uint32_t context, uint32_t mode, const struct px_battle_mid_5_api *api)
{
    const uint32_t resolved = call(0x1085dc68, context, mode, 0, 0, 0, 0, api);
    const uint32_t battler = call(0x108707d4, load32(context + 8, api), resolved, 0, 0, 0, 0, api);
    const uint32_t first = call(0x10874420, battler, 0x11, 0, 0, 0, 0, api) & 0xff;
    if (mode == 1 || mode == 3) return first;
    if (first == 0x17 || first == 0x2a || first == 0x47) return first;
    if (load8(api->byte_table + load8(battler + 0x19, api), api) != 0) return first;
    const uint32_t word = load32(api->byte_word, api);
    const uint32_t halfword = load16(battler + 0xc, api);
    const uint32_t form = load8(battler + 0x153, api);
    uint8_t list[3];
    uint32_t count = 0;
    for (uint32_t k = 0; k < 3; ++k) {
        const uint32_t byte = (word >> (8 * k)) & 0xff;
        call(0x10800b9c, halfword, form, 0, 0, 0, 0, api);
        const uint32_t candidate = call(0x10800ba4, byte, 0, 0, 0, 0, 0, api) & 0xff;
        if (candidate != 0) list[count++] = (uint8_t)candidate;
    }
    if (count == 0) return first;
    return list[call(0x10800484, count, 0, 0, 0, 0, 0, api)];
}

/* 10882338, case 4c: with the flag (the first argument's truth value), the best 10854cdc over the slot at +0x1c's entries (14 bytes from +0x11c,
 * as many as its byte +0x152) is nonzero for the slot itself ("mine"); then for each member of the team of the slot (as in the case 1b, from the
 * index 1086f7c8 returns), a member with a nonzero value 0xd whose own best over its entries (all asked for the member's and the slot at +0x20's
 * +0x19 bytes) is nonzero while mine is not makes the result 1. The slot and team bounds, and the entry counts, are checked by the abort helper,
 * which returns. */
uint32_t px_battle_mid_10882338(uint32_t context, uint32_t arguments, const struct px_battle_mid_5_api *api)
{
    const uint32_t flag = load32(arguments, api) != 0;
    const uint32_t slot_index = load8(context + 0xc2, api);
    const uint32_t table = load32(context, api);
    if (slot_index >= 10) abort_battle(api);
    const uint32_t object = load32(context + 8, api);
    const uint32_t team = load8(table + slot_index + 0x7ec, api);
    if (team >= 4) abort_battle(api);
    const uint32_t list = object + 28 * team + 4;
    const uint32_t start = call(0x1086f7c8, load32(context, api), team, 0, 0, 0, 0, api);
    const uint32_t size = load8(list + 0x18, api);
    const uint32_t slot = load32(context + 0x1c, api);
    const uint32_t other = load32(context + 0x20, api);
    uint32_t mine = 0;
    const uint32_t count = load8(slot + 0x152, api);
    const uint32_t first = load8(slot + 0x19, api);
    const uint32_t second = load8(other + 0x19, api);
    if (count > 0) {
        uint32_t largest = 0;
        for (uint32_t i = 0; count > i; ++i) {
            if (load8(slot + 0x152, api) <= (i & 0xff)) abort_battle(api);
            const uint32_t word = load16(slot + 0x100 + 14 * (i & 0xff) + 0x1c, api);
            const uint32_t got = call(0x10854cdc, load32(context + 4, api), first, second, word, 1, flag, api);
            if (largest < got) largest = got;
        }
        mine = largest != 0;
    }
    for (uint32_t k = start; size > k; ++k) {
        const uint32_t index = k & 0xff;
        const uint32_t member = load8(list + 0x18, api) > index ? load32(list + 4 * index, api) : 0;
        if (call(0x10874420, member, 0xd, 0, 0, 0, 0, api) == 0) continue;
        const uint32_t member_first = load8(member + 0x19, api);
        const uint32_t member_count = load8(member + 0x152, api);
        const uint32_t other_byte = load8(other + 0x19, api);
        uint32_t best = 0;
        uint32_t reached = 0;
        if (member_count > 0) {
            for (uint32_t i = 0; member_count > i; ++i) {
                if (load8(member + 0x152, api) <= (i & 0xff)) abort_battle(api);
                const uint32_t word = load16(member + 0x100 + 14 * (i & 0xff) + 0x1c, api);
                const uint32_t got = call(0x10854cdc, load32(context + 4, api), member_first, other_byte, word, 1, flag, api);
                if (best < got) best = got;
            }
            reached = best != 0;
        }
        if (reached > mine) return 1;
    }
    return 0;
}
