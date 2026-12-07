"""Cerulean Gym and the port interiors (pokecrystal gfx/tilesets/port.png):
FireRed Cerulean Gym art."""
from art import FR, G

CG = FR('frlg_cerulean_gym.png')
RULES = {
    0x283: G(0x12B), 0x285: G(0x12B), 0x2B0: G(0x12B),       # water (animated)
    0x286: CG(0x2B2), 0x284: CG(0x2B2),                      # walkways
    0x2AA: CG(0x281), 0x288: CG(0x281),                      # tiled floor
    0x281: CG(0x28E),                                        # wall
    0x2AB: CG(0x2D0), 0x2AC: CG(0x2D2),                      # statue
}

# ---- the S.S. Aqua at the Olivine / Vermilion piers ------------------------------
# Crystal's ship tiles, recoloured toward FireRed's S.S. Anne (white hull, navy
# trim) and set on the FireRed sea instead of the GBC water around them.
from art import crystal_object  # noqa: E402
SHIP = set(range(0x28D, 0x2A8)) - {0x2A8}
_SHIP_COLORS = {(222, 255, 222): (248, 248, 248), (115, 139, 255): (120, 160, 232),
                (57, 90, 123): (56, 80, 136), (57, 57, 57): (40, 40, 56),
                (189, 189, 255): (200, 216, 248), (148, 156, 255): (120, 160, 232), (106, 98, 255): (72, 104, 184)}
_GBC_WATER = {(189, 189, 255), (148, 156, 255), (106, 98, 255)}
for _q in SHIP:
    RULES.setdefault(_q, crystal_object(G(0x12B), _SHIP_COLORS, _GBC_WATER))

# Shores: FireRed's rim wherever the water meets a pier or the gym floor.
from art import shore_variants  # noqa: E402
_WATER = {0x283, 0x285, 0x2B0}
VARIANTS = {}
shore_variants(VARIANTS, RULES, _WATER,
               _WATER | SHIP | {0x287, 0x289, 0x28A, 0x28B, 0x299, 0x29A, 0x29D, 0x29E, 0x2A1, 0x2A2})

# ---- gangway ends, the Cerulean Gym mat, stairs to the passage ---------------
from art import flat, piece  # noqa: E402
_SC = FR('frlg_silph_co.png')
RULES.update({
    0x28C: CG(0x2B2),                                        # gangway end: walkway
    0x2AD: FR('frlg_lab.png')(0x291), 0x2AE: FR('frlg_lab.png')(0x291),   # exit mat
    0x2AF: flat(piece(_SC(0x352), (8, 0, 16, 16)), piece(_SC(0x353), (0, 0, 8, 16), (8, 0))),   # stairs down
})
