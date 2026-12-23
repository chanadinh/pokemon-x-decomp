#include "battle_mid_6.h"

#define READ_INTEGER 0x10800504u
#define READ_FLOAT 0x10801accu
#define READ_VECTOR 0x10801ab4u
#define READ_BYTES 0x10801af4u
#define FIND_OBJECT 0x1086e340u

static uint32_t load8(uint32_t at, const struct px_battle_mid_6_api *api)
{
    return api->memory->load8(api->memory->user, at);
}

static uint32_t load16(uint32_t at, const struct px_battle_mid_6_api *api)
{
    return api->memory->load16(api->memory->user, at);
}

static uint32_t load32(uint32_t at, const struct px_battle_mid_6_api *api)
{
    return api->memory->load32(api->memory->user, at);
}

static void store8(uint32_t at, uint32_t value, const struct px_battle_mid_6_api *api)
{
    api->memory->store8(api->memory->user, at, (uint8_t)value);
}

static void store16(uint32_t at, uint32_t value, const struct px_battle_mid_6_api *api)
{
    api->memory->store16(api->memory->user, at, (uint16_t)value);
}

static void store32(uint32_t at, uint32_t value, const struct px_battle_mid_6_api *api)
{
    api->memory->store32(api->memory->user, at, value);
}

static uint32_t call(uint32_t function, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f,
                     const struct px_battle_mid_6_api *api)
{
    return api->call(api->user, function, a, b, c, d, e, f);
}

/* An argument reader: (reader, buffer, 1) fills the buffer at `into` (a word, a float or a 12-byte vector). */
static void read_argument(uint32_t reader, uint32_t function, uint32_t into, const struct px_battle_mid_6_api *api)
{
    call(function, reader, into, 1, 0, 0, 0, api);
}

/* A method of the object at `object`: the word `offset` of its table, which is read at each use. */
static uint32_t method(uint32_t object, uint32_t offset, const struct px_battle_mid_6_api *api)
{
    return load32(load32(object, api) + offset, api);
}

/* 10881278, 1088777c and 1088434c: two integers. With the first 1 every object 1086e340(object, 1, i) finds for the
 * count 108567f8(object) (signed, none when it is not above 0) is visited, otherwise the one for index 0. A found object answering
 * the method +0x98 is given the truth value of the second integer: through the method +0xfc (also a 0), the method +0x108, or, when the
 * byte object+0xed is set, 10800a6c(word object+0x1ec, word found+0xa4, truth value, -1). */
enum { VISIT_FC, VISIT_108, VISIT_EXPANDED };

static void visit_found(uint32_t reader, uint32_t object, unsigned kind, const struct px_battle_mid_6_api *api)
{
    read_argument(reader, READ_INTEGER, api->scratch, api);
    read_argument(reader, READ_INTEGER, api->scratch + 4, api);
    int32_t count = 1;
    if (load32(api->scratch, api) == 1) {
        count = (int32_t)call(0x108567f8, object, 0, 0, 0, 0, 0, api);
        if (count <= 0) return;
    }
    for (int32_t i = 0; i < count; ++i) {
        const uint32_t found = call(FIND_OBJECT, object, load32(api->scratch, api), (uint32_t)i, 0, 0, 0, api);
        if (found == 0) continue;
        if (call(method(found, 0x98, api), found, 0, 0, 0, 0, 0, api) == 0) continue;
        const uint32_t flag = load32(api->scratch + 4, api) != 0;
        if (kind == VISIT_FC) {
            call(method(found, 0xfc, api), found, flag, 0, 0, 0, 0, api);
        } else if (kind == VISIT_108) {
            call(method(found, 0x108, api), found, flag, 0, 0, 0, 0, api);
        } else if (load8(object + 0xed, api) != 0) {
            call(0x10800a6c, load32(object + 0x1ec, api), load32(found + 0xa4, api), flag, 0xffffffffu, 0, 0, api);
        }
    }
}

