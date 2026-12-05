# PlayersHouse2F: items left to port by hand

## Scripts

- PlayersHouse2FInitializeRoomCallback: `special ToggleDecorationsVisibility` has no equivalent yet; skipped
- PlayersHouse2FSetUpTileDecorationsCallback: `special ToggleMaptileDecorations` has no equivalent yet; skipped
- PlayersHouseGameConsoleScript: `describedecoration DECODESC_CONSOLE` (unknown command) skipped
- PlayersHousePosterScript: `conditional_event EVENT_PLAYERS_ROOM_POSTER, .Script` (unknown command) skipped
- PlayersHousePosterScript.Script: `describedecoration DECODESC_POSTER` (unknown command) skipped
- PlayersHouseDoll1Script: `describedecoration DECODESC_LEFT_DOLL` (unknown command) skipped
- PlayersHouseDoll2Script: `describedecoration DECODESC_RIGHT_DOLL` (unknown command) skipped
- PlayersHouseBigDollScript: `describedecoration DECODESC_BIG_DOLL` (unknown command) skipped
- PlayersHousePCScript: `special PlayersHousePC` has no equivalent yet; skipped

## Sprites

- object 1 (PlayersHouseGameConsoleScript): SPRITE_CONSOLE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 2 (PlayersHouseDoll1Script): SPRITE_DOLL_1 has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 3 (PlayersHouseDoll2Script): SPRITE_DOLL_2 has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 4 (PlayersHouseBigDollScript): SPRITE_BIG_DOLL has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1

## Music

- MUSIC_POKEMON_TALK (script music) has no GBA arrangement yet; skipped

## Warps

- PlayersHousePCScript.Warp: `warp NONE, 0, 0` goes to a map not converted yet; skipped

## Signs

- bg event 3 (PlayersHousePosterScript) is conditional (BGEVENT_IFSET); ported as always active
