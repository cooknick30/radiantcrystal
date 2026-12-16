#ifndef GUARD_DAYCARE_H
#define GUARD_DAYCARE_H

#include "constants/daycare.h"

u8 *GetMonNickname2(struct Pokemon *mon, u8 *dest);
u8 *GetBoxMonNickname(struct BoxPokemon *mon, u8 *dest);
u8 CountPokemonInDaycare(struct DayCare *daycare);
void InitDaycareMailRecordMixing(struct DayCare *daycare, struct RecordMixingDayCareMail *daycareMail);
void StoreSelectedPokemonInDaycare(void);
u16 TakePokemonFromDaycare(void);
void GetDaycareCost(void);
u8 GetNumLevelsGainedFromDaycare(void);
void TriggerPendingDaycareEgg(void);
void RejectEggFromDayCare(void);
void CreateEgg(struct Pokemon *mon, u16 species, u8 metLocation, bool8 forceShiny);
void GiveEggFromDaycare(void);
bool8 ShouldEggHatch(void);
bool8 ShouldEggHatchOnStep(bool8 crystalRules);
bool8 CrystalDaycareUsesOriginalRules(void);
bool8 CrystalGiveOddEgg(void);
bool8 CrystalDaycareServicesReady(void);
bool8 CrystalDaycareEggSelectionAllowed(void);
u8 CrystalDaycareValidateDeposit(void);
u8 CrystalDaycareGetSlotState(void);
u16 GetSelectedMonNicknameAndSpecies(void);
void GetDaycareMonNicknames(void);
u8 GetDaycareState(void);
void SetDaycareCompatibilityString(void);
bool8 NameHasGenderSymbol(const u8 *name, u8 genderRatio);
void ShowDaycareLevelMenu(void);
void ChooseSendDaycareMon(void);

u16 CrystalDaycareYardParentSpecies(u8 slot);
void CrystalDaycareRefreshYard(void);
u16 CrystalDaycarePrepareYardTalk(void);
u8 CrystalDaycarePrepareYardCompatibility(void);

#endif // GUARD_DAYCARE_H