void px_battle_mid_10881278(uint32_t reader, uint32_t object, const struct px_battle_mid_6_api *api)
{
    visit_found(reader, object, VISIT_FC, api);
}

void px_battle_mid_1088777c(uint32_t reader, uint32_t object, const struct px_battle_mid_6_api *api)
{
    visit_found(reader, object, VISIT_108, api);
}

void px_battle_mid_1088434c(uint32_t reader, uint32_t object, const struct px_battle_mid_6_api *api)
{
    visit_found(reader, object, VISIT_EXPANDED, api);
}

/* 108863bc: three integers; the object 1086e340(object, first, 0) finds, when it answers +0x98: method +0xd0 with the low byte of the second
 * integer, method +0xcc with 0 (the table read again each time), and with the third integer 1 the word +0x74 becomes 0x13. */
void px_battle_mid_108863bc(uint32_t reader, uint32_t object, const struct px_battle_mid_6_api *api)
{
    read_argument(reader, READ_INTEGER, api->scratch, api);
    read_argument(reader, READ_INTEGER, api->scratch + 4, api);
    read_argument(reader, READ_INTEGER, api->scratch + 8, api);
    const uint32_t found = call(FIND_OBJECT, object, load32(api->scratch, api), 0, 0, 0, 0, api);
    if (found == 0) return;
    if (call(method(found, 0x98, api), found, 0, 0, 0, 0, 0, api) == 0) return;
    call(method(found, 0xd0, api), found, load32(api->scratch + 4, api) & 0xff, 0, 0, 0, 0, api);
    call(method(found, 0xcc, api), found, 0, 0, 0, 0, 0, api);
    if (load32(api->scratch + 8, api) == 1) store32(found + 0x74, 0x13, api);
}

/* 10882d18, 10887194 and 10885f14: two integers; the handle h = 10854a98(word object+0x1a0, 0x22, first, 0), with 108003a4(0, 0, 0)
 * (the abort helper, which returns) when it is 0, and then for each of the count (signed, read once) entries of the command's list (entry
 * word +0x34c list, count +0x324): 1085f5fc(entry, h, x, y, truth value of the second integer), the truth value also stored at the frame's +0.
 * 10885f14 calls only for an entry whose word +0xb0 is nonzero. */
static void apply_handle(uint32_t reader, uint32_t object, uint32_t command, uint32_t x, uint32_t y, int gated,
                         const struct px_battle_mid_6_api *api)
{
    const uint32_t index = load32(command + 0xc, api);
    read_argument(reader, READ_INTEGER, api->scratch + 4, api);
    read_argument(reader, READ_INTEGER, api->scratch + 8, api);
    const uint32_t handle = call(0x10854a98, load32(object + 0x1a0, api), 0x22, load32(api->scratch + 4, api), 0, 0, 0, api);
    if (handle == 0) call(0x108003a4, 0, 0, 0, 0, 0, 0, api);
    const uint32_t base = object + 4 * index;
    const int32_t count = (int32_t)load32(base + 0x324, api);
    for (int32_t i = 0; i < count; ++i) {
        const uint32_t entry = load32(load32(base + 0x34c, api) + 4 * (uint32_t)i, api);
        const uint32_t flag = load32(api->scratch + 8, api) != 0;
        if (gated && load32(entry + 0xb0, api) == 0) continue;
        store32(api->scratch, flag, api);
        call(0x1085f5fc, entry, handle, x, y, flag, 0, api);
    }
}

void px_battle_mid_10882d18(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api)
{
    apply_handle(reader, object, command, 2, 0, 0, api);
}

void px_battle_mid_10887194(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api)
{
    apply_handle(reader, object, command, 3, 1, 0, api);
}

void px_battle_mid_10885f14(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api)
{
    apply_handle(reader, object, command, 2, 2, 1, api);
}

/* 10884f20 and 10884fd0: two integers (frame +0, +4); for every non-null entry of the command's list (word +0x448, count +0x45c, signed, read
 * once) the handle h = 10854a98(word object+0x1a0, 0x22, first, 0): when set, the word +0x70 of the entry is h and its byte +0x6c the truth
 * value of the second integer; otherwise 108003a4(0, 0, 0). */
