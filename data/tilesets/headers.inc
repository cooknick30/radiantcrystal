	.align 2
gTileset_General:: @ 83DF704
	.byte TRUE @ is compressed
	.byte FALSE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_General
	.4byte gTilesetPalettes_General
	.4byte gMetatiles_General
	.4byte gMetatileAttributes_General
	.4byte InitTilesetAnim_General
	.4byte gTilesetPalOverrides_General

	.align 2
gTileset_RecoloredGeneral::
	.byte TRUE
	.byte FALSE
	.2byte 0
	.4byte gTilesetTiles_General
	.4byte gTilesetPalettes_RecoloredGeneral
	.4byte gMetatiles_General
	.4byte gMetatileAttributes_General
	.4byte InitTilesetAnim_General
	.4byte gTilesetPalOverrides_General

	.align 2
gTileset_RecoloredNewBark::
	.byte TRUE
	.byte TRUE
	.2byte 0
	.4byte gTilesetTiles_NewBark
	.4byte gTilesetPalettes_RecoloredNewBark
	.4byte gMetatiles_NewBark
	.4byte gMetatileAttributes_NewBark
	.4byte InitTilesetAnim_NewBark
	.4byte gTilesetPalOverrides_NewBark

	.align 2
gTileset_NewBark:: @ 83DF71C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_NewBark
	.4byte gTilesetPalettes_NewBark
	.4byte gMetatiles_NewBark
	.4byte gMetatileAttributes_NewBark
	.4byte InitTilesetAnim_NewBark
	.4byte gTilesetPalOverrides_NewBark

	.align 2
gTileset_Goldenrod:: @ 83DF734
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Goldenrod
	.4byte gTilesetPalettes_Rustboro
	.4byte gMetatiles_Goldenrod
	.4byte gMetatileAttributes_Goldenrod
	.4byte InitTilesetAnim_Goldenrod
	.4byte gTilesetPalOverrides_Goldenrod

	.align 2
gTileset_Violet:: @ 83DF74C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Violet
	.4byte gTilesetPalettes_Violet
	.4byte gMetatiles_Violet
	.4byte gMetatileAttributes_Violet
	.4byte InitTilesetAnim_Violet
	.4byte gTilesetPalOverrides_Violet

	.align 2
gTileset_Slateport:: @ 83DF764
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Slateport
	.4byte gTilesetPalettes_Slateport
	.4byte gMetatiles_Slateport
	.4byte gMetatileAttributes_Slateport
	.4byte InitTilesetAnim_Slateport
	.4byte NULL @ palette overrides

	.align 2
gTileset_Mauville:: @ 83DF77C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Mauville
	.4byte gTilesetPalettes_Mauville
	.4byte gMetatiles_Mauville
	.4byte gMetatileAttributes_Mauville
	.4byte InitTilesetAnim_Mauville
	.4byte NULL @ palette overrides

	.align 2
gTileset_Azalea:: @ 83DF794
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Azalea
	.4byte gTilesetPalettes_Azalea
	.4byte gMetatiles_Azalea
	.4byte gMetatileAttributes_Azalea
	.4byte InitTilesetAnim_Azalea
	.4byte gTilesetPalOverrides_Azalea

	.align 2
gTileset_Fallarbor:: @ 83DF7AC
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Fallarbor
	.4byte gTilesetPalettes_Fallarbor
	.4byte gMetatiles_Fallarbor
	.4byte gMetatileAttributes_Fallarbor
	.4byte InitTilesetAnim_Fallarbor
	.4byte NULL @ palette overrides

	.align 2
gTileset_Fortree:: @ 83DF7C4
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Fortree
	.4byte gTilesetPalettes_Fortree
	.4byte gMetatiles_Fortree
	.4byte gMetatileAttributes_Fortree
	.4byte InitTilesetAnim_Fortree
	.4byte NULL @ palette overrides

	.align 2
gTileset_Lilycove:: @ 83DF7DC
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Lilycove
	.4byte gTilesetPalettes_Lilycove
	.4byte gMetatiles_Lilycove
	.4byte gMetatileAttributes_Lilycove
	.4byte InitTilesetAnim_Lilycove
	.4byte NULL @ palette overrides

	.align 2
gTileset_Mossdeep:: @ 83DF7F4
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Mossdeep
	.4byte gTilesetPalettes_Mossdeep
	.4byte gMetatiles_Mossdeep
	.4byte gMetatileAttributes_Mossdeep
	.4byte InitTilesetAnim_Mossdeep
	.4byte NULL @ palette overrides

	.align 2
gTileset_EverGrande:: @ 83DF80C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_EverGrande
	.4byte gTilesetPalettes_EverGrande
	.4byte gMetatiles_EverGrande
	.4byte gMetatileAttributes_EverGrande
	.4byte InitTilesetAnim_EverGrande
	.4byte NULL @ palette overrides

	.align 2
gTileset_Pacifidlog:: @ 83DF824
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Pacifidlog
	.4byte gTilesetPalettes_Pacifidlog
	.4byte gMetatiles_Pacifidlog
	.4byte gMetatileAttributes_Pacifidlog
	.4byte InitTilesetAnim_Pacifidlog
	.4byte NULL @ palette overrides

	.align 2
gTileset_Sootopolis:: @ 83DF83C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Sootopolis
	.4byte gTilesetPalettes_Sootopolis
	.4byte gMetatiles_Sootopolis
	.4byte gMetatileAttributes_Sootopolis
	.4byte InitTilesetAnim_Sootopolis
	.4byte NULL @ palette overrides

	.align 2
gTileset_BattleFrontierOutsideWest:: @ 83DF854
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_BattleFrontierOutsideWest
	.4byte gTilesetPalettes_BattleFrontierOutsideWest
	.4byte gMetatiles_BattleFrontierOutsideWest
	.4byte gMetatileAttributes_BattleFrontierOutsideWest
	.4byte InitTilesetAnim_BattleFrontierOutsideWest
	.4byte NULL @ palette overrides

	.align 2
gTileset_BattleFrontierOutsideEast:: @ 83DF86C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_BattleFrontierOutsideEast
	.4byte gTilesetPalettes_BattleFrontierOutsideEast
	.4byte gMetatiles_BattleFrontierOutsideEast
	.4byte gMetatileAttributes_BattleFrontierOutsideEast
	.4byte InitTilesetAnim_BattleFrontierOutsideEast
	.4byte NULL @ palette overrides

	.align 2
gTileset_Building:: @ 83DF884
	.byte TRUE @ is compressed
	.byte FALSE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_InsideBuilding
	.4byte gTilesetPalettes_InsideBuilding
	.4byte gMetatiles_InsideBuilding
	.4byte gMetatileAttributes_InsideBuilding
	.4byte InitTilesetAnim_Building
	.4byte NULL @ palette overrides

	.align 2
