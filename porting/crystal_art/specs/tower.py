"""Sprout Tower, Burned Tower, Tin Tower, and the Ecruteak/Cianwood/Pewter gyms
(pokecrystal gfx/tilesets/tower.png): FireRed dojo art (gTileset_Building + PewterGym)."""
from art import FR

B = FR('frlg_building.png')

P = FR('frlg_pewter_gym.png')
RULES = {
    0x281: P(0x2C0),                                         # wood floor
    0x284: P(0x2D5), 0x285: P(0x2C9), 0x286: P(0x2CD),       # posts and partition walls
    0x294: P(0x2CF), 0x29B: P(0x2E4),                        # scrolls, vases
    0x28F: P(0x2D6), 0x290: P(0x2DE),                        # gym statue
    0x299: P(0x2E1), 0x29A: P(0x2E1),                        # exit mat
    0x2B0: P(0x2C8), 0x2B1: P(0x2C8),                        # Ecruteak's hidden path: pit and floor look alike
    0x29F: P(0x2CD),                                         # pillars
    0x2A1: P(0x2E1), 0x2A2: P(0x2E1),                        # up mats
    0x287: P(0x2C9), 0x288: P(0x2C9), 0x289: P(0x2C9), 0x28A: P(0x2C9),  # outer walls
    0x282: B(0x017), 0x283: B(0x016),                        # stairs
}

# ---- Sprout Tower's centre pillar, statues, urns; Tin Tower walls -----------
RULES.update({
    0x28B: P(0x2C9), 0x28C: P(0x2C9), 0x28D: P(0x2C9), 0x28E: P(0x2C9),   # swaying pillar
    0x291: P(0x2CD), 0x292: P(0x2CD),                                    # pillar foot
    0x2AF: P(0x2D6), 0x2AB: P(0x2D6),                                    # Bellsprout statues
    0x2AD: P(0x2E4),                                                     # urn
    0x2AC: P(0x2CF), 0x2AE: P(0x2CF),                                    # scrolls
    0x2A5: P(0x2C9), 0x2A6: P(0x2C9), 0x2A7: P(0x2C9), 0x2A9: P(0x2C9),  # Tin Tower walls
    0x2B5: P(0x2C9), 0x2B6: P(0x2C9), 0x2B7: P(0x2C9),
    0x2A4: P(0x2D5), 0x2A8: P(0x2D5),                                    # posts
})
RULES.update({
    0x296: P(0x2CD), 0x2B3: P(0x2CD),                                    # columns
    0x2AA: P(0x2CD),                                                     # Tin Tower roof: where the ridge meets the walk
    0x2B4: P(0x2C9), 0x2B8: P(0x2C9),
    0x295: P(0x2B2),                                                     # gym sign
})
from art import A  # noqa: E402
_ROOF = A('johto_house.png', 1, 0)
RULES.update({0x297: _ROOF, 0x298: _ROOF, 0x29C: _ROOF, 0x29D: _ROOF})  # Tin Tower roof

# ---- rubble (Burned Tower, Pewter and Cianwood gyms): FireRed's Pewter Gym
# boulder on the plank floor; it was drawn as a white partition post
from art import over  # noqa: E402
from interior import key_out  # noqa: E402
RULES[0x29F] = over(P(0x2C0), key_out(P(0x2A2), [(131, 106, 82), (164, 139, 115), (197, 189, 139)]))
