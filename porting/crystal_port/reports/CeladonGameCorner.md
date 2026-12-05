# CeladonGameCorner: items left to port by hand

## Sprites

- object 4 (CeladonGameCornerTeacherScript): SPRITE_TEACHER has no GBA sprite; stand-in OBJ_EVENT_GFX_WOMAN_2
- object 5 (CeladonGameCornerFishingGuruScript): SPRITE_FISHING_GURU has no GBA sprite; stand-in OBJ_EVENT_GFX_OLD_MAN
- object 8 (CeladonGymGuideScript): SPRITE_GYM_GUIDE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_2

## Text

- CeladonGameCornerTeacherText: text uses commands that need porting by hand; shows a placeholder
- CeladonGameCornerFishingGuruText: text uses commands that need porting by hand; shows a placeholder
- CeladonGameCornerFisherText1: text uses commands that need porting by hand; shows a placeholder
- CeladonGameCornerFisherFullCoinCaseText: text uses commands that need porting by hand; shows a placeholder
- CeladonGymGuideText: text uses commands that need porting by hand; shows a placeholder
- CeladonGameCornerGrampsText: text uses commands that need porting by hand; shows a placeholder

## Time of day

- object 6 (CeladonGameCornerFisherScript) only appears at hours/period -1,DAY; shown all day for now
- object 7 (CeladonGameCornerFisherScript) only appears at hours/period -1,NITE; shown all day for now

## Scripts

- CeladonGameCornerFisherScript: `checkcoins MAX_COINS - 1` has no equivalent yet; skipped
- CeladonGameCornerFisherScript: `givecoins 18` has no equivalent yet; skipped
- CeladonGameCornerCardFlipScript: `special CardFlip` has no equivalent yet; skipped
- CeladonGameCornerSodaCanScript: `special CardFlip` has no equivalent yet; skipped
- CeladonGameCornerLuckySlotMachineScript: `special SlotMachine` has no equivalent yet; skipped
- CeladonGameCornerSlotMachineScript: `special SlotMachine` has no equivalent yet; skipped
