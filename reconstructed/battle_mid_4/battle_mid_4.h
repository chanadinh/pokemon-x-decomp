#ifndef PX_BATTLE_MID_4_H
#define PX_BATTLE_MID_4_H

#include <stdint.h>
#include "../pokemon_constructor/pokemon_constructor.h"

/* DllBattle condition cases of the static band 10880000-108a6000: the targets
 * of the jump table of the switch at 108a0fbc (analyst names "caseD_NN" in
 * REA), each a small function of (context, arguments) that evaluates one
 * condition of a battle script and returns its value. The context holds the
 * battle object at +0x8 (and, as used here, the slots at +0x1c and +0x20, the
 * current id's data at +0x4 and a halfword at +0xc6); the arguments are an
 * array of words. Functions are named by address. All calls outside this
 * milestone go through `call` by static address with up to six arguments (r0-r3
 * and the first two stacked words); results are the callee's return values.
 * Logical ARM32 addresses. */
struct px_battle_mid_4_api {
    const struct px_pokemon_api *memory;
    void *user;
    uint32_t (*call)(void *user, uint32_t function, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f);
    /* The global the literal 10880184 holds (relocated; its word at +0x5c is a handle). */
    uint32_t global;
};

uint32_t px_battle_mid_10880050(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api);   /* caseD_1b */
uint32_t px_battle_mid_10880124(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api);   /* caseD_16 */
uint32_t px_battle_mid_10880140(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api);   /* caseD_2e */
uint32_t px_battle_mid_10880188(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api);   /* caseD_50 */
uint32_t px_battle_mid_108801d4(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api);   /* caseD_1e */
uint32_t px_battle_mid_108814f8(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api);   /* caseD_3e */
uint32_t px_battle_mid_10881544(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api);   /* caseD_38 */
uint32_t px_battle_mid_10881568(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api);   /* caseD_34 */
uint32_t px_battle_mid_108815f0(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api);   /* caseD_5e */
uint32_t px_battle_mid_10882324(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api);   /* caseD_2b */
uint32_t px_battle_mid_1088256c(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api);   /* caseD_5f */
uint32_t px_battle_mid_108825b4(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api);   /* caseD_5d */
uint32_t px_battle_mid_108825fc(uint32_t context, const struct px_battle_mid_4_api *api);                        /* caseD_12 (no arguments) */
uint32_t px_battle_mid_10888380(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api);   /* caseD_4e */
uint32_t px_battle_mid_108a535c(uint32_t context, uint32_t arguments, const struct px_battle_mid_4_api *api);   /* caseD_5c */

#endif
