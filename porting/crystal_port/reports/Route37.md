# Route37: items left to port by hand

## Connections

- south to Route36: that map still uses the older enlarged layout, so the seam will not line up until it is reconverted

## Sprites

- object 1 (TrainerTwinsAnnandanne1): SPRITE_WEIRD_TREE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 2 (TrainerTwinsAnnandanne2): SPRITE_WEIRD_TREE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 4 (Route37FruitTree1): SPRITE_FRUIT_TREE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 6 (Route37FruitTree2): SPRITE_FRUIT_TREE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 7 (Route37FruitTree3): SPRITE_FRUIT_TREE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1

## Trainers

- object 1 TrainerTwinsAnnandanne1: battle not wired yet (needs the trainer data converter); talks only
- object 2 TrainerTwinsAnnandanne2: battle not wired yet (needs the trainer data converter); talks only
- object 3 TrainerPsychicGreg: battle not wired yet (needs the trainer data converter); talks only

## Fruit trees

- object 4: fruittree FRUITTREE_ROUTE_37_1 needs a fruit tree entry
- object 6: fruittree FRUITTREE_ROUTE_37_2 needs a fruit tree entry
- object 7: fruittree FRUITTREE_ROUTE_37_3 needs a fruit tree entry

## Scripts

- object 5: SunnyScript needs porting by hand
- sign Route37HiddenEther needs porting by hand

## Flags

- object 5: EVENT_ROUTE_37_SUNNY_OF_SUNDAY has no engine flag yet; object/item never hides
- hidden item Route37HiddenEther: EVENT_ROUTE_37_HIDDEN_ETHER has no engine flag yet; object/item never hides
