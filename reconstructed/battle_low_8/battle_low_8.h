#ifndef PX_BATTLE_LOW_8_H
#define PX_BATTLE_LOW_8_H

#include "../battle_low_2/battle_low_2.h"

/* DllBattle low-address command handlers, eighth batch: 26 more handlers of
 * the command table whose parts battle_low_5, battle_low_6 and battle_low_7
 * reconstructed (static analysis addresses; runtime addresses are
 * module-relative). A handler takes the battle context ('ctx') and the
 * command's argument words ('args'; the stepped ones also take a pointer to a
 * step counter) and returns 1 when it is done (the stepped ones return 0 until
 * their last step). Where the original traps on a bad argument, the abort
 * helper 10800394(0, 0, 0) is called and the code goes on, as in the original
 * (REA lists it as FAULT). The names are analyst interpretations; the
 * functions are named by address.
 *
 * 'battler(ctx, word)': the low byte of an argument word picks an entry of the
 * pointer table at ctx+8 (24 entries from +0x84), as in battle_low_5.
 * Services are called through the low_2 API. 'marker' is the value that the
 * marker test compares with the word at ctx+0x30 (the relocated code pointer
 * 108072e4, which with the zero word at +0x34 looks like a member-function
 * pointer test). 'flags' is the logical address of the relocated byte table
 * 10b07a8e (24 flag bytes, one per battler, written by 10807a4c), 'text' that
 * of the relocated data 108d2482 that 1080c8a0 passes to 1086fe6c, and 'table'
 * that of the relocated word table 108d1ca0 whose halfwords 1080ed7c reads
 * (stride 4).
 *
 * Two services take a stack object: 108c76b0 gets a six-byte record (a word
 * and a halfword) by address ('call_record'; 'bytes' is NULL when the original
 * passes zero), and 10874810 stores a pointer through its second argument and
 * returns a count ('call_out'). */
struct px_battle_low_8_api {
    const struct px_battle_low_2_api *base;
    void (*abort)(void *user);   /* 10800394(0, 0, 0) */
    uint32_t marker;             /* literal 108072e4 */
    uint32_t flags;              /* literal 10b07a8e */
    uint32_t text;               /* literal 108d2482 */
    uint32_t table;              /* literal 108d1ca0 */
    uint32_t (*call_record)(void *user, uint32_t target, uint32_t a, uint32_t b, const uint8_t *bytes, uint32_t count);
    uint32_t (*call_out)(void *user, uint32_t target, uint32_t a, uint32_t *out);
};

/* 'args' commands (the battler's record is the one the first argument names unless said otherwise). */
uint32_t px_battle_command_10807878(uint32_t ctx, uint32_t args, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_10807930(uint32_t ctx, uint32_t args, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_10808994(uint32_t ctx, uint32_t args, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_10808b0c(uint32_t ctx, uint32_t args, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_108098e4(uint32_t ctx, uint32_t args, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_10809b2c(uint32_t ctx, uint32_t args, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_1080ffc4(uint32_t ctx, uint32_t args, const struct px_battle_low_8_api *api);
/* Commands on ctx alone. */
uint32_t px_battle_command_10807e78(uint32_t ctx, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_1080bb98(uint32_t ctx, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_1080eb3c(uint32_t ctx, const struct px_battle_low_8_api *api);
/* Stepped commands: 'step' points at the step counter. */
uint32_t px_battle_command_10806f70(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_10807a4c(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_10807f20(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_10808054(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_10808300(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_10808708(uint32_t ctx, uint32_t step, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_10808810(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_10808fec(uint32_t ctx, uint32_t step, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_1080c8a0(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_1080c9ac(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_1080d3d0(uint32_t ctx, uint32_t step, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_1080d594(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_1080ed7c(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_1080fdb0(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_1080ff24(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api);
uint32_t px_battle_command_10810384(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_8_api *api);

#endif