static void store_handle(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api)
{
    const uint32_t index = load32(command + 0xc, api);
    read_argument(reader, READ_INTEGER, api->scratch, api);
    read_argument(reader, READ_INTEGER, api->scratch + 4, api);
    const uint32_t base = object + 4 * index;
    const int32_t count = (int32_t)load32(base + 0x45c, api);
    for (int32_t i = 0; i < count; ++i) {
        const uint32_t entry = load32(load32(base + 0x448, api) + 4 * (uint32_t)i, api);
        if (entry == 0) continue;
        const uint32_t handle = call(0x10854a98, load32(object + 0x1a0, api), 0x22, load32(api->scratch, api), 0, 0, 0, api);
        if (handle != 0) {
            store32(entry + 0x70, handle, api);
            store8(entry + 0x6c, load32(api->scratch + 4, api) != 0, api);
        } else {
            call(0x108003a4, 0, 0, 0, 0, 0, 0, api);
        }
    }
}

void px_battle_mid_10884f20(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api)
{
    store_handle(reader, object, command, api);
}

void px_battle_mid_10884fd0(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api)
{
    store_handle(reader, object, command, api);
}

/* 10885e74 and 10888894: an integer (frame +4) and a vector (+8); the span is command+8 minus command+4. For each of the count (signed, read
 * once) entries of the command's list, the vector's three words are copied to the frame's +0x14 and, for a non-null entry,
 * 1085419c(object, entry, span, integer, the frame's +0x14 (also stored at +0)). 10885e74 walks the list at +0x34c (count +0x324);
 * 10888894 the list at +0x2fc (count +0x2d4, read again on each pass, a pass beyond it has the entry 0), and does nothing for an index of 10 or more. */
static void copy_to_frame(const struct px_battle_mid_6_api *api)
{
    uint32_t words[3];
    for (uint32_t k = 0; k < 3; ++k) words[k] = load32(api->scratch + 8 + 4 * k, api);
    for (uint32_t k = 0; k < 3; ++k) store32(api->scratch + 0x14 + 4 * k, words[k], api);
}

void px_battle_mid_10885e74(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api)
{
    const uint32_t span = load32(command + 8, api) - load32(command + 4, api);
    const uint32_t index = load32(command + 0xc, api);
    read_argument(reader, READ_INTEGER, api->scratch + 4, api);
    read_argument(reader, READ_VECTOR, api->scratch + 8, api);
    const uint32_t base = object + 4 * index;
    const int32_t count = (int32_t)load32(base + 0x324, api);
    for (int32_t i = 0; i < count; ++i) {
        const uint32_t entry = load32(load32(base + 0x34c, api) + 4 * (uint32_t)i, api);
        copy_to_frame(api);
        if (entry == 0) continue;
        store32(api->scratch, api->scratch + 0x14, api);
        call(0x1085419c, object, entry, span, load32(api->scratch + 4, api), api->scratch + 0x14, 0, api);
    }
}

void px_battle_mid_10888894(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api)
{
    const uint32_t span = load32(command + 8, api) - load32(command + 4, api);
    const uint32_t index = load32(command + 0xc, api);
    read_argument(reader, READ_INTEGER, api->scratch + 4, api);
    read_argument(reader, READ_VECTOR, api->scratch + 8, api);
    const uint32_t base = object + 4 * index;
    const int32_t count = (int32_t)load32(base + 0x2d4, api);
    for (int32_t i = 0; i < count; ++i) {
        uint32_t entry = 0;
        if ((int32_t)load32(base + 0x2d4, api) > i) entry = load32(load32(base + 0x2fc, api) + 4 * (uint32_t)i, api);
        copy_to_frame(api);
        if (index >= 10) continue;
        if (entry == 0) continue;
        store32(api->scratch, api->scratch + 0x14, api);
        call(0x1085419c, object, entry, span, load32(api->scratch + 4, api), api->scratch + 0x14, 0, api);
    }
}

