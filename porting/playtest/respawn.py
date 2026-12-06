"""Crystal's Pokemon Center respawn: walking into a town's Pokemon Center from outside
makes that town the blackout point (warp_connection.asm), in Johto and in Kanto.

    python3 porting/playtest/respawn.py [Town ...]
"""
import sys, os, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from kanto import *

TOWNS = ['NewBarkTown', 'CherrygroveCity', 'VioletCity', 'Route32', 'AzaleaTown', 'GoldenrodCity',
         'EcruteakCity', 'OlivineCity', 'CianwoodCity', 'MahoganyTown', 'LakeOfRage', 'BlackthornCity',
         'SilverCaveOutside', 'PalletTown', 'ViridianCity', 'PewterCity', 'CeruleanCity', 'Route10North',
         'LavenderTown', 'VermilionCity', 'SaffronCity', 'CeladonCity', 'FuchsiaCity', 'CinnabarIsland',
         'Route23']
CENTERS = ('Pokecenter1F', 'PokemonCenter_1F', 'POKECENTER_1F', 'POKEMON_CENTER_1F', 'POKECOM_CENTER')


def center_door(town):
    j = json.load(open(os.path.join(ROMDIR, 'data/maps', town, 'map.json')))
    for w in j.get('warp_events', []):
        if any(c.upper() in w['dest_map'].upper() for c in CENTERS):
            return j['id'], w['x'], w['y']
    return j['id'], None, None


def main(towns):
    e = Emu(save=OUT + '/respawn.sav')
    base(e)
    bad = []
    for town in towns:
        mapc, x, y = center_door(town)
        if x is None:
            print('%-18s no Pokemon Center door' % town); continue
        warp(e, mapc, x, y + 1)
        walk(e, 'UP', 1, stop_on_script=False)
        for _ in range(100):
            if map_name(e) != mapc and not busy(e): break
            e.f(10)
        e.f(30)
        h = last_heal(e)
        ok = h[0] == mapc
        print('%-18s %-28s respawn -> %s (%d,%d) %s' % (town, map_name(e), h[0], h[1], h[2], 'OK' if ok else 'FAIL'), flush=True)
        if not ok: bad.append(town)
    # a blackout sends the player to the last town entered
    warp(e, 'MAP_ROUTE_9', 10, 10)
    run_script(e, '\tspecial SetCB2WhiteOut\n\twaitstate\n\tend\n')
    for _ in range(200):
        e.f(10)
        if map_name(e) != 'MAP_ROUTE_9' and not busy(e): break
    e.f(60)
    print('blackout ->', map_name(e), pos(e), flush=True)
    return bad


if __name__ == '__main__':
    bad = main(sys.argv[1:] or TOWNS)
    print('FAILED:' if bad else 'all OK', ' '.join(bad))
    sys.exit(1 if bad else 0)
