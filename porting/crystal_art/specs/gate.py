"""Route gatehouses (pokecrystal gfx/tilesets/gate.png): FireRed gatehouse
art (gTileset_Building + GenericBuilding2)."""
from art import FR, below_wall

G2 = FR('frlg_generic_building_2.png')
RULES, VARIANTS = {}, {}

BASE = {
    0x281: 0x281, 0x283: 0x284, 0x28A: 0x284, 0x28E: 0x284,  # floor, shaded floor
    0x282: 0x28F,                                            # back wall
    0x285: 0x2C6,                                            # north doorway
    0x28D: 0x2C6,                                            # south exit mat
    0x2AD: 0x2D9, 0x2AE: 0x2DA,                              # side exits
    0x288: 0x2A5, 0x28B: 0x296, 0x287: 0x296, 0x290: 0x296,  # guard counters
    0x28C: 0x28D, 0x289: 0x28D, 0x2BC: 0x28D, 0x28F: 0x295,
    0x2B7: 0x2F1, 0x2BB: 0x2F1, 0x2B4: 0x2F1,                # planters
    0x2BA: 0x2B3,                                            # stairs down
    0x2B0: 0x2DC, 0x2B1: 0x2E4, 0x2B2: 0x2D4,                # PC, notice
}
for q, a in BASE.items():
    RULES[q] = G2(a)
below_wall(VARIANTS, [0x281], [0x282, 0x285], G2(0x284))

# Goldenrod Underground and the National Park gates
from art import FR as _FR  # noqa: E402
from office import refloor  # noqa: E402
_PC = _FR('frlg_pokemon_center.png')
RULES.update({
    0x2B6: refloor(_PC(0x2F5), _PC(0x281), G2(0x281)),       # stools
    0x2B8: G2(0x2E8), 0x2B9: G2(0x2F0),                      # potted plants
    0x2B5: G2(0x2B3),                                        # Underground exit stairs
})
