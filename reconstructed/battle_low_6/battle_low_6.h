#ifndef PX_BATTLE_LOW_6_H
#define PX_BATTLE_LOW_6_H

#include "../battle_low_2/battle_low_2.h"

/* DllBattle low-address command handlers, sixth batch: 23 small handlers of the
 * command table whose first part battle_low_5 reconstructed, and two helpers they
 * lead to (static analysis
 * addresses; runtime addresses are module-relative). A handler takes the battle
 * context ('ctx') and the command's argument words ('args'; the stepped ones
 * also take a pointer to a step counter) and returns 1 when it is done (the
 * stepped ones return 0 until their last step). Where the original traps on a
 * bad argument, the abort helper 10800394(0, 0, 0) is called and the code goes
 * on, as in the original (REA lists it as FAULT). The names are analyst
 * interpretations; the functions are named by address.
 *
 * 'battler(ctx, args)': the low byte of the first argument word picks an entry
 * of the pointer table at ctx+8 (24 entries from +0x84), as in battle_low_5.
 * Services are called through the low_2 API. 'byte_table' is the logical address
 * of the relocated byte table of 1080b1b4 (literal 1080b240) and 'marker' the
 * value that 10806ae4, 10806b78 and 108070b0 compare with the word at ctx+0x30
 * (literals 10806b74, 10806c08, 10807134: the relocated code pointer 108072e4,
 * which with the zero word at +0x34 looks like a member-function pointer test).
 * 'codes' and 'tables' are the logical addresses of the two relocated word
 * tables 108d8be0 and 108d8bf8 of 1083b030 (literals 1083b104, 1083b108). The
 * state ids 194a and fb3 of 1083b030 are literals of its own, tracked through
 * the low_2 state object as in battle_low_2. */
struct px_battle_low_6_api {
    const struct px_battle_low_2_api *base;
    void (*abort)(void *user);   /* 10800394(0, 0, 0) */
    uint32_t byte_table;
    uint32_t marker;
    uint32_t codes;     /* 108d8be0 */
    uint32_t tables;    /* 108d8bf8 */
};

/* 'args' commands (the battler's record is the one the first argument names). */
uint32_t px_battle_command_10808434(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_108084b8(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_108099d8(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_10809a4c(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_10809abc(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_1080b088(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_1080b1b4(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_1080c2ec(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_1080c49c(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_1080c51c(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_1080c598(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_1080cabc(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_1080cba8(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api);
/* Stepped commands: 'step' points at the step counter. */
uint32_t px_battle_command_10806ae4(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_10806b78(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_1080703c(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_108070b0(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_108083c0(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_10808634(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_1080890c(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_10808f84(uint32_t ctx, uint32_t step, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_1080979c(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api);
uint32_t px_battle_command_10809814(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api);

/* Two functions the first batches reach: 1081cb44 passes two battlers (looked up by index, with the two traps each) and
 * two words on to 1081edc4; 'extra' is the float word the original takes on its stack (it loads and stores it with
 * VFP instructions, unchanged). 1083b030 sets up a page: 'object' is the page object whose vtable +0xbc says whether
 * to take the first branch. */
void px_battle_service_1081cb44(uint32_t ctx, uint32_t first, uint32_t second, uint32_t value, uint32_t extra, const struct px_battle_low_6_api *api);
void px_battle_state_1083b030(uint32_t object, uint32_t step, const struct px_battle_low_6_api *api);

#endif