/* 10883ba8 and 108873c8: a vector (frame +4) and an integer (+0x10); the span is command+8 minus command+4. For each entry of the command's list
 * (10883ba8: word +0x34c, count +0x324 read once; 108873c8: word +0x2fc, count +0x2d4 read once and again on each pass, a pass beyond it
 * has the entry 0, and nothing is done for an index of 10 or more, nor for the entry 0): with the integer nonzero and the byte object+0x25d
 * nonzero the entry is told through its method +0x88 with 1 (10883ba8 does this even for a null entry); a non-null entry is then given,
 * for the span 0, its method +0xc with the vector's address and otherwise 10857b60(word object+0x194, entry, its method +8's answer, the
 * vector's address, span), the span also stored at the frame's +0. */
static void tell_entry(uint32_t object, uint32_t entry, const struct px_battle_mid_6_api *api)
{
    if (load32(api->scratch + 0x10, api) != 0 && load8(object + 0x25d, api) != 0)
        call(method(entry, 0x88, api), entry, 1, 0, 0, 0, 0, api);
}

static void give_entry(uint32_t object, uint32_t entry, uint32_t span, const struct px_battle_mid_6_api *api)
{
    if (span == 0) {
        call(method(entry, 0xc, api), entry, api->scratch + 4, 0, 0, 0, 0, api);
        return;
    }
    const uint32_t answer = call(method(entry, 8, api), entry, 0, 0, 0, 0, 0, api);
    store32(api->scratch, span, api);
    call(0x10857b60, load32(object + 0x194, api), entry, answer, api->scratch + 4, span, 0, api);
}

void px_battle_mid_10883ba8(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api)
{
    const uint32_t span = load32(command + 8, api) - load32(command + 4, api);
    const uint32_t index = load32(command + 0xc, api);
    read_argument(reader, READ_VECTOR, api->scratch + 4, api);
    read_argument(reader, READ_INTEGER, api->scratch + 0x10, api);
    const uint32_t base = object + 4 * index;
    const int32_t count = (int32_t)load32(base + 0x324, api);
    for (int32_t i = 0; i < count; ++i) {
        const uint32_t entry = load32(load32(base + 0x34c, api) + 4 * (uint32_t)i, api);
        tell_entry(object, entry, api);
        if (entry == 0) continue;
        give_entry(object, entry, span, api);
    }
}

void px_battle_mid_108873c8(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api)
{
    const uint32_t span = load32(command + 8, api) - load32(command + 4, api);
    const uint32_t index = load32(command + 0xc, api);
    read_argument(reader, READ_VECTOR, api->scratch + 4, api);
    read_argument(reader, READ_INTEGER, api->scratch + 0x10, api);
    const uint32_t base = object + 4 * index;
    const int32_t count = (int32_t)load32(base + 0x2d4, api);
    for (int32_t i = 0; i < count; ++i) {
        uint32_t entry = 0;
        if ((int32_t)load32(base + 0x2d4, api) > i) entry = load32(load32(base + 0x2fc, api) + 4 * (uint32_t)i, api);
        if (index >= 10) continue;
        if (entry == 0) continue;
        tell_entry(object, entry, api);
        give_entry(object, entry, span, api);
    }
}

/* 108837c0: a float (frame +8), an integer (+0x18), two integers (+4, +0xc) and a float (+0x10); into every non-null entry of the command's list
 * (word +0x448, count +0x45c, signed, read once): the first float's bits at +0x1d8, the byte +0x1dc the truth value of the first integer, the
 * words +0x1e0, +0x1e4 the next two integers and +0x1e8 the second float's bits. */
