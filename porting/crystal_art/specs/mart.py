"""Marts and department stores (pokecrystal gfx/tilesets/mart.png): FireRed
Poké Mart art (gTileset_Building + Mart)."""
from art import FR, room_variants

M = FR('frlg_mart.png')
RULES, VARIANTS = {}, {}

BASE = {
    0x2B2: 0x281, 0x283: 0x281, 0x288: 0x281,                # floors
    0x289: 0x2B9,                                            # exit mat
    0x282: 0x28F, 0x28C: 0x28F, 0x284: 0x28E,                # walls, windows, notice
    0x2B5: 0x2A5, 0x28D: 0x2A5, 0x28E: 0x29D, 0x2B6: 0x2AD,  # cashier counter
    0x291: 0x2B3, 0x292: 0x2B4, 0x293: 0x2B4,                # long counters
    0x298: 0x2B3, 0x299: 0x2B4,
    0x28A: 0x2B0, 0x28B: 0x2C0,                              # display cases
    0x28F: 0x2B5,                                            # plant
    0x2A0: 0x293, 0x2A1: 0x29B,                              # drinks fridge
    0x2A2: 0x296, 0x2A3: 0x2A6,                              # short shelf
    0x29A: 0x29E, 0x29B: 0x2AE,                              # tall shelf
    0x29C: 0x29E, 0x29D: 0x29F, 0x29E: 0x2AE, 0x29F: 0x2AF,  # wide shelf
}

# the Mart shared by 13 towns
room_variants(RULES, VARIANTS, BASE, 'mart', '''
2A0 2A0 2B5 2A2 2A0 2A0 29C 29D 29C 29D 29C 29D
2A1 2A1 28D 2A3 2A1 2A1 29E 29F 29E 29F 29E 29F
2B2 2B2 28E 2B2 2B2 2B2 2B2 2B2 2B2 2B2 2B2 2B2
2B2 2B2 28D 2B2 2B2 2B2 2B2 2B2 2B2 2B2 2B2 2B2
2A2 2A2 2B6 2B2 29C 29D 29C 29D 29C 29D 2B2 29A
2A3 2A3 2B2 2B2 29E 29F 29E 29F 29E 29F 2B2 29B
2B2 2B2 2B2 2B2 2B2 2B2 2B2 2B2 2B2 2B2 2B2 29A
2B2 2B2 289 289 2B2 2B2 2B2 2B2 2B2 2B2 2B2 29B
''', '''
293 293 2A5 296 293 293 287 287 287 287 287 287
29B 29B 2A5 2A6 29B 29B 28F 28F 28F 28F 28F 28F
281 281 29D 281 281 281 281 281 281 281 281 281
281 281 2A5 281 281 281 281 281 281 281 281 281
29E 29E 2AD 281 29E 29F 29E 29F 29E 29F 281 296
2AE 2AE 281 281 2AE 2AF 2AE 2AF 2AE 2AF 281 29E
281 281 281 281 281 281 281 281 281 281 281 2A6
281 281 2B9 2B9 281 281 281 281 281 281 281 2AE
''', M)
