# LakeOfRage: items left to port by hand

## Field moves

- CUT_TREE square at (23,4) is solid until Cut is wired up
- CUT_TREE square at (18,9) is solid until Cut is wired up
- CUT_TREE square at (11,12) is solid until Cut is wired up
- CUT_TREE square at (5,14) is solid until Cut is wired up
- CUT_TREE square at (6,21) is solid until Cut is wired up

## Music

- MUSIC_LAKE_OF_RAGE has no GBA arrangement yet; using MUS_VIOLET

## Scripts

- two MAPCALLBACK_OBJECTS callbacks; check the order of LakeOfRageFlypointCallback_Callback and LakeOfRageWesleyCallback_Callback
- WesleyScript.MetWesley: `verbosegiveitem BLACKBELT_I` item BLACKBELT_I is not in the engine yet; treated as not there
- LakeOfRageTMDetect: `itemball TM_DETECT` has no equivalent yet; skipped
- MagikarpHouseSignScript.MagikarpLengthRecord: `special MagikarpHouseSign` has no equivalent yet; skipped

## Sprites


## Text

- LakeOfRageLanceIntroText: unresolved constant in "<PLAY_G>."
- LakeOfRageLanceRadioSignalText: unresolved constant in "for you, <PLAY_G>."

## Movement

- LakeOfRageLanceTeleportIntoSkyMovement: `teleport_from` has no Emerald movement yet; skipped
