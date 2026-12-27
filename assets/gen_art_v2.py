#!/usr/bin/env python3
"""Arte v2 do Juquinha (25/12/2026): cenas fullscreen 233x233 logicas
(exibidas x2 = 466x466) + sprite caramelo detalhado com expressoes.

Desenha em supersample 4x com sombreamento/gradientes (PIL), reduz com
LANCZOS e quantiza pra paleta de 256 cores com dithering -> visual pixel
art rico, perto dos mockups aprovados, sem o bloco 64x64 da v1.
Saidas: PNGs de preview + juquinha_art_v2.h (paleta RGB565 + indices).
"""
import math, random
from PIL import Image, ImageDraw, ImageFont, ImageFilter

SS = 4
W = 233
random.seed(42)

def S(v): return v * SS
def box(x0, y0, x1, y1): return [S(x0), S(y0), S(x1), S(y1)]

FONT_B = "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"
FONT_R = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
def font(sz, bold=True): return ImageFont.truetype(FONT_B if bold else FONT_R, int(S(sz)))

def vgrad(img, top, bottom, y0=0, y1=W):
    d = ImageDraw.Draw(img)
    for y in range(int(S(y0)), int(S(y1))):
        t = (y / SS - y0) / max(1, (y1 - y0))
        c = tuple(int(top[i] + (bottom[i] - top[i]) * t) for i in range(3))
        d.line([(0, y), (S(W), y)], fill=c)

def glow(img, cx, cy, r, color, alpha=90):
    layer = Image.new("RGBA", img.size, (0, 0, 0, 0))
    d = ImageDraw.Draw(layer)
    d.ellipse(box(cx - r, cy - r, cx + r, cy + r), fill=color + (alpha,))
    layer = layer.filter(ImageFilter.GaussianBlur(S(r / 2.2)))
    img.alpha_composite(layer)

def cloud(d, cx, cy, s, col=(255, 244, 230), shade=(240, 200, 190)):
    for dx, dy, r in [(-16, 2, 10), (-6, -4, 13), (6, -3, 12), (16, 3, 9), (0, 4, 12)]:
        d.ellipse(box(cx + (dx - r) * s, cy + (dy - r * .62) * s,
                      cx + (dx + r) * s, cy + (dy + r * .62) * s), fill=shade)
    for dx, dy, r in [(-16, 0, 10), (-6, -6, 13), (6, -5, 12), (16, 1, 9), (0, 2, 12)]:
        d.ellipse(box(cx + (dx - r) * s, cy + (dy - r * .62) * s,
                      cx + (dx + r) * s, cy + (dy + r * .62) * s), fill=col)

def heart(d, cx, cy, s, col=(244, 92, 130)):
    d.ellipse(box(cx - s, cy - s * .75, cx - s * .05, cy + s * .25), fill=col)
    d.ellipse(box(cx + s * .05, cy - s * .75, cx + s, cy + s * .25), fill=col)
    d.polygon([(S(cx - s * .92), S(cy - s * .1)), (S(cx + s * .92), S(cy - s * .1)),
               (S(cx), S(cy + s))], fill=col)
    d.ellipse(box(cx - s * .62, cy - s * .55, cx - s * .3, cy - s * .25), fill=(255, 190, 205))

def wood_sign(d, x0, y0, x1, y1, lines, title_sz=13, sub_sz=7.5):
    d.rounded_rectangle(box(x0, y0, x1, y1), radius=S(5), fill=(122, 78, 44),
                        outline=(74, 44, 24), width=int(S(1.6)))
    for i in range(1, 3):
        yy = y0 + (y1 - y0) * i / 3
        d.line([(S(x0 + 3), S(yy)), (S(x1 - 3), S(yy))], fill=(100, 62, 34), width=int(S(.7)))
    cy = y0 + 3
    for text, sz, col in lines:
        f = font(sz)
        tw = d.textlength(text, font=f) / SS
        d.text((S((x0 + x1) / 2 - tw / 2), S(cy)), text, font=f, fill=col)
        cy += sz + 3.5

def bubble(d, x0, y0, x1, y1, lines, tail_x, sz=10.5):
    d.rounded_rectangle(box(x0, y0, x1, y1), radius=S(9), fill=(255, 248, 235),
                        outline=(90, 58, 38), width=int(S(1.5)))
    d.polygon([(S(tail_x - 6), S(y1 - 2)), (S(tail_x + 7), S(y1 - 2)), (S(tail_x - 2), S(y1 + 10))],
              fill=(255, 248, 235), outline=(90, 58, 38))
    d.line([(S(tail_x - 5), S(y1 - 1.6)), (S(tail_x + 6), S(y1 - 1.6))], fill=(255, 248, 235), width=int(S(2)))
    cy = y0 + 6
    for text in lines:
        f = font(sz)
        tw = d.textlength(text, font=f) / SS
        d.text((S((x0 + x1) / 2 - tw / 2), S(cy)), text, font=f, fill=(74, 48, 32))
        cy += sz + 4

