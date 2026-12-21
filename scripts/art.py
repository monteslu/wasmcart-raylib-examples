"""Package native Romdev frames and render transparent launcher lettering."""
from PIL import Image, ImageDraw, ImageFont
from pathlib import Path
from shutil import copyfile
import json
import sys


def lettering(draw, center, label, size, color, width):
    while True:
        font = ImageFont.truetype('ports/rink/assets/fonts/russo_one_regular.ttf', size)
        if font.getlength(label) <= width:
            break
        size -= 1
    draw.text(center, label, color, font, anchor='mm')


# Portraits, square icons and backgrounds are captured directly from the games.
def package_3d():
    gallery = {
        'hydro': ('HYDRO RUSH', '3bf6ff', 62, 467, 1718, 'Slingshot|Racing Vega|Sunset roll'),
        'neon': ('NEON PURSUIT', 'ff5293', 58, 528, 991, 'Returning a drone strike|Seafront getaway|Breaking contact'),
        'wildwood': ('WILDWOOD', 'ffee85', 391, 828, 1390, 'Pip takes the lead|Ash lands a slam|Wisp glides'),
        'crystal': ('CRYSTAL DEPTHS', '75fff5', 79, 780, 1390, "Garden shrine|Starwell prisms|Vault hydra"),
        'starbreaker': ('STARBREAKER', 'ff9564', 20, 247, 918, 'City airspace|Dogfight|Flagship battle'),
        'ironworks': ('IRONWORKS', 'ffb633', 62, 372, 925, 'Smelter|Waterworks|Sky Dock'),
    }
    for name, (title, accent, first, second, third, labels) in gallery.items():
        src = Path('out/gate') / name
        dest = Path('art') / name
        dest.mkdir(parents=True, exist_ok=True)
        spec = {key: key+'.png' for key in ('icon', 'cover', 'background', 'title', 'logo')}
        for key in ('icon', 'cover', 'background', 'title'):
            source = src.parent / 'wire' if name == 'neon' and key == 'title' else src
            copyfile(source / spec[key], dest / spec[key])
        spec['screenshots'] = []
        for i, (frame, caption) in enumerate(zip((f'tick-{first}', f'tick-{second}', f'tick-{third}'),
                                                 labels.split('|')), 1):
            filename = f'screenshot-{i}.png'
            copyfile(src / (frame+'.png'), dest / filename)
            spec['screenshots'].append(dict(path=filename, label=caption))
        for stage, tick, label in {
            'neon': [('skyjack', 95, 'Helmet view · EMP'), ('skyjack', 511, 'Motorcycle getaway'),
                     ('fence', 330, 'Copying the records'), ('wire', 687, 'Jun at the terminal'),
                     ('city', 1380, 'Port Coral map'), ('city', 1595, 'Quinn’s garage'),
                     ('city', 2400, 'Escaping in the V8'), ('press', 140, 'Pier Wheel'),
                     ('press', 415, 'North Light'), ('press', 1060, 'South Sails'),
                     ('gallery', 322, 'Orchid Gallery'), ('gallery', 590, 'The diamond'),
                     ('gallery', 918, 'Ruby detour'), ('yard', 1265, 'Getaway at the docks'),
                     ('glass', 115, 'Time the reload'), ('glass', 124, 'Chain discharge'),
                     ('rider', 116, 'Seawall impact'), ('smash', 332, 'Patrol shunt')],
            'crystal': [('crystal', 1450, 'Prism cut'), ('crystal', 1610, 'Last crown')],
            'hydro': [('hydro', 407, 'Cockpit roll'), ('hydro', 840, 'The Narrows')],
            'wildwood': [('wildwood', 1720, 'Fern charges'), ('wildwood', 1850, 'Breaking the binding'),
                         ('canopy', 712, 'Pip scales the high trail'), ('canopy', 820, 'The firebird'),
                         ('bloom', 1062, 'The windflower crossing')],
            'ironworks': [('ironworks', 1330, 'Dynamo'), ('ironworks', 1855, 'Meltdown'),
                          ('crane', 49, 'Swinging a powder cell'), ('crane', 453, 'Lining up a double')],
            'starbreaker': [('starbreaker', 1365, 'Clearing the airlock'),
                            ('starbreaker', 1517, 'Reverse the current'),
                            ('starbreaker', 1766, 'Drawing the strike'),
                            ('starbreaker', 1877, 'Friendly fire'),
                            ('starbreaker', 2074, 'The reactor'),
                            ('starbreaker', 1227, 'Towing an escape pod'),
                            ('starbreaker', 1299, 'Docking collar')],
        }.get(name, []):
            filename = f'screenshot-{len(spec["screenshots"])+1}.png'
            copyfile(Path('out/gate') / stage / f'tick-{tick}.png', dest / filename)
            spec['screenshots'].append(dict(path=filename, label=label))
        logo = Image.new('RGBA', (1280, 240))
        draw = ImageDraw.Draw(logo)
        for offset, color in ((10, '#081426'), (5, '#'+accent), (0, '#ffffff')):
            lettering(draw, (640-offset//2, 115+offset), title, 188, color, 1250)
        logo.save(dest / spec['logo'])
        (dest / 'art.json').write_text(json.dumps(spec, indent=2)+'\n')


def classics():
    selections = {
        'sunskip': ([52, 1290, 978], 'Ferry approach|Fighting the lighthouse fire|Hoisting the survivor|Race start|First gate|Fuel pickup'),
        'court': ([1, 3, 5], 'First serve|Comet return|Starfall|Team serve|In the air|Return volley'),
        'brine': ([414, 1320, 703, 1970, 3650], 'Docking at the wreck|The predator|Radio salon|Rescue pods|Turbine hall'),
        'reef': ([1, 5, 11], 'First clash|Trident|Burst|Pearl rush|Pulse|Crown chase'),
        'circuit': ([6, 3, 8], 'Rail reversal|Dodge the surge|Shield pickup|Return the plasma|Break the shield|Final attack'),
        'moth': ([], 'Honeybank|Wildfire Fen|Dawn Chorus|Double loop|Amber Vale|Last pond'),
    }
    for name, (frames, labels) in selections.items():
        src = Path('out/gate') / name
        dest = Path('art') / name
        spec = json.loads((dest/'art.json').read_text())
        for key in ('icon', 'cover', 'background', 'title'):
            spec[key] = key+'.png'
            copyfile(src / spec[key], dest / spec[key])
        prefix = 'tick' if name in ('brine', 'sunskip') else 'play'
        shots = [f'{prefix}-{frame}' for frame in frames]
        if name == 'court':
            shots[2] = 'tick-132'
        if name == 'reef':
            shots = ['tick-240', 'tick-689', 'tick-907'] + shots
        if name == 'moth':
            shots = ['../gardens/tick-139', '../gardens/tick-992', '../gardens/tick-2907',
                     'tick-165', 'tick-1470', 'tick-2450']
        if name == 'circuit':
            shots.extend(['tick-85', 'tick-1145', 'tick-1422'])
        if name in ('sunskip', 'court'):
            shots.extend(['multi-1', 'multi-2', 'multi-3'])
        spec['screenshots'] = [dict(path=f'screenshot-{i+1}.png') for i in range(len(shots))]
        for shot, label, item in zip(shots, labels.split('|'), spec['screenshots'], strict=True):
            copyfile(src / (shot+'.png'), dest / item['path'])
            item['label'] = label
        if name == 'circuit':
            copyfile(src / 'play-1.png', Path('games/circuit/first-round.png'))
        (dest/'art.json').write_text(json.dumps(spec, indent=2)+'\n')


if __name__ == '__main__':
    if sys.argv[1:] == ['--3d']:
        package_3d()
    elif sys.argv[1:] == ['--classics']:
        classics()
    else:
        raise SystemExit('Usage: python3 scripts/art.py --3d | --classics')
