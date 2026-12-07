"""Magnet Train stations, Fighting Dojo, Celadon and Viridian Gyms (pokecrystal
gfx/tilesets/train_station.png): FireRed gatehouse, dojo and Celadon Gym art.
FireRed has no train or tracks, so the platform (tracks, the train, the
ticket gates) keeps Crystal's drawing repainted in FireRed's greys, as the
S.S. Aqua is in specs/port.py."""
from art import FR, A, G, _chain, crystal_object, over

G2 = FR('frlg_generic_building_2.png')
C = FR('frlg_celadon_gym.png')
P = FR('frlg_pewter_gym.png')
HEDGE = over(G2(0x281), A('cut_tree.png', 0, 0))
RULES = {
    0x282: G2(0x281), 0x2A9: G2(0x284),                      # station floor
    0x28A: G2(0x28F),                                        # station wall
    0x2A4: P(0x2C0),                                         # wood floor
    0x2A2: C(0x281), 0x2A3: over(C(0x281), A('cut_tree.png', 0, 0)),  # gym lawn, hedges
    0x28C: C(0x2B6),                                         # flower beds
    0x288: G2(0x2C6),                                        # exit mat
    # station hall: seats, planters, ticket machine
    0x281: G2(0x2E6),
    0x28D: G2(0x2F0), 0x2A7: C(0x2B6), 0x2AC: G2(0x2F0),
    0x2AA: G2(0x2DC), 0x2AB: G2(0x2E4),
    # gym statues (Celadon, the Fighting Dojo) on the wood floor
    0x2A5: P(0x2D6), 0x2A6: P(0x2DE), 0x2A9: P(0x2DE),
    0x2A8: P(0x2CF),                                         # dojo scrolls
    # Viridian Gym's hedge maze
    0x28E: HEDGE, 0x28F: HEDGE, 0x2AF: HEDGE, 0x2AD: HEDGE, 0x2AE: HEDGE, 0x2B0: HEDGE,
}

_GREYS = {(246, 230, 213): (248, 248, 240), (156, 156, 156): (197, 197, 189),
          (106, 106, 106): (139, 139, 148), (57, 57, 57): (74, 74, 90),
          (255, 131, 8): (240, 128, 48)}
PLATFORM = [0x283, 0x284, 0x285, 0x286, 0x287, 0x289, 0x28B, 0x29F, 0x2A0, 0x2A1] + list(range(0x291, 0x29F))
for _q in PLATFORM:
    RULES[_q] = crystal_object(G(0x001), _GREYS)

VARIANTS = {}
# the station's back wall is two squares tall: FireRed's moulding on top
_ch, _names = _chain(VARIANTS, 0x28A)
_ch.choosers.append(lambda cell: 'upper' if cell.at(0, 1) in (0x28A, 0x289) and not cell.outside(0, 1) else None)
_names['upper'] = G2(0x287)

# the planters (0x28C over 0x28D) stand in the station halls and on Celadon
# Gym's lawn: a potted plant on the station floor, flowers on the lawn
RULES[0x28D] = C(0x2B7)
_HALL = {0x282, 0x290, 0x2A9, 0x2AC, 0x285}
for _q, _art in ((0x28C, G2(0x2E8)), (0x28D, G2(0x2F0)), (0x2A7, G2(0x2F0))):
    _ch, _names = _chain(VARIANTS, _q)
    _ch.choosers.append(lambda cell: 'hall' if any(cell.at(dx, dy) in _HALL for dx, dy in
                                                   ((-1, 0), (1, 0), (0, -1), (0, 1))) else None)
    _names['hall'] = _art