void px_battle_mid_108837c0(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api)
{
    const uint32_t index = load32(command + 0xc, api);
    read_argument(reader, READ_FLOAT, api->scratch + 8, api);
    read_argument(reader, READ_INTEGER, api->scratch + 0x18, api);
    read_argument(reader, READ_INTEGER, api->scratch + 4, api);
    read_argument(reader, READ_INTEGER, api->scratch + 0xc, api);
    read_argument(reader, READ_FLOAT, api->scratch + 0x10, api);
    const uint32_t base = object + 4 * index;
    const int32_t count = (int32_t)load32(base + 0x45c, api);
    for (int32_t i = 0; i < count; ++i) {
        const uint32_t entry = load32(load32(base + 0x448, api) + 4 * (uint32_t)i, api);
        if (entry == 0) continue;
        store32(entry + 0x1d8, load32(api->scratch + 8, api), api);
        store8(entry + 0x1dc, load32(api->scratch + 0x18, api) != 0, api);
        store32(entry + 0x1e0, load32(api->scratch + 4, api), api);
        store32(entry + 0x1e4, load32(api->scratch + 0xc, api), api);
        store32(entry + 0x1e8, load32(api->scratch + 0x10, api), api);
    }
}

/* 1088133c: two integers (frame +0xc, +8) and a vector (+0x10); the span is command+8 minus command+4 and E the entry at object+4*index+0x470.
 * With the first integer 0 the entry taken is the first of the list at +0x2fc of the list the second integer selects (count +0x2d4, nothing when
 * it is not above 0), with 1 the first of the list at +0x34c, for any other value nothing happens; a null first entry also does nothing.
 * E is given the vector through its method +0x18, then the first entry at +0x7c, 0 at +0x80, the span at +0x84 and the byte 1 at +0x88. */
void px_battle_mid_1088133c(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api)
{
    const uint32_t span = load32(command + 8, api) - load32(command + 4, api);
    const uint32_t index = load32(command + 0xc, api);
    read_argument(reader, READ_INTEGER, api->scratch + 0xc, api);
    read_argument(reader, READ_INTEGER, api->scratch + 8, api);
    read_argument(reader, READ_VECTOR, api->scratch + 0x10, api);
    const uint32_t target = load32(object + 4 * index + 0x470, api);
    const uint32_t mode = load32(api->scratch + 0xc, api);
    uint32_t list;
    if (mode == 0) {
        const uint32_t base = object + 4 * load32(api->scratch + 8, api);
        if ((int32_t)load32(base + 0x2d4, api) <= 0) return;
        list = load32(base + 0x2fc, api);
    } else if (mode == 1) {
        list = load32(object + 4 * load32(api->scratch + 8, api) + 0x34c, api);
    } else {
        return;
    }
    const uint32_t first = load32(list, api);
    if (first == 0) return;
    call(method(target, 0x18, api), target, api->scratch + 0x10, 0, 0, 0, 0, api);
    store32(target + 0x7c, first, api);
    store32(target + 0x80, 0, api);
    store32(target + 0x84, span, api);
    store8(target + 0x88, 1, api);
}

/* 10882068: two integers (frame +4, +0x1c) and a vector (+0xc); E is the entry at object+4*index+0x470 and the span command+8 minus command+4.
 * E is given the vector through its method +0x18; its byte +0x78 becomes the low byte of 10855c34(object, first, 0), the words +0x80 and
 * +0x84 the second integer and the span, and its byte +0x88 becomes 1. */
void px_battle_mid_10882068(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api)
{
    const uint32_t span = load32(command + 8, api) - load32(command + 4, api);
    const uint32_t index = load32(command + 0xc, api);
    read_argument(reader, READ_INTEGER, api->scratch + 4, api);
    read_argument(reader, READ_INTEGER, api->scratch + 0x1c, api);
    read_argument(reader, READ_VECTOR, api->scratch + 0xc, api);
    const uint32_t target = load32(object + 4 * index + 0x470, api);
    const uint32_t found = call(0x10855c34, object, load32(api->scratch + 4, api), 0, 0, 0, 0, api);
    call(method(target, 0x18, api), target, api->scratch + 0xc, 0, 0, 0, 0, api);
    store8(target + 0x78, found, api);
    store32(target + 0x80, load32(api->scratch + 0x1c, api), api);
    store32(target + 0x84, span, api);
    store8(target + 0x88, 1, api);
}

