#ifndef GUARD_GAME_BUILD_H
#define GUARD_GAME_BUILD_H

// 8 bits major, 8 bits minor, 16 bits patch (cannot go beyond 999)
// Crystal Recolored demo 0.1: five 16-bit stat-experience fields.
// This save interpretation is incompatible with the old GBA foundation.
#define GAME_VER_MAJOR      0
#define GAME_VER_MINOR      1
#define GAME_VER_PATCH      4
#define GAME_BUILD          ((GAME_VER_MAJOR << 24) | (GAME_VER_MINOR << 16) | GAME_VER_PATCH)

// byteswapped CRD1; do not reinterpret old Emerald EV bytes as Crystal statEXP.
#define SAVE_BLOCK_MAGIC    0x31445243

// Save format. A player's save has to keep working across every update, so:
//  - never move, resize or reorder anything in SaveBlock1, SaveBlock2 or
//    PokemonStorage (game_build.c fails the build if their sizes change);
//    new data goes into a filler/unused field or an audited unused flag/var;
//  - never renumber a map, flag, var, item or species that a save can hold;
//  - when an update has to change what saved data means (moving a flag, say),
//    bump SAVE_FORMAT_VERSION and add a step to MigrateSaveData that converts
//    a save from the format before it. Steps run in order on CONTINUE, so a
//    save from any older release reaches the current format.
// porting/save_compat checks saves made by earlier releases on every build.
//   0: saves made before versioning (up to v0.1.4 builds of 2026-12-06)
//   1: FLAG_FORCED_CALL_ELM_SS_TICKET, FLAG_AUTO_RUN and
//      FLAG_CRYSTAL_DECO_INITIALIZED moved off the phone's flags 0x20-0x22
//   2: the Celadon Mansion moved to FireRed's floor plans; a save made inside
//      it re-enters the floor by a warp on CONTINUE
//   3: the Pokémon Centers (the 21 standard ones, their floor upstairs and
//      the Indigo Plateau's) moved to FireRed's floor plans; a save made
//      inside one continues on its entrance mat (upstairs: at the top of the
//      escalator)
//   4: the 13 Poké Marts on Crystal's shared room moved to FireRed's floor
//      plan; a save made inside one continues on its entrance mat
//   5: the Goldenrod and Celadon Dept Stores (every floor but the Goldenrod
//      rooftop and basement, and both elevators) moved to FireRed's Department
//      Store floors; a save made inside one continues at its warp 0 (1F: the
//      door; the floors above: their first staircase; the elevator: its mat)
//   6: 25 route gates (the east-west and north-south gates, the Underground
//      Path's entrances and the Victory Road gate) moved to FireRed's floor
//      plans; a save made inside one continues on the mat of the side the
//      player stood on
//   7: Kanto's gyms (all but Seafoam's) and the Fighting Dojo moved to
//      FireRed's gyms; a save made inside one continues on its entrance mat
//   8: the Elite Four's rooms and Lance's moved to FireRed's League rooms; a
//      save made inside one continues in front of its shut entry
//      Professor Elm's and Professor Oak's labs moved to FireRed's lab; a
//      save made inside one continues just inside its door
//   9: both Game Corners, Celadon's prize room, the two cafés, Goldenrod's
//      Bike Shop and the Safari Zone's main office moved to FireRed's rooms;
//      a save made inside one continues on its entrance mat
//  10: the Battle Tower moved to Emerald's Battle Tower rooms; a save made
//      in its lobby continues in front of the receptionist
//  11: Mr. Pokémon's house, the Ruins of Alph research center, Earl's
//      Academy, the Trainer House's basement, the Underground Path, Silph
//      Co.'s lobby and the Power Plant moved to FireRed's and Emerald's
//      rooms; a save made inside one continues just inside its way in
//  12: Violet's and Ecruteak's old houses, Kurt's house, the Mahogany Mart,
//      the Mt. Moon gift shop, Route 39's barn and the Dance Theater moved
//      to Emerald's and FireRed's rooms; a save made inside one continues
//      on its door mat
//  13: Ecruteak's Tin Tower entrance, the Wise Trio's room and the Dragon
//      Shrine moved to the rooms of Emerald's Battle Arena; a save made
//      inside one continues just inside its way in
//  14: the player's house (both floors) moved to FireRed's house; a save
//      made downstairs continues on the door mat, one made in the bedroom
//      at the top of the stairs
//  15: the Fast Ship (both decks and the cabins) was rebuilt from FireRed's
//      S.S. Anne and both Magnet Train stations moved to Emerald's Cable Car
//      station; a save made inside one continues in the same part of it
//  16: Goldenrod's Radio Tower (1F to 5F) and Lavender's were rebuilt with
//      Emerald's Weather Institute, every square one row further down; a
//      save made inside one continues on the same square of the new floor
//  17: Johto's gyms were redrawn (Emerald's and FireRed's gym art round
//      Crystal's floor plans; CrystalDust's rooms for Violet, Azalea and
//      Goldenrod), which moved the squares of every room but Olivine's; a
//      save made inside one continues at its warp 0 (the entrance mat;
//      Blackthorn's upper floor: its first ladder)
//  18: the National Park's two gates moved to FireRed's gate rooms
//      (frlg_gate.py); a save made inside one continues on its mat to the
//      route
//  19: Sprout Tower's three floors moved to CrystalDust's rooms
//      (johto_tower.py); a save made inside continues on the same floor,
//      beside the way down
//  20: the Seafoam Gym (FireRed's Seafoam Islands cave round Crystal's floor
//      plan), the two port passages (FireRed's Underground Path rooms) and
//      the PokéCom Center's admin room (FireRed's Cinnabar lab room) were
//      rebuilt; a save made in the gym continues on the same square, one
//      made in a passage under its door or beside the nearer stairs, one
//      made in the admin room just inside its door
//  21: a Pokemon hatched from a gift egg kept the egg's Japanese text
//      marker (its name showed as five letters in the Japanese font); the
//      marker is put right on every hatched Pokemon in the save
//  22: the Goldenrod Dept. Store's rooftop was rebuilt on FireRed's roof
//      (porting/crystal_art/frlg_deptstore.py); a save made on it continues
//      at the top of its stairs
//  23: the Radio Tower's director no longer comes back standing on 5F's
//      stairs after the boss; a save made with him there (nobody could leave
//      the studio) continues at the top of those stairs
//  24: Raikou and Entei roam Johto as in Crystal (the saved roamer held
//      Emerald's single Latias/Latios before); a save made after the Burned
//      Tower scene gets both set loose and all three beasts listed as seen
//  25: the PC stores PC_ITEMS_TOTAL_COUNT kinds of item instead of 50; the
//      new slots use the save space of the other players' secret bases
//      (never filled in this game), cleared for an older save
//  26: Red's house and Copycat's house use the player's house's rooms
//      (porting/crystal_art/kanto_house.py); a save made inside one continues
//      on its door mat or at the top of its stairs
//  27: the bag has six pockets, each too big to fill in play: ITEMS (250
//      stacks), KEY ITEMS (72) and POKé BALLS (24) moved after the PC's
//      extra slots in the secret bases' save space, berries went back to
//      BERRIES and Apricorns got a pocket of their own in the old ITEMS
//      array (item.c SetBagItemsPointers); an older bag is moved over
// Map art may change freely: CONTINUE never restores the saved map view
// (InitMapFromSavedGame in fieldmap.c), it always draws the map as built.
// A map's floor plan may not: a position saved in the old room can be inside
// a wall of the new one, and the people saved with it stand where they stood.
// Give the map a migration step like formats 2 to 5 (re-enter by a warp).
#define SAVE_FORMAT_VERSION 27

#define GET_VER_MAJOR(x)    (((x) & 0xFF000000) >> 24)
#define GET_VER_MINOR(x)    (((x) & 0xFF0000) >> 16)
#define GET_VER_PATCH(x)    ((x) & 0xFFFF)

void SetBuildNumber(void);
bool32 CheckBuildNumber(void);
bool32 CheckSaveBlockMagic(void);
void MigrateSaveData(void);
u8 *GetGameVersionString(u8 *str);
u8 *GetSaveVersionString(u8 *str);

#endif // GUARD_GAME_BUILD_H
