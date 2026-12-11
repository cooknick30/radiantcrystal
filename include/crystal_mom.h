#ifndef GUARD_CRYSTAL_MOM_H
#define GUARD_CRYSTAL_MOM_H

#include "phone_contact.h"

// Mom spends the money she saves for the player (pokecrystal
// engine/events/mom_phone.asm) and calls to say what she bought.
void CrystalMom_NoteTrainerBattleWon(void);
bool32 CrystalMom_TakePendingLook(void);
bool32 CrystalMom_TryToBuySomething(void);
void CrystalMom_BufferPurchase(const struct PhoneContact *contact, bool8 incoming);

#endif // GUARD_CRYSTAL_MOM_H