gTileset_Shop:: @ 83DF89C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Shop
	.4byte gTilesetPalettes_Shop
	.4byte gMetatiles_Shop
	.4byte gMetatileAttributes_Shop
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_PokemonCenter:: @ 83DF8B4
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_PokemonCenter
	.4byte gTilesetPalettes_PokemonCenter
	.4byte gMetatiles_PokemonCenter
	.4byte gMetatileAttributes_PokemonCenter
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_Cave:: @ 83DF8CC
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Cave
	.4byte gTilesetPalettes_Cave
	.4byte gMetatiles_Cave
	.4byte gMetatileAttributes_Cave
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_PokemonSchool:: @ 83DF8E4
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_PokemonSchool
	.4byte gTilesetPalettes_PokemonSchool
	.4byte gMetatiles_PokemonSchool
	.4byte gMetatileAttributes_PokemonSchool
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_RadioTower:: @ 83DF8FC
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_RadioTower
	.4byte gTilesetPalettes_RadioTower
	.4byte gMetatiles_RadioTower
	.4byte gMetatileAttributes_RadioTower
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_Gatehouse:: @ 83DF914
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Gatehouse
	.4byte gTilesetPalettes_Gatehouse
	.4byte gMetatiles_Gatehouse
	.4byte gMetatileAttributes_Gatehouse
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_RockTunnel:: @ 83DF92C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_RockTunnel
	.4byte gTilesetPalettes_RockTunnel
	.4byte gMetatiles_RockTunnel
	.4byte gMetatileAttributes_RockTunnel
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_Underground:: @ 83DF944
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Underground
	.4byte gTilesetPalettes_Underground
	.4byte gMetatiles_Underground
	.4byte gMetatileAttributes_Underground
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CableClub:: @ 83DF95C
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CableClub
	.4byte gTilesetPalettes_CableClub
	.4byte gMetatiles_CableClub
	.4byte gMetatileAttributes_CableClub
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_PagodaTower:: @ 83DF974
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_PagodaTower
	.4byte gTilesetPalettes_PagodaTower
	.4byte gMetatiles_PagodaTower
	.4byte gMetatileAttributes_PagodaTower
	.4byte InitTilesetAnim_PagodaTower
	.4byte NULL @ palette overrides

	.align 2
gTileset_RuinsOfAlph:: @ 83DF98C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_RuinsOfAlph
	.4byte gTilesetPalettes_RuinsOfAlph
	.4byte gMetatiles_RuinsOfAlph
	.4byte gMetatileAttributes_RuinsOfAlph
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_PokemonDayCare:: @ 83DF9A4
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_PokemonDayCare
	.4byte gTilesetPalettes_PokemonDayCare
	.4byte gMetatiles_PokemonDayCare
	.4byte gMetatileAttributes_PokemonDayCare
	.4byte InitTilesetAnim_PokemonDayCare
	.4byte NULL @ palette overrides

	.align 2
gTileset_Facility:: @ 83DF9BC
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Facility
	.4byte gTilesetPalettes_Facility
	.4byte gMetatiles_Facility
	.4byte gMetatileAttributes_Facility
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_BikeShop:: @ 83DF9D4
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_BikeShop
	.4byte gTilesetPalettes_BikeShop
	.4byte gMetatiles_BikeShop
	.4byte gMetatileAttributes_BikeShop
	.4byte NULL @ palette overrides
	.4byte NULL @ palette overrides

	.align 2
gTileset_Forest:: @ 83DF9EC
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Forest
	.4byte gTilesetPalettes_Forest
	.4byte gMetatiles_Forest
	.4byte gMetatileAttributes_Forest
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_SecretBaseBrownCave:: @ 83DFA04
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_SecretBaseBrownCave
	.4byte gTilesetPalettes_SecretBaseBrownCave
	.4byte gMetatiles_SecretBaseSecondary
	.4byte gMetatileAttributes_SecretBaseSecondary
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_SecretBaseTree:: @ 83DFA1C
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_SecretBaseTree
	.4byte gTilesetPalettes_SecretBaseTree
	.4byte gMetatiles_SecretBaseSecondary
	.4byte gMetatileAttributes_SecretBaseSecondary
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_SecretBaseShrub:: @ 83DFA34
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_SecretBaseShrub
	.4byte gTilesetPalettes_SecretBaseShrub
	.4byte gMetatiles_SecretBaseSecondary
	.4byte gMetatileAttributes_SecretBaseSecondary
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_SecretBaseBlueCave:: @ 83DFA4C
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_SecretBaseBlueCave
	.4byte gTilesetPalettes_SecretBaseBlueCave
	.4byte gMetatiles_SecretBaseSecondary
	.4byte gMetatileAttributes_SecretBaseSecondary
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_SecretBaseYellowCave:: @ 83DFA64
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_SecretBaseYellowCave
	.4byte gTilesetPalettes_SecretBaseYellowCave
	.4byte gMetatiles_SecretBaseSecondary
	.4byte gMetatileAttributes_SecretBaseSecondary
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_SecretBaseRedCave:: @ 83DFA7C
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_SecretBaseRedCave
	.4byte gTilesetPalettes_SecretBaseRedCave
	.4byte gMetatiles_SecretBaseSecondary
	.4byte gMetatileAttributes_SecretBaseSecondary
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_MagnetTrain:: @ 83DFA94
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_MagnetTrain
	.4byte gTilesetPalettes_MagnetTrain
	.4byte gMetatiles_MagnetTrain
	.4byte gMetatileAttributes_MagnetTrain
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_DepartmentStore:: @ 83DFAAC
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_DepartmentStore
	.4byte gTilesetPalettes_DepartmentStore
	.4byte gMetatiles_DepartmentStore
	.4byte gMetatileAttributes_DepartmentStore
	.4byte NULL @ animation callback
	.4byte gTilesetPalOverrides_DepartmentStore

	.align 2
gTileset_Contest:: @ 83DFAC4
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Contest
	.4byte gTilesetPalettes_Contest
	.4byte gMetatiles_Contest
	.4byte gMetatileAttributes_Contest
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_LilycoveMuseum:: @ 83DFADC
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_LilycoveMuseum
	.4byte gTilesetPalettes_LilycoveMuseum
	.4byte gMetatiles_LilycoveMuseum
	.4byte gMetatileAttributes_LilycoveMuseum
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_PlayersHouse:: @ 83DFAF4
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_PlayersHouse
	.4byte gTilesetPalettes_PlayersHouse
	.4byte gMetatiles_PlayersHouse
	.4byte gMetatileAttributes_PlayersHouse
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_Lab:: @ 83DFB0C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Lab
	.4byte gTilesetPalettes_Lab
	.4byte gMetatiles_Lab
	.4byte gMetatileAttributes_Lab
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_Underwater:: @ 83DFB24
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Underwater
	.4byte gTilesetPalettes_Underwater
	.4byte gMetatiles_Underwater
	.4byte gMetatileAttributes_Underwater
	.4byte InitTilesetAnim_Underwater
	.4byte NULL @ palette overrides

	.align 2
gTileset_VioletGym:: @ 83DFB3C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_VioletGym
	.4byte gTilesetPalettes_VioletGym
	.4byte gMetatiles_VioletGym
	.4byte gMetatilesAttributes_VioletGym
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_SootopolisGym:: @ 83DFB54
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_SootopolisGym
	.4byte gTilesetPalettes_SootopolisGym
	.4byte gMetatiles_SootopolisGym
	.4byte gMetatileAttributes_SootopolisGym
	.4byte InitTilesetAnim_SootopolisGym
	.4byte NULL @ palette overrides

	.align 2
