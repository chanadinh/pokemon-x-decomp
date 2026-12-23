#ifndef PX_BATTLE_MID_6_H
#define PX_BATTLE_MID_6_H

#include <stdint.h>
#include "../pokemon_constructor/pokemon_constructor.h"

/* DllBattle functions of the static band 10880000-108a6000: script-command handlers that read their arguments from a
 * reader through the argument readers 10800504 (one integer), 10801acc (one float), 10801ab4 (one 12-byte vector) and
 * 10801af4 (a block of bytes), and then act on a battle object, one of its lists or an object found by 1086e340.
 * A handler takes (reader, object, command), as in battle_mid_5: the reader is passed unchanged to the argument readers,
 * which fill a buffer standing for the handler's stack frame (api->scratch, at least 0x30 bytes, the offsets of the
 * frame); command+4 and command+8 hold two words whose difference some handlers pass on, command+0xc holds the index of
 * one of the object's lists. Functions are named by address.
 * All calls outside this milestone go through `call` by static address with up to six arguments (r0-r3 and the first
 * two stacked words); a call through a loaded pointer (blx) passes that pointer as the function. A stacked word the
 * handler writes to the frame's +0 is stored there first. The handlers return nothing: the value they leave in r0 is
 * not modelled. Logical ARM32 addresses. */
struct px_battle_mid_6_api {
    const struct px_pokemon_api *memory;
    void *user;
    uint32_t (*call)(void *user, uint32_t function, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f);
    /* Base of the 0x30 bytes standing in for the stack frame of a handler. */
    uint32_t scratch;
};

/* Two integers; the objects 1086e340 finds (every one of them when the first is 1, otherwise the one at index 0) are asked
 * through the method +0x98 and, when it answers, through +0xfc (+0x108, or 10800a6c when the byte object+0xed is set). */
void px_battle_mid_10881278(uint32_t reader, uint32_t object, const struct px_battle_mid_6_api *api);
void px_battle_mid_1088777c(uint32_t reader, uint32_t object, const struct px_battle_mid_6_api *api);
void px_battle_mid_1088434c(uint32_t reader, uint32_t object, const struct px_battle_mid_6_api *api);
/* Three integers; the object 1086e340 finds, when it answers +0x98: its methods +0xd0 and +0xcc; the word +0x74 set to 0x13 for the third integer 1. */
void px_battle_mid_108863bc(uint32_t reader, uint32_t object, const struct px_battle_mid_6_api *api);
/* Two integers; the handle 10854a98(object+0x1a0 word, 0x22, first, 0) and 1085f5fc over every entry of the list at +0x34c (count +0x324). */
void px_battle_mid_10882d18(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api);
void px_battle_mid_10887194(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api);
void px_battle_mid_10885f14(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api);
/* Two integers; the handle of the first stored into every non-null entry of the list at +0x448 (count +0x45c): +0x70, and the byte +0x6c. */
void px_battle_mid_10884f20(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api);
void px_battle_mid_10884fd0(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api);
/* An integer and a vector; 1085419c over every entry of the list at +0x34c (+0x2fc), the vector copied into the frame at +0x14 each time. */
void px_battle_mid_10885e74(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api);
void px_battle_mid_10888894(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api);
/* A vector and an integer; the entries of the list at +0x324/+0x34c (+0x2d4/+0x2fc) are told through +0x88, then +0xc or 10857b60. */
void px_battle_mid_10883ba8(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api);
void px_battle_mid_108873c8(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api);
/* A float, three integers and a float, stored in five places of every non-null entry of the list at +0x448. */
void px_battle_mid_108837c0(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api);
/* Two integers and a vector; the first entry of one of the object's lists given to the entry at object+4*index+0x470. */
void px_battle_mid_1088133c(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api);
/* Two integers and a vector; the entry at object+4*index+0x470 given the vector, a value of 10855c34 and an integer. */
void px_battle_mid_10882068(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api);
/* An integer read and dropped; six slots of the table at +0x190 given a value of 10874420. */
void px_battle_mid_10880748(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api);
/* An integer; the object 10855c34 selects, asked through +0x98, then its halfword +0x13a made equal to a byte of the object its parts give. */
void px_battle_mid_1089e240(uint32_t reader, uint32_t object, const struct px_battle_mid_6_api *api);
/* Three integers; the object at object+4*word+0x118, when it answers +0x98: 10801744 with the second integer (9 or 10 for 8 and a zero word) and 1080174c with the truth value of the third. */
void px_battle_mid_10886758(uint32_t reader, uint32_t object, const struct px_battle_mid_6_api *api);
/* Three integers and a block of 16 bytes; the low three bytes of a word of the object the chain 108004c4... finds are replaced by the integers' low bytes (+0x10, and +0x14 in 10885208). */
void px_battle_mid_10885104(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api);
void px_battle_mid_10885208(uint32_t reader, uint32_t object, uint32_t command, const struct px_battle_mid_6_api *api);

#endif
