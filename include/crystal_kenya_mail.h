#ifndef GUARD_CRYSTAL_KENYA_MAIL_H
#define GUARD_CRYSTAL_KENYA_MAIL_H

#include "constants/easy_chat.h"

/* Scoped literal codec in the existing nine-word field; no SaveBlock ABI change.
 * This valid-token escape represents "DARK CAVE leads\nto another road".
 * It is distinct from the legacy Kenya DARK/PLACE/NEAR message. Trailing words
 * are outside the expected prefix, just as CheckPokeMail stops at expected '@'.
 * Arbitrary Crystal freeform text/editor behavior is not represented here. */
#define CRYSTAL_KENYA_MAIL_WORDS \
    EC_WORD_DARK, EC_WORD_ANOTHER, EC_WORD_ADVENTURE, \
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF

static inline bool8 CrystalMailHasRoute31Prefix(const u16 *words)
{
    return words[0] == (EC_WORD_DARK)
        && words[1] == (EC_WORD_ANOTHER)
        && words[2] == (EC_WORD_ADVENTURE);
}

#endif /* GUARD_CRYSTAL_KENYA_MAIL_H */
