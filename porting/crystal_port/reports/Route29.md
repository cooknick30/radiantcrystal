# Route29: items left to port by hand

## Field moves

- CUT_TREE square at (30,9) is solid until Cut is wired up
- CUT_TREE square at (21,11) is solid until Cut is wired up

## Sprites

- object 1 (CatchingTutorialDudeScript): SPRITE_COOLTRAINER_M has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_3
- object 3 (Route29TeacherScript): SPRITE_TEACHER has no GBA sprite; stand-in OBJ_EVENT_GFX_WOMAN_2
- object 4 (Route29FruitTree): SPRITE_FRUIT_TREE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 6 (Route29CooltrainerMScript): SPRITE_COOLTRAINER_M has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_3
- object 7 (TuscanyScript): SPRITE_TEACHER has no GBA sprite; stand-in OBJ_EVENT_GFX_WOMAN_2

## Scripts

- CatchingTutorialDudeScript: `readvar VAR_BOXSPACE` has no equivalent yet; skipped
- CatchingTutorialDudeScript: `catchtutorial BATTLETYPE_TUTORIAL` has no equivalent yet; skipped
- Route29Tutorial1: `follow ROUTE29_COOLTRAINER_M1, PLAYER`: the follower stays put (no follow in this engine yet)
- Route29Tutorial1: `catchtutorial BATTLETYPE_TUTORIAL` has no equivalent yet; skipped
- Route29Tutorial2: `follow ROUTE29_COOLTRAINER_M1, PLAYER`: the follower stays put (no follow in this engine yet)
- Route29Tutorial2: `catchtutorial BATTLETYPE_TUTORIAL` has no equivalent yet; skipped

## Fruit trees

- object 4: fruittree FRUITTREE_ROUTE_29 needs a fruit tree entry
