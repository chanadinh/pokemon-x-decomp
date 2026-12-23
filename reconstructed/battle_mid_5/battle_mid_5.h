#ifndef PX_BATTLE_MID_5_H
#define PX_BATTLE_MID_5_H

#include <stdint.h>
#include "../pokemon_constructor/pokemon_constructor.h"

/* DllBattle functions of the static band 10880000-108a6000: the script-command
 * handlers that read their arguments from a reader (the callers of the argument
 * readers 10800504, 10801acc and 10801ab4: one integer, one float, one 12-byte
 * vector), two functions the condition cases of battle_mid_4 call (108a08f0,
 * 108a5378), the case 4c beside the case 4e and a list walk. A handler takes
 * (reader, object, command): the reader is passed unchanged to the argument
 * readers, which fill a buffer standing for the handler's stack frame (api->scratch);
 * command+0xc holds the index of an object list. Functions are named by address.
 * All calls outside this milestone go through `call` by static address with up to
 * six arguments (r0-r3 and the first two stacked words); a call through a loaded
 * pointer (blx) passes that pointer as the function. The handlers return nothing:
 * the value they leave in r0 is not modelled. Logical ARM32 addresses. */
struct px_battle_mid_5_api {
    const struct px_pokemon_api *memory;
    void *user;
    uint32_t (*call)(void *user, uint32_t function, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f);
    /* Base of the 0x30 bytes standing in for the stack frame of a handler (plus the words a handler indexes by a byte). */
    uint32_t scratch;
    /* The globals the relocated literals hold: 108802a4 (its word at +0x60 heads a list), 10887a78 (two pairs of
     * words at +0xc8 and +0xe0), 108a09e4 (a table of bytes) and 108a09e8 (a word of three ability bytes). */
    uint32_t list_global;
    uint32_t pair_global;
    uint32_t byte_table;
    uint32_t byte_word;
};

/* One argument into the buffer, then a call or a store through the handle at object+4*index+0x414 (index = command+0xc). */
void px_battle_mid_10880820(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_5_api *api);
void px_battle_mid_10880858(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_5_api *api);
/* A float read; below 0.0 it is replaced by 50.0; stored to object+0xf8. */
void px_battle_mid_1088070c(uint32_t reader, uint32_t object, const struct px_battle_mid_5_api *api);
/* Two vectors copied into every entry of the list at object+4*index+0x448 (count at +0x45c): offsets +0x11c/+0x128 and +0x104/+0x110. */
void px_battle_mid_10883888(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_5_api *api);
void px_battle_mid_10885080(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_5_api *api);
/* One integer, 10857848 on the object with its truth value twice. */
void px_battle_mid_10884af0(uint32_t reader, uint32_t object, const struct px_battle_mid_5_api *api);
/* One integer; each entry of the list at +0x34c (count at +0x324) is called through its method +0xa8 with the truth value. */
void px_battle_mid_108853a0(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_5_api *api);
/* Two integers read and dropped. */
void px_battle_mid_1088638c(uint32_t reader, const struct px_battle_mid_5_api *api);
/* One integer used as an index into object+0x6d0; two pairs of words of the global copied into the object at +0x190. */
void px_battle_mid_10887a0c(uint32_t reader, uint32_t object, const struct px_battle_mid_5_api *api);
/* One integer, its low halfword times a float constant, stored in the object at +0x2ac. */
void px_battle_mid_10887ac8(uint32_t reader, uint32_t object, const struct px_battle_mid_5_api *api);
/* As 108853a0 over the list at +0x2fc (count at +0x2d4, checked again on each pass). */
void px_battle_mid_10888130(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_5_api *api);
/* Two integers, the object found by 1086e340, two of its methods (+0x98, then +0x100 or +0x104). */
void px_battle_mid_10882108(uint32_t reader, uint32_t object, const struct px_battle_mid_5_api *api);
void px_battle_mid_10885748(uint32_t reader, uint32_t object, const struct px_battle_mid_5_api *api);
/* A vector and an integer; with the integer 1 and the byte object+0x25d set the vector's third component is negated; 10800fb4. */
void px_battle_mid_10882cb4(uint32_t reader, uint32_t object, const struct px_battle_mid_5_api *api);
/* Six pairs of integers read; 1080107c when the one the byte object+0x73d selects is set; the other one is stored in the reader at +0x18. */
void px_battle_mid_10889668(uint32_t reader, uint32_t object, const struct px_battle_mid_5_api *api);
/* An integer and a vector, then 1085419c on the object with the entry at object+4*index+0x470, the span of two command words, the integer and the vector. */
void px_battle_mid_108866cc(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_5_api *api);
/* Marks the nodes of the list at the global's +0x60 whose byte +0x3b is the object's byte +0x19 and whose byte +0x10 is 5. */
void px_battle_mid_10880250(uint32_t object, const struct px_battle_mid_5_api *api);
/* Whether a node of the list 1084d3c0(1), 1084d370(node)... has the halfword +0x38 equal to the argument. */
uint32_t px_battle_mid_108a5378(uint32_t value, const struct px_battle_mid_5_api *api);
/* The ability-like byte of the battler (10874420 key 0x11), or one of the battler's three table bytes chosen at random (10800484). */
uint32_t px_battle_mid_108a08f0(uint32_t context, uint32_t mode, const struct px_battle_mid_5_api *api);
/* The case 4c: whether a member of the team (from 1086f7c8) with a nonzero value 0xd has a larger best 10854cdc than the slot at +0x1c. */
uint32_t px_battle_mid_10882338(uint32_t context, uint32_t arguments, const struct px_battle_mid_5_api *api);

#endif
