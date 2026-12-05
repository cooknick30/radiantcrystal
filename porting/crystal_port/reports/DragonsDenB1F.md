# DragonsDenB1F: items left to port by hand

## Field moves

- WHIRLPOOL square at (10,20) is solid until Whirlpool is wired up

## Music

- MUSIC_DRAGONS_DEN has no GBA arrangement yet; using MUS_UNION_CAVE
- MUSIC_CLAIR (script music) has no GBA arrangement yet; skipped

## Sprites

- object 2 (ObjectEvent): SPRITE_CLAIR has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 4 (TrainerCooltrainermDarin): SPRITE_COOLTRAINER_M has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_3
- object 5 (TrainerCooltrainerfCara): SPRITE_COOLTRAINER_F has no GBA sprite; stand-in OBJ_EVENT_GFX_WOMAN_5
- object 6 (TrainerTwinsLeaandpia1): SPRITE_TWIN has no GBA sprite; stand-in OBJ_EVENT_GFX_LITTLE_GIRL
- object 7 (TrainerTwinsLeaandpia2): SPRITE_TWIN has no GBA sprite; stand-in OBJ_EVENT_GFX_LITTLE_GIRL

## Scripts

- DragonsDenB1F_ClairScene: `giveitem TM_DRAGONBREATH` item TM_DRAGONBREATH is not in the engine yet; treated as not there
- DragonsDenB1F_ClairScene: `getitemname STRING_BUFFER_3, TM_DRAGONBREATH` has no equivalent yet; skipped
