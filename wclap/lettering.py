"""Sets the labels in Rechoir's pictures in Jersey 10, VT323 and Source Sans 3:
python3 wclap/lettering.py <the original's resource folder> <VT323-Regular.ttf> <Jersey10-Regular.ttf> <SourceSans3[wght].ttf> <output folder>

Every label is taken out by repeating the background beside it (it only changes from top to bottom), and drawn again in the
same box and colour. All other pixels stay as they are. Needs Pillow and NumPy."""
import sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont

WHITE, PINK, DARK = (255, 255, 255), (243, 179, 166), (55, 55, 55)
# text, box of the original's letters (left, top, right, bottom), column with only background, colour
TITLE = [("RE", (15, 17, 41, 31), 5, DARK), ("CHOIR", (71, 17, 139, 31), 62, PINK)]
LABELS = [("VERSION", (885, 21, 937, 30), 875, PINK), ("PLUGIN BY IGORSKI.NL", (436, 572, 577, 581), 420, WHITE)] + [
    (text, (left, top, right, top + 9), 985 if top in (242, 277, 477, 507) else left - 8, WHITE) for text, left, right, top in (
        ("DELAY", 271, 308, 104), ("PITCH", 801, 836, 104), ("FREEZE", 566, 609, 242), ("TIME", 108, 139, 277), ("FDBK.", 267, 301, 277),
        ("MIX", 432, 457, 277), ("SHIFT", 724, 758, 277), ("SCALE", 884, 920, 277), ("CHOIR", 260, 297, 333), ("DECIMATOR", 545, 615, 333),
        ("FILTER", 801, 841, 333), ("MOD", 53, 80, 477), ("SYNC", 271, 302, 477), ("ODD", 163, 186, 507), ("EVEN", 385, 415, 507),
        ("GRIT", 560, 588, 507), ("CUTOFF", 722, 765, 507), ("RES.", 891, 915, 507))]
# the marks around the Scale knob: first and last angle in degrees, clockwise from the top
CENTRE, BASE, TOP = (900, 219), 71.3, 79.7
RING = [("OFF", 226.6, 241.2), ("NEUTRAL", 258.1, 292), ("HAPPY", 315, 340.2), ("SAD", 21.2, 37.3), ("DARK", 72.3, 94), ("EVIL", 126.6, 143)]
LINES = [248.6, 299.3, 358, 56.6, 103]


def letters(text, width, height, font, gap):
    """the text's coverage (0..1) with a border of a pixel, capitals as high as the box; letters are stretched to fill its width"""
    s = 16
    scale = 1000 * height * s / -ImageFont.truetype(font, 1000).getbbox("H", anchor="ls")[1]
    f = ImageFont.truetype(font, scale)
    boxes = [f.getbbox(c, anchor="ls") if c != " " else (0, 0, 3 * s, 0) for c in text]
    ink, gaps = sum(b[2] - b[0] for b in boxes), gap * s * (len(text) - 1)
    stretch = (width * s - gaps) / ink
    m = Image.new("L", (round((width + 2) * s / stretch), (height + 2) * s))
    draw, x = ImageDraw.Draw(m), s / stretch
    for c, b in zip(text, boxes):
        draw.text((x - b[0], (height + 1) * s), c, font=f, fill=255, anchor="ls")
        x += b[2] - b[0] + gap * s / stretch
    return np.asarray(m.resize((width + 2, height + 2), Image.BOX), float)[..., None] / 255


def ring(shape, font):
    k, half = 8, 100
    m, size = Image.new("L", (2 * half * k, 2 * half * k)), (TOP - BASE) * k / 0.66
    f = ImageFont.truetype(font, size)
    f.set_variation_by_axes([400])
    for text, first, last in RING:
        widths = [f.getlength(c) for c in text]
        span, x = np.radians(last - first) * BASE * k, 0
        stretch = span / sum(widths)
        for c, w in zip(text, widths):
            angle = first + np.degrees((x + w / 2) * stretch / (BASE * k))
            one = Image.new("L", m.size)
            ImageDraw.Draw(one).text((half * k, (half - BASE) * k), c, font=f, fill=255, anchor="ms")
            m.paste(255, mask=one.rotate(-angle, Image.BICUBIC))
            x += w
    draw = ImageDraw.Draw(m)
    for angle in LINES:
        s, c = np.sin(np.radians(angle)), -np.cos(np.radians(angle))
        draw.line([(half + r * v) * k for r in (68, 80) for v in (s, c)], fill=255, width=round(0.8 * k))
    cover = np.zeros(shape)
    x, y = CENTRE[0] - half, CENTRE[1] - half
    cover[y:y + 2 * half, x:x + 2 * half] = np.asarray(m.resize((2 * half, 2 * half), Image.BOX), float) / 255
    return cover


def main(folder, title, labels, sans, output):
    picture = np.array(Image.open(f"{folder}/background.png").convert("RGB")).astype(float)
    result = picture.copy()
    for font, gap, texts in ((title, 4, TITLE), (labels, 1, LABELS)):
        for text, (left, top, right, bottom), clean, colour in texts:
            area = result[top - 1:bottom + 1, left - 1:right + 1]
            area[:] = picture[top - 1:bottom + 1, clean][:, None]
            area += letters(text, right - left, bottom - top, font, gap) * (np.array(colour) - area)
    yy, xx = np.mgrid[:picture.shape[0], :picture.shape[1]]
    around = np.hypot(xx - CENTRE[0], yy - CENTRE[1])
    marks = (around > 66) & (around < 83) & (yy < 277)
    result[marks] = np.broadcast_to(picture[:, 985][:, None], picture.shape)[marks]
    result += ring(picture.shape[:2], sans)[..., None] * 0.45 * (np.array((32, 32, 48)) - result)
    Image.fromarray(result.round().astype(np.uint8)).save(f"{output}/background.png", optimize=True)

    version = np.array(Image.open(f"{folder}/version.png").convert("RGB")).astype(float)
    version[:] = version[0, 0]
    area = version[:, 9:41]
    area += letters("1.0.0", 30, 9, labels, 2)[:version.shape[0]] * (np.array(PINK) - area)
    Image.fromarray(version.round().astype(np.uint8)).save(f"{output}/version.png", optimize=True)


main(*sys.argv[1:])