# ---------------------------------------------------------------- cachorro
# Sprite 140x140 logico, sentado de frente, cabeca grande (chibi).
DOG = 140
def draw_dog(expr):
    img = Image.new("RGBA", (S(DOG), S(DOG)), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    fur, fur_d, fur_l = (196, 128, 62), (150, 92, 40), (224, 164, 96)
    cream, cream_d = (252, 238, 214), (232, 208, 172)
    ink = (58, 36, 22)
    ears_up = expr in ("ouvindo",)
    # rabo
    d.polygon([(S(96), S(112)), (S(124), S(96)), (S(128), S(84)), (S(118), S(82)),
               (S(104), S(98)), (S(94), S(104))], fill=fur_d)
    d.ellipse(box(112, 78, 130, 94), fill=fur_l)
    # corpo sentado
    d.ellipse(box(38, 78, 102, 134), fill=fur)
    d.ellipse(box(38, 78, 102, 134), outline=ink, width=int(S(1.4)))
    d.ellipse(box(52, 92, 88, 132), fill=cream)               # barriga
    d.ellipse(box(44, 84, 62, 118), fill=fur_l)               # luz lateral
    # patas dianteiras + pes
    for x in (52, 78):
        d.rounded_rectangle(box(x, 104, x + 11, 132), radius=S(5), fill=fur,
                            outline=ink, width=int(S(1.2)))
        d.ellipse(box(x - 3, 126, x + 14, 136), fill=cream, outline=ink, width=int(S(1.1)))
        for t in (-1, 4):
            d.line([(S(x + 5 + t), S(129)), (S(x + 5 + t), S(134))], fill=ink, width=int(S(.8)))
    for x in (30, 96):                                        # pes traseiros
        d.ellipse(box(x, 122, x + 18, 136), fill=fur_d, outline=ink, width=int(S(1.1)))
    # orelhas
    if ears_up:
        for sx, flip in ((44, 1), (96, -1)):
            d.polygon([(S(sx), S(38)), (S(sx + 4 * flip), S(4)), (S(sx + 20 * flip), S(16)),
                       (S(sx + 18 * flip), S(42))], fill=fur_d, outline=ink)
            d.polygon([(S(sx + 5 * flip), S(34)), (S(sx + 7 * flip), S(13)),
                       (S(sx + 15 * flip), S(20)), (S(sx + 14 * flip), S(36))], fill=(240, 170, 150))
    else:
        droop = 8 if expr in ("puto", "choro", "sono") else 0
        for x0 in (24, 92):
            d.ellipse(box(x0, 26 + droop, x0 + 26, 78 + droop), fill=fur_d, outline=ink, width=int(S(1.4)))
            d.ellipse(box(x0 + 5, 36 + droop, x0 + 19, 70 + droop), fill=(168, 104, 52))
    # cabeca
    d.ellipse(box(30, 14, 110, 92), fill=fur, outline=ink, width=int(S(1.6)))
    d.ellipse(box(38, 20, 74, 52), fill=fur_l)                # luz na testa
    d.ellipse(box(30, 14, 110, 92), outline=ink, width=int(S(1.6)))
    # focinho
    d.ellipse(box(48, 54, 92, 90), fill=cream)
    d.ellipse(box(56, 62, 84, 88), fill=(255, 246, 228))
    # nariz
    d.ellipse(box(62, 56, 78, 68), fill=(46, 30, 26))
    d.ellipse(box(65, 58, 71, 62), fill=(140, 110, 100))
    # bochechas
    for x in (40, 92):
        d.ellipse(box(x, 62, x + 12, 72), fill=(244, 160, 130))
    # olhos + sobrancelhas
    eyes_closed = expr in ("sono", "piscando", "feliz")
    for cx in (52, 88):
        if eyes_closed:
            d.arc(box(cx - 7, 40, cx + 7, 52), start=15, end=165, fill=ink, width=int(S(2.2)))
        elif expr == "sarcastico":
            d.ellipse(box(cx - 6, 42, cx + 6, 54), fill=(40, 26, 20))
            d.ellipse(box(cx - 2, 43, cx + 2, 48), fill=(255, 255, 255))
            d.rectangle(box(cx - 8, 38, cx + 8, 46), fill=fur)   # palpebra pesada
            d.line([(S(cx - 8), S(46)), (S(cx + 8), S(46))], fill=ink, width=int(S(1.8)))
        else:
            d.ellipse(box(cx - 7, 38, cx + 7, 56), fill=(40, 26, 20))
            d.ellipse(box(cx - 3, 40, cx + 2, 47), fill=(255, 255, 255))
            d.ellipse(box(cx + 2, 49, cx + 5, 53), fill=(255, 220, 190))
    brow = {"puto": ((44, 34, 60, 42), (96, 34, 80, 42)),
            "choro": ((44, 40, 60, 33), (96, 40, 80, 33)),
            "sarcastico": ((44, 36, 60, 34), (96, 32, 80, 36)),
            "ouvindo": ((44, 33, 60, 31), (96, 33, 80, 31))}.get(expr)
    if brow:
        for (x0, y0, x1, y1) in brow:
            d.line([(S(x0), S(y0)), (S(x1), S(y1))], fill=ink, width=int(S(2.6)))
    # boca por expressao / visema
    if expr in ("feliz", "ouvindo"):
        d.pieslice(box(58, 64, 82, 88), start=10, end=170, fill=(120, 52, 48), outline=ink, width=int(S(1.2)))
        d.ellipse(box(63, 76, 77, 90), fill=(244, 130, 150), outline=ink, width=int(S(1)))
        d.line([(S(70), S(80)), (S(70), S(88))], fill=(210, 96, 118), width=int(S(1.2)))
    elif expr == "puto":
        d.rounded_rectangle(box(58, 72, 82, 84), radius=S(3), fill=(255, 252, 246),
                            outline=ink, width=int(S(1.4)))
        for x in (64, 70, 76):
            d.line([(S(x), S(72)), (S(x), S(84))], fill=ink, width=int(S(1)))
        d.line([(S(58), S(78)), (S(82), S(78))], fill=ink, width=int(S(1)))
        d.polygon([(S(60), S(72)), (S(64), S(72)), (S(62), S(79))], fill=(255, 255, 255), outline=ink)
        d.polygon([(S(76), S(72)), (S(80), S(72)), (S(78), S(79))], fill=(255, 255, 255), outline=ink)
        for x, y in ((34, 30), (104, 26)):                    # veia de raiva
            d.line([(S(x - 4), S(y)), (S(x + 4), S(y))], fill=(220, 60, 60), width=int(S(2)))
            d.line([(S(x), S(y - 4)), (S(x), S(y + 4))], fill=(220, 60, 60), width=int(S(2)))
    elif expr == "choro":
        d.arc(box(60, 74, 80, 90), start=200, end=340, fill=ink, width=int(S(2.2)))
        for x in (42, 94):
            d.polygon([(S(x), S(56)), (S(x - 4), S(68)), (S(x + 4), S(68))], fill=(110, 190, 245))
            d.ellipse(box(x - 4, 64, x + 4, 74), fill=(110, 190, 245))
            d.ellipse(box(x - 2, 66, x + 1, 70), fill=(210, 240, 255))
    elif expr == "sarcastico":
        d.arc(box(58, 62, 84, 82), start=20, end=130, fill=ink, width=int(S(2.2)))
    elif expr == "sono":
        d.ellipse(box(64, 72, 76, 84), fill=(120, 52, 48), outline=ink, width=int(S(1.2)))
        f = font(13)
        for i, (x, y, sz) in enumerate(((104, 30, 10), (114, 18, 13), (126, 4, 16))):
            d.text((S(x), S(y)), "z", font=font(sz), fill=(150, 180, 240))
    elif expr.startswith("fala"):
        v = expr[-1]
        if v == "0":
            d.arc(box(60, 64, 80, 80), start=15, end=165, fill=ink, width=int(S(2.2)))
        elif v == "1":
            d.ellipse(box(61, 70, 79, 82), fill=(120, 52, 48), outline=ink, width=int(S(1.2)))
            d.ellipse(box(64, 76, 76, 82), fill=(244, 130, 150))
        elif v == "2":
            d.ellipse(box(58, 68, 82, 90), fill=(120, 52, 48), outline=ink, width=int(S(1.3)))
            d.ellipse(box(63, 79, 77, 90), fill=(244, 130, 150))
            d.rectangle(box(62, 68, 78, 73), fill=(255, 252, 246))
        else:
            d.ellipse(box(63, 70, 77, 84), fill=(120, 52, 48), outline=ink, width=int(S(1.3)))
            d.ellipse(box(66, 73, 74, 81), fill=(90, 36, 36))
    else:  # neutro / piscando
        d.arc(box(58, 62, 70, 76), start=15, end=165, fill=ink, width=int(S(2)))
        d.arc(box(70, 62, 82, 76), start=15, end=165, fill=ink, width=int(S(2)))
    # coleira verde + medalha
    d.arc(box(44, 78, 96, 104), start=15, end=165, fill=(34, 140, 84), width=int(S(6)))
    d.ellipse(box(63, 94, 77, 108), fill=(250, 196, 64), outline=(170, 120, 30), width=int(S(1.2)))
    heart(d, 70, 100, 4.2, col=(196, 128, 62))
    return img

# ---------------------------------------------------------------- cenas
def scene_home():
    img = Image.new("RGBA", (S(W), S(W)), (0, 0, 0, 255))
    vgrad(img, (86, 140, 205), (250, 190, 120), 0, 150)
    d = ImageDraw.Draw(img)
    glow(img, 118, 118, 42, (255, 205, 110), 120)
    d = ImageDraw.Draw(img)
    d.ellipse(box(104, 104, 132, 132), fill=(255, 224, 140))
    cloud(d, 92, 42, .8); cloud(d, 160, 30, .62); cloud(d, 52, 66, .5)
    # lua crescente
    d.ellipse(box(196, 26, 212, 42), fill=(252, 240, 190))
    d.ellipse(box(202, 23, 216, 39), fill=(104, 152, 208))
    # morros distantes
    d.ellipse(box(-40, 108, 110, 168), fill=(96, 150, 96))
    d.ellipse(box(120, 104, 280, 170), fill=(84, 138, 90))
    # casinha direita
    d.rectangle(box(168, 96, 224, 158), fill=(250, 236, 210), outline=(120, 84, 54), width=int(S(1.4)))
    for yy in range(104, 156, 9):
        d.line([(S(169), S(yy)), (S(223), S(yy))], fill=(238, 216, 184), width=int(S(1)))
    d.polygon([(S(160), S(98)), (S(196), S(66)), (S(232), S(98))], fill=(176, 84, 58), outline=(110, 52, 36))
    for i in range(5):
        d.line([(S(168 + i * 3), S(94 - i * 5)), (S(224 - i * 3), S(94 - i * 5))],
               fill=(150, 66, 46), width=int(S(1.4)))
    d.rectangle(box(188, 122, 206, 158), fill=(128, 80, 46), outline=(84, 50, 28), width=int(S(1.4)))
    d.ellipse(box(201, 138, 205, 142), fill=(250, 200, 80))
    for x in (174, 210):
        d.rectangle(box(x, 106, x + 12, 120), fill=(255, 214, 130), outline=(120, 84, 54), width=int(S(1.3)))
        d.line([(S(x + 6), S(106)), (S(x + 6), S(120))], fill=(120, 84, 54), width=int(S(1)))
        d.line([(S(x), S(113)), (S(x + 12), S(113))], fill=(120, 84, 54), width=int(S(1)))
    # cerca
    for x in range(138, 168, 8):
        d.rectangle(box(x, 140, x + 4, 158), fill=(146, 102, 62), outline=(100, 68, 40), width=int(S(.7)))
    d.rectangle(box(136, 146, 170, 149), fill=(146, 102, 62))
    # grama
    vgrad(img, (92, 176, 84), (44, 120, 52), 150, W)
    d = ImageDraw.Draw(img)
    d.ellipse(box(-30, 138, 150, 190), fill=(104, 186, 88))
    d.ellipse(box(90, 142, 270, 196), fill=(88, 168, 78))
    # caminho de terra
    d.polygon([(S(196), S(158)), (S(208), S(158)), (S(226), S(233)), (S(178), S(233))], fill=(214, 178, 128))
    for _ in range(26):
        x, y = random.uniform(186, 218), random.uniform(164, 228)
        d.ellipse(box(x, y, x + random.uniform(2, 5), y + 2), fill=(192, 154, 104))
    # jabuticabeira esquerda
    d.polygon([(S(34), S(168)), (S(42), S(104)), (S(50), S(104)), (S(56), S(168))], fill=(104, 70, 44))
    for x1, y1 in ((16, 66), (30, 48), (58, 44), (76, 64)):
        d.line([(S(46), S(112)), (S(x1), S(y1))], fill=(104, 70, 44), width=int(S(5)))
    for _ in range(90):
        cx, cy = random.gauss(46, 30), random.gauss(58, 26)
        r = random.uniform(9, 19)
        col = random.choice([(52, 128, 62), (66, 150, 70), (42, 110, 56), (84, 168, 80), (58, 140, 88)])
        d.ellipse(box(cx - r, cy - r * .8, cx + r, cy + r * .8), fill=col)
    for _ in range(46):  # jabuticabas no tronco e copa
        if random.random() < .45:
            x, y = random.uniform(36, 56), random.uniform(104, 164)
        else:
            x, y = random.gauss(46, 27), random.gauss(62, 24)
        r = random.uniform(2.4, 3.8)
        d.ellipse(box(x - r, y - r, x + r, y + r), fill=(52, 34, 84))
        d.ellipse(box(x - r * .45, y - r * .55, x, y - r * .1), fill=(150, 130, 200))
    for _ in range(20):  # flores rosas na copa
        x, y = random.gauss(46, 30), random.gauss(54, 24)
        d.ellipse(box(x - 2, y - 2, x + 2, y + 2), fill=(248, 168, 196))
    # arbustos + flores + grama detalhe
    for cx in (18, 84, 132, 222):
        for _ in range(14):
            x, y = cx + random.gauss(0, 10), 162 + random.gauss(0, 6)
            r = random.uniform(6, 11)
            d.ellipse(box(x - r, y - r * .7, x + r, y + r * .7),
                      fill=random.choice([(58, 142, 66), (74, 162, 74), (46, 122, 58)]))
    for _ in range(240):
        x, y = random.uniform(0, W), random.uniform(158, W)
        d.line([(S(x), S(y)), (S(x + random.uniform(-1.5, 1.5)), S(y - random.uniform(3, 7)))],
               fill=random.choice([(120, 200, 96), (70, 160, 72), (150, 216, 110)]), width=int(S(.9)))
    for _ in range(52):
        x, y = random.uniform(2, W - 2), random.uniform(164, W - 4)
        col = random.choice([(248, 130, 170), (252, 210, 90), (255, 255, 255), (196, 150, 240)])
        for dx, dy in ((-2, 0), (2, 0), (0, -2), (0, 2)):
            d.ellipse(box(x + dx - 1.6, y + dy - 1.6, x + dx + 1.6, y + dy + 1.6), fill=col)
        d.ellipse(box(x - 1.2, y - 1.2, x + 1.2, y + 1.2), fill=(250, 180, 60))
    for x, y, r in ((24, 206, 6), (208, 196, 5), (150, 220, 4)):
        d.ellipse(box(x - r, y - r * .6, x + r, y + r * .6), fill=(168, 168, 160), outline=(120, 120, 112), width=int(S(.8)))
    # borboleta
    for dx in (-6, 6):
        d.ellipse(box(128 + dx - 6, 84, 128 + dx + 6, 96), fill=(150, 92, 210))
    d.ellipse(box(126, 86, 130, 98), fill=(70, 44, 90))
    # HUD: coracao + barra, plaquinha relogio, placa nome, dots
    heart(d, 30, 32, 7)
    d.rounded_rectangle(box(46, 29, 76, 38), radius=S(4), fill=(70, 44, 40), outline=(40, 26, 24), width=int(S(1)))
    d.rounded_rectangle(box(47.5, 30.5, 66, 36.5), radius=S(3), fill=(244, 120, 150))
    wood_sign(d, 14, 46, 92, 68, [("   15:30", 13, (255, 238, 200))])
    d.ellipse(box(23, 52, 33, 62), fill=(255, 248, 230), outline=(90, 58, 38), width=int(S(1)))
    d.line([(S(28), S(57)), (S(28), S(53))], fill=(90, 58, 38), width=int(S(1.2)))
    d.line([(S(28), S(57)), (S(31), S(58))], fill=(90, 58, 38), width=int(S(1.2)))
    wood_sign(d, 52, 196, 182, 228, [("Juquinha", 14, (255, 226, 170)),
                                     ("Oi! Vamos brincar?", 8, (255, 244, 220))])
    heart(d, 168, 207, 5)
    for i, x in enumerate((104, 117, 130)):
        d.ellipse(box(x - 3, 224, x + 3, 230), fill=(255, 255, 255) if i == 0 else (200, 220, 200))
    return img

def office_base(warm=(146, 96, 58)):
    img = Image.new("RGBA", (S(W), S(W)), (0, 0, 0, 255))
    vgrad(img, (168, 116, 72), (120, 76, 46), 0, 178)
    d = ImageDraw.Draw(img)
    for x in range(0, W, 29):  # paineis de madeira
        d.line([(S(x), 0), (S(x), S(178))], fill=(138, 92, 56), width=int(S(1.4)))
    for _ in range(40):
        x, y = random.uniform(0, W), random.uniform(0, 170)
        d.line([(S(x), S(y)), (S(x), S(y + random.uniform(8, 26)))], fill=(150, 102, 64), width=int(S(.8)))
    # quadro na parede
    d.rectangle(box(96, 18, 148, 62), fill=(110, 72, 42), outline=(74, 46, 26), width=int(S(2)))
    vgrad(img, (120, 180, 220), (250, 200, 130), 22, 58)
    d = ImageDraw.Draw(img)
    d.rectangle(box(100, 22, 144, 58), outline=(74, 46, 26), width=int(S(1)))
    d.ellipse(box(108, 28, 120, 40), fill=(255, 224, 140))
    d.polygon([(S(100), S(58)), (S(122), S(40)), (S(144), S(58))], fill=(86, 150, 84))
    # planta pendurada esquerda
    d.rectangle(box(26, 30, 48, 42), fill=(176, 96, 64), outline=(120, 62, 40), width=int(S(1.2)))
    for _ in range(46):
        x = random.gauss(37, 13); y = 40 + abs(random.gauss(0, 26))
        r = random.uniform(3.5, 7)
        d.ellipse(box(x - r, y - r * .7, x + r, y + r * .7),
                  fill=random.choice([(58, 142, 66), (74, 162, 74), (44, 118, 56)]))
    # estante direita
    d.rectangle(box(176, 44, 228, 168), fill=(104, 66, 40), outline=(70, 42, 24), width=int(S(1.6)))
    book_cols = [(196, 84, 84), (84, 130, 196), (96, 176, 110), (240, 190, 90), (160, 110, 200), (240, 140, 90)]
    for shelf_y in (78, 112, 146):
        x = 180
        while x < 218:
            bw = random.uniform(4, 7); bh = random.uniform(20, 30)
            d.rectangle(box(x, shelf_y - bh + 22, x + bw, shelf_y + 22),
                        fill=random.choice(book_cols), outline=(60, 40, 30), width=int(S(.6)))
            x += bw + 1.2
        d.rectangle(box(177, shelf_y + 22, 227, shelf_y + 26), fill=(84, 52, 32))
    d.rectangle(box(196, 52, 216, 72), fill=(250, 236, 210), outline=(120, 84, 54), width=int(S(1.2)))
    heart(d, 206, 62, 5.5)
    # luminaria esquerda
    glow(img, 44, 118, 40, (255, 205, 120), 110)
    d = ImageDraw.Draw(img)
    d.line([(S(30), S(168)), (S(40), S(122))], fill=(70, 52, 40), width=int(S(3.4)))
    d.ellipse(box(18, 164, 44, 172), fill=(70, 52, 40))
    d.polygon([(S(30), S(104)), (S(58), S(112)), (S(52), S(128)), (S(32), S(122))],
              fill=(250, 196, 96), outline=(150, 104, 44))
    d.ellipse(box(38, 116, 52, 126), fill=(255, 240, 190))
    # mesa
    vgrad(img, (160, 104, 60), (112, 68, 38), 176, W)
    d = ImageDraw.Draw(img)
    d.rectangle(box(0, 174, W, 180), fill=(186, 128, 76))
    for _ in range(24):
        y = random.uniform(184, 228)
        d.line([(0, S(y)), (S(W), S(y + random.uniform(-3, 3)))], fill=(132, 84, 48), width=int(S(.9)))
    # tapete
    d.ellipse(box(140, 204, 236, 240), fill=(178, 84, 84))
    d.ellipse(box(152, 210, 224, 236), fill=(206, 120, 104))
    d.ellipse(box(166, 216, 210, 232), fill=(178, 84, 84))
    return img

def scene_escuta():
    img = office_base()
    d = ImageDraw.Draw(img)
    # laptop
    d.polygon([(S(128), S(150)), (S(176), S(142)), (S(176), S(182)), (S(128), S(188))],
              fill=(86, 92, 110), outline=(50, 54, 70))
    d.polygon([(S(118), S(188)), (S(186), S(182)), (S(196), S(196)), (S(126), S(202))],
              fill=(110, 116, 134), outline=(60, 64, 82))
    heart(d, 152, 162, 5, col=(244, 150, 170))
    # caneca + papeis
    d.rounded_rectangle(box(52, 182, 76, 204), radius=S(4), fill=(252, 246, 238),
                        outline=(150, 120, 100), width=int(S(1.2)))
    d.arc(box(72, 186, 86, 200), start=270, end=90, fill=(252, 246, 238), width=int(S(3.4)))
    heart(d, 64, 193, 5.5)
    d.polygon([(S(88), S(200)), (S(122), S(196)), (S(126), S(208)), (S(92), S(212))], fill=(252, 248, 238))
    for i in range(3):
        d.line([(S(94), S(201 + i * 3.4)), (S(118), S(198 + i * 3.4))], fill=(170, 160, 150), width=int(S(1)))
    # planta direita baixa
    for _ in range(26):
        x, y = random.gauss(206, 12), random.gauss(168, 10)
        r = random.uniform(4, 8)
        d.ellipse(box(x - r, y - r * .7, x + r, y + r * .7),
                  fill=random.choice([(58, 142, 66), (84, 172, 80)]))
    d.polygon([(S(196), S(178)), (S(218), S(178)), (S(214), S(194)), (S(200), S(194))],
              fill=(196, 110, 72), outline=(140, 74, 46))
    bubble(d, 50, 30, 188, 80, ["Ouvindo...", "pode falar comigo!"], tail_x=100, sz=11)
    heart(d, 178, 72, 5)
    # ondas sonoras
    for i, col in enumerate([(250, 200, 90), (120, 220, 170), (110, 190, 245)]):
        r = 12 + i * 9
        d.arc(box(150 - r, 118 - r, 150 + r, 118 + r), start=300, end=60, fill=col, width=int(S(3)))
    # barra waveform
    d.rounded_rectangle(box(48, 204, 186, 220), radius=S(6), fill=(96, 60, 38),
                        outline=(64, 38, 22), width=int(S(1.2)))
    cols = [(244, 130, 170), (250, 200, 90), (120, 220, 170), (110, 190, 245)]
    for i in range(22):
        x = 58 + i * 5.6; h = 3 + 6 * abs(math.sin(i * 1.7))
        d.rounded_rectangle(box(x, 212 - h / 2, x + 2.6, 212 + h / 2), radius=S(1.3), fill=cols[i % 4])
    # mic icon
    d.rounded_rectangle(box(192, 40, 216, 64), radius=S(6), fill=(70, 52, 66), outline=(40, 30, 40), width=int(S(1.2)))
    d.rounded_rectangle(box(200, 46, 208, 56), radius=S(4), fill=(255, 255, 255))
    d.arc(box(197, 50, 211, 62), start=0, end=180, fill=(255, 255, 255), width=int(S(2)))
    return img

def scene_respondendo():
    img = office_base()
    d = ImageDraw.Draw(img)
    d.polygon([(S(128), S(150)), (S(176), S(142)), (S(176), S(182)), (S(128), S(188))],
              fill=(86, 92, 110), outline=(50, 54, 70))
    d.polygon([(S(118), S(188)), (S(186), S(182)), (S(196), S(196)), (S(126), S(202))],
              fill=(110, 116, 134), outline=(60, 64, 82))
    heart(d, 152, 162, 5, col=(244, 150, 170))
    d.rounded_rectangle(box(52, 182, 76, 204), radius=S(4), fill=(252, 246, 238),
                        outline=(150, 120, 100), width=int(S(1.2)))
    heart(d, 64, 193, 5.5)
    bubble(d, 96, 30, 222, 96, ["Entendi!", "Amanha as 9h te", "lembro do passeio," , "pode deixar!"],
           tail_x=118, sz=10)
    # notas musicais
    for x, y, col in ((196, 116, (244, 130, 170)), (214, 100, (250, 200, 90))):
        d.ellipse(box(x, y + 8, x + 8, y + 14), fill=col)
        d.line([(S(x + 8), S(y + 10)), (S(x + 8), S(y - 6))], fill=col, width=int(S(2.2)))
        d.polygon([(S(x + 8), S(y - 6)), (S(x + 15), S(y - 3)), (S(x + 8), S(y + 1))], fill=col)
    d.rounded_rectangle(box(48, 204, 186, 220), radius=S(6), fill=(96, 60, 38),
                        outline=(64, 38, 22), width=int(S(1.2)))
    cols = [(244, 130, 170), (250, 200, 90), (120, 220, 170), (110, 190, 245)]
    for i in range(22):
        x = 58 + i * 5.6; h = 3 + 6 * abs(math.sin(i * 2.3 + 1))
        d.rounded_rectangle(box(x, 212 - h / 2, x + 2.6, 212 + h / 2), radius=S(1.3), fill=cols[i % 4])
    return img

# ---------------------------------------------------------------- export
def finalize(img, size):
    img = img.resize((size, size), Image.LANCZOS)
    return img

def quantize(img, colors=256):
    return img.convert("RGB").quantize(colors=colors, dither=Image.Dither.NONE)

def rgb565(r, g, b):
    return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)

