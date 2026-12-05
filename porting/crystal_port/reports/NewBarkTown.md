# NewBarkTown: items left to port by hand

## Connections

- east to Route27: map not converted yet, connection left out

## Sprites

- object 1 (NewBarkTownTeacherScript): SPRITE_TEACHER has no GBA sprite; stand-in OBJ_EVENT_GFX_WOMAN_2

## Text

- Text_TellMomIfLeaving: unresolved constant in "Hi, <PLAY_G>!"
- Text_WaitPlayer: unresolved constant in "Wait, <PLAY_G>!"

## Scripts

- NewBarkTownRivalScript: `follow PLAYER, NEWBARKTOWN_RIVAL`: the follower stays put (no follow in this engine yet)
- NewBarkTown_TeacherStopsYouScene1: `follow NEWBARKTOWN_TEACHER, PLAYER`: the follower stays put (no follow in this engine yet)
- NewBarkTown_TeacherStopsYouScene2: `follow NEWBARKTOWN_TEACHER, PLAYER`: the follower stays put (no follow in this engine yet)

## Sound

- SFX_TACKLE has no Emerald sound yet; using SE_SELECT
