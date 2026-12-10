#ifndef GUARD_FOLLOWER_H
#define GUARD_FOLLOWER_H

// HGSS-style following Pokémon. The chosen party Pokémon walks one tile behind
// the player. It is picked with FOLLOW in the party menu and remembered by its
// personality value in the save (VAR_FOLLOWER_*).

// The follower uses OBJ palette 1, which otherwise only holds the player's
// reflection palette; while a follower is out the player's reflection uses the
// player's own palette instead.
#define FOLLOWER_PALETTE_SLOT 1
#define FOLLOWER_COPY_PALETTE_TAG 0x11FE // sprite palette tag of a follower picture outside the field

bool8 Follower_IsEnabledFor(struct Pokemon *mon);
bool8 Follower_CanFollow(struct Pokemon *mon);
void Follower_SetMon(struct Pokemon *mon);
void Follower_Stop(void);

void Follower_Update(void);
void Follower_OnHeldMovementSet(struct ObjectEvent *objectEvent, u8 movementActionId);
void Follower_OnMovementScript(u8 localId, const u8 *movementScript);
bool8 Follower_IsFollowerObject(const struct ObjectEvent *objectEvent);
bool8 Follower_PaletteActive(void);
u8 Follower_GetReflectionPaletteNum(const struct ObjectEvent *objectEvent, u8 paletteNum);
const struct ObjectEventGraphicsInfo *Follower_GetGraphicsInfo(void);
void Follower_LoadPalette(void);
u8 Follower_LoadPaletteForCopy(void);
void Follower_Interact(void);
const u8 *Follower_GetFollowText(struct Pokemon *mon);

#endif // GUARD_FOLLOWER_H