def emit_indexed(f, name, qimg, transparent_from=None):
    pal = qimg.getpalette()
    w, h = qimg.size
    f.write(f"static const uint16_t {name}_pal[256] = {{\n")
    for i in range(256):
        f.write(f"0x{rgb565(pal[i*3], pal[i*3+1], pal[i*3+2]):04x},")
        if i % 12 == 11: f.write("\n")
    f.write("\n};\n")
    data = list(qimg.getdata())
    if transparent_from is not None:
        # indice 0 = transparente: remapeia
        alpha = transparent_from.resize((w, h), Image.LANCZOS).split()[3]
        adata = list(alpha.getdata())
        used = sorted(set(v for v, a in zip(data, adata) if a > 110))
        remap = {old: i + 1 for i, old in enumerate(used[:255])}
        newpal = [0] + [rgb565(pal[o*3], pal[o*3+1], pal[o*3+2]) for o in used[:255]]
        newpal += [0] * (256 - len(newpal))
        f.seek(f.tell())  # paleta ja escrita; reescreve abaixo nao — ver nota
        data = [remap.get(v, 0) if a > 110 else 0 for v, a in zip(data, adata)]
        return newpal, data, w, h
    f.write(f"static const uint8_t {name}[{w*h}] = {{\n")
    for i, v in enumerate(data):
        f.write(f"{v},")
        if i % 24 == 23: f.write("\n")
    f.write("\n};\n")
    return None, data, w, h