gTileset_GenericBuilding:: @ 83DFB6C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_GenericBuilding
	.4byte gTilesetPalettes_GenericBuilding
	.4byte gMetatiles_GenericBuilding
	.4byte gMetatileAttributes_GenericBuilding
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_GameCorner:: @ 83DFB84
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_GameCorner
	.4byte gTilesetPalettes_GameCorner
	.4byte gMetatiles_GameCorner
	.4byte gMetatileAttributes_GameCorner
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_GoldenrodGym:: @ 83DFB9C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_GoldenrodGym
	.4byte gTilesetPalettes_GoldenrodGym
	.4byte gMetatiles_GoldenrodGym
	.4byte gMetatileAttributes_GoldenrodGym
	.4byte InitTilesetAnim_GoldenrodGym @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_AzaleaGym:: @ 83DFBB4
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_AzaleaGym
	.4byte gTilesetPalettes_AzaleaGym
	.4byte gMetatiles_AzaleaGym
	.4byte gMetatileAttributes_AzaleaGym
	.4byte InitTilesetAnim_AzaleaGym
	.4byte NULL @ palette overrides

	.align 2
gTileset_MauvilleGym:: @ 83DFBCC
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_MauvilleGym
	.4byte gTilesetPalettes_MauvilleGym
	.4byte gMetatiles_MauvilleGym
	.4byte gMetatileAttributes_MauvilleGym
	.4byte InitTilesetAnim_MauvilleGym
	.4byte NULL @ palette overrides

	.align 2
gTileset_LavaridgeGym:: @ 83DFBE4
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_LavaridgeGym
	.4byte gTilesetPalettes_LavaridgeGym
	.4byte gMetatiles_LavaridgeGym
	.4byte gMetatileAttributes_LavaridgeGym
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_TrickHousePuzzle:: @ 83DFBFC
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_TrickHousePuzzle
	.4byte gTilesetPalettes_TrickHousePuzzle
	.4byte gMetatiles_TrickHousePuzzle
	.4byte gMetatileAttributes_TrickHousePuzzle
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FortreeGym:: @ 83DFC14
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FortreeGym
	.4byte gTilesetPalettes_FortreeGym
	.4byte gMetatiles_FortreeGym
	.4byte gMetatileAttributes_FortreeGym
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_MossdeepGym:: @ 83DFC2C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_MossdeepGym
	.4byte gTilesetPalettes_MossdeepGym
	.4byte gMetatiles_MossdeepGym
	.4byte gMetatileAttributes_MossdeepGym
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_InsideShip:: @ 83DFC44
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_InsideShip
	.4byte gTilesetPalettes_InsideShip
	.4byte gMetatiles_InsideShip
	.4byte gMetatileAttributes_InsideShip
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_SecretBase:: @ 83DFC5C
	.byte FALSE @ is compressed
	.byte FALSE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_SecretBase
	.4byte gTilesetPalettes_SecretBase
	.4byte gMetatiles_SecretBasePrimary
	.4byte gMetatileAttributes_SecretBasePrimary
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTilesetPointer_SecretBase:: @ 83DFC74
	.4byte gTileset_SecretBase

	.align 2
gTilesetPointer_SecretBaseRedCave:: @ 83DFC78
	.4byte gTileset_SecretBaseRedCave

	.align 2
gTileset_EliteFour:: @ 83DFC7C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_EliteFour
	.4byte gTilesetPalettes_EliteFour
	.4byte gMetatiles_EliteFour
	.4byte gMetatileAttributes_EliteFour
	.4byte InitTilesetAnim_EliteFour
	.4byte NULL @ palette overrides

	.align 2
gTileset_BattleFrontier:: @ 83DFC94
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_BattleFrontier
	.4byte gTilesetPalettes_BattleFrontier
	.4byte gMetatiles_BattleFrontier
	.4byte gMetatileAttributes_BattleFrontier
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_BattlePalace:: @ 83DFCAC
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_BattlePalace
	.4byte gTilesetPalettes_BattlePalace
	.4byte gMetatiles_BattlePalace
	.4byte gMetatileAttributes_BattlePalace
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_BattleDome:: @ 83DFCC4
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_BattleDome
	.4byte gTilesetPalettes_BattleDome
	.4byte gMetatiles_BattleDome
	.4byte gMetatileAttributes_BattleDome
	.4byte InitTilesetAnim_BattleDome
	.4byte NULL @ palette overrides

	.align 2
gTileset_BattleFactory:: @ 83DFCDC
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_BattleFactory
	.4byte gTilesetPalettes_BattleFactory
	.4byte gMetatiles_BattleFactory
	.4byte gMetatileAttributes_BattleFactory
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_BattlePike:: @ 83DFCF4
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_BattlePike
	.4byte gTilesetPalettes_BattlePike
	.4byte gMetatiles_BattlePike
	.4byte gMetatileAttributes_BattlePike
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_BattleArena:: @ 83DFD0C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_BattleArena
	.4byte gTilesetPalettes_BattleArena
	.4byte gMetatiles_BattleArena
	.4byte gMetatileAttributes_BattleArena
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_BattlePyramid:: @ 83DFD24
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_BattlePyramid
	.4byte gTilesetPalettes_BattlePyramid
	.4byte gMetatiles_BattlePyramid
	.4byte gMetatileAttributes_BattlePyramid
	.4byte InitTilesetAnim_BattlePyramid
	.4byte NULL @ palette overrides

	.align 2
gTileset_MirageTower:: @ 83DFD3C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_MirageTower
	.4byte gTilesetPalettes_MirageTower
	.4byte gMetatiles_MirageTower
	.4byte gMetatileAttributes_MirageTower
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_MossdeepGameCorner:: @ 83DFD54
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_MossdeepGameCorner
	.4byte gTilesetPalettes_MossdeepGameCorner
	.4byte gMetatiles_MossdeepGameCorner
	.4byte gMetatileAttributes_MossdeepGameCorner
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_IslandHarbor:: @ 83DFD6C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_IslandHarbor
	.4byte gTilesetPalettes_IslandHarbor
	.4byte gMetatiles_IslandHarbor
	.4byte gMetatileAttributes_IslandHarbor
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_TrainerHill:: @ 83DFD84
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_TrainerHill
	.4byte gTilesetPalettes_TrainerHill
	.4byte gMetatiles_TrainerHill
	.4byte gMetatileAttributes_TrainerHill
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_NavelRock:: @ 83DFD9C
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_NavelRock
	.4byte gTilesetPalettes_NavelRock
	.4byte gMetatiles_NavelRock
	.4byte gMetatileAttributes_NavelRock
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_BattleFrontierRankingHall:: @ 83DFDB4
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_BattleFrontierRankingHall
	.4byte gTilesetPalettes_BattleFrontierRankingHall
	.4byte gMetatiles_BattleFrontierRankingHall
	.4byte gMetatileAttributes_BattleFrontierRankingHall
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_BattleTent:: @ 83DFDCC
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_BattleTent
	.4byte gTilesetPalettes_BattleTent
	.4byte gMetatiles_BattleTent
	.4byte gMetatileAttributes_BattleTent
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_MysteryEventsHouse:: @ 83DFDE4
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_MysteryEventsHouse
	.4byte gTilesetPalettes_MysteryEventsHouse
	.4byte gMetatiles_MysteryEventsHouse
	.4byte gMetatileAttributes_MysteryEventsHouse
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_UnionRoom:: @ 83DFDFC
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_UnionRoom
	.4byte gTilesetPalettes_UnionRoom
	.4byte gMetatiles_UnionRoom
	.4byte gMetatileAttributes_UnionRoom
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_NationalPark::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_NationalPark
	.4byte gTilesetPalettes_NationalPark
	.4byte gMetatiles_NationalPark
	.4byte gMetatileAttributes_NationalPark
	.4byte InitTilesetAnim_NationalPark
	.4byte NULL @ palette overrides

	.align 2
