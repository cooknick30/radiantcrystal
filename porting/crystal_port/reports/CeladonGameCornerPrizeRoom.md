# CeladonGameCornerPrizeRoom: items left to port by hand

## Sprites

- object 2 (CeladonGameCornerPrizeRoomPharmacistScript): SPRITE_PHARMACIST has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1

## Text

- CeladonGameCornerPrizeRoomPharmacistText: text uses commands that need porting by hand; shows a placeholder

## Scripts

- CeladonPrizeRoom_tmcounterloop: `special DisplayCoinCaseBalance` has no equivalent yet; skipped
- CeladonPrizeRoom_tmcounterloop: `loadmenu CeladonPrizeRoom_TMMenuHeader` (unknown command) skipped
- CeladonPrizeRoom_tmcounterloop: `verticalmenu` (unknown command) skipped
- CeladonPrizeRoom_tmcounterloop: `closewindow` (unknown command) skipped
- CeladonPrizeRoom_tmcounterloop.DoubleTeam: `checkcoins CELADONGAMECORNERPRIZEROOM_TM32_COINS` has no equivalent yet; skipped
- CeladonPrizeRoom_tmcounterloop.DoubleTeam: `takecoins CELADONGAMECORNERPRIZEROOM_TM32_COINS` has no equivalent yet; skipped
- CeladonPrizeRoom_tmcounterloop.Psychic: `checkcoins CELADONGAMECORNERPRIZEROOM_TM29_COINS` has no equivalent yet; skipped
- CeladonPrizeRoom_tmcounterloop.Psychic: `getitemname STRING_BUFFER_3, TM_PSYCHIC_M` has no equivalent yet; skipped
- CeladonPrizeRoom_tmcounterloop.Psychic: `giveitem TM_PSYCHIC_M` item TM_PSYCHIC_M is not in the engine yet; treated as not there
- CeladonPrizeRoom_tmcounterloop.Psychic: `takecoins CELADONGAMECORNERPRIZEROOM_TM29_COINS` has no equivalent yet; skipped
- CeladonPrizeRoom_tmcounterloop.HyperBeam: `checkcoins CELADONGAMECORNERPRIZEROOM_TM15_COINS` has no equivalent yet; skipped
- CeladonPrizeRoom_tmcounterloop.HyperBeam: `takecoins CELADONGAMECORNERPRIZEROOM_TM15_COINS` has no equivalent yet; skipped
- CeladonGameCornerPrizeRoomPokemonVendor.loop: `special DisplayCoinCaseBalance` has no equivalent yet; skipped
- CeladonGameCornerPrizeRoomPokemonVendor.loop: `loadmenu .MenuHeader` (unknown command) skipped
- CeladonGameCornerPrizeRoomPokemonVendor.loop: `verticalmenu` (unknown command) skipped
- CeladonGameCornerPrizeRoomPokemonVendor.loop: `closewindow` (unknown command) skipped
- CeladonGameCornerPrizeRoomPokemonVendor.Pikachu: `checkcoins CELADONGAMECORNERPRIZEROOM_PIKACHU_COINS` has no equivalent yet; skipped
- CeladonGameCornerPrizeRoomPokemonVendor.Pikachu: `special GameCornerPrizeMonCheckDex` has no equivalent yet; skipped
- CeladonGameCornerPrizeRoomPokemonVendor.Pikachu: `givepoke PIKACHU, 25` gives the Pokémon without the nickname prompt
- CeladonGameCornerPrizeRoomPokemonVendor.Pikachu: `takecoins CELADONGAMECORNERPRIZEROOM_PIKACHU_COINS` has no equivalent yet; skipped
- CeladonGameCornerPrizeRoomPokemonVendor.Porygon: `checkcoins CELADONGAMECORNERPRIZEROOM_PORYGON_COINS` has no equivalent yet; skipped
- CeladonGameCornerPrizeRoomPokemonVendor.Porygon: `special GameCornerPrizeMonCheckDex` has no equivalent yet; skipped
- CeladonGameCornerPrizeRoomPokemonVendor.Porygon: `givepoke PORYGON, 15` gives the Pokémon without the nickname prompt
- CeladonGameCornerPrizeRoomPokemonVendor.Porygon: `takecoins CELADONGAMECORNERPRIZEROOM_PORYGON_COINS` has no equivalent yet; skipped
- CeladonGameCornerPrizeRoomPokemonVendor.Larvitar: `checkcoins CELADONGAMECORNERPRIZEROOM_LARVITAR_COINS` has no equivalent yet; skipped
- CeladonGameCornerPrizeRoomPokemonVendor.Larvitar: `special GameCornerPrizeMonCheckDex` has no equivalent yet; skipped
- CeladonGameCornerPrizeRoomPokemonVendor.Larvitar: `givepoke LARVITAR, 40` gives the Pokémon without the nickname prompt
- CeladonGameCornerPrizeRoomPokemonVendor.Larvitar: `takecoins CELADONGAMECORNERPRIZEROOM_LARVITAR_COINS` has no equivalent yet; skipped