def main():
    import os
    here = os.path.dirname(os.path.abspath(__file__))
    scenes = {"home": scene_home(), "escuta": scene_escuta(), "respondendo": scene_respondendo()}
    exprs = ["neutro", "feliz", "piscando", "ouvindo", "fala0", "fala1", "fala2", "fala3",
             "puto", "sarcastico", "choro", "sono"]
    dogs = {e: draw_dog(e) for e in exprs}
    # previews compostos (o que a tela mostra)
    place = {"home": ("feliz", 59, 80, 0.82), "escuta": ("ouvindo", 36, 76, 0.88), "respondendo": ("fala2", 20, 78, 0.92)}
    for name, bg in scenes.items():
        e, x, y, sc = place[name]
        comp = bg.copy()
        dog = dogs[e].resize((int(S(DOG) * sc), int(S(DOG) * sc)), Image.LANCZOS)
        comp.alpha_composite(dog, (S(x), S(y)))
        prev = finalize(comp, 466)
        # mascara circular (AMOLED redonda)
        mask = Image.new("L", (466, 466), 0)
        ImageDraw.Draw(mask).ellipse([0, 0, 465, 465], fill=255)
        out = Image.new("RGB", (466, 466), (0, 0, 0))
        out.paste(prev.convert("RGB"), (0, 0), mask)
        out.save(os.path.join(here, f"v2_preview_{name}.png"))
        finalize(bg, W).convert("RGB").save(os.path.join(here, f"v2_bg_{name}.png"))
    sheet = Image.new("RGBA", (S(DOG) * 4, S(DOG) * 3), (40, 40, 48, 255))
    for i, e in enumerate(exprs):
        sheet.alpha_composite(dogs[e], (S(DOG) * (i % 4), S(DOG) * (i // 4)))
    finalize(sheet, DOG * 4).convert("RGB").save(os.path.join(here, "v2_dog_sheet.png"))
    # header C
    with open(os.path.join(here, "juquinha_art_v2.h"), "w") as f:
        f.write("/* Arte v2 gerada por assets/gen_art_v2.py — nao editar a mao.\n"
                " * Cenas 233x233 indexadas (x2 = 466), sprite 140x140 indexado\n"
                " * (indice 0 = transparente). */\n#pragma once\n#include <stdint.h>\n")
        f.write(f"#define JQ_ART_W {W}\n#define JQ_DOG_W {DOG}\n")
        for name, bg in scenes.items():
            q = quantize(finalize(bg, W))
            emit_indexed(f, f"jq_bg_{name}", q)
        for e in exprs:
            small = finalize(dogs[e], DOG)
            q = quantize(small)
            # paleta com transparente no indice 0
            pal = q.getpalette()
            alpha = small.split()[3]
            data = list(q.getdata()); adata = list(alpha.getdata())
            used = sorted(set(v for v, a in zip(data, adata) if a > 110))[:255]
            remap = {old: i + 1 for i, old in enumerate(used)}
            newpal = [0] + [rgb565(pal[o*3], pal[o*3+1], pal[o*3+2]) for o in used]
            newpal += [0] * (256 - len(newpal))
            f.write(f"static const uint16_t jq_dog_{e}_pal[256] = {{\n")
            for i, v in enumerate(newpal):
                f.write(f"0x{v:04x},")
                if i % 12 == 11: f.write("\n")
            f.write("\n};\n")
            data = [remap.get(v, 0) if a > 110 else 0 for v, a in zip(data, adata)]
            f.write(f"static const uint8_t jq_dog_{e}[{DOG*DOG}] = {{\n")
            for i, v in enumerate(data):
                f.write(f"{v},")
                if i % 24 == 23: f.write("\n")
            f.write("\n};\n")
    print("ok: previews + juquinha_art_v2.h")

if __name__ == "__main__":
    main()
