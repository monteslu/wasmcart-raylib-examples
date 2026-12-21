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
        'hydro': ('HYDRO RUSH', '3bf6ff', 107, 840, 1780, 'Jump timing|Perfect landing|Sunset finish'),
        'neon': ('NEON PURSUIT', 'ff5293', 253, 490, 760, 'Interception|Skybridge|Underpass'),
        'wildwood': ('WILDWOOD', 'ffee85', 120, 1880, 2277, 'Sky chain|Autumn leap|The keepers'),
        'crystal': ('CRYSTAL DEPTHS', '75fff5', 72, 156, 580, 'First pulse|Shattering a spire|Gem rush'),
        'starbreaker': ('STARBREAKER', 'ff9564', 216, 782, 915, 'Overdrive|The flagship|Counter burst'),
        'ironworks': ('IRONWORKS', 'ffb633', 372, 1330, 1855, 'Perfect magnet|Rotor arms|Meltdown'),
    }
    for name, (title, accent, first, second, third, labels) in gallery.items():
        src = Path('out/gate') / name
        dest = Path('art') / name
        dest.mkdir(parents=True, exist_ok=True)
        spec = {key: key+'.png' for key in ('icon', 'cover', 'background', 'title', 'logo')}
        for key in ('icon', 'cover', 'background', 'title'):
            copyfile(src / spec[key], dest / spec[key])
        spec['screenshots'] = []
        for i, (frame, caption) in enumerate(zip((f'tick-{first}', f'tick-{second}', f'tick-{third}'),
                                                 labels.split('|')), 1):
            filename = f'screenshot-{i}.png'
            copyfile(src / (frame+'.png'), dest / filename)
            spec['screenshots'].append(dict(path=filename, label=caption))
        logo = Image.new('RGBA', (1280, 240))
        draw = ImageDraw.Draw(logo)
        for offset, color in ((10, '#081426'), (5, '#'+accent), (0, '#ffffff')):
            lettering(draw, (640-offset//2, 115+offset), title, 188, color, 1250)
        logo.save(dest / spec['logo'])
        (dest / 'art.json').write_text(json.dumps(spec, indent=2)+'\n')


def classics():
    for name in ('sunskip','court','brine','reef','circuit','moth'):
        src = Path('out/gate') / name
        dest = Path('art') / name
        spec = json.loads((dest/'art.json').read_text())
        for key in ('icon', 'cover', 'background', 'title'):
            spec[key] = key+'.png'
            copyfile(src / spec[key], dest / spec[key])
        (dest/'art.json').write_text(json.dumps(spec, indent=2)+'\n')


if __name__ == '__main__':
    if sys.argv[1:] == ['--3d']:
        package_3d()
    elif sys.argv[1:] == ['--classics']:
        classics()
    else:
        raise SystemExit('Usage: python3 scripts/art.py --3d | --classics')