/* 10880748: an integer read and dropped; the span is command+8 minus command+4, 0x28 when it is 0. For each of the six slots (word
 * object+4*i+0x798 of the table at object+0x190, read again each time, null skipped) with the owner o = its word +0xc: the value
 * 10874420(o, 0xd) and 10874420(o, 0xe) (dropped); a slot whose word +4 (an object) answers nonzero through its method +0xbc, or whose word
 * +0x40 already is the value, is left alone; otherwise, unless 1085f844(o) answers nonzero while the word +0x3c is 0, its byte +0x35
 * is cleared; then the byte +0x50 is 1, the word +0x40 the value, +0x48 the span and +0x4c 5. */
void px_battle_mid_10880748(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api)
{
    uint32_t span = load32(command + 8, api) - load32(command + 4, api);
    read_argument(reader, READ_INTEGER, api->scratch, api);
    if (span == 0) span = 0x28;
    for (uint32_t i = 0; i < 6; ++i) {
        const uint32_t slot = load32(load32(object + 0x190, api) + 4 * i + 0x798, api);
        if (slot == 0) continue;
        const uint32_t value = call(0x10874420, load32(slot + 0xc, api), 0xd, 0, 0, 0, 0, api);
        call(0x10874420, load32(slot + 0xc, api), 0xe, 0, 0, 0, 0, api);
        const uint32_t owner = load32(slot + 4, api);
        if (call(method(owner, 0xbc, api), owner, 0, 0, 0, 0, 0, api) != 0) continue;
        if (load32(slot + 0x40, api) == value) continue;
        if (call(0x1085f844, load32(slot + 0xc, api), 0, 0, 0, 0, 0, api) == 0 || load32(slot + 0x3c, api) != 0)
            store8(slot + 0x35, 0, api);
        store8(slot + 0x50, 1, api);
        store32(slot + 0x40, value, api);
        store32(slot + 0x48, span, api);
        store32(slot + 0x4c, 5, api);
    }
}

/* 1089e240: an integer; E is the entry at object+4*10855c34(object, integer, 0)+0x100. A null E, or one that does not answer the method +0x98,
 * does nothing. Otherwise the object q is the method +0x20 of E's word +0x68 given that word and the low byte of the word +0x6c; when E's halfword
 * +0x138 is 0x2a9 and its halfword +0x13a differs from the byte q+0x153 that byte becomes the halfword and 108011b4(word E+0x12c, byte) is called. */
void px_battle_mid_1089e240(uint32_t reader, uint32_t object, const struct px_battle_mid_6_api *api)
{
    read_argument(reader, READ_INTEGER, api->scratch, api);
    const uint32_t index = call(0x10855c34, object, load32(api->scratch, api), 0, 0, 0, 0, api);
    const uint32_t target = load32(object + 4 * index + 0x100, api);
    if (target == 0) return;
    if (call(method(target, 0x98, api), target, 0, 0, 0, 0, 0, api) == 0) return;
    const uint32_t part = load32(target + 0x68, api);
    const uint32_t other = call(method(part, 0x20, api), part, load32(target + 0x6c, api) & 0xff, 0, 0, 0, 0, api);
    if (load16(target + 0x138, api) != 0x2a9) return;
    const uint32_t byte = load8(other + 0x153, api);
    if (load16(target + 0x13a, api) == byte) return;
    store16(target + 0x13a, byte, api);
    call(0x108011b4, load32(target + 0x12c, api), byte, 0, 0, 0, 0, api);
}

/* 10886758: three integers (frame +4, +0xc, +0x10). The first is written back as the word at object+4*first+0x6d0, w. When the second integer is 8
 * and w is 0, the answer of the method +0xf4 of the object (1 or 2) makes the second integer (also stored at +0xc) 9 or 10, any other answer
 * leaves it. The target is the object at object+4*w+0x118; when it answers +0x98: 10801744 with its word +0xb8 and the second integer, 1080174c
 * with the word +0xb8 and the truth value of the third. */
