# RadioTower2F: items left to port by hand

## Music

- RADIO_TOWER_MUSIC | MUSIC_GOLDENROD_CITY has no GBA arrangement yet; using MUS_VIOLET

## Sprites

- object 2 (RadioTower2FTeacherScript): SPRITE_TEACHER has no GBA sprite; stand-in OBJ_EVENT_GFX_WOMAN_2
- object 10 (Buena): SPRITE_BEAUTY has no GBA sprite; stand-in OBJ_EVENT_GFX_WOMAN_4

## Scripts

- Buena: `readvar VAR_HOUR` has no equivalent yet; skipped
- Buena: `readvar VAR_BLUECARDBALANCE` has no equivalent yet; skipped
- Buena: `special AskRememberPassword` has no equivalent yet; skipped
- Buena.PlayedAlready: `checkcellnum PHONE_BUENA` has no equivalent yet; skipped
- Buena.TooEarly: `checkcellnum PHONE_BUENA` has no equivalent yet; skipped
- Buena.TuneIn: `checkcellnum PHONE_BUENA` has no equivalent yet; skipped
- Buena.NoBlueCard: `checkcellnum PHONE_BUENA` has no equivalent yet; skipped
- Buena.BlueCardCapped0: `checkcellnum PHONE_BUENA` has no equivalent yet; skipped
- Buena.DontNeedToMove: `special BuenasPassword` has no equivalent yet; skipped
- Buena.DontNeedToMove: `readvar VAR_BLUECARDBALANCE` has no equivalent yet; skipped
- Buena.DontNeedToMove: `writevar VAR_BLUECARDBALANCE` (unknown command) skipped
- Buena.DontNeedToMove: `readvar VAR_BLUECARDBALANCE` has no equivalent yet; skipped
- Buena.BlueCardCapped1: `checkcellnum PHONE_BUENA` has no equivalent yet; skipped
- Buena.AskForNumber: `askforphonenumber PHONE_BUENA` has no equivalent yet; skipped
- Buena.AskForNumber: `addcellnum PHONE_BUENA` (unknown command) skipped
- RadioTowerBuenaPrizeReceptionist: `special BuenaPrize` has no equivalent yet; skipped

## Text

- RadioTower2FBuenaJoinTheShowText: unresolved constant in "…<PLAY_G>, OK!"
- RadioTower2FBuenaJoinTheShowText: unresolved constant in "Come on, <PLAY_G>."
- RadioTower2FBuenaEveryoneSayPasswordText: unresolved constant in "<PLAY_G>!"
- RadioTower2FBuenaThanksForComingText: unresolved constant in "<PLAY_G>."
- RadioTower2FBuenaOfferNumberAgainText: unresolved constant in "BUENA: <PLAY_G>,"
- RadioTower2FBuenaOfferPhoneNumberText: unresolved constant in "often, <PLAY_G>."
- RadioTower2FBuenaYourPhoneIsFullText: unresolved constant in "BUENA: <PLAY_G>,"
