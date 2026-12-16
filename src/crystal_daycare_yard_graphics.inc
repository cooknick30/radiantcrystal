/* Original LoadOverworldMonIcon selects a menu icon from the deposited
 * species. Reuse the existing official GBA menu-icon sheets/palettes, without
 * adding object graphics IDs, assets or any save fields. */
#define CRYSTAL_YARD_PALETTE_TAG 0xDCA0
extern const u8 Route34_EventScript_CrystalDaycareMon1[];
extern const u8 Route34_EventScript_CrystalDaycareMon2[];
extern const u8 Route34_EventScript_LegacyDecorationDormant[];
static const u8 sCrystalYardTransparentTiles[512] = {0};
static EWRAM_DATA struct
{
    struct ObjectEventGraphicsInfo info[2];
    struct SpriteFrameImage images[2][9];
    u16 species[2];
    /* What info[] was last built from. The object code asks for a yard
     * Pokemon's graphics many times a frame; building it each time (decrypting
     * the parent, scanning every sprite's palette) cost two frames in three. */
    bool8 built[2];
    const struct SaveBlock1 *builtFor[2];
    u16 builtSpecies[2];
} sCrystalYardGraphics = {0};

/* A yard object's sprite is about to be made (map load, walking into view,
 * return from a menu or a battle): build its graphics and load its palette
 * afresh on the next request. */
static void CrystalDaycareYardForgetGraphics(u8 localId, u8 mapNum, u8 mapGroup)
{
    if ((localId == 8 || localId == 9)
     && mapNum == MAP_NUM(ROUTE34) && mapGroup == MAP_GROUP(ROUTE34))
        sCrystalYardGraphics.built[localId - 8] = FALSE;
}

static bool8 CrystalDaycareYardGraphicsBuilt(u8 slot)
{
    return sCrystalYardGraphics.built[slot]
        && sCrystalYardGraphics.builtFor[slot] == gSaveBlock1Ptr
        && sCrystalYardGraphics.builtSpecies[slot] == CrystalDaycareYardParentSpecies(slot);
}

static bool8 CrystalDaycareYardMap(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(ROUTE34)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(ROUTE34);
}

static bool8 CrystalDaycareYardTemplate(u8 slot)
{
    const struct ObjectEventTemplate *object;
    const u8 *script;
    /* The converted Crystal Route 34 has 13 objects (the old map had 14);
     * the yard mons are local ids 8 and 9 at template indices 7 and 8 in both. */
    if (slot > 1 || !CrystalDaycareYardMap() || gMapHeader.events == NULL
     || gMapHeader.events->objectEvents == NULL || gMapHeader.events->objectEventCount < 9)
        return FALSE;
    object = &gMapHeader.events->objectEvents[slot + 7];
    script = slot ? Route34_EventScript_CrystalDaycareMon2 : Route34_EventScript_CrystalDaycareMon1;
    return object->localId == slot + 8 && object->script == script
        && object->graphicsId == (slot ? OBJ_EVENT_GFX_VAR_F : OBJ_EVENT_GFX_VAR_E);
}

/* Keep the old14 template indices so normal Continue can refresh scripts by
 * index without moving trainers or losing saved NPC movement. The added
 * local10 decoration is a dormant compatibility slot, never a live object. */
static bool8 CrystalDaycareYardSuppressedObject(u8 localId, u8 mapNum, u8 mapGroup)
{
    const struct ObjectEventTemplate *object;
    if (!CheckSaveBlockMagic() || !CrystalDaycareYardMap()
     || mapNum != MAP_NUM(ROUTE34) || mapGroup != MAP_GROUP(ROUTE34)) return FALSE;
    if (localId == 8 || localId == 9)
        return CrystalDaycareYardTemplate(localId - 8)
            && !CrystalDaycareYardParentSpecies(localId - 8);
    if (localId != 10 || gMapHeader.events == NULL
     || gMapHeader.events->objectEvents == NULL || gMapHeader.events->objectEventCount != 14) return FALSE;
    object = &gMapHeader.events->objectEvents[9];
    return object->localId == 10 && object->graphicsId == OBJ_EVENT_GFX_WOOPER
        && object->script == Route34_EventScript_LegacyDecorationDormant;
}

/* Also resolve cached16px R2 placeholders before resume allocates sprite tiles.
 * Outside CRD1, preserve the old two static decoration graphics as fallback. */