void px_battle_mid_10886758(uint32_t reader, uint32_t object, const struct px_battle_mid_6_api *api)
{
    read_argument(reader, READ_INTEGER, api->scratch + 4, api);
    read_argument(reader, READ_INTEGER, api->scratch + 0xc, api);
    read_argument(reader, READ_INTEGER, api->scratch + 0x10, api);
    const uint32_t word = load32(object + 4 * load32(api->scratch + 4, api) + 0x6d0, api);
    const int override = load32(api->scratch + 0xc, api) == 8 && word == 0;
    store32(api->scratch + 4, word, api);
    if (override) {
        const uint32_t answer = call(method(object, 0xf4, api), object, 0, 0, 0, 0, 0, api);
        if (answer == 1) store32(api->scratch + 0xc, 9, api);
        else if (answer == 2) store32(api->scratch + 0xc, 0xa, api);
    }
    const uint32_t target = load32(object + 4 * load32(api->scratch + 4, api) + 0x118, api);
    const uint32_t second = load32(api->scratch + 0xc, api);
    const uint32_t flag = load32(api->scratch + 0x10, api) != 0;
    if (call(method(target, 0x98, api), target, 0, 0, 0, 0, 0, api) != 0) {
        call(0x10801744, load32(target + 0xb8, api), second, 0, 0, 0, 0, api);
        call(0x1080174c, load32(target + 0xb8, api), flag, 0, 0, 0, 0, api);
    }
}

/* 10885104 and 10885208: three integers (frame +0x18, +0x1c, +0x20) and 16 bytes (+4; the five words +4..+0x14 are cleared first). The handle h is the
 * word object+4*index+0x414 (nothing for a null one); the chain 108004c4(method +0x80 of h's table, h+4), 108004cc(that, the 16 bytes),
 * 108004d4(h+8, that) gives t, and the word +0x10 (+0x14 in 10885208) of 108004e4(t) keeps its top byte and takes the integers' low bytes in
 * its other three; it is stored through a second 108004e4(t). */
static void store_bytes(uint32_t reader, uint32_t object, uint32_t command, uint32_t offset, const struct px_battle_mid_6_api *api)
{
    const uint32_t index = load32(command + 0xc, api);
    for (uint32_t k = 0; k < 5; ++k) store32(api->scratch + 4 + 4 * k, 0, api);
    read_argument(reader, READ_INTEGER, api->scratch + 0x18, api);
    read_argument(reader, READ_INTEGER, api->scratch + 0x1c, api);
    read_argument(reader, READ_INTEGER, api->scratch + 0x20, api);
    call(READ_BYTES, reader, api->scratch + 4, 0x10, 1, 0, 0, api);
    const uint32_t handle = load32(object + 4 * index + 0x414, api);
    if (handle == 0) return;
    uint32_t t = call(0x108004c4, load32(load32(handle, api) + 0x80, api), load32(handle + 4, api), 0, 0, 0, 0, api);
    t = call(0x108004cc, t, api->scratch + 4, 0, 0, 0, 0, api);
    t = call(0x108004d4, load32(handle + 8, api), t, 0, 0, 0, 0, api);
    const uint32_t old = load32(call(0x108004e4, t, 0, 0, 0, 0, 0, api) + offset, api);
    uint32_t word = (old & 0xffffff00u) | (load32(api->scratch + 0x18, api) & 0xffu);
    word = (word & 0xffff00ffu) | ((load32(api->scratch + 0x1c, api) << 8) & 0xff00u);
    word = (word & 0xff00ffffu) | ((load32(api->scratch + 0x20, api) << 16) & 0xff0000u);
    store32(call(0x108004e4, t, 0, 0, 0, 0, 0, api) + offset, word, api);
}

void px_battle_mid_10885104(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api)
{
    store_bytes(reader, object, command, 0x10, api);
}

void px_battle_mid_10885208(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api)
{
    store_bytes(reader, object, command, 0x14, api);
}