gTileset_RecoloredAzalea::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_Azalea
	.4byte gTilesetPalettes_RecoloredAzalea
	.4byte gMetatiles_Azalea
	.4byte gMetatileAttributes_Azalea
	.4byte InitTilesetAnim_Azalea
	.4byte gTilesetPalOverrides_Azalea
	.align 2
gTileset_RecoloredAzaleaGym::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_AzaleaGym
	.4byte gTilesetPalettes_RecoloredAzaleaGym
	.4byte gMetatiles_AzaleaGym
	.4byte gMetatileAttributes_AzaleaGym
	.4byte InitTilesetAnim_AzaleaGym
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalJohtoVioletOutG4::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalJohtoVioletOutG4 - gTilesetTiles_CrystalJohtoVioletOutG4 @ size of the tile art
	.4byte gTilesetTiles_CrystalJohtoVioletOutG4
	.4byte gTilesetPalettes_CrystalJohtoVioletOutG4
	.4byte gMetatiles_CrystalJohtoVioletOutG4
	.4byte gMetatileAttributes_CrystalJohtoVioletOutG4
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalJohtoVioletOutG10::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalJohtoVioletOutG10 - gTilesetTiles_CrystalJohtoVioletOutG10 @ size of the tile art
	.4byte gTilesetTiles_CrystalJohtoVioletOutG10
	.4byte gTilesetPalettes_CrystalJohtoVioletOutG10
	.4byte gMetatiles_CrystalJohtoVioletOutG10
	.4byte gMetatileAttributes_CrystalJohtoVioletOutG10
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalJohtoOlivineOutG1::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalJohtoOlivineOutG1 - gTilesetTiles_CrystalJohtoOlivineOutG1 @ size of the tile art
	.4byte gTilesetTiles_CrystalJohtoOlivineOutG1
	.4byte gTilesetPalettes_CrystalJohtoOlivineOutG1
	.4byte gMetatiles_CrystalJohtoOlivineOutG1
	.4byte gMetatileAttributes_CrystalJohtoOlivineOutG1
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalGateIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalGateIn
	.4byte gTilesetPalettes_CrystalGateIn
	.4byte gMetatiles_CrystalGateIn
	.4byte gMetatileAttributes_CrystalGateIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgGate::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgGate
	.4byte gTilesetPalettes_FrlgGate
	.4byte gMetatiles_FrlgGate
	.4byte gMetatileAttributes_FrlgGate
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgGymPewter::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgGymPewter
	.4byte gTilesetPalettes_FrlgGymPewter
	.4byte gMetatiles_FrlgGymPewter
	.4byte gMetatileAttributes_FrlgGymPewter
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgGymCerulean::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgGymCerulean
	.4byte gTilesetPalettes_FrlgGymCerulean
	.4byte gMetatiles_FrlgGymCerulean
	.4byte gMetatileAttributes_FrlgGymCerulean
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgGymVermilion::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgGymVermilion
	.4byte gTilesetPalettes_FrlgGymVermilion
	.4byte gMetatiles_FrlgGymVermilion
	.4byte gMetatileAttributes_FrlgGymVermilion
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgGymCeladon::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgGymCeladon
	.4byte gTilesetPalettes_FrlgGymCeladon
	.4byte gMetatiles_FrlgGymCeladon
	.4byte gMetatileAttributes_FrlgGymCeladon
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgGymFuchsia::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgGymFuchsia
	.4byte gTilesetPalettes_FrlgGymFuchsia
	.4byte gMetatiles_FrlgGymFuchsia
	.4byte gMetatileAttributes_FrlgGymFuchsia
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgGymSaffron::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgGymSaffron
	.4byte gTilesetPalettes_FrlgGymSaffron
	.4byte gMetatiles_FrlgGymSaffron
	.4byte gMetatileAttributes_FrlgGymSaffron
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgGymViridian::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgGymViridian
	.4byte gTilesetPalettes_FrlgGymViridian
	.4byte gMetatiles_FrlgGymViridian
	.4byte gMetatileAttributes_FrlgGymViridian
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_JohtoGymMahogany::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_JohtoGymMahogany
	.4byte gTilesetPalettes_JohtoGymMahogany
	.4byte gMetatiles_JohtoGymMahogany
	.4byte gMetatileAttributes_JohtoGymMahogany
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_JohtoGymEcruteak::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_JohtoGymEcruteak
	.4byte gTilesetPalettes_JohtoGymEcruteak
	.4byte gMetatiles_JohtoGymEcruteak
	.4byte gMetatileAttributes_JohtoGymEcruteak
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_JohtoGymCianwood::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_JohtoGymCianwood
	.4byte gTilesetPalettes_JohtoGymCianwood
	.4byte gMetatiles_JohtoGymCianwood
	.4byte gMetatileAttributes_JohtoGymCianwood
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_JohtoGymOlivine::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_JohtoGymOlivine
	.4byte gTilesetPalettes_JohtoGymOlivine
	.4byte gMetatiles_JohtoGymOlivine
	.4byte gMetatileAttributes_JohtoGymOlivine
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_JohtoGymBlackthorn1f::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_JohtoGymBlackthorn1f
	.4byte gTilesetPalettes_JohtoGymBlackthorn1f
	.4byte gMetatiles_JohtoGymBlackthorn1f
	.4byte gMetatileAttributes_JohtoGymBlackthorn1f
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_JohtoGymBlackthorn2f::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_JohtoGymBlackthorn2f
	.4byte gTilesetPalettes_JohtoGymBlackthorn2f
	.4byte gMetatiles_JohtoGymBlackthorn2f
	.4byte gMetatileAttributes_JohtoGymBlackthorn2f
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgSeafoamGym::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgSeafoamGym
	.4byte gTilesetPalettes_FrlgSeafoamGym
	.4byte gMetatiles_FrlgSeafoamGym
	.4byte gMetatileAttributes_FrlgSeafoamGym
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgPortPassage::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgPortPassage
	.4byte gTilesetPalettes_FrlgPortPassage
	.4byte gMetatiles_FrlgPortPassage
	.4byte gMetatileAttributes_FrlgPortPassage
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgPokecomAdmin::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgPokecomAdmin
	.4byte gTilesetPalettes_FrlgPokecomAdmin
	.4byte gMetatiles_FrlgPokecomAdmin
	.4byte gMetatileAttributes_FrlgPokecomAdmin
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgLeagueWill::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgLeagueWill
	.4byte gTilesetPalettes_FrlgLeagueWill
	.4byte gMetatiles_FrlgLeagueWill
	.4byte gMetatileAttributes_FrlgLeagueWill
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgLeagueKoga::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgLeagueKoga
	.4byte gTilesetPalettes_FrlgLeagueKoga
	.4byte gMetatiles_FrlgLeagueKoga
	.4byte gMetatileAttributes_FrlgLeagueKoga
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgLeagueBruno::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgLeagueBruno
	.4byte gTilesetPalettes_FrlgLeagueBruno
	.4byte gMetatiles_FrlgLeagueBruno
	.4byte gMetatileAttributes_FrlgLeagueBruno
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgLeagueKaren::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgLeagueKaren
	.4byte gTilesetPalettes_FrlgLeagueKaren
	.4byte gMetatiles_FrlgLeagueKaren
	.4byte gMetatileAttributes_FrlgLeagueKaren
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgLeagueLance::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgLeagueLance
	.4byte gTilesetPalettes_FrlgLeagueLance
	.4byte gMetatiles_FrlgLeagueLance
	.4byte gMetatileAttributes_FrlgLeagueLance
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgHallOfFame::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgHallOfFame
	.4byte gTilesetPalettes_FrlgHallOfFame
	.4byte gMetatiles_FrlgHallOfFame
	.4byte gMetatileAttributes_FrlgHallOfFame
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgLab::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgLab
	.4byte gTilesetPalettes_FrlgLab
	.4byte gMetatiles_FrlgLab
	.4byte gMetatileAttributes_FrlgLab
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgGameCorner::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgGameCorner
	.4byte gTilesetPalettes_FrlgGameCorner
	.4byte gMetatiles_FrlgGameCorner
	.4byte gMetatileAttributes_FrlgGameCorner
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgPrizeRoom::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgPrizeRoom
	.4byte gTilesetPalettes_FrlgPrizeRoom
	.4byte gMetatiles_FrlgPrizeRoom
	.4byte gMetatileAttributes_FrlgPrizeRoom
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgRestaurant::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgRestaurant
	.4byte gTilesetPalettes_FrlgRestaurant
	.4byte gMetatiles_FrlgRestaurant
	.4byte gMetatileAttributes_FrlgRestaurant
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgBikeShop::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgBikeShop
	.4byte gTilesetPalettes_FrlgBikeShop
	.4byte gMetatiles_FrlgBikeShop
	.4byte gMetatileAttributes_FrlgBikeShop
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgSafariOffice::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgSafariOffice
	.4byte gTilesetPalettes_FrlgSafariOffice
	.4byte gMetatiles_FrlgSafariOffice
	.4byte gMetatileAttributes_FrlgSafariOffice
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgShip::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgShip
	.4byte gTilesetPalettes_FrlgShip
	.4byte gMetatiles_FrlgShip
	.4byte gMetatileAttributes_FrlgShip
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_EmeraldStation::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_EmeraldStation
	.4byte gTilesetPalettes_EmeraldStation
	.4byte gMetatiles_EmeraldStation
	.4byte gMetatileAttributes_EmeraldStation
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_EmeraldRadioTower::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_EmeraldRadioTower
	.4byte gTilesetPalettes_EmeraldRadioTower
	.4byte gMetatiles_EmeraldRadioTower
	.4byte gMetatileAttributes_EmeraldRadioTower
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgPlayersHouse::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgPlayersHouse
	.4byte gTilesetPalettes_FrlgPlayersHouse
	.4byte gMetatiles_FrlgPlayersHouse
	.4byte gMetatileAttributes_FrlgPlayersHouse
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgPlayersRoom::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgPlayersRoom
	.4byte gTilesetPalettes_FrlgPlayersRoom
	.4byte gMetatiles_FrlgPlayersRoom
	.4byte gMetatileAttributes_FrlgPlayersRoom
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_EmeraldBattleTower::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_EmeraldBattleTower
	.4byte gTilesetPalettes_EmeraldBattleTower
	.4byte gMetatiles_EmeraldBattleTower
	.4byte gMetatileAttributes_EmeraldBattleTower
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgSeaCottage::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgSeaCottage
	.4byte gTilesetPalettes_FrlgSeaCottage
	.4byte gMetatiles_FrlgSeaCottage
	.4byte gMetatileAttributes_FrlgSeaCottage
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgResearchRoom::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgResearchRoom
	.4byte gTilesetPalettes_FrlgResearchRoom
	.4byte gMetatiles_FrlgResearchRoom
	.4byte gMetatileAttributes_FrlgResearchRoom
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgUndergroundPath::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgUndergroundPath
	.4byte gTilesetPalettes_FrlgUndergroundPath
	.4byte gMetatiles_FrlgUndergroundPath
	.4byte gMetatileAttributes_FrlgUndergroundPath
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgSilphCo::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgSilphCo
	.4byte gTilesetPalettes_FrlgSilphCo
	.4byte gMetatiles_FrlgSilphCo
	.4byte gMetatileAttributes_FrlgSilphCo
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_EmeraldSchool::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_EmeraldSchool
	.4byte gTilesetPalettes_EmeraldSchool
	.4byte gMetatiles_EmeraldSchool
	.4byte gMetatileAttributes_EmeraldSchool
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_EmeraldEventsHouse::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_EmeraldEventsHouse
	.4byte gTilesetPalettes_EmeraldEventsHouse
	.4byte gMetatiles_EmeraldEventsHouse
	.4byte gMetatileAttributes_EmeraldEventsHouse
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_EmeraldSpaceCenter::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_EmeraldSpaceCenter
	.4byte gTilesetPalettes_EmeraldSpaceCenter
	.4byte gMetatiles_EmeraldSpaceCenter
	.4byte gMetatileAttributes_EmeraldSpaceCenter
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_EmeraldTatamiHouse::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_EmeraldTatamiHouse
	.4byte gTilesetPalettes_EmeraldTatamiHouse
	.4byte gMetatiles_EmeraldTatamiHouse
	.4byte gMetatileAttributes_EmeraldTatamiHouse
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_EmeraldHerbShop::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_EmeraldHerbShop
	.4byte gTilesetPalettes_EmeraldHerbShop
	.4byte gMetatiles_EmeraldHerbShop
	.4byte gMetatileAttributes_EmeraldHerbShop
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgDayCare::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgDayCare
	.4byte gTilesetPalettes_FrlgDayCare
	.4byte gMetatiles_FrlgDayCare
	.4byte gMetatileAttributes_FrlgDayCare
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_EmeraldArena::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_EmeraldArena
	.4byte gTilesetPalettes_EmeraldArena
	.4byte gMetatiles_EmeraldArena
	.4byte gMetatileAttributes_EmeraldArena
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CdPagodaTower::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CdPagodaTower
	.4byte gTilesetPalettes_CdPagodaTower
	.4byte gMetatiles_CdPagodaTower
	.4byte gMetatileAttributes_CdPagodaTower
	.4byte InitTilesetAnim_CdPagodaTower @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_JohtoTinTower::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_JohtoTinTower
	.4byte gTilesetPalettes_JohtoTinTower
	.4byte gMetatiles_JohtoTinTower
	.4byte gMetatileAttributes_JohtoTinTower
	.4byte InitTilesetAnim_JohtoTinTower @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_JohtoTinTowerRoof::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_JohtoTinTowerRoof
	.4byte gTilesetPalettes_JohtoTinTowerRoof
	.4byte gMetatiles_JohtoTinTowerRoof
	.4byte gMetatileAttributes_JohtoTinTowerRoof
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CdPagodaBurned::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CdPagodaBurned
	.4byte gTilesetPalettes_CdPagodaBurned
	.4byte gMetatiles_CdPagodaBurned
	.4byte gMetatileAttributes_CdPagodaBurned
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_EmSkyLighthouse::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_EmSkyLighthouse
	.4byte gTilesetPalettes_EmSkyLighthouse
	.4byte gMetatiles_EmSkyLighthouse
	.4byte gMetatileAttributes_EmSkyLighthouse
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalTraditionalHouseIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalTraditionalHouseIn
	.4byte gTilesetPalettes_CrystalTraditionalHouseIn
	.4byte gMetatiles_CrystalTraditionalHouseIn
	.4byte gMetatileAttributes_CrystalTraditionalHouseIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalHouseIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalHouseIn
	.4byte gTilesetPalettes_CrystalHouseIn
	.4byte gMetatiles_CrystalHouseIn
	.4byte gMetatileAttributes_CrystalHouseIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalPokecenterIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalPokecenterIn
	.4byte gTilesetPalettes_CrystalPokecenterIn
	.4byte gMetatiles_CrystalPokecenterIn
	.4byte gMetatileAttributes_CrystalPokecenterIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgPokemonCenter::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgPokemonCenter
	.4byte gTilesetPalettes_FrlgPokemonCenter
	.4byte gMetatiles_FrlgPokemonCenter
	.4byte gMetatileAttributes_FrlgPokemonCenter
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgPokemonCenter2F::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgPokemonCenter2F
	.4byte gTilesetPalettes_FrlgPokemonCenter2F
	.4byte gMetatiles_FrlgPokemonCenter2F
	.4byte gMetatileAttributes_FrlgPokemonCenter2F
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalMartIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalMartIn
	.4byte gTilesetPalettes_CrystalMartIn
	.4byte gMetatiles_CrystalMartIn
	.4byte gMetatileAttributes_CrystalMartIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgDeptStore::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgDeptStore
	.4byte gTilesetPalettes_FrlgDeptStore
	.4byte gMetatiles_FrlgDeptStore
	.4byte gMetatileAttributes_FrlgDeptStore
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgDeptRoof::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgDeptRoof
	.4byte gTilesetPalettes_FrlgDeptRoof
	.4byte gMetatiles_FrlgDeptRoof
	.4byte gMetatileAttributes_FrlgDeptRoof
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgDeptElevator::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgDeptElevator
	.4byte gTilesetPalettes_FrlgDeptElevator
	.4byte gMetatiles_FrlgDeptElevator
	.4byte gMetatileAttributes_FrlgDeptElevator
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgGoldenrodRoof::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgGoldenrodRoof
	.4byte gTilesetPalettes_FrlgGoldenrodRoof
	.4byte gMetatiles_FrlgGoldenrodRoof
	.4byte gMetatileAttributes_FrlgGoldenrodRoof
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgMart::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgMart
	.4byte gTilesetPalettes_FrlgMart
	.4byte gMetatiles_FrlgMart
	.4byte gMetatileAttributes_FrlgMart
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalTowerIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalTowerIn
	.4byte gTilesetPalettes_CrystalTowerIn
	.4byte gMetatiles_CrystalTowerIn
	.4byte gMetatileAttributes_CrystalTowerIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalTowerCave::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalTowerCave
	.4byte gTilesetPalettes_CrystalTowerCave
	.4byte gMetatiles_CrystalTowerCave
	.4byte gMetatileAttributes_CrystalTowerCave
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalCaveCave::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalCaveCave
	.4byte gTilesetPalettes_CrystalCaveCave
	.4byte gMetatiles_CrystalCaveCave
	.4byte gMetatileAttributes_CrystalCaveCave
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalChampionsRoomIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalChampionsRoomIn
	.4byte gTilesetPalettes_CrystalChampionsRoomIn
	.4byte gMetatiles_CrystalChampionsRoomIn
	.4byte gMetatileAttributes_CrystalChampionsRoomIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalGameCornerIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalGameCornerIn
	.4byte gTilesetPalettes_CrystalGameCornerIn
	.4byte gMetatiles_CrystalGameCornerIn
	.4byte gMetatileAttributes_CrystalGameCornerIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalLighthouseCave::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalLighthouseCave
	.4byte gTilesetPalettes_CrystalLighthouseCave
	.4byte gMetatiles_CrystalLighthouseCave
	.4byte gMetatileAttributes_CrystalLighthouseCave
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalPortOutG15::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalPortOutG15 - gTilesetTiles_CrystalPortOutG15 @ size of the tile art
	.4byte gTilesetTiles_CrystalPortOutG15
	.4byte gTilesetPalettes_CrystalPortOutG15
	.4byte gMetatiles_CrystalPortOutG15
	.4byte gMetatileAttributes_CrystalPortOutG15
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalUndergroundIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalUndergroundIn
	.4byte gTilesetPalettes_CrystalUndergroundIn
	.4byte gMetatiles_CrystalUndergroundIn
	.4byte gMetatileAttributes_CrystalUndergroundIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalJohtoOlivineOutG22::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalJohtoOlivineOutG22 - gTilesetTiles_CrystalJohtoOlivineOutG22 @ size of the tile art
	.4byte gTilesetTiles_CrystalJohtoOlivineOutG22
	.4byte gTilesetPalettes_CrystalJohtoOlivineOutG22
	.4byte gMetatiles_CrystalJohtoOlivineOutG22
	.4byte gMetatileAttributes_CrystalJohtoOlivineOutG22
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalDarkCaveCave::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalDarkCaveCave
	.4byte gTilesetPalettes_CrystalDarkCaveCave
	.4byte gMetatiles_CrystalDarkCaveCave
	.4byte gMetatileAttributes_CrystalDarkCaveCave
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalBattleTowerOutsideOutG22::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalBattleTowerOutsideOutG22 - gTilesetTiles_CrystalBattleTowerOutsideOutG22 @ size of the tile art
	.4byte gTilesetTiles_CrystalBattleTowerOutsideOutG22
	.4byte gTilesetPalettes_CrystalBattleTowerOutsideOutG22
	.4byte gMetatiles_CrystalBattleTowerOutsideOutG22
	.4byte gMetatileAttributes_CrystalBattleTowerOutsideOutG22
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalJohtoNewBarkOutG24::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalJohtoNewBarkOutG24 - gTilesetTiles_CrystalJohtoNewBarkOutG24 @ size of the tile art
	.4byte gTilesetTiles_CrystalJohtoNewBarkOutG24
	.4byte gTilesetPalettes_CrystalJohtoNewBarkOutG24
	.4byte gMetatiles_CrystalJohtoNewBarkOutG24
	.4byte gMetatileAttributes_CrystalJohtoNewBarkOutG24
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalJohtoNewBarkOutG26::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalJohtoNewBarkOutG26 - gTilesetTiles_CrystalJohtoNewBarkOutG26 @ size of the tile art
	.4byte gTilesetTiles_CrystalJohtoNewBarkOutG26
	.4byte gTilesetPalettes_CrystalJohtoNewBarkOutG26
	.4byte gMetatiles_CrystalJohtoNewBarkOutG26
	.4byte gMetatileAttributes_CrystalJohtoNewBarkOutG26
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalJohtoModernAzaleaOutG8::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalJohtoModernAzaleaOutG8 - gTilesetTiles_CrystalJohtoModernAzaleaOutG8 @ size of the tile art
	.4byte gTilesetTiles_CrystalJohtoModernAzaleaOutG8
	.4byte gTilesetPalettes_CrystalJohtoModernAzaleaOutG8
	.4byte gMetatiles_CrystalJohtoModernAzaleaOutG8
	.4byte gMetatileAttributes_CrystalJohtoModernAzaleaOutG8
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalJohtoModernGoldenrodOutG11::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalJohtoModernGoldenrodOutG11 - gTilesetTiles_CrystalJohtoModernGoldenrodOutG11 @ size of the tile art
	.4byte gTilesetTiles_CrystalJohtoModernGoldenrodOutG11
	.4byte gTilesetPalettes_CrystalJohtoModernGoldenrodOutG11
	.4byte gMetatiles_CrystalJohtoModernGoldenrodOutG11
	.4byte gMetatileAttributes_CrystalJohtoModernGoldenrodOutG11
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalJohtoAzaleaOutG5::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalJohtoAzaleaOutG5 - gTilesetTiles_CrystalJohtoAzaleaOutG5 @ size of the tile art
	.4byte gTilesetTiles_CrystalJohtoAzaleaOutG5
	.4byte gTilesetPalettes_CrystalJohtoAzaleaOutG5
	.4byte gMetatiles_CrystalJohtoAzaleaOutG5
	.4byte gMetatileAttributes_CrystalJohtoAzaleaOutG5
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalParkOutG3::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalParkOutG3 - gTilesetTiles_CrystalParkOutG3 @ size of the tile art
	.4byte gTilesetTiles_CrystalParkOutG3
	.4byte gTilesetPalettes_CrystalParkOutG3
	.4byte gMetatiles_CrystalParkOutG3
	.4byte gMetatileAttributes_CrystalParkOutG3
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalRadioTowerIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalRadioTowerIn
	.4byte gTilesetPalettes_CrystalRadioTowerIn
	.4byte gMetatiles_CrystalRadioTowerIn
	.4byte gMetatileAttributes_CrystalRadioTowerIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalJohtoOutG3::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalJohtoOutG3 - gTilesetTiles_CrystalJohtoOutG3 @ size of the tile art
	.4byte gTilesetTiles_CrystalJohtoOutG3
	.4byte gTilesetPalettes_CrystalJohtoOutG3
	.4byte gMetatiles_CrystalJohtoOutG3
	.4byte gMetatileAttributes_CrystalJohtoOutG3
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalRuinsOfAlphCave::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalRuinsOfAlphCave
	.4byte gTilesetPalettes_CrystalRuinsOfAlphCave
	.4byte gMetatiles_CrystalRuinsOfAlphCave
	.4byte gMetatileAttributes_CrystalRuinsOfAlphCave
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalFacilityIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalFacilityIn
	.4byte gTilesetPalettes_CrystalFacilityIn
	.4byte gMetatiles_CrystalFacilityIn
	.4byte gMetatileAttributes_CrystalFacilityIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalKabutoWordRoomCave::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalKabutoWordRoomCave
	.4byte gTilesetPalettes_CrystalKabutoWordRoomCave
	.4byte gMetatiles_CrystalKabutoWordRoomCave
	.4byte gMetatileAttributes_CrystalKabutoWordRoomCave
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalForestCave::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalForestCave
	.4byte gTilesetPalettes_CrystalForestCave
	.4byte gMetatiles_CrystalForestCave
	.4byte gMetatileAttributes_CrystalForestCave
	.4byte InitTilesetAnim_CrystalForestCave @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalGateCave::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalGateCave
	.4byte gTilesetPalettes_CrystalGateCave
	.4byte gMetatiles_CrystalGateCave
	.4byte gMetatileAttributes_CrystalGateCave
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalUndergroundCave::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalUndergroundCave
	.4byte gTilesetPalettes_CrystalUndergroundCave
	.4byte gMetatiles_CrystalUndergroundCave
	.4byte gMetatileAttributes_CrystalUndergroundCave
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalEliteFourRoomIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalEliteFourRoomIn
	.4byte gTilesetPalettes_CrystalEliteFourRoomIn
	.4byte gMetatiles_CrystalEliteFourRoomIn
	.4byte gMetatileAttributes_CrystalEliteFourRoomIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalLabIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalLabIn
	.4byte gTilesetPalettes_CrystalLabIn
	.4byte gMetatiles_CrystalLabIn
	.4byte gMetatileAttributes_CrystalLabIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalTrainStationIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalTrainStationIn
	.4byte gTilesetPalettes_CrystalTrainStationIn
	.4byte gMetatiles_CrystalTrainStationIn
	.4byte gMetatileAttributes_CrystalTrainStationIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalPokecomCenterIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalPokecomCenterIn
	.4byte gTilesetPalettes_CrystalPokecomCenterIn
	.4byte gMetatiles_CrystalPokecomCenterIn
	.4byte gMetatileAttributes_CrystalPokecomCenterIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalPlayersHouseIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalPlayersHouseIn
	.4byte gTilesetPalettes_CrystalPlayersHouseIn
	.4byte gMetatiles_CrystalPlayersHouseIn
	.4byte gMetatileAttributes_CrystalPlayersHouseIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalPlayersRoomIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalPlayersRoomIn
	.4byte gTilesetPalettes_CrystalPlayersRoomIn
	.4byte gMetatiles_CrystalPlayersRoomIn
	.4byte gMetatileAttributes_CrystalPlayersRoomIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalHoOhWordRoomCave::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalHoOhWordRoomCave
	.4byte gTilesetPalettes_CrystalHoOhWordRoomCave
	.4byte gMetatiles_CrystalHoOhWordRoomCave
	.4byte gMetatileAttributes_CrystalHoOhWordRoomCave
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalOmanyteWordRoomCave::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalOmanyteWordRoomCave
	.4byte gTilesetPalettes_CrystalOmanyteWordRoomCave
	.4byte gMetatiles_CrystalOmanyteWordRoomCave
	.4byte gMetatileAttributes_CrystalOmanyteWordRoomCave
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalAerodactylWordRoomCave::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalAerodactylWordRoomCave
	.4byte gTilesetPalettes_CrystalAerodactylWordRoomCave
	.4byte gMetatiles_CrystalAerodactylWordRoomCave
	.4byte gMetatileAttributes_CrystalAerodactylWordRoomCave
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalEliteFourRoomCave::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalEliteFourRoomCave
	.4byte gTilesetPalettes_CrystalEliteFourRoomCave
	.4byte gMetatiles_CrystalEliteFourRoomCave
	.4byte gMetatileAttributes_CrystalEliteFourRoomCave
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalJohtoAzaleaOutG2::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalJohtoAzaleaOutG2 - gTilesetTiles_CrystalJohtoAzaleaOutG2 @ size of the tile art
	.4byte gTilesetTiles_CrystalJohtoAzaleaOutG2
	.4byte gTilesetPalettes_CrystalJohtoAzaleaOutG2
	.4byte gMetatiles_CrystalJohtoAzaleaOutG2
	.4byte gMetatileAttributes_CrystalJohtoAzaleaOutG2
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalJohtoAzaleaOutG9::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalJohtoAzaleaOutG9 - gTilesetTiles_CrystalJohtoAzaleaOutG9 @ size of the tile art
	.4byte gTilesetTiles_CrystalJohtoAzaleaOutG9
	.4byte gTilesetPalettes_CrystalJohtoAzaleaOutG9
	.4byte gMetatiles_CrystalJohtoAzaleaOutG9
	.4byte gMetatileAttributes_CrystalJohtoAzaleaOutG9
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalFacilityCave::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalFacilityCave
	.4byte gTilesetPalettes_CrystalFacilityCave
	.4byte gMetatiles_CrystalFacilityCave
	.4byte gMetatileAttributes_CrystalFacilityCave
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalIcePathCave::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalIcePathCave
	.4byte gTilesetPalettes_CrystalIcePathCave
	.4byte gMetatiles_CrystalIcePathCave
	.4byte gMetatileAttributes_CrystalIcePathCave
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalJohtoCave::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalJohtoCave
	.4byte gTilesetPalettes_CrystalJohtoCave
	.4byte gMetatiles_CrystalJohtoCave
	.4byte gMetatileAttributes_CrystalJohtoCave
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalTowerOutG15::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalTowerOutG15 - gTilesetTiles_CrystalTowerOutG15 @ size of the tile art
	.4byte gTilesetTiles_CrystalTowerOutG15
	.4byte gTilesetPalettes_CrystalTowerOutG15
	.4byte gMetatiles_CrystalTowerOutG15
	.4byte gMetatileAttributes_CrystalTowerOutG15
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalKantoOutG19::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalKantoOutG19 - gTilesetTiles_CrystalKantoOutG19 @ size of the tile art
	.4byte gTilesetTiles_CrystalKantoOutG19
	.4byte gTilesetPalettes_CrystalKantoOutG19
	.4byte gMetatiles_CrystalKantoOutG19
	.4byte gMetatileAttributes_CrystalKantoOutG19
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalIcePathIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalIcePathIn
	.4byte gTilesetPalettes_CrystalIcePathIn
	.4byte gMetatiles_CrystalIcePathIn
	.4byte gMetatileAttributes_CrystalIcePathIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalLighthouseIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalLighthouseIn
	.4byte gTilesetPalettes_CrystalLighthouseIn
	.4byte gMetatiles_CrystalLighthouseIn
	.4byte gMetatileAttributes_CrystalLighthouseIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalBattleTowerInsideIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalBattleTowerInsideIn
	.4byte gTilesetPalettes_CrystalBattleTowerInsideIn
	.4byte gMetatiles_CrystalBattleTowerInsideIn
	.4byte gMetatileAttributes_CrystalBattleTowerInsideIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalKantoOutG12::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalKantoOutG12 - gTilesetTiles_CrystalKantoOutG12 @ size of the tile art
	.4byte gTilesetTiles_CrystalKantoOutG12
	.4byte gTilesetPalettes_CrystalKantoOutG12
	.4byte gMetatiles_CrystalKantoOutG12
	.4byte gMetatileAttributes_CrystalKantoOutG12
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalKantoOutG25::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalKantoOutG25 - gTilesetTiles_CrystalKantoOutG25 @ size of the tile art
	.4byte gTilesetTiles_CrystalKantoOutG25
	.4byte gTilesetPalettes_CrystalKantoOutG25
	.4byte gMetatiles_CrystalKantoOutG25
	.4byte gMetatileAttributes_CrystalKantoOutG25
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalKantoOutG21::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalKantoOutG21 - gTilesetTiles_CrystalKantoOutG21 @ size of the tile art
	.4byte gTilesetTiles_CrystalKantoOutG21
	.4byte gTilesetPalettes_CrystalKantoOutG21
	.4byte gMetatiles_CrystalKantoOutG21
	.4byte gMetatileAttributes_CrystalKantoOutG21
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalKantoOutG18::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalKantoOutG18 - gTilesetTiles_CrystalKantoOutG18 @ size of the tile art
	.4byte gTilesetTiles_CrystalKantoOutG18
	.4byte gTilesetPalettes_CrystalKantoOutG18
	.4byte gMetatiles_CrystalKantoOutG18
	.4byte gMetatileAttributes_CrystalKantoOutG18
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalKantoOutG7::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalKantoOutG7 - gTilesetTiles_CrystalKantoOutG7 @ size of the tile art
	.4byte gTilesetTiles_CrystalKantoOutG7
	.4byte gTilesetPalettes_CrystalKantoOutG7
	.4byte gMetatiles_CrystalKantoOutG7
	.4byte gMetatileAttributes_CrystalKantoOutG7
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalPortIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalPortIn
	.4byte gTilesetPalettes_CrystalPortIn
	.4byte gMetatiles_CrystalPortIn
	.4byte gMetatileAttributes_CrystalPortIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalMansionIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalMansionIn
	.4byte gTilesetPalettes_CrystalMansionIn
	.4byte gMetatiles_CrystalMansionIn
	.4byte gMetatileAttributes_CrystalMansionIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalKantoOutG17::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalKantoOutG17 - gTilesetTiles_CrystalKantoOutG17 @ size of the tile art
	.4byte gTilesetTiles_CrystalKantoOutG17
	.4byte gTilesetPalettes_CrystalKantoOutG17
	.4byte gMetatiles_CrystalKantoOutG17
	.4byte gMetatileAttributes_CrystalKantoOutG17
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalKantoOutG6::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalKantoOutG6 - gTilesetTiles_CrystalKantoOutG6 @ size of the tile art
	.4byte gTilesetTiles_CrystalKantoOutG6
	.4byte gTilesetPalettes_CrystalKantoOutG6
	.4byte gMetatiles_CrystalKantoOutG6
	.4byte gMetatileAttributes_CrystalKantoOutG6
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalCaveIn::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_CrystalCaveIn
	.4byte gTilesetPalettes_CrystalCaveIn
	.4byte gMetatiles_CrystalCaveIn
	.4byte gMetatileAttributes_CrystalCaveIn
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalKantoOutG13::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalKantoOutG13 - gTilesetTiles_CrystalKantoOutG13 @ size of the tile art
	.4byte gTilesetTiles_CrystalKantoOutG13
	.4byte gTilesetPalettes_CrystalKantoOutG13
	.4byte gMetatiles_CrystalKantoOutG13
	.4byte gMetatileAttributes_CrystalKantoOutG13
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalKantoOutG23::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalKantoOutG23 - gTilesetTiles_CrystalKantoOutG23 @ size of the tile art
	.4byte gTilesetTiles_CrystalKantoOutG23
	.4byte gTilesetPalettes_CrystalKantoOutG23
	.4byte gMetatiles_CrystalKantoOutG23
	.4byte gMetatileAttributes_CrystalKantoOutG23
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalKantoOutG16::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalKantoOutG16 - gTilesetTiles_CrystalKantoOutG16 @ size of the tile art
	.4byte gTilesetTiles_CrystalKantoOutG16
	.4byte gTilesetPalettes_CrystalKantoOutG16
	.4byte gMetatiles_CrystalKantoOutG16
	.4byte gMetatileAttributes_CrystalKantoOutG16
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalKantoOutG14::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalKantoOutG14 - gTilesetTiles_CrystalKantoOutG14 @ size of the tile art
	.4byte gTilesetTiles_CrystalKantoOutG14
	.4byte gTilesetPalettes_CrystalKantoOutG14
	.4byte gMetatiles_CrystalKantoOutG14
	.4byte gMetatileAttributes_CrystalKantoOutG14
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_CrystalKantoOutG15::
	.byte FALSE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte gTilesetTilesEnd_CrystalKantoOutG15 - gTilesetTiles_CrystalKantoOutG15 @ size of the tile art
	.4byte gTilesetTiles_CrystalKantoOutG15
	.4byte gTilesetPalettes_CrystalKantoOutG15
	.4byte gMetatiles_CrystalKantoOutG15
	.4byte gMetatileAttributes_CrystalKantoOutG15
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgCondominiums::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgCondominiums
	.4byte gTilesetPalettes_FrlgCondominiums
	.4byte gMetatiles_FrlgCondominiums
	.4byte gMetatileAttributes_FrlgCondominiums
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides

	.align 2
gTileset_FrlgSchool::
	.byte TRUE @ is compressed
	.byte TRUE @ is secondary tileset
	.2byte 0 @ padding
	.4byte gTilesetTiles_FrlgSchool
	.4byte gTilesetPalettes_FrlgSchool
	.4byte gMetatiles_FrlgSchool
	.4byte gMetatileAttributes_FrlgSchool
	.4byte NULL @ animation callback
	.4byte NULL @ palette overrides