static bool8 CrystalDaycareResolveYardObjectGraphics(struct ObjectEvent *object)
{
    u8 slot;
    if (object->localId < 8 || object->localId > 9
     || object->mapGroup != MAP_GROUP(ROUTE34) || object->mapNum != MAP_NUM(ROUTE34)) return FALSE;
    slot = object->localId - 8;
    if (!CrystalDaycareYardTemplate(slot)) return FALSE;
    object->graphicsId = CheckSaveBlockMagic()
        ? (slot ? OBJ_EVENT_GFX_VAR_F : OBJ_EVENT_GFX_VAR_E)
        : (slot ? OBJ_EVENT_GFX_MARILL : OBJ_EVENT_GFX_SENTRET);
    return TRUE;
}


static bool8 CrystalDaycareYardUsesOwnPalette(u8 graphicsId)
{
    if (!CheckSaveBlockMagic()) return FALSE;
    if (graphicsId == OBJ_EVENT_GFX_VAR_E) return CrystalDaycareYardTemplate(0);
    if (graphicsId == OBJ_EVENT_GFX_VAR_F) return CrystalDaycareYardTemplate(1);
    return FALSE;
}

static bool8 CrystalDaycareYardPaletteBanksFree(void)
{
    u8 i;
    for (i = 0; i < MAX_SPRITES; i++)
        if (gSprites[i].inUse && (gSprites[i].oam.paletteNum == 10 || gSprites[i].oam.paletteNum == 11)
         && !CrystalDaycareYardOwnsSpritePalette(&gSprites[i])) return FALSE;
    return TRUE;
}

static bool8 CrystalDaycareYardPaletteMatches(u8 slot, const u16 *palette)
{
    u8 i;
    for (i = 0; i < 16; i++)
        if (gPlttBufferPreDN[0x100 + slot * 16 + i] != palette[i]) return FALSE;
    return TRUE;
}

static const struct ObjectEventGraphicsInfo *CrystalDaycareYardGraphicsInfo(u8 graphicsId)
{
    static const u8 frame[9] = {0, 0, 0, 1, 0, 1, 0, 1, 0};
    struct ObjectEventGraphicsInfo *info;
    const u8 *tiles;
    const u16 *palette;
    u16 species;
    u8 slot, paletteSlot, i;
    if (graphicsId != OBJ_EVENT_GFX_VAR_E && graphicsId != OBJ_EVENT_GFX_VAR_F) return NULL;
    slot = graphicsId == OBJ_EVENT_GFX_VAR_F;
    if (!CrystalDaycareYardTemplate(slot)) return NULL;
    if (!CheckSaveBlockMagic())
        return slot ? &gObjectEventGraphicsInfo_Marill : &gObjectEventGraphicsInfo_Sentret;
    info = &sCrystalYardGraphics.info[slot];
    if (CrystalDaycareYardGraphicsBuilt(slot)) return info;
    species = CrystalDaycareYardParentSpecies(slot);
    sCrystalYardGraphics.built[slot] = TRUE;
    sCrystalYardGraphics.builtFor[slot] = gSaveBlock1Ptr;
    sCrystalYardGraphics.builtSpecies[slot] = species;
    *info = gObjectEventGraphicsInfo_Lugia; /* Existing32x32 OAM/allocation. */
    info->paletteTag1 = 0xFFFF;
    info->paletteTag2 = OBJ_EVENT_PAL_TAG_NONE;
    info->disableReflectionPaletteLoad = TRUE;
    info->images = sCrystalYardGraphics.images[slot];
    paletteSlot = 10 + slot;
    if (!species || !CrystalDaycareYardPaletteBanksFree())
    {
        /* Resource failure must not use palette255 or overrun a16px tile
         * allocation. Keep a transparent32px object; next map reload retries. */
        info->paletteSlot = 2;
        info->inanimate = TRUE;
        sCrystalYardGraphics.species[slot] = 0;
        for (i = 0; i < 9; i++)
        {
            sCrystalYardGraphics.images[slot][i].data = sCrystalYardTransparentTiles;
            sCrystalYardGraphics.images[slot][i].size = 512;
        }
        return info;
    }
    /* Weather owns dynamic12/13. Keep14/15 free for ordinary field effects.
     * Route34 has no normal special object using reserved10/11. */
    palette = GetValidMonIconPalettePtr(species);
    if (sCrystalYardGraphics.species[slot] != species
     || !CrystalDaycareYardPaletteMatches(paletteSlot, palette))
        LoadPaletteDayNight(palette, 0x100 + paletteSlot * 16, 32);
    info->paletteSlot = paletteSlot;
    info->inanimate = FALSE;
    sCrystalYardGraphics.species[slot] = species;
    tiles = GetMonIconTiles(species, FALSE);
    for (i = 0; i < 9; i++)
    {
        sCrystalYardGraphics.images[slot][i].data = tiles + frame[i] * 512;
        sCrystalYardGraphics.images[slot][i].size = 512;
    }
    return info;
}
