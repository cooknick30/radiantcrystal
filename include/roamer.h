#ifndef GUARD_ROAMER_H
#define GUARD_ROAMER_H

#define ROAMER_LEVEL 40

void ClearRoamerData(void);
void ClearRoamerLocationData(void);
void ReleaseRoamers(void);
void SetLegendaryBeastsSeen(void);
void InitRoamer(void);
void UpdateLocationHistoryForRoamer(void);
void RoamerMoveToOtherLocationSet(void);
void RoamerMove(void);
void RoamerMoveAfterBattle(void);
bool8 TryStartRoamerEncounter(void);
void UpdateRoamerHPStatus(struct Pokemon *mon);
void SetRoamerInactive(void);
bool8 IsRoamerSpecies(u16 species);
bool8 GetRoamerLocation(u16 species, u8 *mapGroup, u8 *mapNum);

#endif // GUARD_ROAMER_H
