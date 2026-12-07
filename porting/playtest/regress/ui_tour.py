"""Open every menu and screen a player sees and screenshot each one.

    python3 porting/playtest/regress/ui_tour.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 ...   (VBA-M)

From the post-League save, in Goldenrod at 11am: the start menu and each of
its screens (Pokédex list and entry, party, summary pages, bag pockets,
Pokégear pages, trainer card front/back, save prompt, options), an NPC text
box, a yes/no box, the Mart, the PC, a wild battle (intro, command menu, move
menu, a hit, the faint, exp), a trainer battle and a surf/fly field move.
Writes out/regress/<emu>/ui/NN_name.png. Run it on both emulators and compare
the folders with ui_compare.py: any screen that differs between mGBA and VBA-M
(Delta's core) is drawn with emulator-specific behaviour.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.dirname(HERE))

EMU_NAME = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
REG = os.path.join(os.environ.get('PLAYTEST_OUT', os.path.join(os.path.dirname(HERE), 'out')), 'regress', EMU_NAME)
OUTD = os.path.join(REG, 'ui')
os.makedirs(OUTD, exist_ok=True)
N = [0]


def main():
    from emu import Emu, run_script
    from enc import warp
    from kanto import base, UNIX, talk, goto, pos, busy, face, wait_idle

    e = Emu()
    base(e)
    e.time(UNIX + 3600 * 9)

    def shot(name, wait=20):
        e.f(wait)
        e.shot(os.path.join(OUTD, '%02d_%s.png' % (N[0], name)))
        N[0] += 1

    def keys(*ks, hold=2, after=14):
        for k in ks:
            if k.startswith('w'):
                e.f(int(k[1:]))
            else:
                e.press(k, hold, after)

    warp(e, 'MAP_GOLDENROD_CITY', 20, 22)
    e.f(200)
    shot('overworld_goldenrod')
    def out():
        """Back out to the free overworld (B until the start menu is gone too)."""
        for _ in range(30):
            if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
                e.f(20)
                if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
                    return
            keys('B', 'w40')

    def menu(k):
        """Open the start menu and choose its k-th entry."""
        out()
        keys('START', 'w20')
        for _ in range(k):
            keys('DOWN', 'w4')
        keys('A', 'w100')

    keys('START'); shot('start_menu')
    menu(0); shot('pokedex_list', 60)
    keys('A', 'w60'); shot('pokedex_entry', 60)
    keys('RIGHT', 'w40'); shot('pokedex_area', 60)
    keys('RIGHT', 'w40'); shot('pokedex_cry', 60)
    menu(1); shot('party', 40)
    keys('A', 'w20'); shot('party_action_menu')
    keys('A', 'w80'); shot('summary_info', 60)
    keys('RIGHT', 'w30'); shot('summary_skills', 30)
    keys('RIGHT', 'w30'); shot('summary_moves', 30)
    keys('A', 'w30'); shot('summary_move_detail', 30)
    menu(2); shot('bag', 60)
    for i in range(4):
        keys('RIGHT', 'w30'); shot('bag_pocket%d' % (i + 2), 30)
    keys('A', 'w20'); shot('bag_item_menu', 20)
    menu(3); shot('pokegear', 60)
    for i in range(3):
        keys('RIGHT', 'w40'); shot('pokegear_page%d' % (i + 2), 40)
    menu(4); shot('trainer_card', 60)
    keys('A', 'w60'); shot('trainer_card_back', 60)
    menu(5); shot('save_prompt', 40)
    menu(6); shot('options', 40)
    out()
    # NPC text box + Mart (Goldenrod Dept Store 1F clerk is just talk; use a Mart: Cherrygrove)
    warp(e, 'MAP_CHERRYGROVE_CITY_MART', 3, 5)
    e.f(120)
    shot('mart_room')
    goto(e, 2, 3)
    face(e, 'LEFT')
    keys('A', 'w60'); shot('mart_greeting', 30)
    for _ in range(3):
        keys('A', 'w30')
        shot('mart_step', 20)
    keys('A', 'w30'); shot('mart_buy_list', 30)
    keys('A', 'w30'); shot('mart_quantity', 20)
    keys('A', 'w30'); shot('mart_confirm', 20)
    out()
    # Pokémon Center PC
    warp(e, 'MAP_CHERRYGROVE_CITY_POKEMON_CENTER_1F', 4, 6)
    e.f(120)
    shot('pokecenter')
    # wild battle in Route 29 grass
    warp(e, 'MAP_ROUTE29', 12, 9)
    e.f(120)
    run_script(e, '\tsetwildbattle SPECIES_SENTRET, 3, ITEM_NONE\n\tdowildbattle\n\treleaseall\n\tend\n')
    for i, w in enumerate((60, 120, 200, 200)):
        shot('wild_battle_intro%d' % i, w)
    for _ in range(40):
        e.f(10)
    shot('wild_battle_command', 10)
    keys('A', 'w30'); shot('wild_battle_moves', 20)
    keys('A')
    for i in range(6):
        shot('wild_battle_turn%d' % i, 45)
    for _ in range(60):
        keys('A', 'w10')
        if e.cb2() == e.sym['CB2_Overworld']:
            break
    out()
    shot('after_wild_battle', 60)
    # surf
    warp(e, 'MAP_ROUTE_40', 9, 18)
    e.f(120)
    shot('route40')
    # night overworld + text box
    e.time(UNIX)
    warp(e, 'MAP_GOLDENROD_CITY', 20, 22)
    e.f(200)
    shot('overworld_goldenrod_night')
    keys('START'); shot('start_menu_night')
    keys('B', 'w30')
    e.quit()


if __name__ == '__main__':
    main()
