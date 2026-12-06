# Pokecenter2F: items left to port by hand

## Map header

- LANDMARK_SPECIAL has no region map section; using MAPSEC_NONE

## Scripts

- LinkReceptionistScript_Trade.NoMobile: `readmem wOtherPlayerLinkMode` has no equivalent yet; skipped
- LinkReceptionistScript_Battle.NoMobile: `readmem wOtherPlayerLinkMode` has no equivalent yet; skipped
- LinkReceptionistScript_TimeCapsule: `readmem wOtherPlayerLinkMode` has no equivalent yet; skipped
- TimeCapsuleScript_CheckPlayerGender.FemaleChangeApperance: `faceobject PLAYER, POKECENTER2F_TIME_CAPSULE_RECEPTIONIST` has no equivalent yet; skipped

## Text

- Text_RejectNewMon: text uses commands that need porting by hand; shows a placeholder
- Text_RejectMonWithNewMove: text uses commands that need porting by hand; shows a placeholder
- Text_RejectMonWithMail: text uses commands that need porting by hand; shows a placeholder

## Warps

- warp 1 at (5,0) to TradeCenter: check the warp number, that map was laid out separately
- warp 2 at (9,0) to COLOSSEUM: map not converted yet, loops back to this door for now
- warp 3 at (13,2) to TIME_CAPSULE: map not converted yet, loops back to this door for now
- warp 4 at (6,0) to MOBILE_TRADE_ROOM: map not converted yet, loops back to this door for now
- warp 5 at (10,0) to MOBILE_BATTLE_ROOM: map not converted yet, loops back to this door for now
