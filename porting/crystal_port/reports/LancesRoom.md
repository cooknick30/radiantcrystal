# LancesRoom: items left to port by hand

## Music

- MUSIC_INDIGO_PLATEAU has no GBA arrangement yet; using MUS_VIOLET

## Sprites

- object 1 (LancesRoomLanceScript): SPRITE_LANCE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 2 (ObjectEvent): SPRITE_TEACHER has no GBA sprite; stand-in OBJ_EVENT_GFX_WOMAN_2

## Scripts

- LancesRoomLanceScript: `follow LANCESROOM_MARY, LANCESROOM_OAK`: the follower stays put (no follow in this engine yet)
- LancesRoomLanceScript: `follow LANCESROOM_LANCE, PLAYER`: the follower stays put (no follow in this engine yet)

## Text

- LanceBattleIntroText: unresolved constant in "<PLAY_G>!"
- LanceBattleAfterText: unresolved constant in "<PLAY_G>."
- LancesRoomOakCongratulationsText: unresolved constant in "<PLAY_G>!"
- LancesRoomOakCongratulationsText: unresolved constant in "<PLAY_G>!"
- LancesRoomNoisyText: unresolved constant in "<PLAY_G>, could you"
