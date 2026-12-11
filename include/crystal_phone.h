#ifndef GUARD_CRYSTAL_PHONE_H
#define GUARD_CRYSTAL_PHONE_H

#include "gba/types.h"
#include "constants/crystal_phone.h"

struct PhoneContact;
bool8 CrystalPhoneEnsureInitialized(void);
u8 CrystalPhoneGetCount(void);
u8 CrystalPhoneGetContact(u8 slot);
bool8 CrystalPhoneHasContact(u16 contact);
bool8 CrystalPhoneListHasContact(u16 contact);
bool8 CrystalPhoneAddContact(u16 contact);
bool8 CrystalPhoneDeleteContact(u16 contact);
u8 CrystalPhoneEarlyIndex(u16 contact);
u8 CrystalPhoneEarlyContact(u8 index);
u8 CrystalPhoneRandomByte(void);
u8 CrystalPhoneRandom(u8 bound);
u8 CrystalPhoneSelectCaller(void);
u8 CrystalPhoneFightCount(u8 index);
void CrystalPhoneSetFightCount(u8 index, u8 count);
u8 CrystalPhoneSelectTier(u8 index);
u8 CrystalPhoneGetFishingSwarm(void);
void CrystalPhoneActivateFishingSwarm(u8 selector);
bool8 CrystalPhoneDunsparceSwarmActive(u8 group, u8 map);
void CrystalPhoneActivateDunsparceSwarm(void);
bool8 CrystalPhoneYanmaSwarmActive(void);
void CrystalPhoneActivateYanmaSwarm(void);
void CrystalPhoneStartCanonicalScript(const struct PhoneContact *contact, bool8 incoming);
void CrystalPhoneSetIncoming(const struct PhoneContact *contact, bool8 incoming);
void CrystalPhoneNextMessage(const struct PhoneContact *contact, bool8 incoming);
const u8 *CrystalPhoneCurrentMessage(void);
void CrystalPhoneNpcPrepare(void);
void CrystalPhoneNpcAdvance(void);
void CrystalPhoneNpcRegister(void);
void CrystalPhoneNpcItemResult(void);
void CrystalPhoneStartRematch(void);
void CrystalPhoneFinishRematch(void);
bool8 CrystalPhoneYanmaSwarmActive(void);
void CrystalPhoneActivateYanmaSwarm(void);
bool8 CrystalPhoneIsRematchContact(u16 contact);
bool8 CrystalPhoneRematchContactOnCurrentMap(u16 contact);
u16 CrystalPhoneRematchDisplayTrainer(u16 contact);
bool8 CrystalPhoneRematchStartCall(const struct PhoneContact *contact, bool8 incoming);
void CrystalPhoneRematchNextMessage(void);
const u8 *CrystalPhoneRematchCurrentMessage(void);
void CrystalPhoneRematchNpcPrepare(void);
void CrystalPhoneRematchNpcRegister(void);
void CrystalPhoneRematchNpcAccepted(void);
void CrystalPhoneRematchStartBattle(void);
void CrystalPhoneRematchFinishBattle(void);
void CrystalPhoneRematchGiveGift(void);
void CrystalPhoneRematchNewDay(void);
u8 CrystalPhoneGiftIndex(u16 contact);
u16 CrystalPhoneGiftTrainer(u8 index);
bool8 CrystalPhoneGiftOnCurrentMap(u8 index);
u8 CrystalPhoneGiftBuildCall(u8 index, bool8 incoming, const u8 **lines, u8 max);
void CrystalPhoneGiftNewDay(void);
void CrystalPhoneGiftNpcPrepare(void);
void CrystalPhoneGiftNpcRegister(void);
void CrystalPhoneGiftNpcAccepted(void);
void CrystalPhoneGiftNpcItemResult(void);

#endif
