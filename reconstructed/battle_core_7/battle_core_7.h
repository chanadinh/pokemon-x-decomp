#ifndef PX_BATTLE_CORE_7_H
#define PX_BATTLE_CORE_7_H

#include "../battle_core_6/battle_core_6.h"

/* DllBattle frontier helpers, seventh batch: 24 small functions in
 * 10840000-10880000 and 108a6000 and up that committed code already calls
 * (static analysis addresses; runtime addresses are module-relative). The
 * names are analyst interpretations.
 *
 * Calls to import thunks (1080xxxx) and to helpers reconstructed elsewhere
 * go through one callback, `call`, with the target address and up to five
 * word arguments (r0-r3 and the first stack word); it returns r0. Unused
 * arguments are passed as 0. A function that ends by branching to such a
 * target returns its result. Three functions end by falling through into the
 * function that follows them in the module; the callback `next` stands for
 * that code and receives the registers it would see. The abort helper
 * 10800394 (REA lists its call as "FAULT") is `abort`; the original does not
 * return from it, the host continues with the same arguments as the
 * neighbouring reconstructions do. */
struct px_battle_core_7_api {
    const struct px_pokemon_api *memory;
    void *user;
    uint32_t (*call)(void *user, uint32_t function, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);
    void (*abort)(void *user);                                                  /* 10800394 */
    void (*next)(void *user, uint32_t function, uint32_t r0, uint32_t r1, uint32_t r2, uint32_t r3);
    /* Static addresses reached through relocated literals. */
    uint32_t list_3116; /* 108d1116: three halfwords (literal 1084c814) */
    uint32_t list_311c; /* 108d111c: three halfwords (literal 1084c72c) */
    uint32_t list_3290; /* 108d1290: four halfwords (literal 1084b3f4) */
    uint32_t global_8328; /* 108f8328: flag byte; the word at +0xc leads to a record (literal 10856950) */
};

/* Halfword list tests (1086fe6c with a fixed list). */
uint32_t px_battle_listed_c808(uint32_t value, const struct px_battle_core_7_api *api);   /* 1084c808: list_3116, 3 */
uint32_t px_battle_listed_c720(uint32_t value, const struct px_battle_core_7_api *api);   /* 1084c720: list_311c, 3 */
uint32_t px_battle_listed_b3e8(uint32_t value, const struct px_battle_core_7_api *api);   /* 1084b3e8: list_3290, 4 */

/* Accessors. */
uint32_t px_battle_import_7e4_of(uint32_t object, const struct px_battle_core_7_api *api); /* 1084c0ec: 108007e4(word +0x10 of word +4) */
uint32_t px_battle_import_98c_of(uint32_t object, const struct px_battle_core_7_api *api); /* 108c8540: 1080098c(word +0) */
uint32_t px_battle_flag_40_of_1b(uint32_t object, const struct px_pokemon_api *memory);    /* 1084aa9c */
uint32_t px_battle_byte_10_of_10(uint32_t object, const struct px_pokemon_api *memory);    /* 1084b81c: byte +0x10 of word +0x10 of word +4 */
uint32_t px_battle_byte_0_of_10(uint32_t object, const struct px_pokemon_api *memory);     /* 108544ec: byte +0 of word +0x10 of word +4 */
uint32_t px_battle_below_12(uint32_t value);                                               /* 1084bab4 */
uint32_t px_battle_state_is_3(uint32_t object, const struct px_pokemon_api *memory);       /* 108762f4: byte +0x694 is 3 */
uint32_t px_battle_half_150(uint32_t object, const struct px_pokemon_api *memory);         /* 108c8754 */

/* Updates and small procedures. */
void px_battle_set_low_bit_b7(uint32_t value, const struct px_battle_core_7_api *api);     /* 108568ec */
void px_battle_store_abs_vector(uint32_t object, uint32_t source, const struct px_battle_core_7_api *api); /* 108759c8 */
uint32_t px_battle_record_35(uint32_t object, uint32_t a, uint32_t b, const struct px_battle_core_7_api *api); /* 1086c218: falls into 1086c22c */
void px_battle_reset_pair(uint32_t object, uint32_t value, const struct px_battle_core_7_api *api);  /* 1085a18c */
uint32_t px_battle_prior_equal_count(uint32_t object, uint32_t index, const struct px_battle_core_7_api *api); /* 10871b10 */
void px_battle_find_in_list(uint32_t object, uint32_t source, const struct px_battle_core_7_api *api); /* 1086dcc0: falls into 1086dcf8 */
void px_battle_entry_continue_68(uint32_t object, uint32_t index, uint32_t a, uint32_t b, const struct px_battle_core_7_api *api); /* 108683e4: falls into 1086844c */
void px_battle_entry_continue_71(uint32_t object, uint32_t index, uint32_t a, const struct px_battle_core_7_api *api);            /* 10871bac: falls into 10871c0c */
void px_battle_log_entry_slot(uint32_t object, uint32_t index, const struct px_battle_core_7_api *api);   /* 1084af8c */
void px_battle_clear_target(uint32_t record, uint32_t object, const struct px_battle_core_7_api *api);    /* 10860270 */
void px_battle_set_slot_value(uint32_t writer_object, uint32_t record, uint32_t index, uint32_t value, const struct px_battle_core_7_api *api); /* 10865118 */
void px_battle_clear_idle_35(uint32_t object, const struct px_battle_core_7_api *api);     /* 108577b4 */
uint32_t px_battle_combine_packed_3(uint32_t object, uint32_t packed, const struct px_battle_core_7_api *api); /* 10870900 */

#endif
